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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


#include "rba_Svbb.h"
#include "rba_Svbb_rba_SvbbEtk.h"
#include "rba_SvbbEtk_Prv.h"
#include "rba_Svbb_Cfg_SchM.h"


#if(RBA_SVBB_ENABLE == 1)
#if(RBA_SVBB_ETK_ENABLE == 1)

#include "Mcu.h"
#include "rba_BswSrv.h"

/*
 ***************************************************************************************************
 * global variables
 ***************************************************************************************************
 */
#define  RBA_SVBB_START_SEC_SPDESC_32
#include "rba_Svbb_MemMap.h"
const rba_SvbbEtk_ServicePointDescriptor_tst  rba_SvbbEtk_ServicePointDescriptor_cast[RBA_SVBB_ETK_NUM_TRIGGER];
#define  RBA_SVBB_STOP_SEC_SPDESC_32
#include "rba_Svbb_MemMap.h"


#define  RBA_SVBB_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Svbb_MemMap.h"
rba_SvbbEtk_State_tst                   rba_SvbbEtk_State_st;
#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Svbb_MemMap.h"

#define  RBA_SVBB_START_SEC_VAR_CLEARED_32
#include "rba_Svbb_MemMap.h"
rba_SvbbEtk_ControlVar_tst              rba_SvbbEtk_ControlVar[RBA_SVBB_ETK_NUM_TRIGGER];      /* Caution: In A2L-file this array is defined as array of uint32 */
#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_32
#include "rba_Svbb_MemMap.h"

#define  RBA_SVBB_START_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"
uint8                                   rba_SvbbEtk_StimDataReceived_au8[RBA_SVBB_ETK_NUM_TRIGGER];
#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"


#  define  RBA_SVBB_START_SEC_ETK_WRITE_8
#  include "rba_Svbb_MemMap.h"
volatile uint8 rba_SvbbEtk_WriteBuf_vau8[RBA_SVBB_ETK_SIZE_WRITE_BUFFER];
#  define  RBA_SVBB_STOP_SEC_ETK_WRITE_8
#  include "rba_Svbb_MemMap.h"

#  define  RBA_SVBB_START_SEC_ETK_READ_8
#  include "rba_Svbb_MemMap.h"
const volatile uint8 rba_SvbbEtk_ReadBuf_vau8[RBA_SVBB_ETK_SIZE_READ_BUFFER];
#  define  RBA_SVBB_STOP_SEC_ETK_READ_8
#  include "rba_Svbb_MemMap.h"



#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
/**
 ***************************************************************************************************
 * uint32 rba_SvbbEtk_GetExpectedHookRaster(void)
 *
 * one bit is set for each Hooked-SP which expects stimulation data
 * Bit  0 means (0  + 0RBA_SVBB_ETK_FIRST_SP_HOOKED_ID)
 * Bit 32 means (32 + RBA_SVBB_ETK_FIRST_SP_HOOKED_ID)
 *
 * \param   no parameter
 * \return  ExpectedHooks_u32
 ***************************************************************************************************
 */
uint32 rba_SvbbEtk_GetExpectedHookRaster(void)
{
    uint32 ExpectedHooks_u32 = 0;

    uint32 ctHookedSp_u32;

    /* check for each Hooked SP, if it is configured in ServicePoint Configuration */
    for (ctHookedSp_u32=RBA_SVBB_ETK_FIRST_SP_HOOKED_ID; ctHookedSp_u32<=RBA_SVBB_ETK_LAST_SP_HOOKED_ID; ctHookedSp_u32++)
    {
        const uint32 ctRaster_cu32 = rba_SvbbEtk_SrvPtResId_KWB[ctHookedSp_u32];

        if (ctRaster_cu32 != 0uL)
        {
            const rba_SvbbEtk_ServicePointDescriptor_tst* ThisServicePointDescriptor_pcst;/* Pointer to current Service Point */
            const rba_SvbbEtk_StimuliHeader_tst*          DatTabToEcuPre_pcst;            /* Pointer to stimuli-values */

            /* Get address of ServicePointconfiguration structure */
            ThisServicePointDescriptor_pcst = &rba_SvbbEtk_ServicePointDescriptor_cast[ctRaster_cu32-1uL];
            DatTabToEcuPre_pcst             = ThisServicePointDescriptor_pcst->DatTabToEcuPre_pst;

            /* is at least one Stimuli-Value expected for this Hook-Raster ? */
            if (DatTabToEcuPre_pcst->TableLength_u16 > 0u)
            {
                ExpectedHooks_u32 |= (uint32)(1uL<<(ctHookedSp_u32-RBA_SVBB_ETK_FIRST_SP_HOOKED_ID));
            }
        }
    }

    return ExpectedHooks_u32;
}


/**
 ***************************************************************************************************
 * rba_SvbbEtk_StateMachine
 *
 * SvbbEtk_StateMachine is called from SvbbDrv_Monitor_Proc every 10ms.
 * The transition from RBA_SVBBETK_WAITING_FOR_STIMDATA_E to RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E
 * is performed in SvbbEtk_ServicePointPre and SvbbEtk_ServicePointPost
 *
 * These states are possible:
 *
 * - RBA_SVBBETK_DISABLE_PROCESS_E:
 *      Processes can be disabled but no stimuli values are copied to variables
 *
 * - RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E
 *      Processes can be disabled and stimuli values are copied to variables
 *
 * - RBA_SVBBETK_WAITING_FOR_STIMDATA_E
 *      SvbbEtk is waiting for the very first stimulivalue
 *
 * - RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E
 *      .....................
 *
 * - RBA_SVBBETK_WAITING_FOR_CALLABEL_E
 *      Intecrio is activated, but rba_SvbbEtk_Enable_C is not set
 *
 * - RBA_SVBBETK_WAITING_FOR_INTECRIO_ACTIVATION_E
 *      rba_SvbbEtk_Enable_C is set, but Intecrio is not activated
 *
 * - RBA_SVBBETK_INACTIVE_E
 *      default state, SVBB is not active
 *
 * \param   no parameter
 * \return  no return value
 ***************************************************************************************************
 */
void rba_SvbbEtk_StateMachine(void)
{
    uint32 rbaSvbbEtkEnableC_u32 = SchM_CData_rba_SvbbEtk_rba_SvbbEtk_Enable_C();

    switch(rba_SvbbEtk_stEnable)
    {

        #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
        case ((uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E):
        {
            /* This state can only be reached, if RBA_SVBB_ETK_DISABLE_WITH_RESET is not configured */

            /* no action */
            break;
        }

        case ((uint8)RBA_SVBBETK_DISABLE_PROCESS_E):
        {
            /* Is SVBB stopped by tool ? */
            if (
                   /* Is calibration Label not set anymore? */
                   (    (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_NOW_E)
                     && (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_ALWAYS_E)
                     && (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_AFTER_RESET_E)
                   )
                   ||
                   /* Is Intecrio not configured anymore? */
                   ( (rba_SvbbEtk_SrvPtResId_KWB[0] != RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
                   )
               )
            {
                /* Processes are still disabled, but no Stimulivalues are copied to variables */
                rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E;
            }
            else
            {
                uint32 ctRaster_u32;
                const uint32 numMaxLostRaster_cu32 = RBA_SVBB_ETK_MAX_LOST_RASTER;

                /* Check if there are to much raster-losses. (e.g. ETK-Cable is removed) */
                for (ctRaster_u32=0; ctRaster_u32<RBA_SVBB_ETK_NUM_TRIGGER; ctRaster_u32++ )
                {
                    if (    ((uint32)rba_SvbbEtk_ControlVar[ctRaster_u32].ErrCntPost_u8 > numMaxLostRaster_cu32)
                         || ((uint32)rba_SvbbEtk_ControlVar[ctRaster_u32].ErrCntPre_u8  > numMaxLostRaster_cu32)
                       )
                    {
                        /* rise recovery */
                        #if (RBA_SVBB_ETK_DISABLE_WITH_RESET == 1)
                        {
                            /* rise recovery */
                            uint32 ResetValue_u32 = (RBA_SVBB_RESET_ETK<<24uL) | (RBA_SVBB_RESET_ETK_RP_RASTER_LOSS<<16) | (ctRaster_u32<<0uL);
                            rba_Svbb_SWResetRequest(ResetValue_u32);
                        }
                        #else
                        {
                            rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E;
                        }
                        #endif
                    }
                }
            }

            if(SchM_CData_rba_SvbbEtk_rba_SvbbEtk_DisableStimulation_C() == 0uL)
            {
                rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E;
            }
            break;
        }

        /* (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1) */
        #endif

        case ((uint8)RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E):
        {
            /* Is SVBB stopped by tool ? */
            if (
                   /* Is calibration Label not set anymore? */
                   (    (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_NOW_E)
                     && (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_ALWAYS_E)
                     && (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_AFTER_RESET_E)
                   )
                   ||
                   /* Is Intecrio not configured anymore? */
                   ( (rba_SvbbEtk_SrvPtResId_KWB[0] != RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
                   )
               )
            {
                #if (RBA_SVBB_ETK_DISABLE_WITH_RESET == 1)
                {
                    /* rise recovery */
                    uint32 ResetValue_u32 = (RBA_SVBB_RESET_ETK<<24uL) | (RBA_SVBB_RESET_ETK_RP_STOPPED<<16uL) | (rbaSvbbEtkEnableC_u32<<8uL) | ((uint32)rba_SvbbEtk_SrvPtResId_KWB[0]<<0uL);
                    rba_Svbb_SWResetRequest(ResetValue_u32);
                }
                #else
                {
                    /* Processes are still disabled, but no Stimulivalues are copied to variables */
                    rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E;
                }
                #endif
            }
            else
            {
                uint32 ctRaster_u32;
                const uint32 numMaxLostRaster_cu32 = RBA_SVBB_ETK_MAX_LOST_RASTER;

                /* Check if there are to much raster-losses. (e.g. ETK-Cable is removed) */
                for (ctRaster_u32=0; ctRaster_u32<RBA_SVBB_ETK_NUM_TRIGGER; ctRaster_u32++ )
                {
                    if (    ((uint32)rba_SvbbEtk_ControlVar[ctRaster_u32].ErrCntPost_u8 > numMaxLostRaster_cu32)
                         || ((uint32)rba_SvbbEtk_ControlVar[ctRaster_u32].ErrCntPre_u8  > numMaxLostRaster_cu32)
                       )
                    {
                        /* rise recovery */
                        #if (RBA_SVBB_ETK_DISABLE_WITH_RESET == 1)
                        {
                            /* rise recovery */
                            uint32 ResetValue_u32 = (RBA_SVBB_RESET_ETK<<24uL) | (RBA_SVBB_RESET_ETK_RP_RASTER_LOSS<<16uL) | (ctRaster_u32<<0uL);
                            rba_Svbb_SWResetRequest(ResetValue_u32);
                        }
                        #else
                        {
                            rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E;
                        }
                        #endif
                    }
                }
            }


            #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
            if( SchM_CData_rba_SvbbEtk_rba_SvbbEtk_DisableStimulation_C() != 0u)
            {
                rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_PROCESS_E;
            }
            #endif

            break;
        }


        case ((uint8)RBA_SVBBETK_WAITING_FOR_STIMDATA_E):
        {
            /* Is calibration Label not set anymore? */
            if (    (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_NOW_E)
                 && (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_ALWAYS_E)
               )
            {
                /* Check if rba_SvbbEtk_stEnable is changed meanwhile */
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                if (rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_WAITING_FOR_STIMDATA_E)
                {
                    #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
                    if (rbaSvbbEtkEnableC_u32 == (uint32)RBA_SVBB_DISABLE_FINALLY_E)
                    {
                        rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E;
                    }
                    else
                    #endif
                    {
                        /* Switch rba_SvbbEtk_stEnable "to waiting for calibrationlabel"*/
                        rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_WAITING_FOR_CALLABEL_E;
                    }
                }
                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */

            }

            /* Is Intecrio not configured anymore? */
            if  (rba_SvbbEtk_SrvPtResId_KWB[0] != RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
            {

                /* Check if rba_SvbbEtk_stEnable is changed meanwhile */
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                if (rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_WAITING_FOR_STIMDATA_E)
                {
                    /* Switch rba_SvbbEtk_stEnable "to waiting for Intecrio activation"*/
                    rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_WAITING_FOR_INTECRIO_ACTIVATION_E;
                }
                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */

            }

            break;
        }

        case ((uint8)RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E):
        {
            /* Is calibration Label not set anymore? */
            if  (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_AFTER_RESET_E)
            {

                /* Check if rba_SvbbEtk_stEnable is changed meanwhile */
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                if (rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E)
                {
                    #if (RBA_SVBB_ETK_DISABLE_WITH_RESET == 1)
                    /* Switch rba_SvbbEtk_stEnable inactive */
                    rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_INACTIVE_E;
                    #else
                    rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E;
                    #endif
                }
                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
            }

            {
                /* More than on 1s since sending first Stimuli-Data? */
                if( (Mcu_Rb_GetSysTicks()-rba_SvbbEtk_StartTicks_u32) > MCU_RB_MS_TO_TICKS(1000uL))
                {
                    SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                    if (rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E)
                    {
                        #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
                        /* Switch rba_SvbbEtk_stEnable to RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E */
                        rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E;
                        #else
                        /* Switch rba_SvbbEtk_stEnable to RBA_SVBBETK_INACTIVE_E */
                        rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_INACTIVE_E;
                        #endif
                    }
                    SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                }
            }

            break;
        }

        case ((uint8)RBA_SVBBETK_WAITING_FOR_CALLABEL_E):
        {
            /* start the ETK-bypass with trigger (0-->1) or with "always enable" */
            if (   (    (rbaSvbbEtkEnableC_u32                      == (uint32)RBA_SVBB_ENABLE_NOW_E)
                     && (rba_SvbbEtk_State_st.stSvbbEtkEnableOld_u8 == (uint8) RBA_SVBB_DISABLE_E)
                   )
                || (rbaSvbbEtkEnableC_u32  == (uint32)RBA_SVBB_ENABLE_ALWAYS_E)
               )
            {
                /* Switch rba_SvbbEtk_stEnable "to waiting for StimuliData"*/
                rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_WAITING_FOR_STIMDATA_E;
            }

            /* Is Intecrio not configured anymore? */
            if  (rba_SvbbEtk_SrvPtResId_KWB[0] != RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
            {
                /* Switch rba_SvbbEtk_stEnable to inactive */
                rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_INACTIVE_E;
            }

            #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
            /* Check, if Bypass is fianlly disabled */
            if (rbaSvbbEtkEnableC_u32 == (uint32)RBA_SVBB_DISABLE_FINALLY_E)
            {
                /* Switch rba_SvbbEtk_stEnable "to waiting for Intecrio activation"*/
                rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E;
            }
            #endif

            rba_SvbbEtk_State_st.stSvbbEtkEnableOld_u8 = (uint8)rbaSvbbEtkEnableC_u32;

            break;
        }


        case ((uint8)RBA_SVBBETK_WAITING_FOR_INTECRIO_ACTIVATION_E):
        {
            /* Is Intecrio configured now? */
            if  (rba_SvbbEtk_SrvPtResId_KWB[0] == RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
            {
                rba_SvbbEtk_State_st.stHbbExpected_u32 = rba_SvbbEtk_GetExpectedHookRaster();
                rba_SvbbEtk_stEnable                   = (uint8)RBA_SVBBETK_WAITING_FOR_STIMDATA_E;
            }

            /* Is calibration Label not set anymore? */
            if (    (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_NOW_E)
                 && (rbaSvbbEtkEnableC_u32 != (uint32)RBA_SVBB_ENABLE_ALWAYS_E)
               )
            {
                /* Switch rba_SvbbEtk_stEnable to inactive */
                rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_INACTIVE_E;
            }

            #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
            /* Check, if Bypass is finally disabled */
            if (rbaSvbbEtkEnableC_u32 == (uint32)RBA_SVBB_DISABLE_FINALLY_E)
            {
                /* Switch rba_SvbbEtk_stEnable to "RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E" */
                rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E;
            }
            #endif

            break;
        }


        case ((uint8)RBA_SVBBETK_INACTIVE_E):
        {
            /* Check if Intecrio is configured */
            if  (rba_SvbbEtk_SrvPtResId_KWB[0] == RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
            {
                rba_SvbbEtk_State_st.stHbbExpected_u32 = rba_SvbbEtk_GetExpectedHookRaster();
                rba_SvbbEtk_stEnable                   = (uint8)RBA_SVBBETK_WAITING_FOR_CALLABEL_E;
            }

            /* start the ETK-bypass with trigger (0-->1) or with "always enable" */
            if (    (    (rbaSvbbEtkEnableC_u32                      == (uint32)RBA_SVBB_ENABLE_NOW_E)
                      && (rba_SvbbEtk_State_st.stSvbbEtkEnableOld_u8 == (uint8) RBA_SVBB_DISABLE_E)
                    )
                || (rbaSvbbEtkEnableC_u32 == (uint32)RBA_SVBB_ENABLE_ALWAYS_E)
               )
            {
                /* Switch rba_SvbbEtk_stEnable "to waiting for Intecrio activation"*/
                rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_WAITING_FOR_INTECRIO_ACTIVATION_E;
            }

            #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
            /* Check, if Bypass is fianlly disabled */
            if (rbaSvbbEtkEnableC_u32 == (uint32)RBA_SVBB_DISABLE_FINALLY_E)
            {
                /* Switch rba_SvbbEtk_stEnable to "RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E" */
                rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_BYPASS_ULTIMATELY_E;
            }
            #endif

            rba_SvbbEtk_State_st.stSvbbEtkEnableOld_u8 = (uint8)rbaSvbbEtkEnableC_u32;

            break;
        }


        default:
        {
            /* This instruction should not be reached */
            RBA_BSWSRV_DEBUG_HALT();
            break;
        }
    }
}


/* RBA_SVBBETK_STATEMACHINE == RBA_SVBBETK_VARIANT_STANDARD */
#endif

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* (SVBB_ETK_ENABLE == 1) */
#endif

/* (RBA_SVBB_ENABLE == 1)  */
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
