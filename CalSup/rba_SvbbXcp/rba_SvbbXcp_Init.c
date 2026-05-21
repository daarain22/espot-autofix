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

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_Svbb.h"
#include "rba_Svbb_rba_SvbbXcp.h"
#include "rba_SvbbXcp_Prv.h"

#if (RBA_SVBB_XCP_ENABLE != 0)

/*
 **********************************************************************************************************************
 * Function definitions
 **********************************************************************************************************************
*/

#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

/**
 ***************************************************************************************************
 * rba_SvbbXcp_Ini
 *
 * Initialization of state-variables for SvbbXcp.
 * This function is called from SvbbDrv_Proc_Ini
 *
 * \param    no parameter
 * \return   no return value
 ***************************************************************************************************
 */
void rba_SvbbXcp_Ini(void)
{
    uint32 ct_u32;

    /* Initialize state variable */
    rba_SvbbXcp_stEnable = (uint8)RBA_SVBBXCP_INACTIVE_E;

    /* Tuning protection set ? */
    if (rba_Svbb_stDisableActivation_u8 == 0u)
    {
        /* instead of initialization, variable could also be located to ReIni Section */
        for (ct_u32=0uL; ct_u32<RBA_SVBB_XCP_NUM_STIMEVENTS; ct_u32++)
        {
            /* Initialize Monitoring Variables */
            rba_SvbbXcp_ctMissingStimData_au8[ct_u32] = 0u;
        }

        /* Read calibration label */
        rba_Svbb_XcpEnableOld_u8 = SchM_CData_rba_SvbbXcp_rba_SvbbXcp_Enable_C();

        /* set SvbbXcp_stEnable to Waiting if rba_SvbbXcp_Enable_C == 2 and Svbb is configured in Intecrio */
        if (SchM_CData_rba_SvbbXcp_rba_SvbbXcp_Enable_C() == (uint8)RBA_SVBB_ENABLE_AFTER_RESET_E)
        {
            /* Set State-Machine to RBA_SVBBXcp_WAITING_FOR_DUMMY_SP_E */
            rba_SvbbXcp_stEnable = (uint8)RBA_SVBBXCP_WAITING_FOR_STIMDATA_AFTER_RESET_E;
        }
    }

    return;
}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* (RBA_SVBB_XCP_ENABLE != 0) */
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
