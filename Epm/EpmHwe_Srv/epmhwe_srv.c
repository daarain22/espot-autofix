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
#include "epmhwe_srv_inf.h"


#ifndef CRS_BACKUP_SY
  #error >>>> 'CRS_BACKUP_SY' not defined !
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


/**
 ***************************************************************************************************
 * EpmHwe_CnvAg2HweT
 *
 * This function converts a given angle under consideration of the engine speed in a time based
 * on TBU_TS0_BASE timer.
 * \param       phi         angle difference for that the time should be calculated
 * \param       nEng        engine speed
 * \retval      tiTBU0      calculated time (in lower resolution of TBU_TS0_BASE)
 ***************************************************************************************************
 */
sint32 EpmHwe_CnvAg2HweT(sint16 phi, sint16 nEng)
{
    sint32 tiTBU0;

    if (nEng > 0)
    {
        tiTBU0 = SrvB_MulDiv_S32S32S32_S32((sint32)phi, EPM_FACSPD_TBU0, (sint32)nEng);
    }
    else
    {
        tiTBU0 = MAXSINT32;
    }
    return(tiTBU0);
}

/**
 ***************************************************************************************************
 * EpmHwe_CnvHweT2Ag
 *
 * This function converts a given time based on TBU_TS0_BASE under consideration of the engine speed
 * to an angle
 * \param       ti          time with lower resolution of TBU_TS0_BASE for that the angle should be
 *                          calculated
 * \param       nEng        engine speed
 * \retval      sint16      calculated angle
 ***************************************************************************************************
 */
sint16 EpmHwe_CnvHweT2Ag(sint32 ti, sint16 nEng)
{
    return(SrvB_MulDiv_S32S32S32_S16(ti,(sint32)(nEng), EPM_FACSPD_TBU0));
}

/**
 ***************************************************************************************************
 * EpmHwe_CnvTimeClockTicks2US
 *
 * This function converts Time clock ticks (with 400ns resolution) to micro seconds
 * \param       ticks       ticks with 400ns resolution
 * \retval      sint32      time in micro seconds
 ***************************************************************************************************
 */
sint32 EpmHwe_CnvTimeClockTicks2US(uint32 ticks)
{
    return((sint32)rba_Gtm_Tbu0Ticks2Us(ticks));
}

/**
 ***************************************************************************************************
 * EpmHwe_CnvTimeClockUS2Ticks
 *
 * This function converts micro seconds to Time clock ticks (with 400ns resolution)
 * \param       ti          time in micro seconds
 * \retval      uint32      ticks with 400ns resolution
 ***************************************************************************************************
 */
uint32 EpmHwe_CnvTimeClockUS2Ticks(sint32 ti)
{
    return(rba_Gtm_Tbu0Us2Ticks((uint32)ti));
}

/**
 ***************************************************************************************************
 * EpmHwe_CnvModuleClockTicks2US
 *
 * This function converts ticks with a clock frequency of 20MHZ to micro seconds
 * \param       ticks       ticks with 50ns resolution
 * \retval      sint32      time in micro seconds
 ***************************************************************************************************
 */
sint32 EpmHwe_CnvModuleClockTicks2US(uint32 ticks)
{
    return((sint32)rba_Gtm_Clk1Ticks2Us(ticks));
}

/**
 ***************************************************************************************************
 * EpmHwe_CnvModuleClockTicks2NS
 *
 * This function converts ticks with a clock frequency of 20MHZ to nano seconds
 * \param       ticks       ticks with 50ns resolution
 * \retval      sint32      time in nano seconds
 ***************************************************************************************************
 */
sint32 EpmHwe_CnvModuleClockTicks2NS(uint32 ticks)
{
    return((sint32)rba_Gtm_Clk1Ticks2Ns(ticks));
}

/**
 ***************************************************************************************************
 * EpmHwe_CnvModuleClockUS2Ticks
 *
 * This function converts micro seconds to ticks with a clock frequency of 20MHZ
 * \param       ti          time in micro seconds
 * \retval      uint32      ticks with 50ns resolution
 ***************************************************************************************************
 */
uint32 EpmHwe_CnvModuleClockUS2Ticks(sint32 ti)
{
    return((uint32)rba_Gtm_Clk1Us2Ticks((uint32)ti));
}

/**
 ***************************************************************************************************
 * EpmHwe_GetTimeClock
 *
 * This function returns the value of TBU_TS0 (with 400ns resolution)
 * \param       none
 * \retval      uint32      TBU_TS0 value
 ***************************************************************************************************
 */
uint32 EpmHwe_GetTimeClock(void)
{
    return(rba_Gtm_GetTbuTs0());
}

/**
 ***************************************************************************************************
 * EpmHwe_GetTimeUs
 *
 * This function returns the current time stamp (TBU_TS0 value) in micro second.
 * \param       none
 * \retval      sint32      time stamp in micro seconds
 ***************************************************************************************************
 */
sint32 EpmHwe_GetTimeUs(void)
{
    return((sint32)(rba_Gtm_Tbu0Ticks2Us(rba_Gtm_GetTbuTs0())));
}

/**
 ***************************************************************************************************
 * EpmHwE_Srv_GetTiIncPer
 *
 * This function returns the increment time in normal and backup mode
 * \param       none
 * \retval      sint32      tooth time
 ***************************************************************************************************
 */

sint32 EpmHwE_Srv_GetTiIncPer(void)
{
    sint32 tiIncPer;
    sint16 retval   = 0;         /* set to default/error */
	
    #if (CRS_BACKUP_SY > 0)
    if (EMERGENCY_MODE != EpmHAgClk_Gen_GetAgClkMode())
    {
        retval = EpmHCrS_GetTiDiff(1, &tiIncPer, resRaw);
    }
    else
    {
        tiIncPer = EpmBCr_tiIncPer;
    }
    #else
    retval = EpmHCrS_GetTiDiff(1, &tiIncPer, resRaw);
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
            tiIncPer = EpmHCrS_tiPerTn;
        }
		else
        {
            /* There is no increment value available, take the maximum tooth time as default */
            tiIncPer = EPMHCRS_SIGBUF_TIMAX; /* set to default       */
        }
	}
    return(tiIncPer);
}

/**
 ***************************************************************************************************
 * EpmHwe_GetTimeDiff
 *
 * This function calculates a difference between 2 time-stamps. An overflow check can be done, the differentiation
 * between future and past can be handled via parameter range.
 * \param:      tiNew       newer time in micro second
 * \param:      tiOld       older time in micro second
 * \param:      range       handles the future and past handling
                FULL        tiNew is always is future
                EPMHWE_OVRFLWCHK_HALF only the half-range of the complete timer is the future
 * \retval:     sint32      time difference between the 2 times
 * -> positive value: tiNew was in the future
 * -> negative value: tiNew was in the past or error due to long time-difference
 ***************************************************************************************************
 */
sint32 EpmHwe_GetTimeDiff(sint32 tiNew, sint32 tiOld, EpmHwe_OvrFlwHdl_t range)
{
    sint32 tiDiff = tiNew - tiOld;

    if (EPMHWE_OVRFLWCHK_FULL == range)
    {
        if (tiDiff < 0)
        {
            // in case of a negative value do overflow handling
            tiDiff += (sint32)EPMHWE_TIMESTAMPMAX;
        }
    }
    else
    {
        if (tiDiff < (-((sint32)EPMHWE_TIMESTAMPMAX / 2)) )
        {
            // tiNew was in the future
            tiDiff += (sint32)EPMHWE_TIMESTAMPMAX;
        }
        if (tiDiff > ( (sint32)EPMHWE_TIMESTAMPMAX / 2) )
        {
            // tiNew was in the past
            tiDiff -= (sint32)EPMHWE_TIMESTAMPMAX;
        }
    }
    return(tiDiff);
}

/**
 ***************************************************************************************************
 * EpmHwe_GetCaSTimestampMax
 *
 * This function returns the maximal time value of TBU_TS0.
 * The maximal time is equal to 6,71 second
 * \param       none
 * \retval      uint32      maximal time value of TBU_TS0
 ***************************************************************************************************
 */
uint32 EpmHwe_GetCaSTimestampMax(void)
{
    return(EPMHWE_TIMESTAMPMAX);
}
