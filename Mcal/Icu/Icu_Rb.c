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
</RBHead>*/



//- Includes ------------------------------------------------------------------

#include "Icu.h"

#include "SchM_Icu.h"

 // ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273
#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
// ARREF: AR4.0 ICU243, ICU251
#include "Det.h"
#endif

// Include private Icu header (microcontroller hardware specific ICU
// driver etc.)
#include "Icu_Prv.h"


//- Macros --------------------------------------------------------------------
#define  ICU_START_SEC_CODE
#include ICU_MEMMAP_H

// ---------------------------------------
//! \brief ICU read full signal timings
//!
//! This is a RB enhancement interface to combine all signal information of different
//! measurement modes into one interface, because Gtm provides all information by default
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//! \param xResult_ps      [out]: Pointer to a buffer where the result information shall be placed.
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post for the given channel it is provided
//!       Dutycycle, PulseTime, Period, Transduration, Periodcounter, Signalstatus
//!
// ---------------------------------------
void Icu_RbGetFullSignalTimings ( Icu_ChannelType ChannelNumber_uo, Icu_FullResult_t* xResult_ps )
{
#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETFULLSIGNALTIMINGS, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU159:
        // If development error detection is enabled the function shall check the
        // parameter ChannelNumber_uo and shall raise the error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is not within the range set in the
        // configuration.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETFULLSIGNALTIMINGS, ICU_E_PARAM_CHANNEL);
    }
    else if (xResult_ps == NULL_PTR)
    {
        // Check null pointer parameter
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETFULLSIGNALTIMINGS, ICU_E_PARAM_BUFFER_PTR);
    }
    else
#endif // ICU_CFG_DEV_ERROR_DETECT
    {
        Icu_GtmGetFullSignalTimings( ChannelNumber_uo, xResult_ps );
    }
}


// For IoMcuIcu layer calculate (Gtm)clock ticks into microseconds
uint32 Icu_RbTicksToUs( Icu_ChannelType ChannelNumber_uo, uint32 tiValue_u32 )
{
    uint32 tiReturn;
    // expected max tiValue_u32 is 24bit Ticks for TIM
    // Icu_Prv_GtmClockRes_cu16 is given in [ns]
    if (tiValue_u32 < (uint32)10737419) // smaller than uint32/400 ?
    {
        // max GtmClockRes = 400 [ns] do multiplication first
        tiReturn = (tiValue_u32 * (Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo].Icu_Prv_GtmClockRes_cu16) / 1000u;
    }
    else
    {
        // tiValue_u32 is greater than 24bit, to avoid uint32 overflow do division first
        tiReturn = ( (tiValue_u32 / 1000u) * (Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo].Icu_Prv_GtmClockRes_cu16);
    }
    return (tiReturn);
}

// For IoMcuIcu layer calculate microseconds into (Gtm)clock ticks
// Even if max TIM range is 24bit use full uint32 range
uint32 Icu_RbUsToTicks( Icu_ChannelType ChannelNumber_uo, uint32 tiValue_u32 )
{
    uint32 Icu_ticks_u32;
    uint32 Icu_ClockRes_u32;

    Icu_ClockRes_u32 = (Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo].Icu_Prv_GtmClockRes_cu16;
    switch (Icu_ClockRes_u32) // [ns]
    {
        case 25u: if (tiValue_u32 < 107374183uL) // < (uint32*2**-3/5)
                {
                    Icu_ticks_u32 = tiValue_u32 * 40u;  // FXCLK0, CLK0
                }
                else
                {
                    Icu_ticks_u32 = 0xFFFFFFFFuL;  // max value 32bit

                }
            break;
        case 400u: if (tiValue_u32 < 858993460uL) // < (uint32*2**1/5)
                {
                    Icu_ticks_u32 = (tiValue_u32 * 5u) >> 1u;  // FXCLK1, CLK2
                }
                else
                {
                    Icu_ticks_u32 = 0x80000000uL;  // max value 32bit >> 1

                }
            break;
        default: Icu_ticks_u32 = 0xFFFFFFFFuL;
            break;
    }
    return (Icu_ticks_u32);
}

//! \return uint8: Gtm input level \n
//!                1 - high level \n
//!                0 - low  level \n
uint8 Icu_RbGetChannelLevel( Icu_ChannelType ChannelNumber_uo )
{
    uint8 ChannelLevel_u8;

    #if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETCHANNELLEVEL, ICU_E_UNINIT);
        ChannelLevel_u8=0;
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU159:
        // If development error detection is enabled the function shall check the
        // parameter ChannelNumber_uo and shall raise the error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is not within the range set in the
        // configuration.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETCHANNELLEVEL, ICU_E_PARAM_CHANNEL);
        ChannelLevel_u8=0;
    }
    else
#endif // ICU_CFG_DEV_ERROR_DETECT
    {
        ChannelLevel_u8 = Icu_GtmGetChannelLevel ( ChannelNumber_uo );
    }
    return (ChannelLevel_u8);
}

// return clock resolution in [ns]
uint16  Icu_RbGetChannelClockRes ( Icu_ChannelType ChannelNumber_uo )
{
    uint16 ClockRes_u16;
    #if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETCHANNELCLOCKRES, ICU_E_UNINIT);
        ClockRes_u16=0;
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU159:
        // If development error detection is enabled the function shall check the
        // parameter ChannelNumber_uo and shall raise the error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is not within the range set in the
        // configuration.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETCHANNELCLOCKRES, ICU_E_PARAM_CHANNEL);
        ClockRes_u16=0;
    }
    else
#endif // ICU_CFG_DEV_ERROR_DETECT
    {
        ClockRes_u16 = (Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo].Icu_Prv_GtmClockRes_cu16;
    }
    return (ClockRes_u16);
}

#define  ICU_STOP_SEC_CODE
#include ICU_MEMMAP_H

//-------------------- End of Code -------------------------------------------

//-------------------- End of File -------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
