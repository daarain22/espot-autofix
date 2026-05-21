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

#if (RBA_SVBB_ENABLE == 1)
#if(RBA_SVBB_XCP_ENABLE == 1)
    #include "Xcp.h"
    #include "rba_BswSrv.h"
#endif
#endif

#include "rba_Svbb_rba_SvbbXcp.h"
#include "rba_SvbbXcp_Prv.h"

#if (RBA_SVBB_XCP_ENABLE != 0)

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define  RBA_SVBB_START_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"

uint8 rba_Svbb_XcpEnableOld_u8;         /* Last value of SvbbEtk_Enable_C */

#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"

/*
 **********************************************************************************************************************
 * Function definitions
 **********************************************************************************************************************
*/
#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

/**
 ***************************************************************************************************
 * rba_SvbbXcp_StateMachine
 *
 * rba_SvbbXcp_StateMachine is called from SvbbDrv_Monitor_Proc every 10ms.
 *
 * These states are possible:
 *
 * - RBA_SVBBXCP_USE_STIMDATA
 *      stimuli values are copied to variables
 *
 * - RBA_SVBBXCP_WAITING_FOR_CALLABEL_E
 *      StimData was received, but rba_SvbbXcp_Enable_C is not set
 *
 * - RBA_SVBBXCP_WAITING_FOR_STIMDATA_E
 *      SvbbXcp is waiting for the receiption of stimulivalues for all configured stim-events
 *
 * - RBA_SVBBXCP_WAITING_FOR_STIMDATA_AFTER_RESET_E
 *      .....................
 *
 * - RBA_SVBBXCP_INACTIVE_E
 *      default state, SVBB is not active
 *
 * \param   no parameter
 * \return  no return value
 ***************************************************************************************************
 */
void rba_SvbbXcp_StateMachine(void)
{
    Xcp_GetState_t  XcpState_tst;
    uint32 SvbbXcpEnable_u32;

    XcpState_tst = Xcp_GetState();

    SvbbXcpEnable_u32 = SchM_CData_rba_SvbbXcp_rba_SvbbXcp_Enable_C();

    switch(rba_SvbbXcp_stEnable)
    {
        case (uint8)RBA_SVBBXCP_USE_STIMDATA:
        {
            if (
                 /* Is stimdata missing ? */
                 ( rba_SvbbXcp_Monitor() == 0uL )
                 ||
                 /* Is calibration label not set anymore */
                 (    (SvbbXcpEnable_u32 != (uint32)RBA_SVBB_ENABLE_NOW_E)
                   && (SvbbXcpEnable_u32 != (uint32)RBA_SVBB_ENABLE_ALWAYS_E)
                   && (SvbbXcpEnable_u32 != (uint32)RBA_SVBB_ENABLE_AFTER_RESET_E)
                 )
                 ||
                 /* Is XCP connection not available anymore ? */
                 ( (XcpState_tst.StimState_u8 & XCP_STATE_DAQ_HAS_STOPPED) == XCP_STATE_DAQ_HAS_STOPPED)
               )
            {
                uint32 ResetValue_u32 = (RBA_SVBB_RESET_XCP<<24uL) | (RBA_SVBB_RESET_XCP_STANDARD<<16uL) |
                                        (SvbbXcpEnable_u32<<8uL) | (((uint32)XcpState_tst.StimState_u8)<<0uL);
                rba_Svbb_SWResetRequest(ResetValue_u32);
            }

            break;
        }

        case (uint8)RBA_SVBBXCP_WAITING_FOR_CALLABEL_E:
        {
            /* start the XCP-bypass with trigger (0-->1) or with "always enable" */
            if ((    (SvbbXcpEnable_u32        == (uint32)RBA_SVBB_ENABLE_NOW_E)
                  && (rba_Svbb_XcpEnableOld_u8 == (uint8)RBA_SVBB_DISABLE_E) )
                  || (SvbbXcpEnable_u32        == (uint32)RBA_SVBB_ENABLE_ALWAYS_E)
               )
            {
                /* Switch rba_SvbbXcp_stEnable "use stimdata"*/
                rba_SvbbXcp_stEnable = (uint8)RBA_SVBBXCP_USE_STIMDATA;
            }

            /* Is XCP DAQ-config not available anymore ? */
            if ( (XcpState_tst.StimState_u8 & XCP_STATE_DAQ_HAS_STOPPED) == XCP_STATE_DAQ_HAS_STOPPED)
            {
                rba_SvbbXcp_stEnable       = (uint8)RBA_SVBBXCP_INACTIVE_E; /* Switch rba_SvbbXcp_stEnable "Inactive" */
            }

            break;
        }

        case (uint8)RBA_SVBBXCP_WAITING_FOR_STIMDATA_E:
        {
            /* Is calibration label not set anymore */
            if (   (SvbbXcpEnable_u32 != (uint32)RBA_SVBB_ENABLE_NOW_E)
                && (SvbbXcpEnable_u32 != (uint32)RBA_SVBB_ENABLE_ALWAYS_E)
               )
            {
                /* Switch rba_SvbbXcp_stEnable to "Inactive" */
                rba_SvbbXcp_stEnable = (uint8)RBA_SVBBXCP_INACTIVE_E;
            }

            /* Is stimdata available for all configured rasters */
            if ( (XcpState_tst.StimState_u8 & XCP_STATE_ALL_STIM_DATA_RECEIVED) == XCP_STATE_ALL_STIM_DATA_RECEIVED)
            {
                /* Switch rba_SvbbXcp_stEnable to "Stimulivalues_are_used"*/
                rba_SvbbXcp_stEnable = (uint8)RBA_SVBBXCP_USE_STIMDATA;
            }

            break;
        }

        case (uint8)RBA_SVBBXCP_WAITING_FOR_STIMDATA_AFTER_RESET_E:
        {
            /* Is stimdata available for all configured labels */
            if ( (XcpState_tst.StimState_u8 & XCP_STATE_ALL_STIM_DATA_RECEIVED) == XCP_STATE_ALL_STIM_DATA_RECEIVED)
            {
                /* Switch rba_SvbbXcp_stEnable to "Stimulivalues_are_used" */
                rba_SvbbXcp_stEnable = (uint8)RBA_SVBBXCP_USE_STIMDATA;
            }

            /* Is label still set? */
            if ( SvbbXcpEnable_u32 != (uint32)RBA_SVBB_ENABLE_AFTER_RESET_E )
            {
                /* Switch rba_SvbbXcp_stEnable to "Inactive" */
                rba_SvbbXcp_stEnable = (uint8)RBA_SVBBXCP_INACTIVE_E;
            }

            break;
        }

        case (uint8)RBA_SVBBXCP_INACTIVE_E:
        {
            /* start the XCP-bypass with trigger (0-->1) or with "always enable" */
            if ((    (SvbbXcpEnable_u32        == (uint32)RBA_SVBB_ENABLE_NOW_E)
                  && (rba_Svbb_XcpEnableOld_u8 == (uint8)RBA_SVBB_DISABLE_E) )
                  || (SvbbXcpEnable_u32        == (uint32)RBA_SVBB_ENABLE_ALWAYS_E)
               )
            {
                /* Switch rba_SvbbXcp_stEnable "to waiting for Connect"*/
                rba_SvbbXcp_stEnable = (uint8)RBA_SVBBXCP_WAITING_FOR_STIMDATA_E;
            }

            /* Stimdata available? */
            if ( (XcpState_tst.StimState_u8 & XCP_STATE_ALL_STIM_DATA_RECEIVED) == XCP_STATE_ALL_STIM_DATA_RECEIVED )
            {
                rba_SvbbXcp_stEnable = (uint8)RBA_SVBBXCP_WAITING_FOR_CALLABEL_E;
            }

            break;
        }

        default:
        {
            /* This instruction should not be reached */
            RBA_BSWSRV_DEBUG_HALT();
            break;
        }
    }

    rba_Svbb_XcpEnableOld_u8 = (uint8)SvbbXcpEnable_u32;

    return;
}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* (RBA_SVBB_XCP_ENABLE == 1) */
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
