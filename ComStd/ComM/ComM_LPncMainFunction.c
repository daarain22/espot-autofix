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
* $Name______:ComM_LPncMainFunction$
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

#if COMM_PNC_ENABLED != STD_OFF

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */




/* ComM_LPncMainFunction */
/**************************************************************************************
 * Function name    : ComM_LPncMainFunction
 * Syntax           : ComM_LPncMainFunction
 *                    (
 *                    VAR(NetworkHandleType,AUTOMATIC) PncIndex
 *                    )
 * Description      : Function which contains different states and happening in various stages.
 * Parameters       : PncIndex
 * Return value     : void
 **************************************************************************************/

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"
FUNC( void, COMM_CODE) ComM_LPncMainFunction
                                        (
                                            VAR(NetworkHandleType,AUTOMATIC) PncIndex
                                        )
{
    /* Local variable declaration */

    VAR(ComM_PncModeType,AUTOMATIC)  pncState_e;
    P2VAR(ComM_PncRamStructType, AUTOMATIC, COMM_APPL_DATA) pncRamPtr_ps;
    P2CONST(ComM_PncConfigStruct_t,AUTOMATIC,COMM_APPL_CONST) pncConfigPtr_pcs;
    VAR(ComM_PncModeType,AUTOMATIC)  previousPncState_e;
    P2CONST(ComM_ChannelType,AUTOMATIC,COMM_APPL_CONST) channelConfigPtr_pcs;

    boolean entryToState_b;
	boolean userRequestState_b;
    boolean activeRequestState_b;
    boolean passiveRequestState_b;
    boolean wakeupRequestState_b;

    boolean comSigVal_b;
    uint8 channelId_u8;
    uint8 loopCtr_u8;

    #if (COMM_PNC_GW_ENABLED != STD_OFF)
    boolean activeERAState_b;
    #endif

    #if(COMM_INHIBITION_ENABLED)
    P2VAR(ComM_GlobalVarType, AUTOMATIC, COMM_APPL_DATA) globalRamPtr_ps;
    #endif
    /* Initialization of locals */
    comSigVal_b = FALSE;
    entryToState_b = FALSE;
    pncRamPtr_ps = &ComM_PncRamStruct[PncIndex];
    pncConfigPtr_pcs = &ComM_PncList[PncIndex];

    #if(COMM_INHIBITION_ENABLED)
    globalRamPtr_ps = &ComM_GlobalStruct;
    #endif
    /***********************SNAPSHOT OF REQUESTS STARTS here*********************/
	/* Evaluate if user request is present */
	userRequestState_b = ((pncRamPtr_ps->UserRequestCnt_u8) > C_ZERO);

    /* If any of the inhibition is enabled, then user request has to be ignored depending on inhibition type and PNC state */

    #if(COMM_PREVENT_WAKEUP_ENABLED != STD_OFF)

    /* Ignore user request if,
     * 1. wake up inhibition is enabled in ECU group classification
     * 2. wakeup inhibition counter translated to this PNC is > C_ZERO and
     * 3. PNC is in No communication or prepare sleep state
	 (PNC prepare sleep state is identical to channel's Silent communication state) */
	if((COMM_GET_PREVENT_WAKEUP((globalRamPtr_ps->ComM_EcuGroupClassification_u8))) &&
	   ((pncRamPtr_ps->WakeUpInhibitionCtr_u16) > C_ZERO) &&
	   (((pncRamPtr_ps->PncState_e) == PNC_NO_COMMUNICATION) || ((pncRamPtr_ps->PncState_e) == PNC_PREPARE_SLEEP)))
	{
	    userRequestState_b = FALSE;
	}
    #endif
    #if(COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)

    /* Ignore user request if
     * 1. limit to no com is enabled in ECU group classification
     * 2. limit to no com counter translated to this PNC is > C_ZERO
     * irrespective of PNC state, so as to ensure that PNC as well as channel goes to no com*/

    if ((COMM_GET_LIMIT_TO_NO_COM((globalRamPtr_ps->ComM_EcuGroupClassification_u8))) &&
            (pncRamPtr_ps->LimitToNoComCtr_u16))
    {
        userRequestState_b = FALSE;
    }
    #endif
    #if (COMM_PNC_GW_ENABLED != STD_OFF)

    /* TODO : document why lock is not required and why this order,ActiveERACnt_u8 and ERACnt_u8 */

    /* Evaluate activeERAState_b, that is, either if user request is present or any active ERA == 1 */
	activeERAState_b = ((pncRamPtr_ps->ActiveERACnt_u8 > C_ZERO) || (userRequestState_b));

    /* Evaluate if channel is requested actively, that is, either by User or ERACnt > C_ZERO */
	activeRequestState_b = ((userRequestState_b)||((pncRamPtr_ps->ERACnt_u8) > C_ZERO));

    #else
    /* Evaluate activeERAState_b, that is, either if user request is present */
    activeRequestState_b = ((pncRamPtr_ps->UserRequestCnt_u8) > C_ZERO);
    #endif

    /* Evaluate passive request state of channel, ie., EIRACnt > C_ZERO */
    passiveRequestState_b = ((pncRamPtr_ps->EIRACnt_u8) > C_ZERO);

    #if (COMM_SYNCHRONOUS_WAKE_UP == STD_ON)
    /* Evaluate if Synchronous wake up is indicated on the channel */
    wakeupRequestState_b = pncRamPtr_ps->WakeUpStatus_b;
    #endif

    pncState_e = pncRamPtr_ps->PncState_e;

    previousPncState_e = pncState_e;

    /*************************SNAPSHOT OF REQUESTS ENDS here***********************/


    /***********************PNC state machine handling starts here****************/
    do
    {
        switch (pncState_e)
        {
            case PNC_NO_COMMUNICATION:
            {
                /* First entry to PNC_NO_COMMUNICATION state */
                /* On entry to this state,entryToState_b evaluation is not required
                 * as, if there is any request leading to any other state, then PNC_NO_COMMUNICATION
                 * state is not possible and control doesn't come here */
                if(entryToState_b)
                {
                    /* Clear the entry to state flag as it is processed */
                    entryToState_b = FALSE;

                    /* Notify BswM regarding state change */
                    BswM_ComM_CurrentPNCMode(PncIndex,PNC_NO_COMMUNICATION);
                }
                /* Cyclic part of PNC_NO_COMMUNICATION state */
                else
                {
                    /* Process the requests in PNC_NO_COMMUNICATION state as per below priority
                     * 1. Active request ((User request) or (any ERA == 1 if Gateway is enabled))
                     * 2. Passive request (External request from other ECU's through EIRA)
                     * 3. WakeUp indication, if synchronous wake up is enabled */

                    if(activeRequestState_b)
                    {
                        entryToState_b = TRUE;
                        pncState_e = PNC_REQUESTED;
                    }
                    else if (passiveRequestState_b)
                    {
                        entryToState_b = TRUE;
                        pncState_e = PNC_READY_SLEEP;
                    }
                    else if (wakeupRequestState_b)
                    {
                        entryToState_b = TRUE;
                        pncState_e = PNC_PREPARE_SLEEP;
                    }
                    else
                    {
                        /* PNC is not requested so,remain in PNC_NO_COMMUNICATION state */
                    }

                }
                /* Exit of PNC_NO_COMMUNICATION state */
                if(entryToState_b)
                {
                    #if (COMM_SYNCHRONOUS_WAKE_UP == STD_ON )
                    /* The lock is required only if wake up indication is enabled, as WakeUpStatus_b flag and PncState_e
                     * has to be updated consistently */
                    SchM_Enter_ComM_PNC1NoNest();
                    #endif
                    /* Evaluate previous state of PNC */
                    previousPncState_e = pncRamPtr_ps->PncState_e;
                    /* Update PN state to the RAM structure */
                    pncRamPtr_ps->PncState_e = pncState_e;
                    #if (COMM_SYNCHRONOUS_WAKE_UP == STD_ON )
                    /* Clear synchronous wake up as, if at all present,it is already processed */
                    pncRamPtr_ps->WakeUpStatus_b = FALSE;

                    SchM_Exit_ComM_PNC1NoNest();
                    #endif
                }
            }
            break;

            case PNC_REQUESTED:
            {
                /* First entry to PNC_REQUESTED state */
                if(entryToState_b)
                {
                    /* Clear the entry to state flag as it is processed */
                    entryToState_b = FALSE;

                    /* Notify BswM regarding state change */
                    BswM_ComM_CurrentPNCMode(PncIndex,PNC_REQUESTED);

                    /* Invoke PN to channel interface function, so as to REQUEST channel */
                    ComM_LPncToChannelInterface(PncIndex,PNC_REQUESTED,previousPncState_e);

                    /* Loop through all channels of this PN and depending on
                     * 1. Gateway enabled or disabled,
                     * 2. Gateway type and
                     * 3. the kind of request(active or passive),
                     * evaluate comSigVal_b for the channel  */

                    /* For a passively coordinated channel,comSigVal_b is set only if there is a user request or
                     * ERA of any actively coordinated channel is 1 */

                    for (loopCtr_u8=0; loopCtr_u8 < pncConfigPtr_pcs->NumChannels; loopCtr_u8++)
                    {
                        channelId_u8 = (pncConfigPtr_pcs->Channels[loopCtr_u8]);

                        channelConfigPtr_pcs = &ComM_ChanelList[channelId_u8];

                        if((channelConfigPtr_pcs->TxSigIdList_p[PncIndex])!= COMM_COMSIGNAL_INVALID_ID)
                        {
                            #if (COMM_PNC_GW_ENABLED != STD_OFF)
                            if ((channelConfigPtr_pcs->PncGwType == COMM_GATEWAY_TYPE_ACTIVE)||
                                    ((channelConfigPtr_pcs->PncGwType == COMM_GATEWAY_TYPE_PASSIVE)&&(activeERAState_b)))
                            {
                                comSigVal_b = TRUE;
                                Com_SendSignal(channelConfigPtr_pcs->TxSigIdList_p[PncIndex],&comSigVal_b);
                            }
                            else
                            {
                                comSigVal_b = FALSE;
                                Com_SendSignal(channelConfigPtr_pcs->TxSigIdList_p[PncIndex],&comSigVal_b);
                            }

                            /* Update the value of activeERAState_b to activeERAStateOld_b */
                            pncRamPtr_ps->ActiveERAStateOld_b = activeERAState_b;
                            #else
                            comSigVal_b = TRUE;
                            Com_SendSignal(channelConfigPtr_pcs->TxSigIdList_p[PncIndex],&comSigVal_b);
                            #endif
                        }
                    }
                }
                /* Cyclic part of PNC_REQUESTED state */
                else
                {
                    /* Continue in PNC_REQUESTED state till active request is present */
                    if(activeRequestState_b)
                    {
                        /* Remain in PNC_REQUESTED state as the PNC is being requested actively */
                        #if (COMM_PNC_GW_ENABLED != STD_OFF)

                        /* Transmit comSigVal_b for Passive channel only if the previously indicated value changes */
                        if(pncRamPtr_ps->ActiveERAStateOld_b != activeERAState_b)
                        {
                            for (loopCtr_u8=0; loopCtr_u8 < pncConfigPtr_pcs->NumChannels; loopCtr_u8++)
                            {
                                channelId_u8 = pncConfigPtr_pcs->Channels[loopCtr_u8];
                                channelConfigPtr_pcs = &ComM_ChanelList[channelId_u8];

                                if ((channelConfigPtr_pcs->PncGwType == COMM_GATEWAY_TYPE_PASSIVE))
                                {
                                    if((channelConfigPtr_pcs->TxSigIdList_p[PncIndex])!= COMM_COMSIGNAL_INVALID_ID)
                                    {
                                        if(activeERAState_b)
                                        {
                                            comSigVal_b = TRUE;
                                            Com_SendSignal(channelConfigPtr_pcs->TxSigIdList_p[PncIndex],&comSigVal_b);
                                        }
                                        else
                                        {
                                            comSigVal_b = FALSE;
                                            Com_SendSignal(channelConfigPtr_pcs->TxSigIdList_p[PncIndex],&comSigVal_b);
                                        }
                                    }
                                }
                            }
                            /* As the value of activeERAState_b has changed, update it to activeERAStateOld_b */
                            pncRamPtr_ps->ActiveERAStateOld_b = activeERAState_b;
                        }
                        #endif
                    }
                    else
                    {
                        /* As PNC is not being requested actively, go to PNC_READY_SLEEP state */
                        entryToState_b = TRUE;
                        pncState_e = PNC_READY_SLEEP;
                    }
                }
                if(entryToState_b)
                {
                    /* Evaluate previous state of PNC */
                    previousPncState_e = pncRamPtr_ps->PncState_e;
                    /* Update PN state to the RAM structure */
                    pncRamPtr_ps->PncState_e = pncState_e;
                }
            }
            break;

            case PNC_READY_SLEEP:
            {
                /* First entry to PNC_READY_SLEEP state */
                if(entryToState_b)
                {
                    /* Clear the entry to state flag as it is processed */
                    entryToState_b = FALSE;

                    /* Notify BswM regarding state change */
                    BswM_ComM_CurrentPNCMode(PncIndex,PNC_READY_SLEEP);

                    /* Invoke PN to channel interface function, so as to RELEASE channel */
                    ComM_LPncToChannelInterface(PncIndex,PNC_READY_SLEEP,previousPncState_e);

                    /* On transition from PNC_REQUESTED -> PNC_READY_SLEEP state,
                     * call Com_SendSignal() with '0' for all Com signals assigned to this PN */
                    if(previousPncState_e == PNC_REQUESTED)
                    {
                        comSigVal_b = FALSE;
                        /* For all ComM channels of this PNC,call Com_SendSignal() with '0' as this PN is not requested actively anymore  */
                        for(loopCtr_u8=0; loopCtr_u8 < pncConfigPtr_pcs->NumChannels; loopCtr_u8++)
                        {
                            channelId_u8 = pncConfigPtr_pcs->Channels[loopCtr_u8];
                            channelConfigPtr_pcs = &ComM_ChanelList[channelId_u8];

                            if((channelConfigPtr_pcs->TxSigIdList_p[PncIndex])!= COMM_COMSIGNAL_INVALID_ID)
                            {
                                Com_SendSignal(channelConfigPtr_pcs->TxSigIdList_p[PncIndex],&comSigVal_b);
                            }
                        }
                    }
                }
                /* Cyclic part of PNC_READY_SLEEP state */
                else
                {
                    /* Process the requests as per below priority
                     * 1.Active request ((User request) or (any ERA == 1 if Gateway is enabled))
                     * 2.Passive request (External request from other ECU's through EIRA)*/
                    if(activeRequestState_b)
                    {
                        entryToState_b = TRUE;
                        pncState_e = PNC_REQUESTED;
                    }
                    else if(passiveRequestState_b)
                    {
                        /* PNC is being requested passively, hence remain in PNC_READY_SLEEP */
                    }
                    else
                    {
                        entryToState_b = TRUE;
                        pncState_e = PNC_PREPARE_SLEEP;
                    }
                }
                if(entryToState_b)
                {
                    /* Evaluate previous state of PNC */
                    previousPncState_e = pncRamPtr_ps->PncState_e;
                    /* Update PN state to the RAM structure */
                    pncRamPtr_ps->PncState_e = pncState_e;
                }
            }
            break;

            case PNC_PREPARE_SLEEP:
            {
                /* First entry to PNC_PREPARE_SLEEP state */
                if(entryToState_b)
                {
                    /* Clear the entry to state flag as it is processed */
                    entryToState_b = FALSE;

                    /* Notify BswM regarding state change */
                    BswM_ComM_CurrentPNCMode(PncIndex,PNC_PREPARE_SLEEP);

                    /* Start Prepare sleep timer */
                    /* TODO :Timer generation is currently is milli seconds, this has to be changed to number of main functions
                     * depending on PNC main function period */
                    pncRamPtr_ps->PrepareSleepTimer_u16 = pncConfigPtr_pcs->PrepareSleepTimer ;
                }
                /* Cyclic part of PNC_PREPARE_SLEEP state */
                else
                {
                    /* If the prepare sleep timer has not already expired, decrement the timer*/
                    if(pncRamPtr_ps->PrepareSleepTimer_u16)
                    {
                        --pncRamPtr_ps->PrepareSleepTimer_u16;
                    }
                    /* Process the requests as per below priority
                     * 1.Active request ((User request) or (any ERA == 1 if Gateway is enabled))
                     * 2.Passive request (External request from other ECU's through EIRA)
                     * 3.Prepare sleep timer has expired*/
                    if(activeRequestState_b)
                    {
                        entryToState_b = TRUE;
                        pncState_e = PNC_REQUESTED;
                    }
                    else if(passiveRequestState_b)
                    {
                        entryToState_b = TRUE;
                        pncState_e = PNC_READY_SLEEP;
                    }
                    else if(pncRamPtr_ps->PrepareSleepTimer_u16 == C_ZERO)
                    {
                        entryToState_b = TRUE;
                        pncState_e = PNC_NO_COMMUNICATION;
                    }
                    else
                    {
                        /* As there are no requests, remain in PNC_PREPARE_SLEEP state itself till timer expires */
                    }
                }
                if(entryToState_b)
                {
                    /* Evaluate previous state of PNC */
                    previousPncState_e = pncRamPtr_ps->PncState_e;
                    /* Update PN state to the RAM structure */
                    pncRamPtr_ps->PncState_e = pncState_e;
                }
            }
            break;

            default:
            break;
        }
    }while(entryToState_b);

    /************************PNC state machine handling ends here****************/

}
#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     11.09.2015 BSH4KOR
*   CSCRM00707993	[ComM 40] :Bus wake up inhibition
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201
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
