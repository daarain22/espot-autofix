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
#if (RBA_SVBB_ETK_ENABLE == 1)

#include "Mcu.h"

#define  RBA_SVBB_START_SEC_VAR_CLEARED_32
#include "rba_Svbb_MemMap.h"
uint32 rba_SvbbEtk_StartTicks_u32;
#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_32
#include "rba_Svbb_MemMap.h"

#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"


#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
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

    for (ct_u32=0uL; ct_u32<RBA_SVBB_ETK_NUM_TRIGGER; ct_u32++)
    {
        rba_SvbbEtk_StimDataReceived_au8[ct_u32] = 0u;

        /* needed, if Re-Ini-task is used */
        /* Code would be more efficient by 32bit write acces */
        rba_SvbbEtk_ControlVar[ct_u32].Control_u8              = 0u;
        rba_SvbbEtk_ControlVar[ct_u32].ErrCntPost_u8           = 0u;
        rba_SvbbEtk_ControlVar[ct_u32].ErrCntPre_u8            = 0u;
        rba_SvbbEtk_ControlVar[ct_u32].FailedTriggerCounter_u8 = 0u;
    }

    /* Initialize state variable */
    rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_INACTIVE_E;
    rba_SvbbEtk_State_st.stSvbbEtkEnableOld_u8 = SchM_CData_rba_SvbbEtk_rba_SvbbEtk_Enable_C();

    /* Initialize Monitoring Variables */
    rba_SvbbEtk_State_st.stHbbReceived_u32 = 0uL;
    rba_SvbbEtk_State_st.stHbbExpected_u32 = 0uL;


    /* set SvbbEtk_stEnable to Waiting if rba_SvbbEtk_Enable_C == 2 and Svbb is configured in Intecrio */
    if (    (SchM_CData_rba_SvbbEtk_rba_SvbbEtk_Enable_C() == (uint8)RBA_SVBB_ENABLE_AFTER_RESET_E)
         && (rba_SvbbEtk_SrvPtResId_KWB[0]                 == RBA_SVBB_ETK_INTECRIO_ACTIVE_V3) )
    {
        rba_SvbbEtk_State_st.stHbbExpected_u32 = rba_SvbbEtk_GetExpectedHookRaster();
        /* Set State-Machine to RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E */
        rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E;
    }

    /* Send measurements for all hooked SP */
    for (ctHookedSp_u32=(uint32)RBA_SVBB_ETK_FIRST_SP_HOOKED_ID; ctHookedSp_u32<=(uint32)RBA_SVBB_ETK_LAST_SP_HOOKED_ID; ctHookedSp_u32++)
    {
        rba_SvbbEtk_HbbMeasure(ctHookedSp_u32);
    }

    /* set Timestamp: from now on all StimValues must be received in 1s otherwise svbb is disabled */
    rba_SvbbEtk_StartTicks_u32 =  Mcu_Rb_GetSysTicks();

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

/* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD) */
#endif

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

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
