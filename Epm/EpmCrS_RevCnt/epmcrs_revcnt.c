/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "epmcrs_revcnt_inf.h"

#ifndef EPMCRS_REVSTRTCONT_SC
    #error >>>> 'EPMCRS_REVSTRTCONT_SC' not defined!
#endif
#ifndef EPMCRS_RESLTOTREV_SC
    #error >>>> 'EPMCRS_RESLTOTREV_SC' not defined!
#endif
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Maximum allowed engine revolution counter difference */
#define MAXENREVCNT   (MAXUINT16-(2 << REVCNT_RES_EXP))
#define MAXREVCNTDIFF (MAXENREVCNT/2)
/* Mask out the high significant 14 bits of GT1 */
#define REVCNTMSK    0x00fffC00UL
/* Shift value to adjust result masked by REVCNTMSK in word */
#define GT1ADJ       10
/* Maximum number of GT1 revolution counter */
#define MAXREVCNT    (1024 << REVCNT_RES_EXP)


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */

#if (TOTENGREV_SC==1)
static bool                 EpmCrS_stEEPReadSuccesful;/* EEP read status */
static bool                 EpmCrS_stEEPWriteActive;  /* Atempt EEP write in Post drive */
static bool                 EpmCrS_stRevCntIniFlag;   /* Flag of initialization status of EpmCrS_numRevCntCur */
static uint16               EpmCrS_numRevCntCur;      /* Current Value of EpmCrs_ctRevCnt */
static uint16               EpmCrS_numRevCntThres;    /* Threshold for next 1000 cycle counter increment */
static Eep_EpmCrS_EngRev_t  EpmCrS_EEPData;           /* EEPROM handling for EpmCrS_numRevCntCur
                                                      , EpmCrS_numRevCntThres */
#endif /*(TOTENGREV_SC==1)*/

/**
 ***************************************************************************************************
 * Initialization of engine revolution counter.
 *
 * After reset of the control unit, the engine revolution counter EpmCrS_ctRevCnt is set to zero.
 * The total number of Engine Revolutions EpmCrS_ctEngRevTot and residue value is obtained form the
 * EEPROM.
 * This is an internal function. Not visible for user.
 *
 * \param None
 * \return There is no real return value. The encapsulated variable EpmCrS_ctRevCnt is set to 0.
 * \retval None
 * \seealso Set the encapsulated variable EpmCrS_ctRevCnt to 0.
 * \usedresources EpmCrS_ctRevCnt
 ***************************************************************************************************
 */
void EpmCrS_RevCnt_Proc_IniEnd(void)
{
    EpmCrS_ctRevCnt = (1 << REVCNT_RES_EXP);

    #if (TOTENGREV_SC==1)
    EpmCrS_stRevCntIniFlag = TRUE;
    EpmCrS_stEEPWriteActive = FALSE;
    if(Eep_ReadRam(EEP_EPMCRS_ENGREV, &EpmCrS_EEPData) == EEP_READRAM_I_SUCCEEDED)
    {
        EpmCrS_stEEPReadSuccesful = TRUE;

        /* Initialize total revolution from EEPROM */
        #if(EPMCRS_RESLTOTREV_SC == 0)
            EpmCrS_ctEngRevTot = EpmCrS_EEPData.ctEngRevTot_u32;
        #elif(EPMCRS_RESLTOTREV_SC == 1)
            EpmCrS_ctEngRevTot100 = EpmCrS_EEPData.ctEngRevTot_u32;
        #elif(EPMCRS_RESLTOTREV_SC == 2)
            EpmCrS_ctEngRevTot10 = EpmCrS_EEPData.ctEngRevTot_u32;
        #else
            /*Do Nothing*/
        #endif
        EpmCrS_numRevCntThres = EpmCrS_EEPData.numRevCntThres_u16;
    }
    else
    {
        EpmCrS_stEEPReadSuccesful = FALSE;
    }
    #endif /*(TOTENGREV_SC==1)*/
}

/**
 ***************************************************************************************************
 * Initialization of EpmCrS_ctRevIni
 * Initialize a local revolution counter EpmCrS_numRevCntCur
 * \param None
 * \retval None
 ***************************************************************************************************
 */
void EpmCrS_RevCnt_Proc_SyncIni(void)
{
    EpmCrS_stSyncIniFlag = TRUE;
    EpmCrS_StopRevCnt(&EpmCrS_ctRevIniInt);

    #if (TOTENGREV_SC==1)
    /* Initialize a local revolution counter */
    EpmCrS_stRevCntIniFlag = TRUE;
    EpmCrS_StopRevCnt(&EpmCrS_numRevCntCur);
    #endif /*(TOTENGREV_SC==1)*/
}

/**
 ***************************************************************************************************
 * Supports engine revolution counter from "Winkeluhr" in EpmCrs_ctRevCnt and special revolution
 * counters.
 *
 * EpmCrS_ctRevCnt  - common revolution counter
 * EpmCrS_ctRevStrt / Extd - crankshaft revolutions since "Startabwurf"
 * EpmCrS_ctRevIni  - crankshaft revolutions since synchronisation
 *
 * This function calculates from the "Winkeluhr" the counter of engine revolutions.
 * The "Winkeluhr" is located in GPTA counter GT1 and has a maximum length of 24 bits.
 * The meaning of these bits is as follows:
 *  - The lower 14 bits representing the angle position of the crankshaft.
 *  - The upper 10 bits containing the revolution counter of the crankshaft.
 * How does the revolution crankshaft counter works? Every 360 degrees we get an overflow
 * from the lower 14 bits to the higher 10 ones. So this overflow counts represents an complete
 * number of engine revolutions. Part of this function is to accept revolutions only in the
 * states WAITGAP, GAPFOUND and TIMERMODE. That means if engine isn't running, the affected counter
 * will not be updated an stays to its old number.
 * Moreover this function has to figure the 10 bit "Winkeluhr" value to a 16 bit engine value
 * which starts with 1 if an overflow happens. The correct engine revolution counter is located in
 * variable EpmCrs_ctRevCnt.
 * The "Winkeluhr" ist stored in GPTA_GTTIM.
 * This process is called by every synchro-interrupt.
 *
 * The counters are limited to 32767. The process must scheduled in a Synchro Task.
 ***************************************************************************************************
 * Computation of EpmCrS_ctRevStrt:
 * -------------------------------
 * This counter counts the engine rotation from the point Starter Disengaged onwards. The engine
 * rotation is counted once at every working cycle or once every 2 crankshaft rotation.
 *
 * EpmCrS_numSeg counts the segment interrupts (S_0 and S_1). The counter would count the segments
 * in one working cycle starting from 0 to MAX_SEGMENT_CNT.
 * The counter becomes 0 when the segment for cylinder 2 occurs.
 * Every time the counter overflows and becomes 0, it marks the completion of one working cycle or
 * 2 crankshaft revolutions.
 *
 * This is what is used to count the engine rotation EpmCrS_ctRevStrt. Every time the segment counter
 * overflows, EpmCrS_ctRevStrt is incremented by 2.
 *
 * The counter is incremented until MAXSINT16.
 *
 * EpmCrS_ctRevStrt is reset in case:
 * CoEng_st == COENG_STANDBY OR COENG_READY OR CoEng_st == COENG_CRANKING
 *
 ***************************************************************************************************
 * Computation of EpmCrS_ctRevStrtCont:
 * -----------------------------------
 * EpmCrS_ctRevStrtCont is computed just the way EpmCrS_ctRevStrt. But this counter is not reset
 * even in case
 * CoEng_st == COENG_STANDBY OR COENG_READY OR CoEng_st == COENG_CRANKING
 *
 ***************************************************************************************************
 * Computation of Total number of Engine Revolutions EpmCrS_ctEngRevTot:
 * ---------------------------------------------------------------------
 * Process Description  :The total number of Engine Revolutions EpmCrS_ctEngRevTot is calculated from
 * the Internal revolution counter, obtained from crankshaft rotation counter module by using the
 * function EpmCrS_StrtRevCnt and EpmCrS_DiffRevCnt.The internal revolution counter contains the number
 * of revolution in the current driving cycle.The total number of engine revolution is obtained by
 * adding the internal counter value to the total number of engine revolution. At the end of the driving
 * cycle, EpmCrS_ctEngRevTot is stored in the EEPROM. This value is used at the start of next driving
 * cycle and continued upward.
 * The total number of Engine Revolutions EpmCrS_ctEngRevTot is incremented every 1000 revolutions
 * when the EPMCRS_RESLTOTREV_SC =0
 * The total number of Engine Revolutions EpmCrS_ctEngRevTot100 is incremented every 100 revolutions
 * when the EPMCRS_RESLTOTREV_SC =1
 * The total number of Engine Revolutions EpmCrS_ctEngRevTot10 is incremented every 10 revolutions
 * when the EPMCRS_RESLTOTREV_SC =2
 *
 ***************************************************************************************************
 */

void EpmCrS_RevCnt_Syn_Proc( void )
{
__PRAGMA_USE__epm__nsync__InitRAM__x8__START
    static uint8  numSegLst = 0;
__PRAGMA_USE__epm__nsync__InitRAM__x8__END

    /*----------------------------------------------------------------------------------------------
     *  EpmCrS_ctRevCnt - common revolution counter
     *----------------------------------------------------------------------------------------------
     */
__PRAGMA_USE__epm__nsync__RAM__x16__START
    /* This variable contain the number of revolution from time t-1 */
    static uint16 ctRevCntOld_u16;
__PRAGMA_USE__epm__nsync__RAM__x16__END

    /* This variable contain the number of revolution from time t */
    uint16        ctRevCntNew_u16;
    /* This variable contain the difference of revolution between t and t-1 */
    uint16        ctRevCntDiff_u16;

    #if (TOTENGREV_SC==1)
    /* This variable contain local temporary copy of  Value of EpmCrS_numRevCntCur */
    uint16  numRevCntCur;
    /* This variable contain return Value of Eep_WriteRam function*/
    uint8   stStrResult;
    #endif /*(TOTENGREV_SC==1)*/

    /* Get counter from "Winkeluhr" and adjust it to uint16 */
    ctRevCntNew_u16 = (uint16) ((EpmHCrS_GetAngleCnt & REVCNTMSK) >> GT1ADJ);

    if ((EMERGENCY_MODE == EpmHAgClk_Gen_GetAgClkMode()) || (GAPFOUND == EpmCrS_stSigMode))
    {

        /***************************************************/
        /*                                                 */
        /* Calculate the difference of both counter values */
        /*                                                 */
        /***************************************************/
        if (ctRevCntNew_u16 < ctRevCntOld_u16)
        {
            /* overflow logic: new counter is smaller than old counter */
            ctRevCntDiff_u16 = (MAXREVCNT - ctRevCntOld_u16) + ctRevCntNew_u16;
        }
        else
        {
            ctRevCntDiff_u16 = (ctRevCntNew_u16 - ctRevCntOld_u16);
        }

        /***********************************************************/
        /*                                                         */
        /* Update the official revolution counter EpmCrS_ctRevCnt  */
        /*                                                         */
        /***********************************************************/
        if ((EpmCrS_ctRevCnt >= (MAXUINT16-(1 << REVCNT_RES_EXP))) && (ctRevCntDiff_u16 != 0))
        {
            /* To avoid that EpmCrS_ctRevCnt becomes zero */
            ctRevCntDiff_u16 = ctRevCntDiff_u16 + (2 << REVCNT_RES_EXP);
        }

        EpmCrS_ctRevCnt = EpmCrS_ctRevCnt + ctRevCntDiff_u16;

    }

    /* update counter t-1 to t */
    ctRevCntOld_u16 = ctRevCntNew_u16;


    /*----------------------------------------------------------------------------------------------
     *  EpmCrS_ctRevStrt - crankshaft revolutions since "Startabwurf"
     *----------------------------------------------------------------------------------------------
     */
    #if (EPMCRS_REVSTRTCONT_SC == 1)

     /*Resetting of EpmCrS_ctRevStrtCont upon T15 OFF-ON*/
    if (EpmCrS_stT15 == TRUE)
    {
        /*In some projects, reset is not issued upon every T15 OFF-ON.
          In such cases it is required to reset the revolution counter - EpmCrS_ctRevStrtCont
          explicitly.
        */
        EpmCrS_ctRevStrtCont = 0;
        EpmCrS_stT15 = FALSE;
    }
    else
    {

    }
    #endif

    /* if engine is in starting phase reset the counter */
    if( (CoEng_st == COENG_STANDBY) || (CoEng_st == COENG_READY) || (CoEng_st == COENG_CRANKING) )
    {
        EpmCrS_ctRevStrt = 0;         /* reset the revolution counter */
        EpmCrS_ctRevStrtExtd = 0;
    }
    else
    {
        if( ((EpmCrS_numSeg - numSegLst) < 0) && (Epm_nEng > 0) )
        {
            // increment the counters by 2, because EpmCrS_numSeg has only once per camshaft-rev
            // an overflow
            if ( EpmCrS_ctRevStrt < (MAXSINT16-1) )
            {
                EpmCrS_ctRevStrt += 2;
            }

            if (EpmCrS_ctRevStrtExtd < (MAXSINT32-1))
            {
                EpmCrS_ctRevStrtExtd += 2;
            }

            #if (EPMCRS_REVSTRTCONT_SC == 1)
            if (EpmCrS_ctRevStrtCont < (MAXSINT16-1))
            {
                EpmCrS_ctRevStrtCont += 2;
            }
            #endif
        }
    }
    numSegLst = EpmCrS_numSeg;

    /*----------------------------------------------------------------------------------------------
     *  EpmCrS_ctRevIni  - crankshaft revolutions since synchronisation
     *----------------------------------------------------------------------------------------------
     */
    if(( Epm_stSync == EPM_NO_SYNC )||(EpmCrS_stSyncIniFlag))
    {
        EpmCrS_ctRevIni = 0;
        EpmCrS_StrtRevCnt(&EpmCrS_ctRevIniInt);
        EpmCrS_stSyncIniFlag = FALSE;
    }
    else
    {
        if( (EpmCrS_DiffRevCnt( &EpmCrS_ctRevIniInt, 1)) && (EpmCrS_ctRevIni < MAXSINT16) )
        {
            EpmCrS_StrtRevCnt(&EpmCrS_ctRevIniInt);
            EpmCrS_ctRevIni ++;
        }
    }

    #if (TOTENGREV_SC==1)
    if(EpmCrS_stEEPReadSuccesful == TRUE)
    {
        if(EpmCrS_stRevCntIniFlag == TRUE)
        {
            /* Start a local revolution counter to setup trigger at the next 1000 revolution interval */
            EpmCrS_StrtRevCnt(&EpmCrS_numRevCntCur);
            EpmCrS_stRevCntIniFlag = FALSE;
        }
        else
        {
            /* local temporary copy of  Value of EpmCrS_numRevCntCur */
            numRevCntCur = EpmCrS_numRevCntCur;

            if(EpmCrS_DiffRevCnt(&numRevCntCur, EpmCrS_numRevCntThres))
            {
                /* Increment revolution counter */
                EpmCrS_EEPData.ctEngRevTot_u32++;
            #if(EPMCRS_RESLTOTREV_SC == 0)              
                EpmCrS_ctEngRevTot = EpmCrS_EEPData.ctEngRevTot_u32;
                /* Revolution increment threshold set to 1000 revolutions after 1st revolution */
                EpmCrS_numRevCntThres = 1000;
            #elif(EPMCRS_RESLTOTREV_SC == 1)                
                EpmCrS_ctEngRevTot100 = EpmCrS_EEPData.ctEngRevTot_u32;
                /* Revolution increment threshold set to 100 revolutions*/                
                EpmCrS_numRevCntThres = 100;
                
            #elif(EPMCRS_RESLTOTREV_SC == 2)               
                EpmCrS_ctEngRevTot10 = EpmCrS_EEPData.ctEngRevTot_u32;
                /*Revolution increment threshold set to 10 revolutions*/
                EpmCrS_numRevCntThres = 10;
            #else
                /*Do nothing */
            #endif
                EpmCrS_EEPData.numRevCntThres_u16 = EpmCrS_numRevCntThres;

                EpmCrS_StrtRevCnt(&EpmCrS_numRevCntCur);
            }
            else
            {
                /* Scale into whole revolutions and Calculate revolution increment threshold for next initialisation */
                EpmCrS_EEPData.numRevCntThres_u16 = (EpmCrS_numRevCntThres - ((EpmCrS_SubtrRevCnt(EpmCrS_ctRevCnt, EpmCrS_numRevCntCur))>> REVCNT_RES_EXP));
            }
        }

        /* write into EEPRAM*/
        stStrResult = Eep_WriteRam(EEP_EPMCRS_ENGREV ,&EpmCrS_EEPData);

        if(stStrResult == EEP_WRITERAM_E_SWOFF_ACTIVE)
        {
            /* Set flag to indicate that a write should be attempted in the post drive state */
            EpmCrS_stEEPWriteActive = TRUE;
        }
        else
        {
            /* Data Store in EEPRAM */
            EpmCrS_stEEPWriteActive = FALSE;
        }
    }
    #endif /*(TOTENGREV_SC==1)*/
}


/**
 ***************************************************************************************************
 * Returns to user the current engine revolution counter.
 *
 * This function stores the current engine revolution counter EpmCrs_ctRevCnt in the private
 * variable of the user.
 *
 * \param uint16* ctRev is the private engine revolution counter of the user.
 * \return The function returns no value. The result is written in the address of pointer ctRef.
 * \retval None
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void EpmCrS_StrtRevCnt(uint16* ctRev)
{

    *ctRev = EpmCrS_ctRevCnt;

}

/**
 ***************************************************************************************************
 * Stop the user engine revolution counter.
 *
 * Set user engine revolution counter to zero. This function is useful if the user wants to
 * initialize his own engine revolution counter. If the initialized counter is input for function
 * EpmCrS_DiffRevCnt it returns FALSE.
 *
 * \param uint16* ctRev is the private engine revolution counter of the user.
 * \return The function returns no value. The result is written in the address of pointer ctRef.
 * \retval None
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void EpmCrS_StopRevCnt(uint16* ctRev)
{

    *ctRev = 0;
}


/**
 ***************************************************************************************************
 * Checks whether the current engine revolution counter has reached a given target value.
 *
 * This function supports two parameter. The user engine revolution counter ctRev and and the
 * difference engine revolution counter ctDiffRev. The ctRev is a snapshot counter at time x when
 * the user has called function EpmCrS_StrtRevCnt. ctDiffRev is an add on value to ctRev.
 * The addition of this two values gives a target counter. This function take aim at comparing this
 * calculated target counter with the current engine revolution counter EpmCrS_ctRevCnt. The result
 * returned as TRUE or FALSE. This function is able to handle one overflow of EpmCrS_ctRevCnt.
 *
 * Agreement:
 *  - The difference between EpmCrS_ctRevCnt and ctRev is allowed up to a count of MAXREVCNTDIFF,
 *    otherwise FALSE is returned.
 *  - The parameter ctDiffRev should not be greater then MAXREVCNTDIFF, otherwise FALSE is
 *    returned.
 *  - If *ctRev contains 0 (counter stopped) FALSE is returned
 *  - If *ctRev + ctDiffRev < EpmCrS_ctRevCnt FALSE is returned
 *  - If *ctRev + ctDiffRev >= EpmCrS_ctRevCnt TRUE is returned and *ctRev ist set to zero
 *    (stopped)
 *
 * \param uint16* ctRev is the private engine revolution counter of the user.
 * \param uint16 ctDiffRev is the allowed difference between user and current engine revolution
 *        counter
 * \return See detailed description under Agreement:
 * \retval TRUE or FALSE
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
bool EpmCrS_DiffRevCnt(uint16* ctRev, uint16 ctDiffRev)
{
    /* represents the return result of the function */
    bool   stDiffRevCnt;
    /* Contains the difference of engine revolution counter between current and user value */
    uint32 ctDiffRevTmp;
    /* Stores the current engine revolution counter */
    uint16 ctEngRevCnt;

    /* scale into internal resolution and limit to max internal rev count value (=MAXUINT16) */
    ctDiffRevTmp = (uint32) (ctDiffRev << REVCNT_RES_EXP);
    if( ctDiffRevTmp > MAXENREVCNT )
    {
        ctDiffRev = MAXENREVCNT;
    }
    else
    {
        ctDiffRev = (uint16) ctDiffRevTmp;
    }

    /* Get current counter from engine */
    ctEngRevCnt = EpmCrS_ctRevCnt;

    /*********************************************/
    /*                                           */
    /* Result is FALSE if user counter is stopped*/
    /*                                           */
    /*********************************************/
    if (*ctRev == 0)
    {

        stDiffRevCnt = FALSE;

    }
    /*********************************************/
    /*                                           */
    /* Result is FALSE if difference parameter is*/
    /* greater then max diff threshold           */
    /*                                           */
    /*********************************************/
    else if (ctDiffRev > MAXREVCNTDIFF)
    {

        stDiffRevCnt = FALSE;

    }
    else
    {
        /**************************************/
        /*                                    */
        /* Now the difference calculation take*/
        /* place                              */
        /*                                    */
        /**************************************/

        if (ctEngRevCnt < *ctRev)
        {

            /* Overflow logic */
            ctDiffRevTmp = (uint32) (((MAXENREVCNT + 1) - *ctRev) + ctEngRevCnt);

        }
        else
        {

            /* normal logic */
            ctDiffRevTmp =  (uint32) (ctEngRevCnt - *ctRev);

        }
        /*************************************/
        /*                                   */
        /* Now building the function result  */
        /*                                   */
        /*************************************/
        if (ctDiffRevTmp > MAXREVCNTDIFF)
        {

            /* FALSE if difference greater than difference threshold */
            stDiffRevCnt = FALSE;

        }
        else if (ctDiffRevTmp >= (uint32) ctDiffRev)
        {

            /* TRUE if difference greater or equal user target difference     */
            /* In that case also the user engine revolution counter is stopped */
            stDiffRevCnt = TRUE;
            *ctRev       = 0;

        }
        else
        {

            /* FALSE Difference hasn't reached the target difference */
            stDiffRevCnt = FALSE;

        }

    }

    return stDiffRevCnt;

}

/**
 ***************************************************************************************************
 * Returns the number of revolution since last call of function (or start of revolution counter)
 *
 * The function returns the difference of revolution between the parameter *ctRev and the actual
 * revolution-counter value. At the end of the function the user private engine revolution counter
 * is set to the actual counter value.
 *
 *
 * \param uint16* ctRev is the private engine revolution counter of the user.
 * \return difference between parameter and actual revolution counter
 ***************************************************************************************************
 */
uint16 EpmCrS_GetDiffRevCnt(uint16* ctRev)
{
    /* Contains the difference of engine revolution counter between current and user value */
    uint16 ctDiffRevTmp;
    /* Stores the current engine revolution counter */
    uint16 ctEngRevCnt;

    /* Get current counter from engine */
    ctEngRevCnt = EpmCrS_ctRevCnt;

    if (ctEngRevCnt < *ctRev)
    {
        /* Overflow logic */
        ctDiffRevTmp = (uint16) (((MAXENREVCNT + 1) - *ctRev) + ctEngRevCnt);
    }
    else
    {
        /* normal logic */
        ctDiffRevTmp =  ctEngRevCnt - *ctRev;
    }

    /* update *ctRev */
    *ctRev = ctEngRevCnt;

    return ( (ctDiffRevTmp >> REVCNT_RES_EXP));   /* scale into whole revolutions */
}

/**
 ***************************************************************************************************
 * calculates the difference of two revolution counters.
 *
 * \param uint16 ctRev1 is the first operand.
 * \param uint16 ctRev2 is the second operand.
 * \return difference of ctRev1 - ctRev2
 ***************************************************************************************************
 */
uint16 EpmCrS_SubtrRevCnt(uint16 ctRev1, uint16 ctRev2)
{
    /* Contains the difference of engine revolution counter between current and user value */
    uint16 ctDiffRevTmp;

    if (ctRev1 < ctRev2)
    {
        /* Overflow logic */
        ctDiffRevTmp = (uint16)(((MAXENREVCNT + 1) - ctRev2) + ctRev1);
    }
    else
    {
        /* normal logic */
        ctDiffRevTmp =  ctRev1 - ctRev2;
    }

    return (ctDiffRevTmp);
}

#if ((EPMCRS_REVSTRTCONT_SC == 1)||(TOTENGREV_SC==1))
/**
 ***************************************************************************************************
 * Process Name         : EpmCrS_RevCnt_Proc_10ms()
 *
 * Process Description  :
 * This function checks the status of T15 to determine if there was a T15 ON-OFF-ON.
 * The message T15_st holds the status of T15 switch. So by checking its status we can determine if
 * there was a T15 OFF-ON.
 * T15 OFF-ON transition information is required to clear the counter EpmCrS_ctRevStrtCont.
 * In Start-Stop systems, this counter must be cleared upon every T15 OFF-ON. This is done generally
 * in the ini raster as T15 OFF-ON would cause a reset. But this reset can be masked in some
 * projects by system constants. In such cases, clearing in this way is necessary.
 *
 * The total number of Engine Revolutions and Threshold for next 1000 cycle
 * counter is updated to EEPRAM in the post drive once the engine speed becomes zero. This value is
 * used at the start of next driving cycle and continued upward.
 *
 * Input parameter      : None
 *
 * Output parameter     : None
 ***************************************************************************************************
 */
void EpmCrS_RevCnt_Proc_10ms(void )
{
    #if (TOTENGREV_SC==1)
    /* Write EEPRAM for Engine revolution counter. Configure write back moment for end of post drive!! */
    uint8   stStrResult;
    #endif /*(TOTENGREV_SC==1)*/

    #if (EPMCRS_REVSTRTCONT_SC == 1)
    __PRAGMA_USE__epm__10ms__RAM__x8__START
    static bool EpmCrS_T15stOld = FALSE;
    __PRAGMA_USE__epm__10ms__RAM__x8__END

    if ((T15_st ==  TRUE) && (EpmCrS_T15stOld == FALSE))
    {
        /*T15 is turned OFF-ON. Store the informtion.*/

          EpmCrS_stT15 = TRUE;
    }
    else
    {

    }

    EpmCrS_T15stOld = T15_st;
    #endif /*EPMCRS_REVSTRTCONT_SC == 1*/

    #if (TOTENGREV_SC==1)
    if ((Epm_nEng == ENG_N_ZERO) && (SyC_stSub == SYC_POSTDRIVE) && (EpmCrS_stEEPWriteActive == TRUE))
    {
        /* write into EEPRAM*/
        stStrResult = Eep_WriteRam(EEP_EPMCRS_ENGREV ,&EpmCrS_EEPData);

        if(stStrResult == EEP_WRITERAM_E_SWOFF_ACTIVE)
        {
            /* Set flag to indicate that a write should be attempted in the postdrive state */
            EpmCrS_stEEPWriteActive = TRUE;
        }
        else
        {
            /* Data Store in EEPRAM */
            EpmCrS_stEEPWriteActive = FALSE;
        }
    }
    #endif /*(TOTENGREV_SC==1)*/
}
#endif /*((EPMCRS_REVSTRTCONT_SC == 1)||(TOTENGREV_SC==1))*/
