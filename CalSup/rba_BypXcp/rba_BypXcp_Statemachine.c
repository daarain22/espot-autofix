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
 * \rba_comp rba_BypXcp
 *  @{
 */

#include "rba_Byp.h"
#include "rba_Byp_rba_BypXcp.h"
#include "rba_BypXcp_Prv.h"

#if (RBA_BYP_XCP_ENABLE != 0)

#define  RBA_BYP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"
/* rba_BypXcp statemachine */
rba_BypXcp_State_tst      rba_BypXcp_State_st;
#define  RBA_BYP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"
/**
 ***************************************************************************************************
 * rba_BypXcp_Statemachine - Statemachine of XCP Bypass
 *
 *
 * \param           none
 * \return          State of XCP Bypass
 * \retval          (uint32)rba_BypXcp_State_st.stEcu_en;
 ***************************************************************************************************
 */
uint32 rba_BypXcp_StateMachine(void)
{
    uint32 BypXcpEnable_u32 = SchM_CData_rba_BypXcp_rba_BypXcp_Enable_C();
    switch (rba_BypXcp_State_st.stEcu_en)
    {
        /* Bypass is in state inactive */
        case rba_BypDrv_Inactive_e:
        {
            if (((BypXcpEnable_u32 == (uint32)rba_BypDrv_EnableNow_e) &&
               (rba_BypXcp_State_st.EnableOld_u8 == (uint8)rba_BypDrv_Disable_e)) ||
               (BypXcpEnable_u32   == (uint32)rba_BypDrv_EnableAlways_e))
            {
                rba_BypXcp_State_st.stEcu_en = rba_BypDrv_Waiting_e;
            }
            break;
        }
        /* Bypass is in state active */
        case rba_BypDrv_Active_e:
        {
            if (BypXcpEnable_u32 == (uint32)rba_BypDrv_Disable_e)
            {
                /* ToDo: Reset stEvent_pu8 of all XCP-Events to 0. this is required to support disabling Bypass without Reset.  --> CSCRM00587325 */

                rba_BypXcp_State_st.stEcu_en = rba_BypDrv_Inactive_e;
                rba_BypDrv_SWResetRequest(0xEDC3);
            }
            break;
        }
        /* Bypass is in state waiting */
        case rba_BypDrv_Waiting_e:
        {
            if (BypXcpEnable_u32 == (uint32)rba_BypDrv_Disable_e)
            {
                rba_BypXcp_State_st.stEcu_en = rba_BypDrv_Inactive_e;
            }
            break;
        }
        default:
        {
            break;
        }
    }
    rba_BypXcp_State_st.EnableOld_u8 = (uint8)BypXcpEnable_u32;
    return (uint32)rba_BypXcp_State_st.stEcu_en;
}

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/* (RBA_BYP_XCP_ENABLE != 0) */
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
