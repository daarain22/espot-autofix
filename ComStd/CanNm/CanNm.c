/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanNm$
* $Class_____:C$
* $Name______:CanNm$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanNm_Inl.h"
#include "CanIf.h"
#if (!defined(CANIF_AR_RELEASE_MAJOR_VERSION) || (CANIF_AR_RELEASE_MAJOR_VERSION != CANNM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANIF_AR_RELEASE_MINOR_VERSION) || (CANIF_AR_RELEASE_MINOR_VERSION != CANNM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/* Variable to hold debug information */
#if (CANNM_DEBUG_MODE != STD_OFF)
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
VAR(CanNm_DebugInfo_t, CANNM_VAR) CanNm_DebugData_s[CANNM_NUMBER_OF_CHANNELS];
#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
#endif


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
#if (CANNM_EIRACALC_ENABLED != STD_OFF)
LOCAL_INLINE FUNC(void, CANNM_CODE) CanNm_MainProcess_EIRA(void);
#endif
#if (CANNM_ERACALC_ENABLED != STD_OFF)
LOCAL_INLINE FUNC(void, CANNM_CODE) CanNm_MainProcess_ERA(VAR(NetworkHandleType, AUTOMATIC)    CanNm_NetworkHandle);
#endif

/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : CanNm_MainFunction
 Syntax           : void CanNm_MainFunction( void )
 Description      : This is an autosar specific API describing the Main function of CAN NM
                    This calls each channel specific Main Function with the proper handle and raster period
 Parameter        : None
 Return value     : None
 ***************************************************************************************************/

#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(void, CANNM_CODE) CanNm_MainFunction( void )
                                                {
    VAR(NetworkHandleType, AUTOMATIC)     CanNm_NetworkHandle;

    for(CanNm_NetworkHandle = 0; CanNm_NetworkHandle < CANNM_NUMBER_OF_CHANNELS; CanNm_NetworkHandle++)
    {
        CanNm_InternalMainProcess(CanNm_NetworkHandle);
#if (CANNM_ERACALC_ENABLED != STD_OFF)
        if(CanNm_ConfigData_cs[CanNm_NetworkHandle].EraCalcStatus_b)
        {
            CanNm_MainProcess_ERA(CanNm_NetworkHandle);
        }
#endif
    }
#if (CANNM_EIRACALC_ENABLED != STD_OFF)
    CanNm_MainProcess_EIRA();
#endif

}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"


/***************************************************************************************************
 Function name    : CanNm_InternalMainProcess
 Syntax           : void CanNm_InternalMainProcess( const NetworkHandleType CanNm_NetworkHandle )
 Description      : This is an internal main function of CANNM.
                    This is an internal function that does processing of state machine for all channels.
                    This is called by each channel specific Main Function that is scheduled in certain raster.
 Parameter        : CanNm_NetworkHandle - Identification of the CANNM-channel
 Return value     : None
 ***************************************************************************************************/

#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(void, CANNM_CODE) CanNm_InternalMainProcess(
        CONST(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle
)
{
    /* pointer to configuration data */
    P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST)   ConfigPtr_pcs;

    /* pointer to RAM data */
    P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA)        RamPtr_ps;

    /* Return value of the functions called by Main */
    VAR(uint8_least, AUTOMATIC)     RetValOfFuncs_ui;

    /* Timer to hold NM-Timeout */
    VAR(CanNm_TimerType, AUTOMATIC)   tiNMTimeoutTimer;

    /* Local copy of the flag for Rx indication */
    VAR(boolean, AUTOMATIC) PduRxInd_b;

    /* Local copy of the flag for Tx confirmation */
    VAR(boolean, AUTOMATIC) PduTxConfirmation_b;

#if (CANNM_NODE_DETECTION_ENABLED != STD_OFF)
    /* Repeat Message request state */
    VAR(boolean, AUTOMATIC) stRepeatMessage_b;

    /* Local copy Tx Repeat Message request state */
    VAR(boolean, AUTOMATIC) RepeatMessageRequest_b;

#endif

#if ((CANNM_NODE_DETECTION_ENABLED != STD_OFF)||(CANNM_COORD_SYNC_SUPPORT != STD_OFF))
    /* Local copy of received Control Bit Vector */
    VAR(uint8, AUTOMATIC) CtrlBitVector_u8;

#endif

    /* Status for change of mode */
    VAR(boolean, AUTOMATIC) ModeChange_b;

    /* Network Request state */
    VAR(CanNm_NetworkStateType, AUTOMATIC) stNetworkState_e;

    /* local copy of CanNmRepeatMessageTime [to reduce run-time] */
    CanNm_TimerType RepeatMsgTime;

    /* local copy of CanNm state [to reduce run-time] */
    uint8 StateCopy;

    /* To store local copy of the received NM Coord Priority bits */
#if (CANNM_COORD_SYNC_SUPPORT != STD_OFF)
    uint8 nmCoordPrio;
#endif

    /* To store local copy of ComM ChannelId */
    NetworkHandleType nmChannelHandle;

    /**** End Of Declarations ****/

    /********************************* Start: DET *************************************/

    /* Report DET if CANNM is Uninitialized */
    CANNM_DET_REPORT_ERROR((CanNm_RamData_s[CanNm_NetworkHandle].State_u8 == NM_STATE_UNINIT),
            CanNm_ConfigData_cs[CanNm_NetworkHandle].NetworkHandle, CANNM_SID_MAINFUNCTION, CANNM_E_NO_INIT)

    /*********************************  End: DET  *************************************/

    /* set the pointer to RAM structure of Channel CanNm_NetworkHandle */
    RamPtr_ps = &CanNm_RamData_s[CanNm_NetworkHandle];

    /* Initialization of local variables */
    RetValOfFuncs_ui = E_NOT_OK;

    /* Store a local copy of CanNm state */
    StateCopy = RamPtr_ps->State_u8;

    /* set the pointer to Configuration structure of Channel CanNm_NetworkHandle */
    ConfigPtr_pcs = &CanNm_ConfigData_cs[CanNm_NetworkHandle];

    /* Store ComM ChannelId from the configuration */
    nmChannelHandle = ConfigPtr_pcs->NetworkHandle;

    /* Compute the Free Running timer */
    CanNm_ComputeSwFrTimer(RamPtr_ps);

    /*** protect from interrupt ***/
    SchM_Enter_CanNm_MainFunctionNoNest();

    /* get the indication of Reception */
    PduRxInd_b = RamPtr_ps->RxIndication_b;
    RamPtr_ps->RxIndication_b = FALSE;

    /* get Transmit confirmation status */
    PduTxConfirmation_b = RamPtr_ps->TxConfirmation_b;
    RamPtr_ps->TxConfirmation_b = FALSE;

#if ((CANNM_NODE_DETECTION_ENABLED != STD_OFF)||(CANNM_COORD_SYNC_SUPPORT != STD_OFF))
    /* store the received control bit vector locally */
    CtrlBitVector_u8 = RamPtr_ps->RxCtrlBitVector_u8;

#endif

    /* Reset the control bit vector after storage*/
    RamPtr_ps->RxCtrlBitVector_u8 = (RamPtr_ps->RxCtrlBitVector_u8 & CANNM_RESET_CONTROL_BIT_VECTOR_MASK );

    /*** unprotect ***/
    SchM_Exit_CanNm_MainFunctionNoNest();

#if (CANNM_NODE_DETECTION_ENABLED != STD_OFF)
    /* Read the repeat message bit from the control bit vector */
    stRepeatMessage_b = (boolean)(CtrlBitVector_u8 & CANNM_READ_RPTMSG_MASK);

    /* Read the status of Tx Repeat message request */
    RepeatMessageRequest_b = RamPtr_ps->TxRptMsgStatus_b;

#endif

    /* Initialization: Change of mode is not required */
    ModeChange_b = FALSE;

    /* check whether CanNm is in Network mode */
    if (RamPtr_ps->Mode_u8 == NM_MODE_NETWORK)
    {
        if (PduRxInd_b != FALSE)
        {
            /* restart NMTimeoutTimer on any Rx/Tx indications */
            CanNm_StartTimer(RamPtr_ps->ctNMTimeoutTimer);

#if (CANNM_NETWORK_TIMEOUT != STD_OFF)
            /* Report DEM about NM Timeout Time Good Condition */
            Dem_ReportErrorStatus(CANNM_DEM_EVENTID_NETWORK_TIMEOUT, DEM_EVENT_STATUS_PASSED);
#endif

#if (CANNM_COORD_SYNC_SUPPORT != STD_OFF)

            /* Copy the NM Coordination Priority */
            nmCoordPrio = (CtrlBitVector_u8 & CANNM_READ_NMCOORD_MASK)>>1 ;

            /* Notification of Active Coordination to NM */
            if(nmCoordPrio != 0)
            {
                Nm_ActiveCoordIndication (nmChannelHandle,nmCoordPrio);
            }
#endif

#if (CANNM_REMOTE_SLEEP_IND_ENABLED != STD_OFF)
            /* prepare for next RemoteSleep detection after every NM message reception */
            CanNm_StartTimer(RamPtr_ps->ctRemoteSleepIndTimer);

            /* cancellation of RemoteSleepIndication upon reception is allowed only in these states */
            if ((StateCopy == NM_STATE_NORMAL_OPERATION) || (StateCopy == NM_STATE_READY_SLEEP))
            {
                CanNm_CancelRemoteSleepInd(ConfigPtr_pcs,RamPtr_ps);
            }
#endif

#if (CANNM_BUS_LOAD_REDUCTION_ENABLED != STD_OFF)

            /* check if it is normal operation mode and bus load reduction is activated*/
            if ((StateCopy == NM_STATE_NORMAL_OPERATION) && (ConfigPtr_pcs->stBusLoadReductionActive_b != FALSE))
            {
                /* Reload the NmMsgCycleTimer with MsgReducedTime */
                RamPtr_ps->MsgCyclePeriod = ConfigPtr_pcs->MsgReducedTime;

                /* Restart the NmMessageCycleTimer */
                CanNm_StartTimer(RamPtr_ps->PrevMsgCycleTimestamp);

                /* Restart the NmMessageTimeoutTimer*/
                CanNm_StartTimer(RamPtr_ps->PrevMsgTimeoutTimestamp);
            }
#endif
        }
        else
        {
            if (PduTxConfirmation_b != FALSE)
            {
                /* restart NMTimeoutTimer on any Rx/Tx indications */
                CanNm_StartTimer(RamPtr_ps->ctNMTimeoutTimer);

#if (CANNM_NETWORK_TIMEOUT != STD_OFF)
                /* Report DEM about NM Timeout Time Good Condition */
                Dem_ReportErrorStatus(CANNM_DEM_EVENTID_NETWORK_TIMEOUT, DEM_EVENT_STATUS_PASSED);
#endif
            }
        }
#if (CANNM_PN_ENABLED != STD_OFF)
        /* check the flag for spontaneous transmission of Nm pdu */
        if(RamPtr_ps->PnHandleMultipleNetworkRequests_b != FALSE)
        {
            /* Reset the flag to false  */
            RamPtr_ps->PnHandleMultipleNetworkRequests_b = FALSE;

            /* Load the number of Immediate Nm for spontaneous transmission */
            RamPtr_ps->ImmediateNmTx_u8 = ConfigPtr_pcs->ImmediateNmTransmissions_u8;

            /* Change or Reset CanNm to Repeat Message state */
            CanNm_GotoRepeatMessage(CanNm_NetworkHandle, (Nm_StateType)StateCopy, ConfigPtr_pcs, RamPtr_ps);

            /* copy the current CanNm state to local copy after change or restart  */
            StateCopy = NM_STATE_REPEAT_MESSAGE;
        }
#endif
    }


    /* store globals to local variables: this reduces code size & run-time */
    stNetworkState_e = (CanNm_NetworkStateType)RamPtr_ps->NetworkReqState_u8;
    RepeatMsgTime = ConfigPtr_pcs->RepeatMessageTime;
    tiNMTimeoutTimer = RamPtr_ps->ctNMTimeoutTimer;

    /* start State Machine handling */
    switch(StateCopy)
    {
    case NM_STATE_BUS_SLEEP:
    {
        /* check for Network State: Requested or Released */
        if (stNetworkState_e == CANNM_NETWORK_REQUESTED_E)
        {
            /* Store number of immediate Nm Pdus */
            RamPtr_ps->ImmediateNmTx_u8 = ConfigPtr_pcs->ImmediateNmTransmissions_u8;

            /* check whether active wakeup bit is enabled for the channel*/
            if(ConfigPtr_pcs->ActiveWakeupBitEnabled_b == TRUE)
            {

                /* set active wakeup bit in transmit control bit vector */
                RamPtr_ps->TxCtrlBitVector_u8 = RamPtr_ps->TxCtrlBitVector_u8 | CANNM_ACTIVE_WAKEUP_BIT_POS;
            }

            /* this is a function to do the routine work of transition to Network Mode */
            CanNm_GotoNetworkMode(CanNm_NetworkHandle, NM_STATE_BUS_SLEEP, ConfigPtr_pcs, RamPtr_ps);
        }
        else
        {
            if (PduRxInd_b != FALSE)
            {
                /* indicate Nm about NM start */
                Nm_NetworkStartIndication(nmChannelHandle);

                /* Report DET if NM messages is received in Bus-Sleep Mode */
#if (CANNM_DEV_ERROR_DETECT != STD_OFF)
                Det_ReportError((CANNM_MODULE_ID), nmChannelHandle, CANNM_SID_MAINFUNCTION, CANNM_E_NET_START_IND);
#endif

            }

        }

        break;
    }

    case NM_STATE_PREPARE_BUS_SLEEP:
    {
        /* Go to Network Mode on Rx Indication */
        if (PduRxInd_b != FALSE)
        {
            /* Transit to Network Mode */
            ModeChange_b = TRUE;
        }
        else
        {
            /* check for expiration of Wait Bus Sleep time */
            if (CanNm_TimerExpired(RamPtr_ps->ctWaitBusSleepTimer,ConfigPtr_pcs->WaitBusSleepTime) != FALSE)
            {
                /* goto Bus Sleep without staying in Prepare Bus Sleep */
                CanNm_GotoBusSleep(ConfigPtr_pcs, RamPtr_ps);
            }
            else
            {
                /* Go to Network Mode on Network Request */
                if(stNetworkState_e == CANNM_NETWORK_REQUESTED_E)
                {
                    /* Store number of immediate Nm Pdus */
                    RamPtr_ps->ImmediateNmTx_u8 = ConfigPtr_pcs->ImmediateNmTransmissions_u8;

                    /* check whether active wakeup bit is enabled for the channel*/
                    if(ConfigPtr_pcs->ActiveWakeupBitEnabled_b == TRUE)
                    {

                        /* set active wakeup bit in transmit control bit vector */
                        RamPtr_ps->TxCtrlBitVector_u8 = RamPtr_ps->TxCtrlBitVector_u8 | CANNM_ACTIVE_WAKEUP_BIT_POS;
                    }

                    /* Transit to Network Mode */
                    ModeChange_b = TRUE;
                }
            }
        }

        if(ModeChange_b != FALSE)
        {
            /* this is a function to do the routine work of transition to Network Mode */
            CanNm_GotoNetworkMode(CanNm_NetworkHandle, NM_STATE_PREPARE_BUS_SLEEP, ConfigPtr_pcs, RamPtr_ps);
        }

        /* trigger transmission of an asynchronous message to ensure that other nodes do not enter Bus Sleep */
#if (CANNM_IMMEDIATE_RESTART_ENABLED != STD_OFF)
        if (stNetworkState_e == CANNM_NETWORK_REQUESTED_E)
        {
            /* Transmit the PDU */
            RetValOfFuncs_ui = CanIf_Transmit(ConfigPtr_pcs->TxPduId, &(RamPtr_ps->Pdu_s));

            /* Check if Transmission has failed */
            if(RetValOfFuncs_ui != E_OK)
            {
                /* Report DEM that the Transmission has failed */
#if (CANNM_CANIF_TRANSMIT_ERROR != STD_OFF)
                Dem_ReportErrorStatus(CANNM_DEM_EVENTID_CANIF_TRANSMIT_ERROR , DEM_EVENT_STATUS_FAILED);
#endif
            }

            /* The return value is not used further */
            (void)RetValOfFuncs_ui;
        }
#endif

        break;
    }

    case NM_STATE_READY_SLEEP:
    {
#if (CANNM_NODE_DETECTION_ENABLED != STD_OFF)
        /* process Repeat Message Bit indication */
        if((stRepeatMessage_b != FALSE) || (RepeatMessageRequest_b != FALSE))
        {
            /* this is a function to do the routine work of transition to Repeat Message state */
            CanNm_GotoRepeatMessage(CanNm_NetworkHandle,NM_STATE_READY_SLEEP, ConfigPtr_pcs, RamPtr_ps);

            if(stRepeatMessage_b != FALSE)
            {
#if (CANNM_REPEAT_MSG_IND_ENABLED != STD_OFF)
                /* Notify Repeat Message Bit reception to Nm*/
                Nm_RepeatMessageIndication(nmChannelHandle);
#endif
            }
        }
        else
#endif
        {
            /* Check for Timeout timer expiration */
            if ((CanNm_TimerExpired(tiNMTimeoutTimer, ConfigPtr_pcs->NMTimeoutTime) != FALSE) &&
                    (RamPtr_ps->stCanNmComm != FALSE))
            {
                /* this is a function to do the routine work of transition to Prepare Bus Sleep state */
                CanNm_GotoPrepareBusSleep(ConfigPtr_pcs, RamPtr_ps);
            }
            else
            {
                /* check for Network Request state */
                if (stNetworkState_e == CANNM_NETWORK_REQUESTED_E)
                {
                    /* goto Normal Operation state if Network is requested */
                    CanNm_ReadySleepToNO(CanNm_NetworkHandle,ConfigPtr_pcs, RamPtr_ps);
                }
                else
                {
                    /* stay in Ready Sleep */
                }
            }
        }

        break;
    }

    case NM_STATE_NORMAL_OPERATION:
    {
        /* these timer expirations are valid only if transmission ability is enabled */
        if (RamPtr_ps->stCanNmComm != FALSE)
        {
            /* check if NMTimeout has expired */
            if (CanNm_TimerExpired(tiNMTimeoutTimer, ConfigPtr_pcs->NMTimeoutTime) != FALSE)
            {
                /* restart the timer */
                CanNm_StartTimer(RamPtr_ps->ctNMTimeoutTimer);

#if (CANNM_NETWORK_TIMEOUT != STD_OFF)
                /* Report DEM that the NM Timeout has expired abnormally */
                Dem_ReportErrorStatus(CANNM_DEM_EVENTID_NETWORK_TIMEOUT, DEM_EVENT_STATUS_FAILED);
#endif
            }

            /* check if RemoteSleepTimer has expired */
#if (CANNM_REMOTE_SLEEP_IND_ENABLED != STD_OFF)
            if (CanNm_TimerExpired(RamPtr_ps->ctRemoteSleepIndTimer,ConfigPtr_pcs->RemoteSleepIndTime) != FALSE)
            {
                if (CANNM_REMOTE_SLEEP_DETECTED() == FALSE)
                {
                    CANNM_SET_REMOTE_SLEEP();
                    CanNm_StartTimer(RamPtr_ps->ctRemoteSleepIndTimer);
                    Nm_RemoteSleepIndication(nmChannelHandle);
                }
            }
#endif
        }
#if (CANNM_NODE_DETECTION_ENABLED != STD_OFF)
        /* process Repeat Message Bit indication */
        if((stRepeatMessage_b != FALSE) || (RepeatMessageRequest_b != FALSE))
        {
            /* this is a function to do the routine work of transition to Repeat Message state */
            CanNm_GotoRepeatMessage(CanNm_NetworkHandle,NM_STATE_NORMAL_OPERATION, ConfigPtr_pcs, RamPtr_ps);

            if(stRepeatMessage_b != FALSE)
            {
#if (CANNM_REPEAT_MSG_IND_ENABLED != STD_OFF)
                /* Notify Repeat Message Bit reception to Nm*/
                Nm_RepeatMessageIndication(nmChannelHandle);
#endif
            }
        }
        else
#endif
        {
            /* check for Network State */
            if (stNetworkState_e == CANNM_NETWORK_RELEASED_E)
            {
                /* this is a function to do the routine work of transition to Ready Sleep state */
                CanNm_NormalOperationToRS(ConfigPtr_pcs, RamPtr_ps);
            }
            else
            {
                /* stay in Normal Operation */
            }
        }

        break;
    }

    case NM_STATE_REPEAT_MESSAGE:
    {

        /* check if NMTimeout has expired */
        if ((CanNm_TimerExpired(tiNMTimeoutTimer, ConfigPtr_pcs->NMTimeoutTime) != FALSE) &&
                (RamPtr_ps->stCanNmComm != FALSE))
        {
            /* restart the timer */
            CanNm_StartTimer(RamPtr_ps->ctNMTimeoutTimer);

#if (CANNM_NETWORK_TIMEOUT != STD_OFF)
            /* Report DEM that the NM Timeout has expired abnormally */
            Dem_ReportErrorStatus(CANNM_DEM_EVENTID_NETWORK_TIMEOUT, DEM_EVENT_STATUS_FAILED);
#endif
        }

        /* check if RepeatMessageTimer has expired */
        if (CanNm_TimerExpired(RamPtr_ps->ctRepeatMessageTimer, RepeatMsgTime) != FALSE)
        {

#if (CANNM_NODE_DETECTION_ENABLED != STD_OFF)

            /* Clear Repeat Message request bit */
            RamPtr_ps->TxCtrlBitVector_u8 = ( RamPtr_ps->TxCtrlBitVector_u8 & CANNM_RESET_RPTMSG_MASK );
#endif

            /* check for Network Request state */
            if (stNetworkState_e == CANNM_NETWORK_RELEASED_E)
            {
                /* if network is released, goto Ready Sleep state */
                CanNm_RepeatMessageToRS(ConfigPtr_pcs, RamPtr_ps);
            }
            else
            {
                /* if network is requested, goto Normal Operation state */
                CanNm_RepeatMessageToNO(ConfigPtr_pcs, RamPtr_ps);
            }
        }
        else
        {
            /* stay in Repeat Message State until RepeatMessageTimer expires */
        }

        break;
    }

    default:
    {
        break;
    }
    }

    /* get the updated CanNm state */
    StateCopy = RamPtr_ps->State_u8;

    /* processing for zero wait bus sleep time */
    if ((ConfigPtr_pcs->WaitBusSleepTime == 0) && (StateCopy == NM_STATE_PREPARE_BUS_SLEEP))
    {
        /* goto Bus Sleep without staying in Prepare Bus Sleep */
        CanNm_GotoBusSleep(ConfigPtr_pcs, RamPtr_ps);
    }
    else
    {
        /* no processing */
    }

    if((RepeatMsgTime == 0) && (StateCopy == NM_STATE_REPEAT_MESSAGE))
    {
        if(stNetworkState_e == CANNM_NETWORK_RELEASED_E)
        {
            /* if network is released, goto Ready Sleep state */
            CanNm_RepeatMessageToRS(ConfigPtr_pcs, RamPtr_ps);
        }
        else
        {
            /* if network is requested, goto Normal Operation state */
            CanNm_RepeatMessageToNO(ConfigPtr_pcs, RamPtr_ps);
        }
    }
    else
    {
        /* no processing */
    }

    /* Transmit the CanNm Pdu if Passive Mode is disabled */
#if (CANNM_PASSIVE_MODE_ENABLED == STD_OFF)
    CanNm_MainFunctionTx(CanNm_NetworkHandle);
#endif


#if (CANNM_DEBUG_MODE != STD_OFF)
    /* Update Debug data */
    CanNm_DebugData_s[CanNm_NetworkHandle].State_e = (Nm_StateType)StateCopy;
    CanNm_DebugData_s[CanNm_NetworkHandle].Mode_e = (Nm_ModeType)RamPtr_ps->Mode_u8;
    CanNm_DebugData_s[CanNm_NetworkHandle].NetworkState_e = (CanNm_NetworkStateType)RamPtr_ps->NetworkReqState_u8;
#endif


#if (CANNM_IMMEDIATE_RESTART_ENABLED == STD_OFF)
    (void)RetValOfFuncs_ui;
#endif

    return;
}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"


/***************************************************************************************************
 Function name    : CanNm_MainFunctionTx
 Syntax           : void CanNm_MainFunctionTx( const NetworkHandleType CanNm_NetworkHandle)
 Description      : This is the internal function of CanNm for transmission of Nm messages on CAN.
 Parameter        : CanNm_NetworkHandle - Identification of the CANNM-channel
 Return value     : None
 ***************************************************************************************************/


#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(void, CANNM_CODE) CanNm_MainFunctionTx(CONST(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle)
{

    /* pointer to configuration data */
    P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST)  ConfigPtr_pcs;

    /* pointer to RAM data */
    P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA)        RamPtr_ps;

    /* Return value of the functions called by Main */
    VAR(uint8_least, AUTOMATIC)                             RetValOfFuncs_ui;

    /* To store local copy of ComM ChannelId */
    NetworkHandleType nmChannelHandle;

    /**** End Of Declarations ****/

    /* set the pointer to RAM structure of Channel CanNm_NetworkHandle */
    RamPtr_ps = &CanNm_RamData_s[CanNm_NetworkHandle];

    /* Initialise pointer to configuration structure */
    ConfigPtr_pcs = &CanNm_ConfigData_cs[CanNm_NetworkHandle];

    /* Store ComM ChannelId from the configuration */
    nmChannelHandle = ConfigPtr_pcs->NetworkHandle;

    /* Check for start of transmission and message cycle time expiration */
    if((RamPtr_ps->stCanNmComm != FALSE) &&
            (RamPtr_ps->MsgTxStatus_b != FALSE) &&
            (CanNm_TimerExpired(RamPtr_ps->PrevMsgCycleTimestamp, RamPtr_ps->MsgCyclePeriod) != FALSE))
    {

        /* Check for the number of immediate Nm Pdus to be transmitted */
        if(RamPtr_ps->ImmediateNmTx_u8 == 0)
        {
            /* Store the message cycle time */
            RamPtr_ps->MsgCyclePeriod = ConfigPtr_pcs->MsgCycleTime;
        }
        else
        {
            /* Store the immediate Nm cycle time */
            RamPtr_ps->MsgCyclePeriod = ConfigPtr_pcs->ImmediateNmCycleTime;

            /* Decrement the immediate Nm Tx counter    */
            RamPtr_ps->ImmediateNmTx_u8--;

            /*Check for the number of immediate Nm Pdus after decrementing the immediate Nm Tx counter */
            if(RamPtr_ps->ImmediateNmTx_u8 == 0)
            {
                /* Load with message cycle offset time, after the transmission of all immediate Nm Pdus */
                RamPtr_ps->MsgCyclePeriod = ConfigPtr_pcs->MsgCycleOffset;
            }
        }
        /* Copy the Pdu data into Tx Buffer */
        CanNm_UpdateTxPdu(ConfigPtr_pcs,RamPtr_ps);

        /* Transmit the PDU */
        RetValOfFuncs_ui = CanIf_Transmit(ConfigPtr_pcs->TxPduId, &(RamPtr_ps->Pdu_s));

        /* Start monitoring message cycle time */
        CanNm_StartTimer(RamPtr_ps->PrevMsgCycleTimestamp);

        /* Start Msg timeout timer if there is transmit confirmation */
        if((RetValOfFuncs_ui == E_OK) && (RamPtr_ps->TxConfirmation_b != FALSE))
        {
            /* Start Timeout time */
            CanNm_StartTimer(RamPtr_ps->PrevMsgTimeoutTimestamp);

            /* Msg transmit confirmation required */
            RamPtr_ps->TxConfirmation_b = FALSE;
        }
        else
        {
            if(RetValOfFuncs_ui != E_OK)
            {
                /* Report DEM that the Transmission has failed */
                #if (CANNM_CANIF_TRANSMIT_ERROR != STD_OFF)
                Dem_ReportErrorStatus(CANNM_DEM_EVENTID_CANIF_TRANSMIT_ERROR , DEM_EVENT_STATUS_FAILED);
                #endif
            }
            else
            {
                /* Report DEM that the Transmission has passed (Good Condition) */
                #if (CANNM_CANIF_TRANSMIT_ERROR != STD_OFF)
                Dem_ReportErrorStatus(CANNM_DEM_EVENTID_CANIF_TRANSMIT_ERROR , DEM_EVENT_STATUS_PASSED);
                #endif
            }
        }
    }

    /* Check for Msg timeout timer */
    if (CanNm_TimerExpired(RamPtr_ps->PrevMsgTimeoutTimestamp, ConfigPtr_pcs->MsgTimeoutTime) != FALSE)
    {
        /* Inform NM about Tx Timeout */
        Nm_TxTimeoutException(nmChannelHandle);
#if CANNM_PN_ENABLED
        CanSM_TxTimeoutException(nmChannelHandle);
#endif
    }
}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"


/***************************************************************************************************
 Function name    : CanNm_MainProcess_EIRA
 Syntax           : void CanNm_MainProcess_EIRA( void )
 Description      : This is the internal function of CanNm for transmission of Nm messages on CAN.
 Parameter        : None
 Return value     : None
 ***************************************************************************************************/
#if (CANNM_EIRACALC_ENABLED != STD_OFF)
LOCAL_INLINE FUNC(void, CANNM_CODE) CanNm_MainProcess_EIRA(void)
                        {
    uint8_least Index_u8;
    boolean up_Indication_b;
    P2CONST(CanNm_PNConfigType, AUTOMATIC, CANNM_APPL_CONST)  PnInfoType_pcs;
    VAR(uint8,CANNM_VAR) currentStatusEIRA_au8[CANNM_PN_INFOLENGTH];

    up_Indication_b = FALSE;

    /*** protect from interrupt ***/
    SchM_Enter_CanNm_MainFunctionNoNest();
    /* Copy the Current status into a local status variable */
    for (Index_u8 = 0;Index_u8 < CANNM_PN_INFOLENGTH;Index_u8++)
    {
        /* Check if any PN , which is relevant for ECU, is requested */
        currentStatusEIRA_au8[Index_u8] = CanNM_EIRACurrentStatus_au8[Index_u8];
        /* Reset the Current status as the data is retrieved */
        CanNM_EIRACurrentStatus_au8[Index_u8] = 0;

    }
    SchM_Exit_CanNm_MainFunctionNoNest();

    PnInfoType_pcs = CanNm_GlobalConfigData_pcs->PnInfo_pcs;
    for (Index_u8 = 0; Index_u8 < CANNM_NUMBER_OF_PNS; Index_u8++)
    {

        /* Check if the latest state of the PN is SET */
        if(currentStatusEIRA_au8[PnInfoType_pcs->ByteNum] & (PnInfoType_pcs->BitMask))
        {
            /* Reload the timer */
            /* Timer value +1 is added as the counter is immediately decremented */
            CanNm_PNTimer_au32[Index_u8] = (CanNm_GlobalConfigData_pcs->PnResetTime + 1);
            /* Check if the Status of the EIRA Flag was '0'(to detect a change)*/
            if ((uint8)(CanNM_EIRAGlobalStatus_au8[PnInfoType_pcs->ByteNum] & (PnInfoType_pcs->BitMask)) == (uint8)0x0)
            {
                /* Set the status of the EIRA flag to '1' */
                CanNM_EIRAGlobalStatus_au8[PnInfoType_pcs->ByteNum] = (CanNM_EIRAGlobalStatus_au8[PnInfoType_pcs->ByteNum] | (PnInfoType_pcs->BitMask));

                /* Inform COMM about the change in EIRA Status */
                up_Indication_b = TRUE;
            }
        }

        /* Reduce the ticks for the PN-EIRA timer, if it is started  */
        if (CanNm_PNTimer_au32[Index_u8] != 0)
        {
            CanNm_PNTimer_au32[Index_u8]--;
            /* If there is a Time-Out and if the Old state of the PN was Set */
            if (CanNm_PNTimer_au32[Index_u8] == 0)
            {
                /* Set the status of the EIRA flag to '0' */
                CanNM_EIRAGlobalStatus_au8[PnInfoType_pcs->ByteNum] = (CanNM_EIRAGlobalStatus_au8[PnInfoType_pcs->ByteNum] & (~(uint8)(PnInfoType_pcs->BitMask)));

                /* Inform COMM about the change in EIRA Status */
                up_Indication_b = TRUE;

            }

        }


        /* Check if the latest state of the PN is RESET */
        PnInfoType_pcs++;
    }



    if (up_Indication_b == TRUE)
    {
        PduInfoType Data;
        Data.SduDataPtr = CanNM_EIRAGlobalStatus_au8;
        Data.SduLength = CANNM_PN_INFOLENGTH;
        /*Notify about the change in EIRA*/
        PduR_CanNmRxIndication(CANNM_PNEIRA_RXPDU_ID,&Data);
    }
                        }

#endif


/***************************************************************************************************
 Function name    : CanNm_MainProcess_ERA
 Syntax           : void CanNm_MainProcess_ERA( NetworkHandleType CanNm_NetworkHandle )
 Description      : This is the internal function of CanNm for transmission of Nm messages on CAN.
 Parameter        : CanNm_NetworkHandle - Identification of the CANNM-channel
 Return value     : None
 ***************************************************************************************************/
#if (CANNM_ERACALC_ENABLED != STD_OFF)
LOCAL_INLINE FUNC(void, CANNM_CODE) CanNm_MainProcess_ERA(VAR(NetworkHandleType, AUTOMATIC)    CanNm_NetworkHandle)
                        {

    /* Pointer to Configuration Data */
    P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs;
    P2CONST(CanNm_PNConfigType, AUTOMATIC, CANNM_APPL_CONST)  PnInfoType_pcs;
    P2VAR(uint32, AUTOMATIC, CANNM_APPL_CONST) StartIndex_timer_pu32;
    VAR(uint8,CANNM_VAR) currentStatusERA_au8[CANNM_PN_INFOLENGTH];
    VAR(uint8,CANNM_VAR) Index_u8;
    VAR(uint8,CANNM_VAR) start_index_status_u8;
    VAR(uint8,CANNM_VAR) start_index_timer_u8;
    VAR(uint8,CANNM_VAR) index_ERA_u8;
    boolean up_Indication_b;

    up_Indication_b = FALSE;



    /* Initialize the Config data Ptr */
    ConfigPtr_pcs = &CanNm_ConfigData_cs[CanNm_NetworkHandle];
    /* get the start index for the channel in ERA array */
    start_index_status_u8 = CANNM_GetStartIndex_ERAStatus(ConfigPtr_pcs->ChannelOffset_u8);
    /* get the start index for the channel in Timer array */
    start_index_timer_u8 = CANNM_GetStartIndex_ERATimer(ConfigPtr_pcs->ChannelOffset_u8);

    /*** protect from interrupt ***/
    SchM_Enter_CanNm_MainFunctionNoNest();
    /* Copy the Current status into a local status variable */
    {
        uint8 * StartIndex_Status_pu8;
        StartIndex_Status_pu8 = &CanNM_ERACurrentStatus_au8[start_index_status_u8];
        for (Index_u8 = 0;Index_u8 <CANNM_PN_INFOLENGTH;Index_u8++)
        {
            /* Check if any PN , which is relevant for ECU, is requested */
            currentStatusERA_au8[Index_u8] = *StartIndex_Status_pu8;
            /* Reset the Current status as the data is retrieved */
            *StartIndex_Status_pu8 = 0;
            StartIndex_Status_pu8++;

        }
    }
    SchM_Exit_CanNm_MainFunctionNoNest();

    {
        PnInfoType_pcs = CanNm_GlobalConfigData_pcs->PnInfo_pcs;

        StartIndex_timer_pu32 = &CanNm_PNTimer_ERA_au32[start_index_timer_u8];

        /* Loop through Partial networks for this channel */
        for (Index_u8 =  0; Index_u8 < CANNM_NUMBER_OF_PNS; Index_u8++)
        {
            /* Get the index into the CanNM_ERAGlobalStatus array for this PNC */
            index_ERA_u8 = start_index_status_u8 + PnInfoType_pcs->ByteNum;
            /* Check if the latest state of the PN is SET */
            if(currentStatusERA_au8[PnInfoType_pcs->ByteNum] & (PnInfoType_pcs->BitMask))
            {
                /* Reload the timer */
                /* Timer value +1 is added as the counter is immediately decremented */
                *StartIndex_timer_pu32 = (CanNm_GlobalConfigData_pcs->PnResetTime + 1);
                /* Check if the Status of the ERA Flag was '0'(to detect a change)*/
                if ((uint8)(CanNM_ERAGlobalStatus_au8[index_ERA_u8] & (PnInfoType_pcs->BitMask)) == (uint8)0x0)
                {
                    /* Set the status of the ERA flag to '1' */
                    CanNM_ERAGlobalStatus_au8[index_ERA_u8] = (CanNM_ERAGlobalStatus_au8[index_ERA_u8]  | (PnInfoType_pcs->BitMask));

                    /* Inform COMM about the change in ERA Status */
                    up_Indication_b = TRUE;
                }
            }

            /* Reduce the ticks for the PN-ERA timer, if it is started  */
            if (*StartIndex_timer_pu32 != 0)
            {
                *StartIndex_timer_pu32 = (*StartIndex_timer_pu32) - 1;
                /* If there is a Time-Out and if the Old state of the PN was Set */
                if (*StartIndex_timer_pu32 == 0)
                {
                    /* Set the status of the ERA flag to '0' */
                    CanNM_ERAGlobalStatus_au8[index_ERA_u8] = (CanNM_ERAGlobalStatus_au8[index_ERA_u8] & (~(uint8)(PnInfoType_pcs->BitMask)));

                    /* Inform COMM about the change in ERA Status */
                    up_Indication_b = TRUE;

                }

            }

            /* Increment to point to the next PN */
            PnInfoType_pcs++;
            StartIndex_timer_pu32++;
        }
    }

    if (up_Indication_b == TRUE)
    {
        PduInfoType Data;
        Data.SduDataPtr = &CanNM_ERAGlobalStatus_au8[start_index_status_u8];
        Data.SduLength = CANNM_PN_INFOLENGTH;
        /*Notify about the change in ERA*/
        PduR_CanNmRxIndication(ConfigPtr_pcs->ERA_ComPduId_u8,&Data);
    }

    }

#endif


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782244;CSCRM00881944;CSCRM00881975;CSCRM00882019;CSCRM00893937;CSCRM0
*   0902183;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00855633;CSCRM00878621;CSCRM00874726;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00855712;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     04.04.2015 BSH4KOR
*   CSCRM00835835
* 
* AR40.16.2.0; 0     12.03.2015 BSH4KOR
*   CSCRM00788994	[ComStd][CanNm] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
* 
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00717409	[CanNm AR4.0] Incorrect generation of PduR Handle Id for 
*   TxConfirmation when CANNM_COM_USER_DATA_SUPPORT is STD_OFF
*   CSCRM00708203	[CanNm][AR40] : Validate upper limit of CanNmPnResetTime with 
*   CanNmTimeoutTime
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
* 
* AR40.14.1.0; 0     06.08.2014 BSH4KOR
*   CSCRM00687706	[CanNm AR40] : Support of Repeat Message Request Bit shall be 
*   statically configurable with use of CANNM_NODE_DETECTION_ENABLED switch
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582038	[CanNm AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
* 
* AR40.8.0.0; 0     27.05.2013 KHS4KOR
*   CSCRM00514113 [CANNM 40]:Implement Repeat Message Request feature
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513158 [CanNm40] Fix integration issues
*   CSCRM00499233 [NM40] Change certain validation ERROR to WARNING
* 
* $
*********************************************************************************************************
</BASDKey>*/
