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
#include "rba_Svbb_Cfg_SchM.h"
#include "rba_Svbb_rba_SvbbEtk.h"
#include "rba_SvbbEtk_Prv.h"


#if(RBA_SVBB_ENABLE == 1)
#if(RBA_SVBB_ETK_ENABLE == 1)

#include "rba_BswSrv.h"
#include "Mcu.h"

/*
 ***************************************************************************************************
 * global variables
 ***************************************************************************************************
 */

#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)

/**
 ***************************************************************************************************
 * rba_SvbbEtk_StateMachine
 *
 * SvbbEtk_StateMachine is called from SvbbDrv_Monitor_Proc every 10ms.
 *
 * Following transitions are performed in SvbbEtk_ServicePointPre, SvbbEtk_ServicePointPost and SvbbEtk_SpHbb
 * -  from RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E to RBA_SVBBETK_ENABLED_E
 * -  from RBA_SVBBETK_STIMULI_VALUES_MISSING_E to RBA_SVBBETK_ENABLED_E
 * -  from RBA_SVBBETK_STIMULI_VALUES_MISSING_E to RBA_SVBBETK_NO_WRITEBACK_E
 *
 * -  from RBA_SVBBETK_ENABLED_E to RBA_SVBBETK_ERROR_FROM_ENABLED_E
 * -  from RBA_SVBBETK_NO_WRITEBACK_E to RBA_SVBBETK_ERROR_FROM_NO_WRITEBACK_E
 *
 * These states are possible:
 *
 * - RBA_SVBBETK_NO_CONFIGURATION_E:        == 0
 *      + original process is always called
 *      + Measurements are NOT triggered
 *      + internal values are always used
 *
 * - RBA_SVBBETK_WAITING_FOR_SETTING_OF_CALIBRATION_LABEL_E: == 1
 *      + original process is always called
 *      + Measurements are triggered
 *      + internal values are always used
 *
 * - RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E: == 2
 *      + original process is always called
 *      + Measurements are triggered
 *      + internal values are always used
 *
 * - RBA_SVBBETK_ENABLED_E:                 == 3
 *      + original process can be disabled
 *      + Measurements are triggered
 *      + stimulation values are used
 *
 * - RBA_SVBBETK_NO_WRITEBACK_E:            == 4
 *      + original process is always called
 *      + Measurements are triggered
 *      + stimulation values are not used
 *
 * - RBA_SVBBETK_STATE_OFF_SAFE_E:          == 5
 *      + original process is always called
 *      + Measurements are NOT triggered
 *      + internal values are always used
 *
 * - RBA_SVBBETK_STIMULI_VALUES_MISSING_E:  == 6
 *      + original process is always called
 *      + Measurements are triggered
 *      + internal values are always used
 *
 * - RBA_SVBBETK_ERROR_FROM_ENABLED_E:      == 7
 *      + original process can be disabled
 *      + Measurements are NOT triggered
 *      + old stimulation values are used, reset occurs, if unexpected stimdata is received
 *
 * - RBA_SVBBETK_ERROR_FROM_NO_WRITEBACK_E: == 8
 *      + original process is always called
 *      + Measurements are NOT triggered
 *      + stimulation values are not used
 *
 * \param   no parameter
 * \return  no return value
 ***************************************************************************************************
 */
void rba_SvbbEtk_StateMachine(void)
{
    /* get calibration label for controlling statemachine */
    uint32 EtkBypEna_u32 = SchM_CData_rba_SvbbEtk_rba_SvbbEtk_EtkBypEna_C();

    /* Read Bypass configuration: Number of configured Writebacks */
    rba_SvbbEtk_EtkBypNoWbProc  = (uint8) rba_SvbbEtk_GetNumberWb();

    /* Read Bypass configuration: Valid config available? */
    if (rba_SvbbEtk_SrvPtResId_KWB[0] == RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
    {
        rba_SvbbEtk_EtkBypRpHwState = RBA_SVBBETK_RP_HARDWARE_RUNNING;
    }
    else
    {
        rba_SvbbEtk_EtkBypRpHwState = RBA_SVBBETK_RP_HARDWARE_STOPPED;
    }


    switch(rba_SvbbEtk_EtkBypState)
    {
        /* state 0 */
        case ((uint8)RBA_SVBBETK_NO_CONFIGURATION_E):
        {
            /* 1 second since startup ? --> change state to: RBA_SVBBETK_STATE_OFF_SAFE_E */
            if ( (Mcu_Rb_GetSysTimePart(TIM3)-rba_SvbbEtk_StartTicks_u32) > MCU_RB_MS_TO_TIM3TICKS( (uint32) rba_SvbbEtk_BypWaitTime_C*100uL) )
            {
                rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E;
            }
            else
            {
                /* Valid bypass config existing && CalLabel set correctly ? */
                if (    (rba_SvbbEtk_EtkBypRpHwState == RBA_SVBBETK_RP_HARDWARE_RUNNING)
                     && (EtkBypEna_u32               != (uint32)RBA_SVBBETK_AUTOMATIC_ENABLE_AFTER_IGK_CHANGE_E)
                   )
                {
                    rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_WAITING_FOR_SETTING_OF_CALIBRATION_LABEL_E;
                }
            }
            break;
        }

        /* state 1 */
        case ((uint8)RBA_SVBBETK_WAITING_FOR_SETTING_OF_CALIBRATION_LABEL_E):
        {
            /* Bypass config not valid anymore ? --> change state to RBA_SVBBETK_NO_CONFIGURATION_E */
            if ( rba_SvbbEtk_EtkBypRpHwState == RBA_SVBBETK_RP_HARDWARE_STOPPED)
            {
                rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_NO_CONFIGURATION_E;
            }
            else
            {
                /* --> valid Bypass config existing */

                /* Calibration label changed to RBA_SVBBETK_AUTOMATIC_ENABLE_AFTER_IGK_CHANGE_E ? --> change state to RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E */
                if (    (EtkBypEna_u32 == (uint32)RBA_SVBBETK_AUTOMATIC_ENABLE_AFTER_IGK_CHANGE_E)
                     && (rba_SvbbEtk_State_st.EtkBypEnaOld_u8 == (uint8)RBA_SVBBETK_COMPLETELY_DISABLE_E)
                   )
                {
                    rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E;
                }
                else
                {
                    /* Calibration label changed to RBA_SVBBETK_ENABLE_RIGHT_NOW_E or RBA_SVBBETK_DISABLE_WRITEBACK_E ? --> change state to RBA_SVBBETK_STIMULI_VALUES_MISSING_E */
                    if (    (    (EtkBypEna_u32 == (uint32)RBA_SVBBETK_ENABLE_RIGHT_NOW_E)
                              || (EtkBypEna_u32 == (uint32)RBA_SVBBETK_DISABLE_WRITEBACK_E)
                            )
                         && (rba_SvbbEtk_State_st.EtkBypEnaOld_u8 == (uint8)RBA_SVBBETK_COMPLETELY_DISABLE_E)
                       )
                    {
                        rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_STIMULI_VALUES_MISSING_E;
                    }
                }
            }
            break;
        }

        /* state 2 */
        case ((uint8)RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E):
        {
            /* Bypass config not valid anymore ?  --> change state to RBA_SVBBETK_NO_CONFIGURATION_E */
            if ( rba_SvbbEtk_EtkBypRpHwState == RBA_SVBBETK_RP_HARDWARE_STOPPED)
            {
                /* Check if rba_SvbbEtk_EtkBypState is changed meanwhile */
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E)
                {
                    rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_NO_CONFIGURATION_E;
                }
                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
            }
            else
            {
                /* --> bypass config still valid */

                /* change to RBA_SVBBETK_ENABLED_E is done in SpPre, SpPost and SpHbb */
                /* Calibration label changed to RBA_SVBBETK_ENABLE_RIGHT_NOW_E or RBA_SVBBETK_DISABLE_WRITEBACK_E ?  --> change state to RBA_SVBBETK_STATE_OFF_SAFE_E */
                if (    ( EtkBypEna_u32 == (uint32)RBA_SVBBETK_COMPLETELY_DISABLE_E )
                     || (   ((Mcu_Rb_GetSysTimePart(TIM3)-rba_SvbbEtk_StartTicks_u32) > MCU_RB_MS_TO_TIM3TICKS( (uint32) rba_SvbbEtk_BypWaitTime_C*100uL))
                         && (rba_SvbbEtk_EtkBypNoWbProc>=1u)
                        )
                   )
                {
                    /* Check if rba_SvbbEtk_EtkBypState is changed meanwhile */
                    SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                    if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E)
                    {
                        rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E;
                    }
                    SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                }
            }
            break;
        }

        /* state 3 */
        case ((uint8)RBA_SVBBETK_ENABLED_E):
        {
            /* calibration label changed to RBA_SVBBETK_DISABLE_WRITEBACK_E ? --> change state to RBA_SVBBETK_NO_WRITEBACK_E */
            if ( EtkBypEna_u32 == (uint8)RBA_SVBBETK_DISABLE_WRITEBACK_E )
            {
                /* change state of SVBB, if necessary */
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */

                /* check state under lock, once again, to ensure it was not changed by somebody else meanwhile */
                if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ENABLED_E)
                {
                    rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_NO_WRITEBACK_E;
                }

                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
            }
            else
            {
                /* Bypass config not valid anymore ? */
                /* EtkBypEna == completely disable ? --> change state to RBA_SVBBETK_STATE_OFF_SAFE_E  */
                if (    (rba_SvbbEtk_EtkBypRpHwState == RBA_SVBBETK_RP_HARDWARE_STOPPED)
                     || (EtkBypEna_u32 == (uint32)RBA_SVBBETK_COMPLETELY_DISABLE_E)
                   )
                {
                    /* change state of SVBB, if necessary */
                    SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */

                    /* check state under lock, once again, to ensure it was not changed by somebody else meanwhile */
                    if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ENABLED_E)
                    {
                        rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E;
                    }

                    SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                }
            }

            break;
        }

        /* state 4 */
        case ((uint8)RBA_SVBBETK_NO_WRITEBACK_E):
        {
            /* calibration label changed to RBA_SVBBETK_ENABLE_RIGHT_NOW_E ? --> change state to RBA_SVBBETK_ENABLED_E
             * The conditions RmRpHw && min1RspKfg (stimuli data received and at least one RSP must be configured)
             * are not checked, because these conditions were already checked, when reaching this state */
            if ( EtkBypEna_u32 == (uint32)RBA_SVBBETK_ENABLE_RIGHT_NOW_E )
            {
                /* change state of SVBB, if necessary */
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */

                /* check state under lock, once again, to ensure it was not changed by somebody else meanwhile */
                if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_NO_WRITEBACK_E)
                {
                    rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_ENABLED_E;
                }

                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
            }
            else
            {
                /* Bypass config not valid anymore ? */
                /* EtkBypEna == completely disable ? --> change state to RBA_SVBBETK_STATE_OFF_SAFE_E  */
                if (    (rba_SvbbEtk_EtkBypRpHwState == RBA_SVBBETK_RP_HARDWARE_STOPPED)
                     || (EtkBypEna_u32 == (uint32)RBA_SVBBETK_COMPLETELY_DISABLE_E)
                   )
                {
                    /* change state of SVBB, if necessary */
                    SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */

                    /* check state under lock, once again, to ensure it was not changed by somebody else meanwhile */
                    if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_NO_WRITEBACK_E)
                    {
                        rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E;
                    }

                    SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                }
            }
            break;
        }

        /* state 5 */
        case ((uint8)RBA_SVBBETK_STATE_OFF_SAFE_E):
        {
            /* no action */
            break;
        }

        /* state 6 */
        case ((uint8)RBA_SVBBETK_STIMULI_VALUES_MISSING_E):
        {
            /* calibration label changed to RBA_SVBBETK_COMPLETELY_DISABLE_E ? --> change state to RBA_SVBBETK_STATE_OFF_SAFE_E */
            if (EtkBypEna_u32 == (uint32)RBA_SVBBETK_COMPLETELY_DISABLE_E)
            {
                /* Check if rba_SvbbEtk_EtkBypState is changed meanwhile */
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_STIMULI_VALUES_MISSING_E)
                {
                    rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E;
                }
                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
            }
            else
            {
                /* Bypass config not valid anymore ? */
                if (rba_SvbbEtk_EtkBypRpHwState == RBA_SVBBETK_RP_HARDWARE_STOPPED)
                {
                    /* Check if rba_SvbbEtk_EtkBypState is changed meanwhile */
                    SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                    if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_STIMULI_VALUES_MISSING_E)
                    {
                        rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_NO_CONFIGURATION_E;
                    }
                    SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                }
            }

            break;
        }

        /* state 7 */
        case ((uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E):
        {
            /* Bypass config not valid anymore ? */
            if (    (rba_SvbbEtk_EtkBypRpHwState == RBA_SVBBETK_RP_HARDWARE_STOPPED)
                 || (EtkBypEna_u32 == (uint32)RBA_SVBBETK_COMPLETELY_DISABLE_E)
               )
            {
                rba_SvbbEtk_StateOffSafeAfterReset_u8 = 0u; /* reset flag --> SVBB can be activated directly after next reset */
                rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E;
            }
            break;
        }

        /* state 8 */
        case ((uint8)RBA_SVBBETK_ERROR_FROM_NO_WRITEBACK_E):
        {
            /* Bypass config not valid anymore ? */
            if (    (rba_SvbbEtk_EtkBypRpHwState == RBA_SVBBETK_RP_HARDWARE_STOPPED)
                 || (EtkBypEna_u32 == (uint32)RBA_SVBBETK_COMPLETELY_DISABLE_E)
               )
            {
                rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E;
            }
            break;
        }

        /* never reached */
        default:
        {
            /* This instruction should never be reached */
            RBA_BSWSRV_DEBUG_HALT();
            break;
        }
    }

    rba_SvbbEtk_State_st.EtkBypEnaOld_u8 = (uint8) EtkBypEna_u32;
}

/* RBA_SVBBETK_STATEMACHINE == RBA_SVBBETK_VARIANT_VOLKSWAGEN */
#endif

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* (SVBB_ETK_ENABLE == 1) */
#endif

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
