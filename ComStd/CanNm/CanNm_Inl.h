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
* $Class_____:H$
* $Name______:CanNm_Inl$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#ifndef CANNM_INL_H
#define CANNM_INL_H

/**
\defgroup CANNM_INL_H    CANNM - AUTOSAR interfaces Lower Layer
*/

/**
 ***************************************************************************************************
 * \module description
 *                      CAN NM Inline header file. Contains all inline functions
 *
 * \scope
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanNm_Priv.h"
#include "Nm_Cbk.h"
#if (!defined(NM_AR_RELEASE_MAJOR_VERSION) || (NM_AR_RELEASE_MAJOR_VERSION != CANNM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(NM_AR_RELEASE_MINOR_VERSION) || (NM_AR_RELEASE_MINOR_VERSION != CANNM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
LOCAL_INLINE void CanNm_ComputeSwFrTimer(
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_CancelRemoteSleepInd(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_GotoNetworkMode(
        NetworkHandleType CanNm_NetworkHandle,
        VAR(Nm_StateType, AUTOMATIC)  PrevState,
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_RepeatMessageToNO(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_RepeatMessageToRS(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_GotoRepeatMessage(
        NetworkHandleType CanNm_NetworkHandle,
        VAR(Nm_StateType, AUTOMATIC)  PrevState,
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_NormalOperationToRS(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_ReadySleepToNO(
        NetworkHandleType CanNm_NetworkHandle,
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_GotoPrepareBusSleep(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_GotoBusSleep(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_UpdateTxPdu(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
);

LOCAL_INLINE void CanNm_CopyBuffer(
        P2CONST(uint8, AUTOMATIC, CANNM_APPL_DATA) SrcPtr,
        P2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) DestPtr,
        uint8 Len
);
/*
 ***************************************************************************************************
 * Inline functions
 ***************************************************************************************************
 */



/**
 * @ingroup CANNM_INL_H
 *
 *  This inline function computes the free running timer using Main Function period.            \n
 *
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *
 *  @return None \n
 */

LOCAL_INLINE void CanNm_ComputeSwFrTimer(
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{
    /* Timer to hold current time stamp of an event */
    /* Timer to hold previous time stamp of an event */
    /* return value of functions */
    /**** End Of Declarations ****/
    /* SW Free Running timer handling */
    /* read the current time */
    RamPtr_ps->ctSwFrTimer += CANNM_MAINFUNCTION_PERIOD;
}


/**
 * @ingroup CANNM_INL_H
 *
 *  This inline function cancels Remote Sleep indication if detected already.           \n
 *
 *  @param    ConfigPtr_pcs - pointer to the Configuration structure        \n
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *
 *   @return None \n
 */

LOCAL_INLINE void CanNm_CancelRemoteSleepInd(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{
    if (CANNM_REMOTE_SLEEP_DETECTED() != FALSE)
    {
        CANNM_RESET_REMOTE_SLEEP();

#if (CANNM_REMOTE_SLEEP_IND_ENABLED != STD_OFF)
		Nm_RemoteSleepCancellation(ConfigPtr_pcs->NetworkHandle);
#else
        (void)ConfigPtr_pcs;
#endif
	}
}


/**
 * @ingroup CANNM_INL_H
 *
 *  This Macro does transition to Network Mode from either Bus Sleep state or  Prepare Bus Sleep state.\n
 *
 *  @param    ConfigPtr_pcs - pointer to the Configuration structure        \n
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *  @param    CanNm_NetworkHandle - Identification of the NM-channel            \n
 *  @param    PrevState - state from which Network Mode is entered          \n
 *
 *  @return None \n
 */

LOCAL_INLINE void CanNm_GotoNetworkMode(
        NetworkHandleType CanNm_NetworkHandle,
        VAR(Nm_StateType, AUTOMATIC)  PrevState,
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{
	/* Do state transition to repeat message state */
	CanNm_ChangeState(RamPtr_ps, NM_STATE_REPEAT_MESSAGE, NM_MODE_NETWORK);

	/* indicate Nm about Network mode */
	Nm_NetworkMode(ConfigPtr_pcs->NetworkHandle);

	/* Start Repeat Message timer */
	if(ConfigPtr_pcs->RepeatMessageTime != 0)
	{
		CanNm_StartTimer(RamPtr_ps->ctRepeatMessageTimer);
	}

	/* start NM-Timeout time */
	CanNm_StartTimer(RamPtr_ps->ctNMTimeoutTimer);

	/* start transmission */
#if (CANNM_PASSIVE_MODE_ENABLED == STD_OFF)
	CanNm_StartTransmission(CanNm_NetworkHandle);
#else
    (void)CanNm_NetworkHandle;
#endif

#if (CANNM_STATE_CHANGE_IND_ENABLED != STD_OFF)
	Nm_StateChangeNotification(ConfigPtr_pcs->NetworkHandle, PrevState, NM_STATE_REPEAT_MESSAGE);
#else
    (void)PrevState;
#endif
}



/**
 * @ingroup CANNM_INL_H
 *
 *  This inline function does transition to Normal Operation state from Repeat Message state.   \n
 *
 *  @param    ConfigPtr_pcs - pointer to the Configuration structure        \n
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *
 *  @return None \n
 */

LOCAL_INLINE void CanNm_RepeatMessageToNO(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{
    /* goto Normal Operation state if Network is requested */
    RamPtr_ps->State_u8 = NM_STATE_NORMAL_OPERATION;

#if (CANNM_REMOTE_SLEEP_IND_ENABLED != STD_OFF)
    CanNm_StartTimer(RamPtr_ps->ctRemoteSleepIndTimer);

    /* set the Remote Sleep state to Undetected */
    CANNM_RESET_REMOTE_SLEEP();
#endif

	/* Inform Nm about change of state */
#if (CANNM_STATE_CHANGE_IND_ENABLED != STD_OFF)
	Nm_StateChangeNotification(ConfigPtr_pcs->NetworkHandle,NM_STATE_REPEAT_MESSAGE,NM_STATE_NORMAL_OPERATION);
#else
    (void)ConfigPtr_pcs;
#endif
}


/**
 * @ingroup CANNM_INL_H
 *
 *  This inline function does transition to Ready Sleep state from Repeat Message state.   \n
 *
 *  @param    ConfigPtr_pcs - pointer to the Configuration structure        \n
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *
 *  @return None \n
 */

LOCAL_INLINE void CanNm_RepeatMessageToRS(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{
	RamPtr_ps->State_u8 = NM_STATE_READY_SLEEP;

	/* Inform Nm about change of state */
#if (CANNM_STATE_CHANGE_IND_ENABLED != STD_OFF)
	Nm_StateChangeNotification(ConfigPtr_pcs->NetworkHandle, NM_STATE_REPEAT_MESSAGE, NM_STATE_READY_SLEEP);
#else
    (void)ConfigPtr_pcs;
#endif

    /* stop Tx */
    RamPtr_ps->MsgTxStatus_b = FALSE;
}

/**
 * @ingroup CANNM_INL_H
 *
 *  This function does transition to Repeat Message from either Normal Operation or Ready Sleep state.   \n
 *
 *  @param    ConfigPtr_pcs - pointer to the Configuration structure        \n
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *  @param    PrevState - state from which Network Mode is entered                  \n
 *   @param    CanNm_NetworkHandle - Identification of the NM-channel                   \n
 *
 *    @return None \n
 */

LOCAL_INLINE void CanNm_GotoRepeatMessage(
        NetworkHandleType CanNm_NetworkHandle,
        VAR(Nm_StateType, AUTOMATIC)  PrevState,
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{
	/* Transition to Repeat Message state  */
	RamPtr_ps->State_u8 = NM_STATE_REPEAT_MESSAGE;
#if (CANNM_NODE_DETECTION_ENABLED != STD_OFF)
	/* Reset the Repeat Message Status bit */
	RamPtr_ps->TxRptMsgStatus_b = FALSE;
#endif
	/* Inform Nm about change of state */
#if (CANNM_STATE_CHANGE_IND_ENABLED != STD_OFF)
	Nm_StateChangeNotification(ConfigPtr_pcs->NetworkHandle, PrevState, NM_STATE_REPEAT_MESSAGE);
#else
    (void)PrevState;
#endif

    /* Start Repeat Message timer */
    if(ConfigPtr_pcs->RepeatMessageTime != 0)
    {
        /* start Repeat Message timer */
        CanNm_StartTimer(RamPtr_ps->ctRepeatMessageTimer);
    }

    /* start transmission */
#if (CANNM_PASSIVE_MODE_ENABLED == STD_OFF)
    CanNm_StartTransmission(CanNm_NetworkHandle);
#endif

#if (CANNM_REMOTE_SLEEP_IND_ENABLED != STD_OFF)
    CanNm_CancelRemoteSleepInd(ConfigPtr_pcs,RamPtr_ps);
#endif

#if ((CANNM_STATE_CHANGE_IND_ENABLED == STD_OFF) && (CANNM_PASSIVE_MODE_ENABLED != STD_OFF) && \
		(CANNM_REMOTE_SLEEP_IND_ENABLED == STD_OFF))
    (void)ConfigPtr_pcs;
#endif
}

/**
 * @ingroup CANNM_INL_H
 *
 *  This inline function does transition to Ready Sleep state from Normal Operation state.   \n
 *
 *  @param    ConfigPtr_pcs - pointer to the Configuration structure        \n
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *
 *  @return None \n
 */

LOCAL_INLINE void CanNm_NormalOperationToRS(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{
	RamPtr_ps->State_u8 = NM_STATE_READY_SLEEP;

	/* Inform Nm about change of state */
#if (CANNM_STATE_CHANGE_IND_ENABLED != STD_OFF)
	Nm_StateChangeNotification(ConfigPtr_pcs->NetworkHandle, NM_STATE_NORMAL_OPERATION, NM_STATE_READY_SLEEP);
#else
    (void)ConfigPtr_pcs;
#endif

    /* stop Tx */
    RamPtr_ps->MsgTxStatus_b = FALSE;
}


/**
 * @ingroup CANNM_INL_H
 *
 *  This inline function does transition to Normal Operation state from Ready Sleep state.   \n
 *
 *  @param    ConfigPtr_pcs - pointer to the Configuration structure        \n
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *  @param    CanNm_NetworkHandle - Identification of the CanNm-channel                  \n
 *
 *   @return None \n
 */


LOCAL_INLINE void CanNm_ReadySleepToNO(
        NetworkHandleType CanNm_NetworkHandle,
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{
    /* goto Normal Operation state if Network is requested */
    RamPtr_ps->State_u8 = NM_STATE_NORMAL_OPERATION;

#if (CANNM_PASSIVE_MODE_ENABLED == STD_OFF)
    /* start transmission */
    CanNm_StartTransmission(CanNm_NetworkHandle);
#endif

#if (CANNM_REMOTE_SLEEP_IND_ENABLED != STD_OFF)
    CanNm_StartTimer(RamPtr_ps->ctRemoteSleepIndTimer);

    /* set the Remote Sleep state to Undetected */
    CANNM_RESET_REMOTE_SLEEP();
#endif

    /* Inform Nm about change of state */
#if (CANNM_STATE_CHANGE_IND_ENABLED != STD_OFF)
    Nm_StateChangeNotification(ConfigPtr_pcs->NetworkHandle,NM_STATE_READY_SLEEP,NM_STATE_NORMAL_OPERATION);
#endif

#if ((CANNM_STATE_CHANGE_IND_ENABLED == STD_OFF) && (CANNM_PASSIVE_MODE_ENABLED != STD_OFF))
    (void)ConfigPtr_pcs;
#endif
}


/**
 * @ingroup CANNM_INL_H
 *
 *  This inline function does transition to Prepare Bus Sleep state from Ready Sleep state.   \n
 *
 *  @param    ConfigPtr_pcs - pointer to the Configuration structure        \n
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *
 *  @return None \n
 */

LOCAL_INLINE void CanNm_GotoPrepareBusSleep(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{

    /* Reset active wakeup bit in transmit control bit vector after Network mode is left */
    RamPtr_ps->TxCtrlBitVector_u8 = RamPtr_ps->TxCtrlBitVector_u8 & ( ~ CANNM_ACTIVE_WAKEUP_BIT_POS );

    /* goto Prepare Bus sleep mode as NMTimeout has expired */
    CanNm_ChangeState(RamPtr_ps, NM_STATE_PREPARE_BUS_SLEEP, NM_MODE_PREPARE_BUS_SLEEP);

    /* Notify NM Interface about transition to Prepare Bus Sleep */
    Nm_PrepareBusSleepMode(ConfigPtr_pcs->NetworkHandle);

    /* Inform Nm about change of state */
#if (CANNM_STATE_CHANGE_IND_ENABLED != STD_OFF)
    Nm_StateChangeNotification(ConfigPtr_pcs->NetworkHandle, NM_STATE_READY_SLEEP, NM_STATE_PREPARE_BUS_SLEEP);
#endif

    /* start wait bus sleep time */
    /* NM shall wait in Prepare Bus sleep mode until ctWaitBusSleepTimer expires */
    CanNm_StartTimer(RamPtr_ps->ctWaitBusSleepTimer);
}


/**
 * @ingroup CANNM_INL_H
 *
 *  This inline function does transition to Bus Sleep mode from Prepare Bus Sleep mode.   \n
 *
 *  @param    ConfigPtr_pcs - pointer to the Configuration structure        \n
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *
 *  @return None \n
 */

LOCAL_INLINE void CanNm_GotoBusSleep(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{
    /* goto Bus Sleep as timer expired */
    CanNm_ChangeState(RamPtr_ps, NM_STATE_BUS_SLEEP, NM_MODE_BUS_SLEEP);

    /* clear the Rx status information for this NM Sleep-Cycle */
    RamPtr_ps->RxStatus_b = FALSE;


    /* The CanNm modules initialization and entering the Bus-Sleep Mode shall cause the PN message filtering to be disabled
     * on the respective channel. As a result all received (PN) NM messages shall be processed in the following as
     * being normal NM messages (i.e. NM-Timeout Timer shall be restarted).
     * */
#if (CANNM_PN_ENABLED != STD_OFF)
    CANNM_ResetPnMsgFilteringStatus(RamPtr_ps);
#endif

    /* Inform Nm about change of state */
#if (CANNM_STATE_CHANGE_IND_ENABLED != STD_OFF)
    Nm_StateChangeNotification(ConfigPtr_pcs->NetworkHandle, NM_STATE_PREPARE_BUS_SLEEP, NM_STATE_BUS_SLEEP);
#endif

    /* Notify Nm about transition to Bus Sleep mode */
    /* this triggers shut down of the corresponding bus */
    Nm_BusSleepMode(ConfigPtr_pcs->NetworkHandle);
}


/**
 * @ingroup CANNM_INL_H
 *
 *  This inline function updates User Data in the outgoing NM PDU.   \n
 *
 *  @param    ConfigPtr_pcs - pointer to the Configuration structure        \n
 *  @param    RamPtr_ps - pointer to the RAM structure                       \n
 *
 *  @return None \n
 */


/* MISRA RULE 16.7 VIOLATION: RamPtr_ps is changed inside the called function and hence can not be
   made 'pointer to const' */
/* MISRA RULE 81 VIOLATION: RamPtr_ps is changed inside the called function and hence can not be
   made 'pointer to const' */
LOCAL_INLINE void CanNm_UpdateTxPdu(
        P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs,
        P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps
)
{

    /* Pointer to Tx buffer */
    P2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA)  TxBufferPtr;

    /* variable to hold PduInfo */
#if ( CANNM_COM_USER_DATA_SUPPORT != STD_OFF)
    VAR(PduInfoType, AUTOMATIC)               PduInfo_s;
#endif

#if(CANNM_USER_DATA_ENABLED != STD_OFF)
    /* Pointer to user data */
    P2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA)  UserDataPtr;

    /* Index of the User bytes in Tx buffer */
    VAR(uint8_least, AUTOMATIC) UserDataOffset;
#endif


    /**** End Of Declarations ****/
    RamPtr_ps = RamPtr_ps;

    /* Get the user data bytes if COM User data is enabled */
#if ( CANNM_COM_USER_DATA_SUPPORT != STD_OFF)

    PduInfo_s.SduDataPtr = RamPtr_ps->UserDataBuffer_au8;
    (void)PduR_CanNmTriggerTransmit(ConfigPtr_pcs->PduRId,&PduInfo_s);
#endif

#if(CANNM_USER_DATA_ENABLED != STD_OFF)
    UserDataOffset = ConfigPtr_pcs->PduLength_u8 - ConfigPtr_pcs->UserDataLength_u8;
    UserDataPtr = &(RamPtr_ps->UserDataBuffer_au8[0]);
#endif

    /* Enter Critical Section */
    SchM_Enter_CanNm_UpdateTxPduDataNoNest();

    /* Check if Control bit vector is enabled */
    if(ConfigPtr_pcs->ControlBitVectorPos_u8 != CANNM_PDU_OFF )
    {
        /* Initialize the local TxBuffer */
        TxBufferPtr = &(RamPtr_ps->TxBuffer_au8[0]);

           /* Store the Control bit vector to be transmitted in the TxBuffer */
        TxBufferPtr[ConfigPtr_pcs->ControlBitVectorPos_u8] = RamPtr_ps->TxCtrlBitVector_u8 ;
    }

#if(CANNM_USER_DATA_ENABLED != STD_OFF)

    /* Initialize the local TxBuffer */
    TxBufferPtr = &(RamPtr_ps->TxBuffer_au8[UserDataOffset]);

    /* This is an internal function with predictable run-time; hence doesn't affect interrupt lock */
    CanNm_CopyBuffer(UserDataPtr,TxBufferPtr,ConfigPtr_pcs->UserDataLength_u8);
#endif

#if (CANNM_EIRACALC_ENABLED != STD_OFF)
    {
        P2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) data_pu8;
        P2CONST(uint8, AUTOMATIC, CANNM_APPL_CONST)  PnFilterMask_pcu8;
        uint8 index;
        /* Index of the User bytes in Tx buffer */
        VAR(uint8, AUTOMATIC) PNDataOffset;

        PNDataOffset  = CANNM_PN_INFO_OFFSET - (ConfigPtr_pcs->PduLength_u8 - ConfigPtr_pcs->UserDataLength_u8);
        data_pu8 = &PduInfo_s.SduDataPtr[PNDataOffset];
        PnFilterMask_pcu8 = CanNm_GlobalConfigData_pcs->PnFilterMask_pcu8;
        /* EIRA should not be calculated when
         * 1. The corresponding channel has configured CanNmPNEnabled to FALSE
         * 2. The received message has no PNI bit set in the CBV  */
        if (CANNM_GetPnEnabledStatus(ConfigPtr_pcs))
        {

            for (index = 0;index < CANNM_PN_INFOLENGTH;index++)
            {
                //Check if any PN , which is relevant for ECU, is requested
                if (data_pu8[index] & PnFilterMask_pcu8[index])
                {
                    CanNM_EIRACurrentStatus_au8[index] = CanNM_EIRACurrentStatus_au8[index] | data_pu8[index];
                }
            }
        }
    }
#endif

    /* Leave Critical Section */
    SchM_Exit_CanNm_UpdateTxPduDataNoNest();

}


/**
 * @ingroup CANNM_INL_H
 *
 *  This inline function copies data from SrcPtr to DestPtr.   \n
 *
 *  @param    SrcPtr - pointer to source buffer        \n
 *  @param    DestPtr - pointer to destination buffer                     \n
 *  @param   Len - number of bytes to be copied               \n
 *
 *  @return None \n
 */

LOCAL_INLINE void CanNm_CopyBuffer(
        P2CONST(uint8, AUTOMATIC, CANNM_APPL_DATA) SrcPtr,
        P2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) DestPtr,
        uint8 Len
)
{
    uint8_least Index_ui;

    for(Index_ui = 0; Index_ui < Len; Index_ui++)
    {
        *DestPtr = *SrcPtr;
        SrcPtr++;
        DestPtr++;
    }
}

#endif /* CANNM_INL_H */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782244;CSCRM00881944;CSCRM00881975;CSCRM00882019;CSCRM00893937;CSCRM0
*   0902183;CSCRM00938201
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
* AR40.14.1.0; 0     06.08.2014 BSH4KOR
*   CSCRM00687706	[CanNm AR40] : Support of Repeat Message Request Bit shall be 
*   statically configurable with use of CANNM_NODE_DETECTION_ENABLED switch
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00677301	[CanNm Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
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
* AR40.6.0.0; 1     29.12.2012 VHE4KOR
*   CSCRM00470387:The aggregated state of the external requested PNs is called 
*   External Requests
*   Aggregated (ERA)
* 
* AR40.6.0.0; 0     26.12.2012 KNA1COB
*   for AWB 1.6.0 templates are updated.
*   Comments updated in all files.
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:CanNm_Inl$
**********************************************************************************************************************
</BASDKey>*/
