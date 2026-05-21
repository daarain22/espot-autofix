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
#include "rba_Svbb_rba_SvbbEtk.h"
#include "rba_SvbbEtk_Prv.h"

#if (RBA_SVBB_ENABLE != 0)
#if (RBA_SVBB_ETK_ENABLE != 0)
#include "Mcu.h"


#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)

#define  RBA_SVBB_START_SEC_ETK_WRITE_8
#include "rba_Svbb_MemMap.h"

uint8 rba_SvbbEtk_StateOffSafeAfterReset_u8;

#define  RBA_SVBB_STOP_SEC_ETK_WRITE_8
#include "rba_Svbb_MemMap.h"




#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"
/**
 ***************************************************************************************************
 * rba_SvbbEtk_Ini
 *
 * Initialization of statevariables for SvbbEtk.
 * This function is called from SvbbDrv_Proc_Ini
 * Measurements for all Hooked Sp are sent once
 * Function is only called, if Etks is available
 *
 * \param    no parameter
 * \return   no return value
 ***************************************************************************************************
 */
void rba_SvbbEtk_Ini(void)
{
    uint32 ct_u32;
    uint32 ctHookedSp_u32;

    /* Initialize variables */

    uint32 EtkBypEna_u32                    = SchM_CData_rba_SvbbEtk_rba_SvbbEtk_EtkBypEna_C();
    rba_SvbbEtk_TimeOutOccured              = 0u;
    rba_SvbbEtk_EtkBypState                 = (uint8) RBA_SVBBETK_NO_CONFIGURATION_E;
    rba_SvbbEtk_State_st.EtkBypEnaOld_u8    = (uint8) EtkBypEna_u32;             /* Save rba_SvbbEtk_EtkBypEna_C */

    for (ct_u32=0; ct_u32<RBA_SVBB_ETK_NUM_TRIGGER; ct_u32++)
    {
        rba_SvbbEtk_StimDataReceived_au8[ct_u32] = 0u;

        /* needed, if Re-Ini-task is used */
        /* Code would be more efficient by 32bit write acces */
        rba_SvbbEtk_ControlVar[ct_u32].Control_u8              = 0u;
        rba_SvbbEtk_ControlVar[ct_u32].ErrCntPost_u8           = 0u;
        rba_SvbbEtk_ControlVar[ct_u32].ErrCntPre_u8            = 0u;
        rba_SvbbEtk_ControlVar[ct_u32].FailedTriggerCounter_u8 = 0u;
    }

    /* Valid bypass config existing ? */
    if (rba_SvbbEtk_SrvPtResId_KWB[0] == RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
    {
        rba_SvbbEtk_EtkBypRpHwState = RBA_SVBBETK_RP_HARDWARE_RUNNING;

        if (rba_SvbbEtk_StateOffSafeAfterReset_u8 == 1u)
        {
            /* Disable SVBB, if error state was reached in last driving cycle */
            rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E;
        }
        else
        {
            if (EtkBypEna_u32 == (uint32)RBA_SVBBETK_AUTOMATIC_ENABLE_AFTER_IGK_CHANGE_E)
            {
                rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E;
            }
            else
            {
                rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_WAITING_FOR_SETTING_OF_CALIBRATION_LABEL_E;
            }

            /* Send Measurements for all configured (standard and hooked) ServicePoints */
            for (ctHookedSp_u32=(uint32)RBA_SVBB_ETK_FIRST_SP_HOOKED_ID; ctHookedSp_u32<=(uint32)RBA_SVBB_ETK_LAST_SP_HOOKED_ID; ctHookedSp_u32++)
            {
                rba_SvbbEtk_HbbMeasure(ctHookedSp_u32);
            }
        }
        rba_SvbbEtk_EtkBypNoWbProc = (uint8) rba_SvbbEtk_GetNumberWb();
    }
    else
    {
        rba_SvbbEtk_EtkBypRpHwState = RBA_SVBBETK_RP_HARDWARE_STOPPED;
        rba_SvbbEtk_EtkBypNoWbProc  = 0u;
    }

    /* erase flag, about bypass state after next reset */
    rba_SvbbEtk_StateOffSafeAfterReset_u8 = 0u;

    /* set Timestamp: from now on all StimValues must be received in 1s otherwise svbb is disabled */
    rba_SvbbEtk_StartTicks_u32 =  Mcu_Rb_GetSysTimePart(TIM3);

    return;
}


/**
 ***************************************************************************************************
 * rba_SvbbEtk_IniEnd
 *
 * Check for each Hooked Sp, if Stimuli-data was received
 * Call rba_SvbbEtk_StateMachine() to update statevariable of SvbbEtk.
 *
 * \param    no parameter
 * \return   no return value
 ***************************************************************************************************
 */
void rba_SvbbEtk_IniEnd(void)
{

    uint32 ctHookedSp_u32;
    for (ctHookedSp_u32=(uint32)RBA_SVBB_ETK_FIRST_SP_HOOKED_ID; ctHookedSp_u32<=(uint32)RBA_SVBB_ETK_LAST_SP_HOOKED_ID; ctHookedSp_u32++)
    {
        /* Check receiption of stimuli-data for all bypass-raster */
        rba_SvbbEtk_HbbStim(ctHookedSp_u32);
    }

    return;
}


#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
#endif

/* (EBA_SVBB_ETK_ENABLE == 1) */
#endif

/* (RBA_SVBB_ENABLE != 0) */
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
