/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*---------------------------------------------------------------------------------------------------------------------
 * Includes
 *---------------------------------------------------------------------------------------------------------------------
*/

#include "rba_IoSigIfAdapt_PwmIn.h"

#if (RBA_IOSIGIFADAPT_CFG_PWMIN_ACTIVE == STD_ON)

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

/**
 ***************************************************************************************************
 * this is the general Pwm_InPer function.
 *
 * This function detects period and current state change of the specified signal.
 *
 * \param[in] uint16 ChannelNumber_u16  Identifies the ECU input pin whose state shall be read
 * \param[out] Pwmin_ResultPer_t* xResult_pst  Pointer to result structure
 * \return -
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

FUNC(void, RBA_IOSIGIFADAPT_CODE)  Pwm_InPer(uint16 ChannelNumber_u16, Pwmin_ResultPer_t* xResult_pst)
{
    if (NULL_PTR != xResult_pst)
    {
        rba_IoSigIcu_FullResult_tst PwmIn_SignalResult_st;
        Std_ReturnType retVal_uo = E_NOT_OK;
        retVal_uo = rba_IoSigIcu_GetFullSignalTimings ( ChannelNumber_u16, &PwmIn_SignalResult_st );
        if (retVal_uo == E_OK)
        {
            xResult_pst->Pwmin_stSignal   = PwmIn_SignalResult_st.rba_IoSigIcu_stSignal_u8;
            // return period should be [50ns per bit], convert from result values [25ns]
            xResult_pst->Pwmin_tiPeriod   = PwmIn_SignalResult_st.rba_IoSigIcu_tiPeriod_u32 /
                                            RBA_IOSIGIFADAPTPWMIN_RESOLUTIONFACTOR;
        }
        else
        {
            xResult_pst->Pwmin_stSignal   = 0;
            xResult_pst->Pwmin_tiPeriod   = 0;
        }
    }
    else
    {
        //dummy
    }
}

/**
 ***************************************************************************************************
 * This is the general Pwm_In function.
 *
 * This function detects dutycycle, period,high time and status of the specified signal.
 *
 * \param [in]  uint16 ChannelNumber_u16    Identifies the ECU input pin whose state shall be read
 * \param [out] Pwmin_Result_t* xResult_pst  Pointer to result structure
 * \return -
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

FUNC(void, RBA_IOSIGIFADAPT_CODE)  Pwm_In (uint16 ChannelNumber_u16, Pwmin_Result_t* xResult_pst)
{
    if (NULL_PTR != xResult_pst)
    {
        rba_IoSigIcu_FullResult_tst PwmIn_SignalResult_st;
        Std_ReturnType retVal_uo = E_NOT_OK;
        retVal_uo = rba_IoSigIcu_GetFullSignalTimings ( ChannelNumber_u16, &PwmIn_SignalResult_st );
        if (retVal_uo == E_OK)
        {
            xResult_pst->Pwmin_stSignal   = PwmIn_SignalResult_st.rba_IoSigIcu_stSignal_u8;
            // return period should be [50ns per bit], convert from result values [25ns per bit]
            xResult_pst->Pwmin_tiPeriod   = PwmIn_SignalResult_st.rba_IoSigIcu_tiPeriod_u32 /
                                            RBA_IOSIGIFADAPTPWMIN_RESOLUTIONFACTOR;
            // return period should be [50ns per bit], convert from result values [25ns]
            xResult_pst->Pwmin_tiHighdur  = PwmIn_SignalResult_st.rba_IoSigIcu_tiPulse_u32 /
                                            RBA_IOSIGIFADAPTPWMIN_RESOLUTIONFACTOR;
            // return DC is [0.01%] means 100% = 10000
            xResult_pst->Pwmin_rDutycycle = (RBA_IOSIGIFADAPTPWMIN_MAXRESOLUTION *
                    PwmIn_SignalResult_st.rba_IoSigIcu_rDutycycle_u32) / RBA_IOSIGIFADAPTPWMIN_MAXDUTYCYCLE;
        }
        else
        {
            xResult_pst->Pwmin_stSignal   = 0;
            xResult_pst->Pwmin_tiPeriod   = 0;
            xResult_pst->Pwmin_tiHighdur  = 0;
            xResult_pst->Pwmin_rDutycycle = 0;
        }
    }
    else
    {
        //dummy
    }
}

/**
 ***************************************************************************************************
 * This is the general Pwm_InXt function.
 *
 * This function detects dutycycle, period, high time, time since last level
 * change and status of the specified signal. In addition, a period counter is returned.
 *
 * \param [in]  uint16 ChannelNumber_u16    Identifies the ECU input pin whose state shall be read
 * \param [out] Pwmin_Result_t* xResult_pst  Pointer to result structure
 * \return -
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

FUNC(void, RBA_IOSIGIFADAPT_CODE)  Pwm_InXt (uint16 ChannelNumber_u16, Pwmin_ResultXt_t* xResult_pst)
{
    if (NULL_PTR != xResult_pst)
    {
        rba_IoSigIcu_FullResult_tst PwmIn_SignalResult_st;
        Std_ReturnType retVal_uo = E_NOT_OK;
        retVal_uo = rba_IoSigIcu_GetFullSignalTimings ( ChannelNumber_u16, &PwmIn_SignalResult_st );
        if (retVal_uo == E_OK)
        {
            xResult_pst->Pwmin_stSignal   = PwmIn_SignalResult_st.rba_IoSigIcu_stSignal_u8;
            // return period should be [50ns per bit], convert from result values [25ns]
            xResult_pst->Pwmin_tiPeriod   = PwmIn_SignalResult_st.rba_IoSigIcu_tiPeriod_u32 /
                                            RBA_IOSIGIFADAPTPWMIN_RESOLUTIONFACTOR;
            // return period should be [50ns per bit], convert from result values [25ns]
            xResult_pst->Pwmin_tiHighdur  = PwmIn_SignalResult_st.rba_IoSigIcu_tiPulse_u32 /
                                            RBA_IOSIGIFADAPTPWMIN_RESOLUTIONFACTOR;
            // return DC is [0.01%] means 100% = 10000
            xResult_pst->Pwmin_rDutycycle = (RBA_IOSIGIFADAPTPWMIN_MAXRESOLUTION *
                                    PwmIn_SignalResult_st.rba_IoSigIcu_rDutycycle_u32) / RBA_IOSIGIFADAPTPWMIN_MAXDUTYCYCLE;
            // tiTrandur feature disabled in Mcal, constant return of 0xFFFFFFFF
            xResult_pst->Pwmin_tiTrandur  = PwmIn_SignalResult_st.rba_IoSigIcu_tiTrandur_u32;
            xResult_pst->Pwmin_ctPeriod   = PwmIn_SignalResult_st.rba_IoSigIcu_ctPeriod_u32;
        }
        else
        {
            xResult_pst->Pwmin_stSignal   = 0;
            xResult_pst->Pwmin_tiPeriod   = 0;
            xResult_pst->Pwmin_tiHighdur  = 0;
            xResult_pst->Pwmin_rDutycycle = 0;
            xResult_pst->Pwmin_tiTrandur  = 0;
            xResult_pst->Pwmin_ctPeriod   = 0;
        }
    }
    else
    {
        //Dummy
    }
}

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif
