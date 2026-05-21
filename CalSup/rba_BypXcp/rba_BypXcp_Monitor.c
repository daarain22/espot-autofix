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

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

/**
 ***************************************************************************************************
 * rba_BypXcp_Monitor - monitors Xcp - Events
 *
 * monitors if the bypass is still running. If bypass is running, but no stimulidata was received,
 * the task delay counter is incremented.
 * The function is used for all (e.g. segment synchronous and time synchronous) bypass channels.
 *
 * \param           stEvent_pu8   - State of event from XCP/VX1000 Event (Information, if stim-data was received ever)
 * \param           TaskDelay_pu8 - Pointer to TaskDelay counter of Event.
 * \param           stXcpEventCurrent_u8 - Callback value of last VX1000_BYPASS_STIM-call for this event
 * \return          no return value
 ***************************************************************************************************
 */
void rba_BypXcp_Monitor(uint8* stEvent_pu8, uint8* TaskDelay_pu8, uint8 stXcpEventCurrent_u8)
{
    switch (rba_BypXcp_State_st.stEcu_en)
    {
        /* Bypass is in state waiting */
        case rba_BypDrv_Waiting_e:
        {
            if(stXcpEventCurrent_u8 == RBA_BYPXCP_EVT_SUCCESS)
            {
                /* new data in Raster received, reset TaskDelay counter */
                *TaskDelay_pu8 = 0;
                /* Check if application software allows activation                            */
                if(rba_Byp_stDisableActivation_u8 == (uint8)0u )
                {
                    /* activate Bypass in ECU                                                 */
                    rba_BypXcp_State_st.stEcu_en = rba_BypDrv_Active_e;
                    *stEvent_pu8 = 1;
                }
            }
            break;
        }
        /* Bypass is in state active */
        case rba_BypDrv_Active_e:
        {
            if(stXcpEventCurrent_u8 == RBA_BYPXCP_EVT_SUCCESS)
            {
                /* new data in Raster received, reset TaskDelay counter */
                *TaskDelay_pu8 = 0;
                *stEvent_pu8 = 1;
            }
            else if((stXcpEventCurrent_u8 == RBA_BYPXCP_EVT_TIMEOUT)||(stXcpEventCurrent_u8 == RBA_BYPXCP_EVT_ERROR))
            {
                if (*stEvent_pu8 == 1)
                {
                    /* Timeout or error in Raster occured, TaskDelay counter incremented by 1*/
                    (*TaskDelay_pu8)++;
                    if (*TaskDelay_pu8 > RBA_BYPXCP_MAXLOST_RASTER)
                    {
                        /* ToDo: Reset stEvent_pu8 of all XCP-Events to 0. this is required to support disabling Bypass without Reset.  --> CSCRM00587325 */

                        /* TaskDelay counter reached MaxLostRaster, set Bypass to inactive */
                        rba_BypXcp_State_st.stEcu_en = rba_BypDrv_Inactive_e;
                        /* rise recovery                                                                  */
                        rba_BypDrv_SWResetRequest(0xEDC1);
                    }
                }
            }
            else /* stXcpEventCurrent_u8 == RBA_BYPXCP_EVT_INACTIVE */
            {
                if (*stEvent_pu8 == 1)
                {
                    /* Bypass is disabled via XCP/VX1000 */
                    rba_BypXcp_State_st.stEcu_en = rba_BypDrv_Inactive_e;
                    *stEvent_pu8 = 0;

                    /* ToDo: Reset stEvent_pu8 of all XCP-Events to 0. this is required to support disabling Bypass without Reset. --> CSCRM00587325 */

                    /* rise recovery                                                                  */
                    rba_BypDrv_SWResetRequest(0xEDC2);
                }
            }
            break;
        }
        /* State inactive nothing to do */
        case rba_BypDrv_Inactive_e:
        default:
        {
            break;
        }
    }
    return;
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
