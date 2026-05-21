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

/*!
 * \rba_comp rba_Svbb
 *  @{
 */




#include "rba_Svbb.h"
#include "rba_Svbb_rba_Svbb.h"
#include "rba_Svbb_Prv.h"


#if (RBA_SVBB_ENABLE == 1)

#if(RBA_SVBB_XCP_ENABLE == 1)
    #include "Xcp.h"
#endif

#if(RBA_SVBB_ETK_ENABLE == 1)
#include "rba_Etks.h"

#if (RBA_SVBB_ETK_TIME_MONITOR_SRV_PT == 1)
#include "Mcu.h"
#endif

#endif

#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Svbb_ServicePoint
 *
 * ServicePoint Code
 * This functions handles measurement, stimulation and disabling or original function for all Sp
 *
 * Hint:
 * A Process can be disabled, even if it is not selected as SP in Intecrio. (--> same behaviour as MEDC17)
 * But the according time measurement of process start-time and process end-time is only done, if SP is selected in Intecrio.
 * (for example: rba_SvbbEtk_ProcessStartTime[ctRaster-1]) (--> required recources depend on number of available trigger and not on number of available SP)
 *
 * \param   Fct_pf: Pointer to process which is replaced by ServicePoint
 *          SpId_cu32: ServicePoint-ID --> unique ServicePointNumber which is available in A2l-file
 *          stDisableCopyStim_cu32: 0/1 Stimulation is en/disabled
 *          StimEvent_cu16: Stim-Event-Number (provided via Xcp.h)
 *          DaqEvent_cu16:  DAQ-Event-Number  (provided via Xcp.h)
 * \return  -
 ***************************************************************************************************
 */
void rba_Svbb_ServicePoint(   void Fct_pf(void), const uint32 SpId_cu32
                            #if (RBA_SVBB_DISABLE_STIM == 1)
                            , const uint32 stDisableCopyStim_cu32
                            #endif
                            #if (RBA_SVBB_XCP_ENABLE == 1)
                            , const uint16 StimEvent_cu16
                            , const uint16 DaqEvent_cu16
                            #endif
                          )
{
    uint32 stDisableProcess_u32 = 0;

    #if(RBA_SVBB_ETK_ENABLE == 1)
    uint32 ctRaster_u32         = 0;
    uint32 stEtkActive_u32;
    stEtkActive_u32 = 0;
    /* check if ETK is present and active */
    if (rba_Etks_IsActive() != 0uL)
    {
        stEtkActive_u32 = 1uL;

        /* Check if ServicePoint is configured in Intecrio */
        ctRaster_u32 = rba_SvbbEtk_SrvPtResId_KWB[SpId_cu32];

        if (ctRaster_u32 != 0uL)
        {
            /* ctRaster_u32-1, because Intecrio starts with 1, but the C-Code starts with 0    */
            rba_SvbbEtk_ServicePointPre(ctRaster_u32-1u, SpId_cu32
            #if (RBA_SVBB_DISABLE_STIM == 1)
            , stDisableCopyStim_cu32
            #endif
            );
        }

        /* check if original process shall be disabled */
        /* Process can be disabled, even, if SP is not selected in rba_SvbbEtk_SrvPtResId_KWB[SpId_cu32]*/
        if(
              #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
              (rba_SvbbEtk_stEnable >= (uint8) RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E)
              &&(rba_SvbbEtk_DisableProcExec_KWB[SpId_cu32] == 1u)
              #endif
              #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
              (    (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ENABLED_E)
                || (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E)
              )
              &&(rba_SvbbEtk_DisableProcExec_KWB[SpId_cu32] == 1u)
              #endif
          )
        {
            stDisableProcess_u32 = 1uL;
        }

        #if (RBA_SVBB_ETK_TIME_MONITOR_SRV_PT == 1)
        if (ctRaster_u32 != 0uL)
        {
            if (stDisableProcess_u32 != 1uL)
            {
                /* Set CPU time-stamp: ECU process calculation start time */
                rba_SvbbEtk_ProcessStartTime[ctRaster_u32-1u] = (uint32) Mcu_Rb_GetSysTicks();
            }
        }
        #endif

    }
    /* (RBA_SVBB_ETK_ENABLE == 1) */
    #endif

    if (stDisableProcess_u32 != 1uL)
    {
        /* Process is not disabled */
        (Fct_pf)();
    }

    #if(RBA_SVBB_ETK_ENABLE == 1)
    /* check if ETK is present and active */
    if (stEtkActive_u32 != 0uL)
    {
        /* Check if ServicePoint is configured in Intecrio */
        if (ctRaster_u32 != 0uL )
        {
            #if (RBA_SVBB_ETK_TIME_MONITOR_SRV_PT == 1)
            if (stDisableProcess_u32 != 1uL )
            {
                /* Set CPU time-stamp: ECU process calculation end time */
                rba_SvbbEtk_ProcessEndTime[ctRaster_u32-1u]   = (uint32) Mcu_Rb_GetSysTicks();
            }
            #endif /* (RBA_SVBB_ETK_TIME_MONITOR_SRV_PT == 1) */

            /* ctRaster_u32-1, because Intecrio starts with 1, but the C-Code starts with 0    */
            rba_SvbbEtk_ServicePointPost(ctRaster_u32-1u, SpId_cu32
            #if (RBA_SVBB_DISABLE_STIM == 1)
            , stDisableCopyStim_cu32
            #endif
            );
        }
    }
    /* (RBA_SVBB_ETK_ENABLE == 1) */
    #endif


    #if(RBA_SVBB_XCP_ENABLE == 1)
    {
        /* Measurement */
        {
            (void)Xcp_EventChannel( DaqEvent_cu16 ); /* trigger measurement by calling XCP-Event */
        }
        /* Stimulation */
        {
            /* Stimulation via XCP is only done, if xcp-statemachine is active and if it is not disabled via Cal-Label */
            if(    (rba_SvbbXcp_stEnable == (uint32) RBA_SVBBXCP_USE_STIMDATA) /* check internal state, if StimData available */
                #if (RBA_SVBB_DISABLE_STIM == 1)
                    && (stDisableCopyStim_cu32 != RBA_SVBB_STIMULATION_DISABLED) /* Stimulation disabled via calibration label ? */
                #endif
              )
            {
                Xcp_EventChannelStatus_t stResult_tst;
                stResult_tst = Xcp_EventChannel( StimEvent_cu16 ); /* trigger stimulation by calling XCP-Event */

                /* StimData expected ? */
                if ( (stResult_tst.status_u8 & XCP_STATUSBIT_STIM_STARTED) != 0uL)
                {
                    /* Calculate Task Delay counter
                       numOfReceivedStimdata_u8 may be bigger than rba_SvbbXcp_ctMissingStimData_au8[SpId_cu32] directly after activation,
                       because the stim event is not called until Stim-Data for all SP was received.
                       Therefore this special handling is required
                    */
                    rba_SvbbXcp_ctMissingStimData_au8[SpId_cu32] ++; /* StimData expected --> increment TaskDelayCounter */
                    if( stResult_tst.numOfReceivedStimdata_u8 >= rba_SvbbXcp_ctMissingStimData_au8[SpId_cu32])
                    {
                        rba_SvbbXcp_ctMissingStimData_au8[SpId_cu32] = 0; /* More or exact the correct StimData received --> Reset Counter */
                    }
                    else
                    {
                        rba_SvbbXcp_ctMissingStimData_au8[SpId_cu32] -= stResult_tst.numOfReceivedStimdata_u8; /* Decrement counter */
                    }
                }
            }
        }
    }
    #endif

}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"


/* (RBA_SVBB_ENABLE == 1) */
#endif


/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
