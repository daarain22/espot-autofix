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

#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"


#ifndef DFES_ACTVENHMTSIMCONDPID9F_SC
  #error >>>> 'DFES_ACTVENHMTSIMCONDPID9F_SC' undefined!
#endif

#ifndef DFES_ACTVSIMRCDNPID03_SC
  #error >>>> 'DFES_ACTVSIMRCDNPID03_SC' undefined!
#endif

#if ((DFES_ACTVENHMTSIMCONDPID9F_SC ==1 )&& ( DFES_ACTVSIMRCDNPID03_SC ==1 ))
  #error >>>> PID9F and PID03 cannot be enabled simultaenously for similar condition!
#endif
/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
static uint DFES_SimCond_CmpCondPID9F(uint idxEntry,
                               sint tActVal,
                               sint nActLimMax,
                               sint nActLimMin,
                               sint rActLimMax,
                               sint rActLimMin,
                               const sint *fActLimMax,
                               const sint *fActLimMin
                              );
#elif DFES_ACTVSIMRCDNPID03_SC == 1
static uint DFES_SimCond_CmpCondPID03(uint idxEntry,
                          sint tActVal,
                          sint nActLimMax,
                          sint nActLimMin,
                          sint rActLimMax,
                          sint rActLimMin,
                          sint lActVal1,
                          sint lActVal2);
                         
#else 
static uint DFES_SimCond_CmpCond(uint idxEntry,
                          sint tActVal,
                          sint nActLimMax,
                          sint nActLimMin,
                          sint rActLimMax,
                          sint rActLimMin);
#endif
__PRAGMA_USE__CODE__dsm__NormalSpeed__END





/**
 ***************************************************************************************************
 * This function compares the current values for engine coolant temperature, engine speed and
 * and calculated load value with the freeze frame values of a specific DFES entry regarding
 * the requirements for similar condition recognition
 *
 * \param            uint idxEntry   : DFES entry number to compare
 * \param            sint tActVal    : engine coolant temperature in diagnostic scaling
 * \param            sint nActLimMax : upper limit for engine speed in diagnostic scaling
 * \param            sint nActLimMin : lower limit for engine speed in diagnostic scaling
 * \param            sint rActLimMax : upper limit for calculated load value in diagnostic scaling
 * \param            sint rActLimMin : lower limit for calculated load value in diagnostic scaling
 * \return           return TRUE if actual values correspond with freeze frame values of sel. entry
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
static uint DFES_SimCond_CmpCondPID9F(uint idxEntry,
                               sint tActVal,
                               sint nActLimMax,
                               sint nActLimMin,
                               sint rActLimMax,
                               sint rActLimMin,
                               const sint *fActLimMax,
                               const sint *fActLimMin
                              )
#elif DFES_ACTVSIMRCDNPID03_SC == 1
static uint DFES_SimCond_CmpCondPID03(uint idxEntry,
                          sint tActVal,
                          sint nActLimMax,
                          sint nActLimMin,
                          sint rActLimMax,
                          sint rActLimMin,
                          sint lActVal1,
                          sint lActVal2)                                                    
#else 
static uint DFES_SimCond_CmpCond(uint idxEntry,
                          sint tActVal,
                          sint nActLimMax,
                          sint nActLimMin,
                          sint rActLimMax,
                          sint rActLimMin)
#endif
{
    sint tFFVal;    /* freeze frame value of engine coolant temperature in diagnostic scaling     */
    sint nFFVal;    /* freeze frame value of engine speed in diagnostic scaling                   */
    sint rFFVal;    /* freeze frame value of calculated load value in diagnostic scaling          */
#if DFES_ACTVSIMRCDNPID03_SC == 1
    sint lFFVal1;    /* freeze frame value of lambda control Byte A                               */
    sint lFFVal2;    /* freeze frame value of lambda control Byte B                               */
#endif
    
#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
    sint fFFVal[DFES_PID9F_ARR_SIZE]; /* freeze frame value of Fuel System Percentage Use in
                                         diagnostic scaling                                       */
#endif
    uint stTrg;     /* temp. variable for trigger  state                                          */
    uint adrFFEntry;/* temp. variable for freeze frame address of selected entry                  */
    sint tThres;    /* threshold engine coolant temperature                                       */
#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
    uint idx;     /* array index used for the computation of  PID$9F                              */
#endif

    /* get the position of the selected freeze frame entry */
    adrFFEntry = idxEntry * (uint)DFES_numSumTotFrzFrRAM;

    /* get calculated load from freeze frame (1 byte value) */
    rFFVal = (sint)DFES_FrzFrVal[adrFFEntry + DFES_POS_FF_PID04];
     /* get coolant temperature from freeze frame (1 byte value) */
    tFFVal = (sint)DFES_FrzFrVal[adrFFEntry + DFES_POS_FF_PID05];
    /* get engine speed from freeze frame (2 byte value) */

#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
     /* get Fuel System Percentage Use from freeze freme (8 byte value) */
    for(idx = 1; idx < DFES_PID9F_ARR_SIZE ; idx++)
    {
    fFFVal[idx] = (sint)DFES_FrzFrVal[adrFFEntry + DFES_VAL_FF_PID9F + idx];
    }
#endif

                    
#if DFES_ACTVSIMRCDNPID03_SC == 1    
    /* get PID03 Byte A value from the freeze frame (1byte)   */
    lFFVal1 = (sint)(DFES_FrzFrVal[adrFFEntry + DFES_POS_FF_PID03_A + 1u]);
    /* get PID03 Byte B value from the freeze frame (1byte)   */
    lFFVal2 = (sint)(DFES_FrzFrVal[adrFFEntry + DFES_POS_FF_PID03_B + 1u]);
    
#endif    

#if (DFES_CNF_NUM_FRZFR_DID == 0)
    /* signal values are stored with lowbyte first order in freeze frame */
    nFFVal = (sint)(((uint)(DFES_FrzFrVal[adrFFEntry + DFES_POS_FF_PID0C + 1u]) << 8)
                    +(uint)(DFES_FrzFrVal[adrFFEntry + DFES_POS_FF_PID0C]));

#else
    /* OBD PIDs/DIDs from DCM have highbyte first order in freeze frame */
    nFFVal = (sint)(((uint)(DFES_FrzFrVal[adrFFEntry + DFES_POS_FF_PID0C]) << 8)
                    +(uint)(DFES_FrzFrVal[adrFFEntry + DFES_POS_FF_PID0C + 1u]));
#endif
    /* initialize status - any non similar state will reset state */
    stTrg = TRUE;

    /* get threshold for calculated load */
    tThres = (sint)DFES_GetThresSimCondT;

    /* is the current temperature in similar range compared to threshold temperature */
    /* The threshold value itself is counted to the "warm" range */
    if(tFFVal < tThres)
    {
        /* Freeze Frame value is in "cold" range */

        if (tActVal >= tThres)
        {
            /* Current value is in "warm" range */

            /* Set condition to not fulfilled */
            stTrg = FALSE;
        }
    }
    else
    {
        /* Freeze Frame value is in "warm" range */

        if (tActVal < tThres)
        {
            /* Current value is in "cold" range */

            /* Set condition to not fulfilled */
            stTrg = FALSE;
        }
    }


    /* is the actual engine speed in the right range */
    if( (nFFVal > nActLimMax) || (nFFVal < nActLimMin) )
    {
        stTrg = FALSE;
    }


    /* is the actual load in the right range */
    if( (rFFVal > rActLimMax) || (rFFVal < rActLimMin) )
    {
        stTrg = FALSE;
    }
    
#if DFES_ACTVSIMRCDNPID03_SC == 1  
    /* is the actual fuel system percentage PID03 is equal to freeze frame fuel system percentage */    
    if(((lActVal1 & (sint)DFES_Pid03ASimrCdnMsk_C) != (lFFVal1 & (sint)DFES_Pid03ASimrCdnMsk_C)) 
        || ((lActVal2 & (sint)DFES_Pid03BSimrCdnMsk_C) != (lFFVal2 & (sint)DFES_Pid03BSimrCdnMsk_C)))
    {

        stTrg = FALSE;
    }
#endif

#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
    /* is the actual Fuel System Percentage Use in the right range */
    for(idx = 1; idx < DFES_PID9F_ARR_SIZE ; idx++)
    {
        if( (fFFVal[idx] > fActLimMax[idx]) || (fFFVal[idx] < fActLimMin[idx]) )
        {
            stTrg = FALSE;
        }
    }
#endif
    return (stTrg);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * This function evaluates if similar conditions are currently fulfilled.
 *
 * \param            void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DFES_IsSimrCnd(uint8 idxEntry)
{
    DFES_dataEnvSimrCdnType mySimrCdnEnvData;
#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
    uint idx;        /* array index used for the computation of  PID$9F                               */
#endif
    sint   tActVal;    /* actual value of engine coolant temperature in diagnostic scaling        */
    sint   nActLimMax; /* actual value of engine speed in diagnostic scaling + threshold          */
    sint   nActLimMin; /* actual value of engine speed in diagnostic scaling - threshold          */
    sint   rActLimMax; /* actual value of calculated load value in diagnostic scaling + threshold */
    sint   rActLimMin; /* actual value of calculated load value in diagnostic scaling - threshold */
#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
    sint fActLimMax[DFES_PID9F_ARR_SIZE]; /* actual value of Fuel System Percentage Use in diagnostic scaling + threshold  */
    sint fActLimMin[DFES_PID9F_ARR_SIZE]; /* actual value of Fuel System Percentage Use in diagnostic scaling - threshold  */
#endif
    sint   rThres;     /* threshold engine coolant temperature                                    */
    sint   nThres;     /* threshold calculated load                                               */
#if DFES_ACTVSIMRCDNPID03_SC == 1     
    sint   lActVal1;    /* actual value of Pid 03(lambda sensor) byte A in diagnostic scaling     */
    sint   lActVal2;    /* actual value of PID03 (lambda sensor) byte B in diagnostic scaling     */
#endif    
    bool   retVal;
#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
    sint fThres[DFES_PID9F_ARR_SIZE];     /* threshold Fuel System Percentage Use                                          */
#endif

    retVal = FALSE;
#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1

    /* init actual values to prevent compiler warning */
    for(idx = 0; idx < DFES_PID9F_ARR_SIZE ; idx++)
    {
        fActLimMax[idx] = 0;
        fActLimMin[idx] = 0;
        fThres[idx] = 0;
    }
#endif

    /* assure that data handling has already captured freezeframe data */
    if (DFES_IsObdFrzFrmAvl(idxEntry))
    {
        /* read the sampled environment data
         * Special LOCK macro: if similar condition data compressed into one atomic readable
         * variable the lock can be omitted - decision outside this code ... */
        DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_START();
        mySimrCdnEnvData = DFES_dataEnvSimrCdn;
        DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_END();

        /* get threshold for calculated load */
        rThres = (sint)DFES_GetThresSimCondR;

        /* get threshold for calculated engine speed */
        nThres = (sint)DFES_GetThresSimCondN;

        /* get current value for calculated load value PID 04 + threshold */
        rActLimMax=(sint)mySimrCdnEnvData.loadCondP04 + rThres;

        /* get current value for calculated load value PID 04 - threshold */
        rActLimMin=(sint)mySimrCdnEnvData.loadCondP04 - rThres;

        /* get current value for engine coolant temperature PID05 */
        tActVal   =(sint)mySimrCdnEnvData.coolTempP05;

        /* get current value for engine speed PID 0C + threshold */
        nActLimMax=(sint)mySimrCdnEnvData.engineSpeedP0C + nThres;

        /* get current value for engine speed PID 0C - threshold */
        nActLimMin=(sint)mySimrCdnEnvData.engineSpeedP0C - nThres;
#if DFES_ACTVSIMRCDNPID03_SC == 1         
        /* get current value for lamda sensor PID 03 byte A */
        lActVal1= (sint)mySimrCdnEnvData.lamdaControlP03A;
		/* get current value for lamda sensor PID 03 byte B */
        lActVal2= (sint)mySimrCdnEnvData.lamdaControlP03B;
#endif        

#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1

        /* get threshold for Fuel System Percentage Use */
        /* DFES_POS_PID9Fh_0 is not considered */
        fThres[DFES_POS_PID9Fh_1] = (sint)DFES_GetThresSimCondF1;
        fThres[DFES_POS_PID9Fh_2] = (sint)DFES_GetThresSimCondF2;
        fThres[DFES_POS_PID9Fh_3] = (sint)DFES_GetThresSimCondF3;
        fThres[DFES_POS_PID9Fh_4] = (sint)DFES_GetThresSimCondF4;
        fThres[DFES_POS_PID9Fh_5] = (sint)DFES_GetThresSimCondF5;
        fThres[DFES_POS_PID9Fh_6] = (sint)DFES_GetThresSimCondF6;
        fThres[DFES_POS_PID9Fh_7] = (sint)DFES_GetThresSimCondF7;
        fThres[DFES_POS_PID9Fh_8] = (sint)DFES_GetThresSimCondF8;

        for(idx = 1; idx < DFES_PID9F_ARR_SIZE; idx++)
        {
            /* get current value for Fuel System Percentage Use PID 9F + threshold */
            fActLimMax[idx] = (sint)mySimrCdnEnvData.fuelSysP9F[idx] + fThres[idx];
            /* get current value for Fuel System Percentage Use PID 9F - threshold */
            fActLimMin[idx] = (sint)mySimrCdnEnvData.fuelSysP9F[idx] - fThres[idx];
        }

        retVal = (bool)(DFES_SimCond_CmpCondPID9F(idxEntry,
                                                     tActVal,
                                                     nActLimMax,
                                                     nActLimMin,
                                                     rActLimMax,
                                                     rActLimMin,
                                                     fActLimMax,
                                                     fActLimMin
                                                    ) != 0u);
#elif DFES_ACTVSIMRCDNPID03_SC == 1 
        retVal = (bool)(DFES_SimCond_CmpCondPID03(idxEntry,
                                 tActVal,
                                 nActLimMax,
                                 nActLimMin,
                                 rActLimMax,
                                 rActLimMin,
                                 lActVal1,
                                 lActVal2) != 0u);
    
#else
        retVal = (bool)(DFES_SimCond_CmpCond(idxEntry,
                                 tActVal,
                                 nActLimMax,
                                 nActLimMin,
                                 rActLimMax,
                                 rActLimMin) != 0u);
#endif
    }

    return (retVal);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
