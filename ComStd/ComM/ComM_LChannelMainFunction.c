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
* $Namespace_:\Comp\ComM$
* $Class_____:C$
* $Name______:ComM_LChannelMainFunction$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "ComM_Priv.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

LOCAL_INLINE FUNC( void, COMM_CODE) ComM_LAlignBusSm(
                                                     P2VAR(ComM_ChannelVarType, AUTOMATIC,COMM_APPL_DATA),
                                                     P2CONST(ComM_ChannelType,AUTOMATIC,COMM_APPL_CONST)
                                                    );

/* ComM_LChannelMainFunction */
/**************************************************************************************
 * Function name    : ComM_LChannelMainFunction
 * Syntax           : ComM_LChannelMainFunction
 *                    (
 *                    VAR(NetworkHandleType,AUTOMATIC) ChannelIndex
 *                    )
 * Description      : channel main function
 * Parameters       : ChannelIndex
 * Return value     : void
 **************************************************************************************/
#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"
FUNC( void, COMM_CODE) ComM_LChannelMainFunction
                                                (
                                                    VAR(NetworkHandleType,AUTOMATIC) ChannelIndex
                                                )
{
    /*Local variable declaration */

    VAR(ComM_StateType,AUTOMATIC)  channelState_e;
    VAR(ComM_StateType,AUTOMATIC) previousstate_e;
    VAR(ComM_ModeType,AUTOMATIC) channelMode_e;
    VAR(ComM_ModeType,AUTOMATIC) busSmMode_e;
    P2CONST(ComM_BusSmApiType,AUTOMATIC,COMM_APPL_CONST) FuncPtr;
    P2VAR(ComM_ChannelVarType, AUTOMATIC, COMM_APPL_DATA) channelRamPtr_ps;
    P2CONST(ComM_ChannelType,AUTOMATIC,COMM_APPL_CONST) channelConfigPtr_pcs;
    uint8 busSmChannelId_u8;
    uint8 numStateChanges_u8;
    boolean entryToState_b;
    boolean entryToMode_b;
    boolean userRequestState_b;
    boolean diagnosticRequestState_b;
    boolean activeRequest_b;
    boolean passiveRequest_b;
    #if(COMM_PNC_ENABLED != STD_OFF)
    boolean pncRequestState_b;
    #endif

    Std_ReturnType RetValue;
    ComM_NMVariantType comMNmVariant;
    #if(COMM_INHIBITION_ENABLED)
	P2VAR(ComM_GlobalVarType, AUTOMATIC, COMM_APPL_DATA) globalRamPtr_ps;
    #endif

    /* Initialization section */
    entryToState_b = FALSE;
    entryToMode_b = FALSE;
    numStateChanges_u8 = C_ZERO;
    #if(COMM_PNC_ENABLED != STD_OFF)
    pncRequestState_b = FALSE;
    #endif

    RetValue = E_OK;

    channelRamPtr_ps = &ComM_ChannelStruct[ChannelIndex];
    channelConfigPtr_pcs = &ComM_ChanelList[ChannelIndex];

    #if(COMM_INHIBITION_ENABLED)
    globalRamPtr_ps = &ComM_GlobalStruct;
    #endif
    /* DET Check for ComM initialization */
    #if (COMM_DEV_ERROR_DETECT == STD_ON)
    if (ComM_GlobalStruct.ComM_InitStatus != COMM_INIT)
    {
        /* Report DET with ComM not initialized status*/
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_MAINFNC_APIID,COMM_E_NOT_INITED);
        return;
    }
    #endif
    /* COMM_DEV_ERROR_DETECT */

    /***************************SNAP SHOT OF EVENTS STARTS********************************/

    /* Evaluate if User request is present or not */
    userRequestState_b = ((channelRamPtr_ps->UserRequestCtr_u8) > C_ZERO);
    /* If inhibition is active, then depending on inhibition type and channel state,
     * reevaluate userRequestState_b */
    #if(COMM_PREVENT_WAKEUP_ENABLED != STD_OFF)
    /* Ignore user request, if
     * 1. wake up inhibition is enabled in ECU group classification,
     * 2. Wake up inhibition is requested for channel, and
     * 3. channel is in NO COMMUNICATION or SILENT_COMMUNICATION mode */
    if((COMM_GET_PREVENT_WAKEUP((globalRamPtr_ps->ComM_EcuGroupClassification_u8))) &&
       (COMM_GET_PREVENT_WAKEUP((channelRamPtr_ps->InhibitionReqStatus_u8))) &&
       ((channelRamPtr_ps->ChannelMode_u8 == COMM_NO_COMMUNICATION)|| (channelRamPtr_ps->ChannelMode_u8 == COMM_SILENT_COMMUNICATION)))
    {
        userRequestState_b = FALSE;
    }
    #endif
    #if(COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)
    /* Ignore user request if
     * 1. limit to no com is enabled in ECU group classification
     * 2. limit to no com is requested for the channel
     * irrespective of the channel state,
     * so as to ensure that the channel goes to NO_COMMUNICATION mode */
    if((COMM_GET_LIMIT_TO_NO_COM((globalRamPtr_ps->ComM_EcuGroupClassification_u8))) &&
            (COMM_GET_LIMIT_TO_NO_COM((channelRamPtr_ps->InhibitionReqStatus_u8))))
    {
        userRequestState_b = FALSE;
    }

    #endif

    /* Get the status of diagnostics request(DCM) */
    diagnosticRequestState_b = channelRamPtr_ps->DiagnosticRequestState_b;

    /* Requests from Nm and EcuM are considered as Passive requests */
    /* Passive request status is evaluated here */
    passiveRequest_b = ((channelRamPtr_ps->PassiveRequestState_u8) > C_ZERO);

    #if(COMM_PNC_ENABLED != STD_OFF)
    pncRequestState_b = (channelRamPtr_ps->PncRequestCtr_u8 > C_ZERO);

    /* Request from User and DCM are considered as Active requests
     * Active request status is evaluated here */
    activeRequest_b = (userRequestState_b || diagnosticRequestState_b || pncRequestState_b);

    #else
    activeRequest_b = (userRequestState_b || diagnosticRequestState_b);
    #endif


    /* Snap shot of all requests till the execution of this main function ends here.
     * Any change in the requests beyond this point will be processed in the next main function*/
    /*******************************SNAP SHOT OF EVENTS ENDS***********************************/

    /* Reading the status from channel RAM structure */

    channelState_e = channelRamPtr_ps->ChannelState_e ;

    channelMode_e = channelRamPtr_ps->ChannelMode_u8 ;


    busSmMode_e = channelRamPtr_ps->BusSmMode_u8;

    previousstate_e = channelState_e;

    /* Reading the status from channel configuration structure */

    comMNmVariant = channelConfigPtr_pcs->ComMNmVariant_e;

    busSmChannelId_u8 = channelConfigPtr_pcs->BusSMChannelId_u8 ;

    // Initialize the BusSm function pointer table
    FuncPtr = &ComM_BusSmApi[channelConfigPtr_pcs->BusType_e];

    /*********************************************STATE MACHINE STARTS HERE********************************************/
    /* Channel State machine handling considering only the snap shot of requests */
    /* All the possible state changes are done in this loop*/
    do
    {
        switch (channelMode_e)
        {
            case COMM_NO_COMMUNICATION:
            {
                /* Entry to Mode COMM_NO_COMMUNICATION*/
                if (entryToMode_b)
                {
                    /* Clear the entry flag */
                    entryToMode_b = FALSE;

                    /* RequestBusSm for No_Communication depending on Bus type*/
                    RetValue = (*FuncPtr->BusSm_RequestComMode)(busSmChannelId_u8,COMM_NO_COMMUNICATION);

                    #if (COMM_DEV_ERROR_DETECT == STD_ON)
                    if(RetValue == E_NOT_OK)
                    {
                        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_MAINFNC_APIID,COMM_E_ERROR_IN_PROV_SERVICE);
                    }
                    #else
					(void)(RetValue);
                    #endif
                    /* If Nm variant is FULL, Call Nm_NetworkRelease */
                    #if (COMM_NM_SUPPORT != STD_OFF)
                    if (comMNmVariant == FULL)
                    {
                        Nm_NetworkRelease(ChannelIndex);
                    }
                    #endif

                }
                /* Cyclic part of mode COMM_NO_COMMUNICATION */
                else
                {
                    // POLL and RETRY mechanism : Call internal busSm function
                    ComM_LAlignBusSm(channelRamPtr_ps,channelConfigPtr_pcs);
                }
                switch (channelState_e)
                {
                    case COMM_NO_COM_NO_PENDING_REQUEST:
                    {
                        /* Entry to state COMM_NO_COM_NO_PENDING_REQUEST */
                        if (entryToState_b)
                        {
                            /* HALT STATE : entryToState_b is not evaluated here */
                            /* Clear the entry flag */
                            entryToState_b = FALSE;

                        }
                        /* Cyclic part of state COMM_NO_COM_NO_PENDING_REQUEST */
                        else
                        {
                            /* entryToState_b evaluation is done here ie.,only after
                             * COMM_NO_COM_NO_PENDING_REQUEST state is retained for one main function */

                            /* Evaluate if any request (Active or Passive) is present*/
                            if (activeRequest_b || passiveRequest_b)
                            {
                                entryToState_b = TRUE ;
                                channelState_e = COMM_NO_COM_REQUEST_PENDING;
                            }
                            else
                            {
                                /* State change is not possible, as there is no request.
                                 * Channel continues to be in COMM_NO_COM_NO_PENDING_REQUEST state */
                            }
                        }
                        /* Exit of state COMM_NO_COM_NO_PENDING_REQUEST*/
                        if(entryToState_b)
                        {
                            SchM_Enter_ComM_ChannelNoNest();
                            previousstate_e = channelRamPtr_ps->ChannelState_e;
                            /* Update the channel state to the global structure*/
                            channelRamPtr_ps->ChannelState_e = channelState_e;
                            /* Mode change not possible here */
                            SchM_Exit_ComM_ChannelNoNest();
                        }
                    }
                    break;

                    case COMM_NO_COM_REQUEST_PENDING:
                    {
                        /* Entry to state COMM_NO_COM_REQUEST_PENDING */
                        if (entryToState_b)
                        {
                            /*  Clear the entry flag */
                            entryToState_b = FALSE;

		            		/*Evaluate Communication allowed flag and decide if state change is possible */
		            		if (channelRamPtr_ps->CommunicationAllowed_b)
		            		{
		            			/* Communication Allowed is set, so proceed to COMM_FULL_COM_NETWORK_REQUESTED */
		            			/* As transition from COMM_NO_COM_REQUEST_PENDING to COMM_FULL_COM_NETWORK_REQUESTED
		            			 *  is a mode change, set the flag */
		            			entryToState_b = TRUE;
		            			entryToMode_b = TRUE;
		            			channelState_e = COMM_FULL_COM_NETWORK_REQUESTED;
		            			channelMode_e = COMM_FULL_COMMUNICATION;
		            		}
		            	}
		            	/* Cyclic part of state COMM_NO_COM_REQUEST_PENDING */
		            	else
		            	{
		            		/*Check if request for Full_Communication (active or passive request) still exists */
		            		if (activeRequest_b || passiveRequest_b)
		            		{
		                		if (channelRamPtr_ps->CommunicationAllowed_b)
		                		{
		                			/* Request for Full_Com is still present and CommunicationAllowed is also set,
		                			 * so proceed to COMM_FULL_COM_NETWORK_REQUESTED state*/
		                			entryToState_b = TRUE;
		                			entryToMode_b = TRUE;
		                			channelState_e = COMM_FULL_COM_NETWORK_REQUESTED;
		                			channelMode_e = COMM_FULL_COMMUNICATION;
		                		}
		                		else
		                		{
		                			/* Wait for communication allowed to be set to True */
		                		}
		            		}
		            		else
		            		{
		            			entryToState_b = TRUE;
		            			channelState_e = COMM_NO_COM_NO_PENDING_REQUEST;
		            		}
		            	}
						/* Exit of state COMM_NO_COM_REQUEST_PENDING*/
		            	if(entryToState_b)
						{
		            		SchM_Enter_ComM_ChannelNoNest();
		            		previousstate_e = channelRamPtr_ps->ChannelState_e;
						    /* Update the channel state to the global structure*/
						    channelRamPtr_ps->ChannelState_e = channelState_e;
						    // If there is a mode change possible to COMM_FULL_COMMUNICATION, then clear the respective flags
						    if(entryToMode_b)
						    {
                                channelRamPtr_ps->ChannelMode_u8 = channelMode_e;
                                /*As Passive requests are already processed, clear the flags */
                                channelRamPtr_ps->PassiveRequestState_u8 = C_ZERO;
                            }
                            SchM_Exit_ComM_ChannelNoNest();
                        }
                    }
                    break;

                    default:
                    break;
                }
            }
            break;

            case COMM_FULL_COMMUNICATION:
            {
                /* Entry to Mode COMM_FULL_COMMUNICATION*/
                if (entryToMode_b)
                {
                    /* Clear the entry flag */
                    entryToMode_b = FALSE;
                    /* Request BusSm for No_Communication */
                    RetValue = (*FuncPtr->BusSm_RequestComMode)(busSmChannelId_u8,COMM_FULL_COMMUNICATION);

                    #if (COMM_DEV_ERROR_DETECT == STD_ON)
                    /* Report to DET if BusSM returns E_NOT_OK */
                    if(RetValue == E_NOT_OK)
                    {
                        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_MAINFNC_APIID,COMM_E_ERROR_IN_PROV_SERVICE);
                    }
                    #else
					(void)(RetValue);
                    #endif
                }
                /* Cyclic part of mode COMM_FULL_COMMUNICATION */
                else
                {
                    // POLL and RETRY mechanism : Call internal busSm function
                    ComM_LAlignBusSm(channelRamPtr_ps,channelConfigPtr_pcs);
                }

                /* Handling of the states in COMM_FULL_COMMUNICATION mode.
                 * All the state specific actions are performed here. */
                switch (channelState_e)
                {
                    /* check if the channel is in COMM_FULL_COM_NETWORK_REQUESTED or COMM_FULL_COM_READY_SLEEP state. */
                    case COMM_FULL_COM_NETWORK_REQUESTED:
                    {
                        boolean proceedToReadySleep = FALSE;
                        /* Entry to state COMM_FULL_COM_NETWORK_REQUESTED */
                        if (entryToState_b)
                        {
                            /*This is the first entry to this state, clear the first entry flag and perform
                             * actions to be done on first entry */
                            /* Clear the entry flag */
                            entryToState_b = FALSE;

                            /* Two blocks: if Nm is present -> Depending on request type (Active or Passive) and ComMNmVariant
                            (FULL or PASSIVE) either Network request has to be called or state change to ready sleep has to be done */
                            /* else -> For nmVariant Light and None,minimum full com duration timer has to be started */

                            #if(COMM_NM_SUPPORT != STD_OFF)
                            if ((comMNmVariant == FULL) || (comMNmVariant ==PASSIVE))
                            {
                                /* Network request has to be called only if there is an active request and ComMNmVariant is FULL */
                                /* If ComMNmVariant is PASSIVE, then irrespective of active request or Passive request,
                                 * state has to be changed to ready sleep*/
                                if((comMNmVariant == FULL) && activeRequest_b)
                                {
                                    /* Active request is present, hence request network */
                                    Nm_NetworkRequest(ChannelIndex);
                                    #if(COMM_PNC_ENABLED != STD_OFF)
                                    /* TODO : Document why Lock is not required here */
                                    channelRamPtr_ps ->NmNetworkRequestStatus_b = FALSE;
                                    #endif
                                }
                                else
                                {
                                    /* Evaluate if the request is passive or the Nm variant is passive.
                                     * If so, proceed directly to Ready sleep as there is not active request present */
                                    proceedToReadySleep = TRUE;
                                }
                            }
                            else
                            #endif
                            {
                                /*Start MinFullComDuration timer*/
                                (channelRamPtr_ps->MinFullComTimeoutCtr_u16) = (channelConfigPtr_pcs->TMinFullComModeDuration_u16) ;
                            }
                        }
                        /* Cyclic part of state COMM_FULL_COM_NETWORK_REQUESTED */
                        else
                        {
                            switch (comMNmVariant)
                            {

                            /* If ComM Nm variant PASSIVE, control never comes to cyclic part of COMM_FULL_COM_NETWORK_REQUESTED
                             * state.State immediately changes to Ready sleep state from entry of COMM_FULL_COM_NETWORK_REQUESTED
                             * state
                             */
                                #if(COMM_NM_SUPPORT != STD_OFF)
                                case (FULL):
                                {
                                    /* If bus sleep indication has occurred, proceed to COMM_NO_COM_NO_PENDING_REQUEST state */
                                    if(channelRamPtr_ps->NmBusSleepIndicationStatus_b)
                                    {
                                        entryToState_b = TRUE;
                                        entryToMode_b = TRUE;
                                        channelState_e = COMM_NO_COM_NO_PENDING_REQUEST;
                                        channelMode_e = COMM_NO_COMMUNICATION;
                                    }
                                    else if(activeRequest_b)
                                    {
                                        #if(COMM_PNC_ENABLED != STD_OFF)
                                        if(channelRamPtr_ps->NmNetworkRequestStatus_b)
                                        {
                                            Nm_NetworkRequest(ChannelIndex);

                                            /* TODO : Document why Lock is not required here */
                                            channelRamPtr_ps ->NmNetworkRequestStatus_b = FALSE;
                                        }
                                        #endif
                                        /* Remain in COMM_FULL_COM_NETWORK_REQUESTED state as long as active request is present */
                                    }
                                    else
                                    {
                                        /* As there is no active request, proceed to Ready sleep state */
                                        proceedToReadySleep = TRUE;
                                    }
                                }
                                break;
                                #endif
                                case LIGHT:
                                case NONE :
                                {
                                    if((channelRamPtr_ps->MinFullComTimeoutCtr_u16) != 0)
                                    {
                                        /* Decrement Minimum full com duration timer */
                                        -- (channelRamPtr_ps->MinFullComTimeoutCtr_u16) ;
                                    }
                                    if((channelRamPtr_ps->MinFullComTimeoutCtr_u16) == 0)
                                    {
                                        if(activeRequest_b)
                                        {
                                            /* Even though timer expired,as there is active request,COMM_FULL_COM_NETWORK_REQUESTED
                                             * state has to be retained  */
                                        }
                                        else
                                        {
                                            /* Timer expired and there is no active request, so proceed to Ready sleep state */
                                            proceedToReadySleep = TRUE;
                                        }
                                    }
                                }
                                break;
                                default :
                                break;
                            }
                        }
                        if(proceedToReadySleep)
                        {
                            /*proceedToReadySleep is set, so update the state */
                            entryToState_b = TRUE;
                            channelState_e = COMM_FULL_COM_READY_SLEEP;
                        }

                        /* Exit of state COMM_FULL_COM_NETWORK_REQUESTED*/
                        if(entryToState_b)
                        {
                            SchM_Enter_ComM_ChannelNoNest();
                            previousstate_e = channelRamPtr_ps->ChannelState_e;
                            channelRamPtr_ps->ChannelState_e = channelState_e;
                            if(entryToMode_b)
                            {
                                channelRamPtr_ps->ChannelMode_u8 = channelMode_e;
                                #if(COMM_NM_SUPPORT != STD_OFF)
                                channelRamPtr_ps->NmBusSleepIndicationStatus_b = FALSE ;
                                #endif
                            }
                            SchM_Exit_ComM_ChannelNoNest();
                        }
                    }
                    break;

                    case COMM_FULL_COM_READY_SLEEP:
                    {
                        boolean proceedToNoComNoPending = FALSE;

                        /* Entry to state COMM_FULL_COM_READY_SLEEP */
                        if (entryToState_b)
                        {
                            /* Clear the entry flag */
                            entryToState_b = FALSE;

                            if(previousstate_e == COMM_FULL_COM_NETWORK_REQUESTED)
                            {
                                switch(comMNmVariant)
                                {
                                #if(COMM_NM_SUPPORT != STD_OFF)
                                /* Entry to ready sleep state from Network Requested and from Silent Communication has to be differentiated
                                 * On Entry to Ready sleep from Network requested, Nm api's needs to be called if Nm is present
                                 * but on entry to Ready sleep from Silent Com, No Nm api's needs to be called, as silent com ->
                                 * Ready sleep is only triggered by Nm (Nm_NetworkMode) */
                                case FULL :
                                {
                                    /* Check if Network request was already called, If so, network released has to be called
                                    Otherwise, PassiveStartUp has to be called */

                                    /* Whether NetworkRequested was called or not is determined by using numStateChanges_u8
                                     * If NetworkRequested was called, state change from Network requested to ready sleep doesn't
                                     * happen immediately. If it was not called, it happens immediately and hence the numStateChanges_u8
                                     * will be >= 2*/
                                    if(numStateChanges_u8 >=2)
                                    {
                                        /* As the entry is because of Passive request, call Nm_PassiveStartUp() */
                                        Nm_PassiveStartUp(ChannelIndex);
                                    }
                                    else
                                    {
                                        /* As NetworkRequest was already called, call Nm_NetworkRelease() */
                                        Nm_NetworkRelease(ChannelIndex);
                                    }
                                }
                                break;
                                case PASSIVE :
                                {
                                    /* As Nm variant is passive, always Nm_PassiveStartUp() has to be called */
                                    Nm_PassiveStartUp(ChannelIndex);

                                }
                                break;
                                #endif
                                /* For other Nm variants (Light and None), silent Com state doesn't exist and
                                 * hence entry need not be differentiated*/
                                case LIGHT:
                                {
                                    /* Start NmLightTimeOut timer */
                                    channelRamPtr_ps->LightTimeoutCtr_u32 = channelConfigPtr_pcs->NmLightTimeout_u32;
                                    /* Check if NmLightTimeOut timer expired;*/
                                    if(channelRamPtr_ps->LightTimeoutCtr_u32 == 0)
                                    {
                                        /* As NmLightTimeOut timer has expired,change to COMM_NO_COM_NO_PENDING_REQUEST state */
                                        proceedToNoComNoPending = TRUE;
                                    }
                                }
                                break;
                                case NONE:
                                {
                                    if(channelConfigPtr_pcs->BusType_e == COMM_BUS_TYPE_INTERNAL)
                                    {
                                        /* For bus type internal, immediate transition to COMM_NO_COM_NO_PENDING_REQUEST state */
                                        proceedToNoComNoPending = TRUE;
                                    }
                                    else
                                    {
                                        /*For Bus types other than internal,if NM variant is NONE channel will remain in Ready sleep state.
                                         * It goes to No Com state only on power off */
                                    }
                                }
                                break;
                                default:
                                break;
                                }
                            }
                        }
                        /* Cyclic part of state COMM_FULL_COM_READY_SLEEP */
                        else
                        {
                            #if(COMM_NM_SUPPORT != STD_OFF)
                            /* For nmVariant FULL or PASSIVE, priority of requests is
                             *             1. Bus sleep indication
                             *             2. Active request
                             *             3. Prepare bus sleep indication
                             * Process these requests according to above priority */
                            if ((comMNmVariant == FULL) || (comMNmVariant == PASSIVE))
                            {
                                if (channelRamPtr_ps->NmBusSleepIndicationStatus_b)
                                {
                                    proceedToNoComNoPending = TRUE;
                                }
                                else if((comMNmVariant == FULL) && (activeRequest_b))
                                {
                                    /* For nmVariant Passive, active request will not affect the state,
                                     * channel continues in Ready sleep state
                                     * */
                                    entryToState_b = TRUE;
                                    channelState_e = COMM_FULL_COM_NETWORK_REQUESTED;
                                }
                                else if (channelRamPtr_ps->NmPrepareBusSleepIndicationStatus_b)
                                {
                                    entryToState_b = TRUE;
                                    entryToMode_b = TRUE;
                                    channelState_e = COMM_SILENT_COM;
                                    channelMode_e = COMM_SILENT_COMMUNICATION;
                                }
                                else
                                {
                                    /* Do nothing */
                                }
                            }
                            else
                            #endif
                                /* For nmVariant Light, priority of requests is
                                 *             1. Active request
                                 *             2. Expire of LightTimeOutTimer
                                 * These requests are processed according to above priority*/
                                if (comMNmVariant == LIGHT)
                                {
                                    if(activeRequest_b)
                                    {
                                        entryToState_b = TRUE;
                                        channelState_e = COMM_FULL_COM_NETWORK_REQUESTED;
                                    }
                                    else
                                    {
                                        if(channelRamPtr_ps->LightTimeoutCtr_u32 != 0)
                                        {
                                            --channelRamPtr_ps->LightTimeoutCtr_u32;
                                            if(channelRamPtr_ps->LightTimeoutCtr_u32 == 0)
                                            {
                                                proceedToNoComNoPending = TRUE;
                                            }
                                            else
                                            {
                                                /* Wait till Light time out time expires */
                                            }
                                        }
                                    }
                                }
                                else
                                {
                                    /*If Nm variant is None, nothing needs to be done in "continuous" state of
                                     * COMM_FULL_COM_READY_SLEEP state */
                                }
                        }
                        if (proceedToNoComNoPending)
                        {
                            entryToState_b = TRUE;
                            entryToMode_b = TRUE;
                            channelState_e = COMM_NO_COM_NO_PENDING_REQUEST;
                            channelMode_e = COMM_NO_COMMUNICATION;
                        }

                        /* Exit of state COMM_FULL_COM_READY_SLEEP*/
                        if(entryToState_b)
                        {
                            SchM_Enter_ComM_ChannelNoNest();
                            previousstate_e = channelRamPtr_ps->ChannelState_e;
                            channelRamPtr_ps->ChannelState_e = channelState_e;
                            // Since the flag NmPrepareBusSleepIndicationStatus can be set in COMM_FULL_COM_READY_SLEEP, clear as the state is exited
                            #if(COMM_NM_SUPPORT != STD_OFF)
                            channelRamPtr_ps->NmPrepareBusSleepIndicationStatus_b = FALSE ;
                            #endif
                            if(entryToMode_b)
                            {
                                channelRamPtr_ps->ChannelMode_u8 = channelMode_e;
                                #if(COMM_NM_SUPPORT != STD_OFF)
                                channelRamPtr_ps->NmBusSleepIndicationStatus_b = FALSE ;
                                #endif
                            }
                            SchM_Exit_ComM_ChannelNoNest();
                        }
                    }
                    break;

                    default:
                    break;
                }
            }
            break;

            #if (COMM_NM_SUPPORT != STD_OFF)
            case COMM_SILENT_COMMUNICATION:
            {
                /* Entry to mode COMM_SILENT_COMMUNICATION */
                if (entryToMode_b)
                {
                    /* Clear the entry flag */
                    entryToMode_b = FALSE;

                    /* Request BusSm for COMM_SILENT_COMMUNICATION */
                    RetValue = (*FuncPtr->BusSm_RequestComMode)(busSmChannelId_u8,COMM_SILENT_COMMUNICATION);

                    #if (COMM_DEV_ERROR_DETECT == STD_ON)
                    /* Report to DET if BusSM returns E_NOT_OK */
                    if(RetValue == E_NOT_OK)
                    {
                        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_MAINFNC_APIID,COMM_E_ERROR_IN_PROV_SERVICE);
                    }
                    #else
					(void)(RetValue);
                    #endif
                }
                /* Cyclic part of COMM_SILENT_COMMUNICATION mode*/
                else
                {
                    // POLL and RETRY mechanism : Call internal busSm function
                    ComM_LAlignBusSm(channelRamPtr_ps,channelConfigPtr_pcs);
                }
                switch (channelState_e)
                {
                    case COMM_SILENT_COM:
                    {
                        /* Entry to state COMM_SILENT_COM */
                        if (entryToState_b)
                        {
                            /* HALT STATE : entryToState_b is not evaluated here */
                            /* Clear the entry flag */
                            entryToState_b = FALSE;
                        }
                        /* Cyclic part of COMM_SILENT_COM mode*/
                        else
                        {
                            /*Priority for comMNmVariant "FULL"
                             *             1. BusSleepIndication
                             *             2. Active request
                             *             3. Network Mode indication */

                            /*Priority for comMNmVariant "PASSIVE"
                             *             1. BusSleepIndication
                             *             2. Network Mode indication */
                            if(channelRamPtr_ps->NmBusSleepIndicationStatus_b)
                            {
                                entryToState_b = TRUE;
                                entryToMode_b = TRUE;
                                channelState_e = COMM_NO_COM_NO_PENDING_REQUEST;
                                channelMode_e = COMM_NO_COMMUNICATION;
                            }
                            /* Active request in Silent com state is handled only in case of comMNmVariant "FULL".
                             * For comMNmVariant "PASSIVE", active request is ignored, as network cannot be requested actively
                             * for a passive channel*/
                            else if ((comMNmVariant == FULL) && (activeRequest_b))
                            {
                                entryToState_b = TRUE;
                                entryToMode_b = TRUE;
                                channelState_e = COMM_FULL_COM_NETWORK_REQUESTED;
                                channelMode_e = COMM_FULL_COMMUNICATION;
                            }
                            else if ((channelRamPtr_ps->NmNetworkModeStatus_b))
                            {
                                entryToState_b = TRUE;
                                entryToMode_b = TRUE;
                                channelState_e = COMM_FULL_COM_READY_SLEEP;
                                channelMode_e = COMM_FULL_COMMUNICATION;
                            }
                            else
                            {
                                /* Continue in Silent Communication state as there is no new request */
                            }
                        }
                        /* Exit of state COMM_SILENT_COM*/
                        if(entryToState_b)
                        {
                            SchM_Enter_ComM_ChannelNoNest();
                            previousstate_e = channelRamPtr_ps->ChannelState_e;
                            channelRamPtr_ps->ChannelState_e = channelState_e;
                            channelRamPtr_ps->ChannelMode_u8 = channelMode_e;
                            #if(COMM_NM_SUPPORT != STD_OFF)
                            channelRamPtr_ps->NmNetworkModeStatus_b = FALSE;
                            channelRamPtr_ps->NmBusSleepIndicationStatus_b = FALSE;
                            #endif
                            SchM_Exit_ComM_ChannelNoNest();
                        }
                    }
                    break;
                    default:
                    break;
                }
            }
            break;
            #endif

            default:
            break;
        }

		numStateChanges_u8++;

    } while (entryToState_b);

    /*********************************************STATE MACHINE ENDS HERE*********************************************/

    /* If there is a change in BusSm mode,
     * 1. Notify the change in the mode to BSWM and DCM
     * 2. Reevaluate channel state counters for all users of the channel
     * 3. Evaluate if there is a change in leastBusSmMode for any user and
     * if there is a change, notify it to RTE
     */

    /* busSmMode_e contains the mode of BusSm on entry to state machine and
     * channelRamPtr_ps->BusSmMode_u8 contains latest BusSm mode on exit of state machine */

    if(busSmMode_e != channelRamPtr_ps->BusSmMode_u8)
    {

        /* Notify the change to BswM,DCM (per channel) */
        ComM_LNotifyChannelMode(ChannelIndex);

        /* Reevaluate counters for all users of channel and notify the change in least com mode to RTE*/
        ComM_LUpdateChannelModes(ChannelIndex,busSmMode_e,channelRamPtr_ps->BusSmMode_u8);

    }

    return;
}


/* ComM_LBusSm */
/**************************************************************************************
 * Function name    : ComM_LAlignBusSm
 * Syntax           : ComM_LAlignBusSm
 *                    (
 *                     VAR(NetworkHandleType,AUTOMATIC) ChannelIndex
 *                    )
 * Description      : Internal function to request <Bus>Sm
 * Parameters       : ChannelIndex : Channel Id
 * Return value     : void
 **************************************************************************************/

LOCAL_INLINE FUNC( void, COMM_CODE) ComM_LAlignBusSm(
                                                     P2VAR(ComM_ChannelVarType, AUTOMATIC,COMM_APPL_DATA) channelRamPtr_ps,
                                                     P2CONST(ComM_ChannelType,AUTOMATIC,COMM_APPL_CONST) channelConfigPtr_pcs
                                                    )
{


    P2CONST(ComM_BusSmApiType,AUTOMATIC,COMM_APPL_CONST) FuncPtr;

    uint8 busSmChannelId_u8;

    VAR(ComM_ModeType,AUTOMATIC) channelMode_e;
    VAR(ComM_ModeType,AUTOMATIC) busSmMode_e;

    Std_ReturnType RetValue;


    busSmChannelId_u8 = channelConfigPtr_pcs->BusSMChannelId_u8;
    channelMode_e = channelRamPtr_ps->ChannelMode_u8;

    // Initialize the BusSm function pointer table
    FuncPtr = &ComM_BusSmApi[channelConfigPtr_pcs->BusType_e];

    /* POLL and RETRY mechanism : If BusSm is not in the same mode as requested, request again */

    // POLLING
    RetValue = (*FuncPtr->BusSm_GetCurrentComMode)(busSmChannelId_u8,&busSmMode_e);

    // RETRY
    if(busSmMode_e != channelMode_e)
    {
        /* Request BusSm as per the channel mode */
        RetValue = (*FuncPtr->BusSm_RequestComMode)(busSmChannelId_u8,channelMode_e);

        #if (COMM_DEV_ERROR_DETECT == STD_ON)
        /* Report to DET if BusSM returns E_NOT_OK */
        if(RetValue == E_NOT_OK)
        {
            Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_MAINFNC_APIID,COMM_E_ERROR_IN_PROV_SERVICE);
        }
        #endif
    }
    (void)(RetValue);

    // Update the latest busSm mode to the global variable
    channelRamPtr_ps->BusSmMode_u8 = busSmMode_e ;

}



/* ComM_NotifyChannelMode */
/**************************************************************************************
 * Function name    : ComM_LNotifyChannelMode
 * Syntax           : ComM_LNotifyChannelMode
 *                    (
 *                     VAR(NetworkHandleType,AUTOMATIC) ChannelIndex
 *                    )
 * Description      : Internal function to notify change in the channel mode to DCM and BSWM
 * Parameters       : ChannelIndex : Channel Id
 * Return value     : void
 **************************************************************************************/

FUNC(void, COMM_CODE) ComM_LNotifyChannelMode(VAR(NetworkHandleType,AUTOMATIC) ChannelIndex)
{

    /* Local variable declaration */

    P2VAR(ComM_ChannelVarType, AUTOMATIC, COMM_APPL_DATA) channelRamPtr_ps;
    VAR(ComM_ModeType,AUTOMATIC) channelMode_e;

    channelRamPtr_ps = &ComM_ChannelStruct[ChannelIndex];

    channelMode_e = channelRamPtr_ps->ChannelMode_u8;

    // Notify BswM and DCM regarding Mode change
    BswM_ComM_CurrentMode(ChannelIndex,channelMode_e);

    #if (COMM_DCM_SUPPORT == STD_ON)

    // Depending on the channel mode, call respective DCM function to notify the mode change

    switch(channelMode_e)
    {
        case COMM_NO_COMMUNICATION : Dcm_ComM_NoComModeEntered(ChannelIndex);
            break;
        case COMM_FULL_COMMUNICATION : Dcm_ComM_FullComModeEntered(ChannelIndex);
            break;
        case COMM_SILENT_COMMUNICATION : Dcm_ComM_SilentComModeEntered(ChannelIndex);
            break;
        default:
            break;
    }

    #endif
}

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     11.09.2015 BSH4KOR
*   CSCRM00707993	[ComM 40] :Bus wake up inhibition
* 
* AR40.18.0.0; 1     15.07.2015 BSH4KOR
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00783223;CSCRM00878615;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00824220;CSCRM00788949;CSCRM00835835;CSCRM00797954;CSCRM00823949;CSCRM0
*   0774569;CSCRM00797886;CSCRM00813329;CSCRM00793370
* 
* AR40.16.2.0; 0     13.03.2015 BSH4KOR
*   CSCRM00707991	[ComM 4.0] Pnc issue
*   CSCRM00754309	[ComM 4.0] PN Statemachine redesign
*   CSCRM00788987	[ComStd] [ComM] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
*   CSCRM00782942	[COM - COMM 40] serialization after preperae action
* 
* AR40.14.0.3; 0     11.03.2015 KHS4KOR
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
