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
#include "epmhcrs_interface_inf.h"


#ifndef CRSTYP_SY
    #error >>>> 'CRSTYP_SY' not defined!
#endif

#ifndef CRS_CY30CONF_SY
    #error >>>> 'CRS_CY30CONF_SY' not defined!
#endif



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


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



/*
 ***************************************************************************************************
 * Initialization of interface variables.
 *
 * \param           none
 * \retval          none
 ***************************************************************************************************
 */

void EpmHCrS_InterfaceInin (void)
{
    // initialization of uint16 position counter to undefined value
    EpmHCrS_ctIncEngPos = MAXUINT16;
}


/*
 ***************************************************************************************************
 * Conversion function for angle to microticks.
 *
 * The function converts a angle phiAbs to the hardware angle base (e.g. GT1 counter).
 * The angle phiAbs base on the engine angle system. The
 * function checks also if the angle is in the past or in future. The parameter phiLimit is the
 * length of the future. If the event is in the past it will mapped to the angle base also in the
 * past.
 *
 * \param           sint32 phiAbs   absolute angle of an event base on the engine angle system.
 * \param           sint32 phiLimit limit of step from future to past
 * \return          sint32 counter value in mikroticks for angle base of the event
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
sint32 EpmHCrS_CnvAg( sint32 phiAbs, sint32 phiLimit )
{
    sint32 phiCurrGT1;
    sint32 phiTmp;

    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    //
    // get current value of angle base full length
    phiCurrGT1 = (sint32)EpmHCrS_GetAngleCnt;
    // add the offset of angle base to phiAbs
    // phiTmp is the angle of the event related to angle base
    phiTmp = EpmSyn_phiOffs + phiAbs;
    // cal. the difference between current counter value of angle base and the angle of the event
    phiTmp -= phiCurrGT1;
    // compensation of 720 deg under- / overflow
    phiTmp &= (sint32)EPM_PHIMAXMSK;
    // check if the event is in the past
    if ( phiTmp > phiLimit )
    {
        // shift the event to past of angle base
        // if the GTC cell, used for the event, is configured for
        // creater equal compare, the event will happend immediate
        phiTmp -= EPMHCRS_AGCNT_MSK + 1;
    }
    // add the distance to the current counter value to get full counter value for the event
    phiTmp += phiCurrGT1;
    // compensation of angle counter under- / overflow
    phiTmp &= (sint32)EPMHCRS_AGCNT_MAX;


    return( phiTmp );
}

/*
 ***************************************************************************************************
 * Conversion function for angle to microticks
 *
 * The function converts a angle phiAbs to the hardware angle base (e.g. GT1 counter).
 * The angle phiAbs base on the engine angle system with zero at the gap or at first TDC. The
 * function checks also if the angle is in the past or in future. The parameter phiLimit is the
 * length of the future. If the event is in the past it will mapped to the angel base also in the
 * past. If the GTC cell, used for the event, is configured for "creater equal" compare, the event
 * will happend immediately.
 * The functions corrects the angle shift between the real engine position and the electrical
 * system if EpmSyn_phiIncCor_CUR !=0 is calibrated. If EpmSyn_phiIncCor_CUR calibrated with 0,
 * the function works like EpmHCrs_CnvAg ()
 * \param           sint32 phiAbs   absolute angle of an event base on the engine angle system.
 * \param           sint32 phiLimit limit of step from future to past
 * \return          sint32 counter value in mikroticks for angle base of the event
 ***************************************************************************************************
 */
sint32 EpmHCrS_CnvAgCor( sint32 phiAbs, sint32 phiLimit )
{
    sint32 phiCurrGT1;
    sint32 phiTmp;

    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    //
    // get current value of angle base full length
    phiCurrGT1 = (sint32)EpmHCrS_GetAngleCnt;
    // add the offset of angle base to phiAbs
    // phiTmp is the angle of the event related to angle base
    phiTmp = EpmSyn_phiOffsCor + phiAbs;
    // cal. the difference between current counter value of angle base and the angle of the event
    phiTmp -= phiCurrGT1;
    // compensation of 720 deg under- / overflow
    phiTmp &= (sint32)EPM_PHIMAXMSK;
    // check if the event is in the past
    if ( phiTmp > phiLimit )
    {
        // shift the event to past of angle base
        // if the GTC cell, used for the event, is configured for
        // creater equal compare, the event will happend immediate
        phiTmp -= EPMHCRS_AGCNT_MSK + 1;
    }
    // add the distance to the current counter value to get full counter value for the event
    phiTmp += phiCurrGT1;
    // compensation of angle counter under- / overflow
    phiTmp &= (sint32)EPMHCRS_AGCNT_MAX;


    return( phiTmp );
}

/*
 ***************************************************************************************************
 * Conversion function from microticks of GT1-timer to absolute angle
 *
 * The function converts a value of the GT1-timer (e.g. captured from a GTC) to an absolute angle
 * between 0 and 720 degCrS
 *
 * \param           sint32 GT1Ticks GT1-timer-value that should be converted
 * \return          sint16 absolute angle
 ***************************************************************************************************
 */
sint16 EpmHCrS_CnvGT12AgAbs(sint32 GT1Ticks)
{
    sint16 phiAbs;
    sint16 phiRel16;

    // reduce 24bit-Timer-resoulution of GT1 to 16-Bit
    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    phiRel16 = (sint16)(GT1Ticks & (sint32)EPM_PHIMAXMSK);
    // subtract EpmSyn_phiOffs to get the absolute angle
    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    phiAbs = (sint16)((phiRel16 - EpmSyn_phiOffs) & EPM_PHIMAXMSK);

    return(phiAbs);
}

/*
 ***************************************************************************************************
 * Conversion function from microticks of GT1-timer to absolute angle
 *
 * The function converts a value of the GT1-timer (e.g. captured from a GTC) to an absolute angle
 * between 0 and 720 deg CrS. The corrected angle-offset EpmSyn_phiOffsCor is used
 * (necessary for inductive sensors)
 *
 * \param           sint32 GT1Ticks GT1-timer-value that should be converted
 * \return          sint16 absolute angle
 ***************************************************************************************************
 */
sint16 EpmHCrS_CnvGT12AgAbsCor(sint32 GT1Ticks)
{
    sint16 phiAbs;
    sint16 phiRel16;

    // reduce 24bit-Timer-resoulution of GT1 to 16-Bit
    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    phiRel16 = (sint16)(GT1Ticks & (sint32)EPM_PHIMAXMSK);
    // subtract EpmSyn_phiOffs to get the absolute angle
    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    phiAbs = (sint16)((phiRel16 - EpmSyn_phiOffsCor) & EPM_PHIMAXMSK);

    return(phiAbs);
}

/*
 ***************************************************************************************************
 * Get the current engine position out of angle base
 *
 * The function reads the counter value of the angle base and convert it, so that the angle relates
 * to the zero of the engine angle system.
 *
 * \param           none
 * \return          sint16 current angle, related to zero of engine angle system
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
sint16 EpmHCrS_GetCurrPos( void )
{
    sint32 phiAbs;

    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    //
    // get counter of angle base and mapping to a 720 deg period
    phiAbs  = (sint32)(EpmHCrS_GetAngleCnt & (uint32)EPMHCRS_AGCNT_MSK);
    // add the offset of angle base
    phiAbs -= EpmSyn_phiOffs;
    //compensation of 720 deg under- / overflow
    phiAbs &= (sint32)EPM_PHIMAXMSK;

    return( (sint16)phiAbs );
}

/*
 ***************************************************************************************************
 * Get the current engine position out of angle base
 *
 * The function reads the counter value of the angle base and convert it, so that the angle relates
 * to the zero of the engine angle system. The corrected angle-offset EpmSyn_phiOffsCor is used
 * (necessary for inductive sensors)
 *
 * \param           none
 * \return          sint16 current angle, related to zero of engine angle system
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
sint16 EpmHCrS_GetCurrPosCor( void )
{
    sint32 phiAbs;

    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
    //
    // get counter of angle base and mapping to a 720 deg period
    phiAbs  = (sint32)(EpmHCrS_GetAngleCnt & (uint32)EPMHCRS_AGCNT_MSK);
    // add the offset of angle base
    phiAbs -= EpmSyn_phiOffsCor;
    //compensation of 720 deg under- / overflow
    phiAbs &= (sint32)EPM_PHIMAXMSK;

    return( (sint16)phiAbs );
}


/*
 ***************************************************************************************************
 * set the plaus-window-values in the PRAN
 *
 * The function programs the values of the plaus-window to the PRAM-Area
 *
 * \param          tiGlitchFilterAct: Time for Glitch filtering of Active Edge
 * \param          tiGlitchFilterInAct: Time for Glitch filtering of InActive Edge
 * \param          facIncPlausLow: factor to calculate Low plaus window
 * \param          facIncPlausHigh: factor for the upper boarder of plaus window (for increment)
 * \param          facGapPlausHigh: factor for the upper boarder of plaus window (for gap)
 ***************************************************************************************************
 */
void EpmHCrS_SetPlausWin(sint32 tiGlitchFilterAct, sint32 tiGlitchFilterInAct, uint8 facIncPlausLow, uint8 facIncPlausHigh,
                         uint8  facGapPlausHigh)
{
    if ( EpmHCrS_stActEdge != EPMHCRS_RISING_EDGE ) /*If Project using Rising Edge as a Active Edge */
    {
        EpmHwE_FilSetTiFE (EPM_CRS_ID, tiGlitchFilterAct);
        EpmHwE_FilSetTiRE (EPM_CRS_ID, tiGlitchFilterInAct);
        // only if individual de-glitch mode there is a delay of time stamp
        EpmHCrS_tiFilDlyActvEdge   = EpmHwE_FilGetTiDlyFE (EPM_CRS_ID);
        EpmHCrS_tiFilDlyInActvEdge = EpmHwE_FilGetTiDlyRE (EPM_CRS_ID);
    }
    else /*If Project using Falling Edge as a Active Edge */
    {
        EpmHwE_FilSetTiFE (EPM_CRS_ID, tiGlitchFilterInAct);
        EpmHwE_FilSetTiRE (EPM_CRS_ID, tiGlitchFilterAct);
        // only if individual de-glitch mode there is a delay of time stamp
        EpmHCrS_tiFilDlyActvEdge   = EpmHwE_FilGetTiDlyRE (EPM_CRS_ID);
        EpmHCrS_tiFilDlyInActvEdge = EpmHwE_FilGetTiDlyFE (EPM_CRS_ID);
    }
    // write plausibility factor low to PRAM
    EpmHCrS_facIncPlausLow  = (uint32)((uint32)(facIncPlausLow) << 6);
    // program timeout factors to PRAM
    EpmHCrS_facIncPlausHigh = (uint32)((uint32) facIncPlausHigh << 6);
    EpmHCrS_facGapPlausHigh = (uint32)((uint32) facGapPlausHigh << 6);
}

/*
 ***************************************************************************************************
 * set the gap-criterias in RAM
 *
 * The function programs the values of the gap-criterias to the PRAM-Area
 *
 * \param          facGapCrit1: first gap criteria
 * \param          facGapCrit2: second gap criteria
 ***************************************************************************************************
 */
void EpmHCrS_SetGapCrit(uint8 facGapCrit1, uint8 facGapCrit2)
{
    // program values down to PRAM
    EpmHCrS_facGapCrit1 = facGapCrit1;
    EpmHCrS_facGapCrit2 = facGapCrit2;
}


/**
*************************************************************************************************
* EpmHCrS_GetTiIncPer
* This function returns the tooth time with 400ns resolution
*
* \param           none
* \retval          Function returns the tooth time with 400ns resolution
**************************************************************************************************
**/
sint32 EpmHCrS_GetTiIncPer (void)
{
    sint32 tiIncPer;
    sint16 retval   = 0;         /* set to default/error */	
	
#if (CRS_BACKUP_SY > 0)
    if(EMERGENCY_MODE != EpmHAgClk_Gen_GetAgClkMode())
    {
        retval = EpmHCrS_GetTiDiff( 1 ,  &tiIncPer ,  resRawLow);
    }
    else
    {
        tiIncPer = EpmBCr_tiIncPer >> 3;
    }
#else
    retval = EpmHCrS_GetTiDiff( 1 ,  &tiIncPer ,  resRawLow);
#endif

        /* check if values are valid */
    if ((retval == 0) || (tiIncPer == 0))
    {
         /*  for tiIncPer == 0 && retval == 0  EpmHCrS_tiPerTn or EPMHCRS_SIGBUF_TIMAX
         *      tiIncPer == 0 && retval != 0  EpmHCrS_tiPerTn or EPMHCRS_SIGBUF_TIMAX(Buffer-content not reasonable)
         *      tiIncPer != 0 && retVal == 0  not possible (due to ..GetTiDiff) -> default
         *
         *  default / init value is provided 
         *  - EPMHCRS_SIGBUF_TIMAX if not calculated
         *  - value calculated due to current Epm status WAITGAP
         *  - otherwise buffer has valid information
         */
		if (EpmHCrS_tiPerTn > 0)
        {
            /* read last increment value from the crankshaft driver */ 
            tiIncPer = EpmHCrS_tiPerTn >> 3;    /* 400ns resolution  */
        }
	    else
        {
	        /* There is no increment value available, take the maximum tooth time as default */
            tiIncPer = EPMHCRS_SIGBUF_TIMAX; /* set to default       */
        }
    }
    return(tiIncPer);
}




#if (CRS_TOOTHAVRG_SY == 1)

/*
 ***************************************************************************************************
 * EpmHCrS_CalcTiIncPerAvrg
 *
 * This function calculates the average increment period time
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

sint32 EpmHCrS_CalcTiIncPerAvrg (void)
{
    sint32  tiTmp;
    uint16  numTiInc = (uint16)EpmCrS_numTiIncPerAvrg;
#if (CRS_BACKUP_SY > 0)
    if(EMERGENCY_MODE != EpmHAgClk_Gen_GetAgClkMode())
    {
        numTiInc = (uint16)(EpmHCrS_GetTiDiff((sint16) numTiInc, &tiTmp, resRawLow));
    }
    else
    {
        tiTmp = EpmBCr_tiIncPer >> 3;
		/* Set numTiInc=1 because only tiTmp should be returned in backup mode */
		numTiInc = 1;
    }
#else
    numTiInc = (uint16) (EpmHCrS_GetTiDiff((sint16) numTiInc, &tiTmp, resRawLow));
#endif

    /* check if values are valid */
    if ((numTiInc == 0) || (tiTmp <= 0))
    {
         /*  for tiTmp == 0 && numTiInc == 0  EpmHCrS_tiPerTn or EPMHCRS_SIGBUF_TIMAX
         *      tiTmp == 0 && numTiInc != 0  EpmHCrS_tiPerTn or EPMHCRS_SIGBUF_TIMAX (Buffer-content not reasonable)
         *      tiTmp != 0 && numTiInc == 0  not possible (due to ..GetTiDiff) -> default
         *
         *  default / init value is provided 
         *  - EPMHCRS_SIGBUF_TIMAX if not calculated
         *  - value calculated due to current Epm status WAITGAP
         *  - otherwise buffer has valid information
         */
			 
	    /* Set numTiInc=1 because only one tooth time is taken as default*/
        numTiInc = 1L;
        if (EpmHCrS_tiPerTn > 0)
        {
            /* read last increment value from the crank shaft driver */ 
            tiTmp = EpmHCrS_tiPerTn >> 3;   /* 400ns resolution  */
        }
        else
        {
	        /* There is no increment value available, take the maximum tooth time as default */
            tiTmp = EPMHCRS_SIGBUF_TIMAX; /* set to default       */
        }
    }
    tiTmp /= numTiInc;
	
    return(tiTmp);
}

#endif



/*
 ***************************************************************************************************
 * set the ignore and limit values to the RAM
 *
 * The function programs the ignore and limit values to the PRAM-Area
 *
 * \param          tiIgnSig: Time how long increments should be ignored
 * \param          numIgnInc: no of increments to be ignored
 * \param          nMinInc: minimum engine speed at which the signal is valid
 * \param          nMaxInc: maximum engine speed at which the signal is valid
 ***************************************************************************************************
 */
void EpmHCrS_SetIgnLimit(sint32 tiIgnSig, uint8 numIgnInc, sint16 nMaxInc )
{
    sint32 tiMinPer;

    // calculate Ignore Time in [400ns/Bit]
    tiIgnSig = (sint32)(rba_Gtm_Tbu0Ms2Ticks((uint32)tiIgnSig));

    // calculate minimum period time (at max speed) for one increment in [50ns/Bit]
    tiMinPer = (sint32)(EpmHwe_CnvModuleClockUS2Ticks( (sint32)(((60000000 / nMaxInc) * ENG_N_RES_REV) / EpmHCrS_numInc_Var)));

    // program values down to PRAM
    EpmHCrS_tiIgnSig   = (tiIgnSig << 3);
    EpmHCrS_numDebInc  = numIgnInc;
    EpmHAgClk_tiMinPer = tiMinPer;
}


/*
 ***************************************************************************************************
 * Reads the current angle count from the angle clock
 *
 * \return       current angle clock value, resolution 9 x 8000 hext = 720 deg crank angle
 ***************************************************************************************************
 */
uint32 EpmHCrS_GetAgCnt(void)
{
    uint32 phiCurr;

    phiCurr = GTM.TBU_CH1_BASE;

    return(phiCurr);
}

/*
 ***************************************************************************************************
 * Triggers a quick resynchronization
 *
 * \return       none
 ***************************************************************************************************
 */
void EpmHCrS_ResyncUpperLvl(void)
{
    EpmHCrS_ctResyncUpperLvl++;

    if (EpmHCrS_stSigMode == GAPFOUND)
    {
        EpmSeq_ForceResync();
    }
}



/*
 ***************************************************************************************************
 * EpmHCrS_GetBufIncPer
 *
 * This function reads the timestamp difference of falling edges between two neighbour storage
 * locations in the crankshaft data buffer
 * \param           numNew    Storage location for the end timestamp
 *                            0: The latest value in data buffer
 *                            1: The next older value in data buffer
 * \param           *tiPer    Address of the storage location for the timestamp difference
 * \param           stMode    State for operation mode
 * \param           rdIdx     Crankshaft data buffer read index
 * \retval          0 period duration could be computed
 * \retval          1 period duration  is not valid because not enough elements inside the
 *                    crankshaft buffer are available
 ***************************************************************************************************
 */

uint8 EpmHCrS_GetBufIncPer(sint16 numNew, sint32 *tiPer, uint8 stMode, sint16 rdIdx)
{
    return(EpmHCrS_GetBufTiDiff(numNew, 1, tiPer, stMode, rdIdx));
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetBufSeg
 *
 * This function calculates the time duration of a desired segment length from the data buffer
 *
 * \param           phiAbs   The absolute angle of a segment end in the past
 * \param           phiLen   The segment length for the time calculation
 *                           The segment length starts at phiAbs + phiLen and ends at phiAbs
 * \param           *tiSeg   Address of the storage location for timestamp difference (segment time)
 * \retval          0 segment time could be computed
 * \retval          1 segment time is not valid because segment boundaries are outside of the
 *                    valid buffers entries
 ***************************************************************************************************
 */
uint8 EpmHCrS_GetBufSeg(sint16 phiAbs, sint16 phiLen, sint32* tiSeg)
{
    return(EpmHCrS_GetTiSeg(phiAbs, phiLen, 0, tiSeg, (IPO_MSK | TAA_MSK), resMicro));
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetBufSegHi
 *
 * This function calculates the time duration of a desired segment length from the data buffer
 *
 * \param           phiAbs   The absolute angle of a segment end in the past
 * \param           phiLen   The segment length for the time calculation
 *                           The segment length starts at phiAbs + phiLen and ends at phiAbs
 * \param           *tiSeg   Address of the storage location for timestamp difference (segment time)
 * \retval                  0 segment time could be computed
 * \retval          1 segment time is not valid because segment boundaries are outside of the
 *                    valid buffers entries
 ***************************************************************************************************
 */
uint8 EpmHCrS_GetBufSegHi(sint16 phiAbs, sint16 phiLen, sint32* tiSeg)
{
    return(EpmHCrS_GetTiSeg(phiAbs, phiLen, 0, tiSeg, (IPO_MSK | TAA_MSK), resNano));
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetBufSegFBC
 *
 * This function calculates the time duration of a desired segment length from the data buffer
 *
 * \param           phiAbs   The absolute angle of a segment end in the past
 * \param           phiLen   The segment length for the time calculation
 *                           The segment length starts at phiAbs + phiLen and ends at phiAbs
 * \param           *tiSeg   Address of the storage location for timestamp difference (segment time)
 * \retval          0 segment time could be computed
 * \retval          1 segment time is not valid because segment boundaries are outside of the
 *                    valid buffers entries
 ***************************************************************************************************
 */
uint8 EpmHCrS_GetBufSegFBC(sint16 phiAbs, sint16 phiLen, sint32* tiSeg)
{
    return(EpmHCrS_GetTiSeg(phiAbs, phiLen, 0, tiSeg, IPO_MSK, resNano));
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetBufSegRaw
 *
 * This function calculates the time duration of a desired segment length from the data buffer
 * The angle input parameter for the segment will be round up or off to the whole increment
 *
 * \param           phiAbs   The absolute angle of a segment end in the past
 * \param           phiLen   The segment length for the time calculation
 *                           The segment length starts at phiAbs + phiLen and ends at phiAbs
 * \param           *tiSeg   Address of the storage location for timestamp difference (segment time)
 * \retval                   0 segment time could be computed
 * \retval                   1 segment time is not valid because segment boundaries are outside of
 *                             the valid buffers entries
 ***************************************************************************************************
 */
uint8 EpmHCrS_GetBufSegRaw(sint16 phiAbs, sint16 phiLen, sint32* tiSeg)
{
    return(EpmHCrS_GetTiSeg(phiAbs, phiLen, 0, tiSeg, 0, resRaw));
}


/*
 ***************************************************************************************************
 * EpmHCrS_GetBufPerRaw
 *
 * This function returns the raw period from the crankshaft data buffer relative to the last
 * crankshaft increment
 *
 * \param           numDiff  Number of crankshaft increment between synchro and the desired storage
 *                           location
 * \param           *tiPer   Address of the  desired storage location for the tooth time
 * \retval                   0 tooth time could be computed
 * \retval                   1 tooth time is not valid because the buffer is not yet filled
 *                             completely
 ***************************************************************************************************
 */

uint8 EpmHCrS_GetBufPerRaw(sint16 numDiff, sint32* tiPer)
{
    return (EpmHCrS_GetBufPer(numDiff, tiPer, 0, resNano));
}


#if (CRS_TAA_SY > 0)

/*
 ***************************************************************************************************
 * EpmHCrS_GetBufPerTAA
 *
 * This function return the period with TAA correction from the crankshaft signal buffer relative
 * to the current interrupt position.
 * This function may be called only from a synchron task.
 *
 * \param           numDiff  Number of crankshaft increment between synchro and the desired storage
 *                           location
 * \param           *tiPer   Address of the  desired storage location for the tooth time
 * \return                   Function return state:
 * \retval                   0 tooth time could be computed
 * \retval                   1 tooth time is not valid because the buffer is not yet filled
 *                             completely
 ***************************************************************************************************
 */

uint8 EpmHCrS_GetBufPerTAA( sint16 numDiff, sint32* tiPer)
{
    return (EpmHCrS_GetBufPer(numDiff, tiPer, TAA_MSK, resNano));
}

#endif

/*
 ***************************************************************************************************
 * EpmHCrS_GetBufNumPer
 *
 * This function returns the number of tooth times from the crankshaft data buffer
 * The gap number is not coded within the tooth time
 * The read access starts with the latest data buffer element
 *
 * \param           numPer   Number of periods from the crankshaft data buffer
 * \param           tiPer[]  Array for the number of the desired tooth times
 * \param           *idxWr   Pointer to the data buffer write index when tiPer[] is written
 * \param           *ctInc   Pointer to the increment counter when tiPer[] is written
 * \retval                   0 tooth time could be computed
 * \retval                   1 tooth time is not valid because the buffer is not yet filled
 *                             completely
 ***************************************************************************************************
 */

uint8 EpmHCrS_GetBufNumPer(sint16 numPer, sint32* tiPer, sint16 *idxWr, uint16 *ctInc)
{
    return (EpmHCrS_GetBufAry(numPer, tiPer, idxWr, (sint16*)ctInc, LIS_MSK, resMicro));
}

/*
 ***************************************************************************************************
 * EpmHCrS_GetBufNumPerRaw
 *
 * This function returns the number of tooth times from the crankshaft data buffer
 * The gap number is coded within the tooth time
 * The read access starts with the latest data buffer element
 *
 * \param           numPer   Number of periods from the crankshaft data buffer
 * \param           tiPer[]  Array for the number of the desired tooth times
 * \param           *idxWr   Pointer to the data buffer write index when tiPer[] is written
 * \param           *ctInc   Pointer to the CrS position counter when tiPer[] is written
 * \retval                   0 tooth time could be computed
 * \retval                   1 tooth time is not valid because the buffer is not yet filled
 *                             completely
 ***************************************************************************************************
 */
uint8 EpmHCrS_GetBufNumPerRaw(sint16 numPer, sint32* tiPer, sint16 *idxWr, uint16 *ctInc)
{
    return (EpmHCrS_GetBufAry(numPer, tiPer, idxWr, (sint16*)ctInc, GAP_MSK | LIS_MSK, resMicro));
}


#if (CRS_TAA_SY > 0)

/*
 ***************************************************************************************************
 * EpmHCrS_SetTAABuf/EpmHCrS_SetTAABufHiRes
 *
 * This function receives the angle position correction values of CrS edges (output from tooth
 * angle adaptation (TAA)) and write this information to EpmHAgClk_TAACor_s.
 *
 * \param           IncCorBuf[]     Array of angle correction values of CrS edges (from TAA)
 * \param           numIncCorBuf    Number of elements to be coppied
 * \param           idxIncCorBuf    Start index of copy range
 *                                  (idxIncCorBuf + numIncCorBuf must not exceed array size)
 * \retval          none
 ***************************************************************************************************
 */

#if (TWCOR_HIRES_SC == 1)
void EpmHCrS_SetTAABufHiRes( const sint16* IncCorBuf, sint numIncCorBuf, sint idxIncCorBuf)
{
    EpmHAgClk_Gen_SetTAABufHiRes(IncCorBuf, numIncCorBuf, idxIncCorBuf);
}
#else
void EpmHCrS_SetTAABuf( const sint8* IncCorBuf, sint numIncCorBuf, sint idxIncCorBuf)
{
    EpmHAgClk_Gen_SetTAABuf(IncCorBuf, numIncCorBuf, idxIncCorBuf);
}
#endif

#endif
