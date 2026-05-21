/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:C$
* $Name______:DcmDspUds_Roe$
* $Variant___:AR40.10.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Roe_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Roe_Priv.h"

#if(DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_DspRoeState_ten, DCM_VAR) Dcm_stDspRoeState_en;                  /* State for ROE state machine */
VAR(DcmDspRoeOnDtcStatusChg_tst,DCM_VAR) Dcm_stDspOnDTCStatusChange_st;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint8,DCM_VAR)  Dcm_idxDspRoeEvent_u8;    /* Variable to store the ROE event index information */
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(boolean,     DCM_VAR) Dcm_stDspRoeStorageState_b; /* Variable to store the storage bit information */
#define DCM_STOP_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_DcmResponseOnEventIni:
 * Initialisation function for Response On Event Service.
 *
 * \parameters           None
 * \return value         None
 *
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DcmResponseOnEventIni (void)
{
    /* Reset the ROE state to default state */
	Dcm_stDspRoeState_en = DCM_DSP_ROE_INIT;
    /* Reset all the static global variables */
	/*MR12 RULE VIOLATION: The is required for implementation*/
	Dcm_stDspRoeStorageState_b = FALSE;
    Dcm_idxDspRoeEvent_u8    = 0x0;
    Dcm_ResetRoeOnDtcevents();
#if(DCM_CFG_DSP_ROE_DEMDTCQUEUEING_ENABLED != DCM_CFG_OFF)
    Dcm_InitializeRoeDtcCircularQueue();
#endif
}

/**
 **************************************************************************************************
 * Dcm_DcmResponseOnEvent : The ResponseOnEvent service requests a server to start stop or clear
 * transmission of responses on a specified event and setting up of events.
 * This service provides the possibility of automatically executing a diagnostic service in the
 * event that a specified event occurs in the server.
 *
 * \parameters           pMsgContext Pointer to message structure
 *                                   (input : RequestLength, Response buffer size, request bytes)
 *                                   (output: Response bytes and Response length )
 * \return value         None
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_DcmResponseOnEvent (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR(uint16,         AUTOMATIC)   nrRespLen_u16;           /* Local variable to store Response Length */
    VAR(uint16_least,   AUTOMATIC)   idxLoop_qu8;               /* Index for loop counter */
    VAR(uint8,          AUTOMATIC)   dataEventType_u8;          /* Local variable to store event type */
    VAR(uint8,          AUTOMATIC)   dataEventWindowTime_u8;    /* Local variable to store event window time */
    VAR(uint8,          AUTOMATIC)   posnServiceRec_u8;      /* Local variable for position of Service Record */
    VAR(uint8,          AUTOMATIC)   nrEventRecordLen_u8;     /* Length of the event record */
    VAR(uint8,          AUTOMATIC)   nrServiceRecordLen_u8;   /* Length of the Service record */
    VAR(uint8,          AUTOMATIC)   nrMinReqLen_u8;          /* Minimum request length of ROE request */
    VAR(Std_ReturnType, AUTOMATIC)   dataReturnVal_u8;             /* Local variable to store return from DcmAppl API */
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegRespCode_u8; /* Local variable to get Negative response code */
#if(DCM_CFG_DSP_ROEDID_ENABLED!=DCM_CFG_OFF)
    VAR(Dcm_DspRoeEventState_ten,  AUTOMATIC) dataRoeEvtStatus_u8;
    VAR(Dcm_RoeStateType,          AUTOMATIC) dataRoeActStatus_u8;
    VAR(uint8,          AUTOMATIC) idxRoeDid_u8;
    VAR(uint16,         AUTOMATIC)   dataRoeDid_u16;           /* Local variable to store Response Length */
    VAR(Std_ReturnType, AUTOMATIC) dataRetStartFunc_u8;
    VAR(boolean, AUTOMATIC) dataStatusflag_b;
#endif

    dataNegRespCode_u8 = 0x0; /* Local variable initialisation */
#if(DCM_CFG_DSP_ROEDID_ENABLED!=DCM_CFG_OFF)
    dataRoeEvtStatus_u8=DCM_ROE_CLEARED;
    dataRoeActStatus_u8=DCM_ROE_UNACTIVE;
    idxRoeDid_u8=0;
    dataRoeDid_u16=0;
    dataRetStartFunc_u8=E_NOT_OK;
	/*MR12 RULE VIOLATION: The is required for implementation*/
    dataStatusflag_b=FALSE;
#endif
    /* Initialised state */
    if(Dcm_stDspRoeState_en == DCM_DSP_ROE_INIT)
    {
		/* Copy event type to local variable */
        dataEventType_u8 = pMsgContext->reqData[DCM_DSP_ROE_POSEVENT];
        /* Initialise the storage state to FALSE */
		/*MR12 RULE VIOLATION: The is required for implementation*/
        Dcm_stDspRoeStorageState_b  = FALSE;

        /* Evaluate the storage state from the eventType */
        /*MR12 RULE VIOLATION : Required for implementation */
        Dcm_stDspRoeStorageState_b = (dataEventType_u8 & DCM_DSP_ROE_STORAGEBIT_MSK);

        /* Clear the storage state bit in the local variable */
        dataEventType_u8 = (dataEventType_u8 & ((uint8)(~DCM_DSP_ROE_STORAGEBIT_MSK)));

        /* Loop for all the event types configured */
        for(idxLoop_qu8=0u; idxLoop_qu8 < DCM_ROE_MAX_EVENTS; idxLoop_qu8++)
        {   /* Check if the event type is configured */
            if(dataEventType_u8 == DcmDspRoeEvents[idxLoop_qu8].EventType_u8)
            {   /* Event type is configured */
                break;
            }
        }
        /* If the event type is configured */
        if(idxLoop_qu8 < DCM_ROE_MAX_EVENTS)
        {   /* Set the minimum request length */
            nrMinReqLen_u8 = 0x02;

            /* Check for the request length */
            #if(DCM_CFG_ROE_WINTIMEINREPEVENTSREQ == DCM_CFG_OFF)
            /* If the event type requested is reportActiveEvents */
            if(dataEventType_u8 == DCM_ROE_REPORTACTIVEEVENTS)
            {   /* Set the minimum request length to 1 byte */
                nrMinReqLen_u8 = DCM_DSP_ROE_MINREQLEN;
            }
            #endif

            /* Check if the eventType sent in the request is DCM_ROE_ONDTCSTATUSCHANGE or DCM_ROE_ONCHANGEOFDID */
            if((dataEventType_u8 == DCM_ROE_ONDTCSTATUSCHANGE)||(dataEventType_u8 == DCM_ROE_ONCHANGEOFDID))
            {
                /* Calculate the actual request length considering event record length and service record length */
                nrRespLen_u16 = (uint16)(nrMinReqLen_u8 + (DcmDspRoeEvents[idxLoop_qu8].EventRecordLen_u8 + \
                                       DcmDspRoeEvents[idxLoop_qu8].ServiceRecordLen_u8));
                /* Check for the request length */
                if((pMsgContext->reqDataLen > (nrMinReqLen_u8 + DcmDspRoeEvents[idxLoop_qu8].EventRecordLen_u8))&&
                   (pMsgContext->reqDataLen <= nrRespLen_u16))
                {
                    /* Change the ROE state to perform permission check */
                    Dcm_stDspRoeState_en = DCM_DSP_ROE_CHECKPERMISSION;
                    /* Copy the event index to global variable */
                    Dcm_idxDspRoeEvent_u8 = (uint8)idxLoop_qu8;
                }
                else
                {   /* Check if the request is invalid */
                    if(pMsgContext->reqDataLen > nrRespLen_u16)
                    {   /*Set negative response code */
                        dataNegRespCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                    }
                    else
                    {   /*Set negative response code */
                        dataNegRespCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
                    }
                }
            }
            /* Check if the request length for an event type is correct */
            else if(pMsgContext->reqDataLen == nrMinReqLen_u8)
            {
                /* Change the ROE state to perform permission check */
                Dcm_stDspRoeState_en = DCM_DSP_ROE_CHECKPERMISSION;
                /* Copy the event index to global variable */
                Dcm_idxDspRoeEvent_u8 = (uint8)idxLoop_qu8;
            }
            else
            {   /*Set negative response code */
                dataNegRespCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
            }
        }
        else
        {   /*Set negative response code */
            dataNegRespCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTED;
        }
    }
    /* Check for permissions from application to process the eventType sent from tester */
    if(Dcm_stDspRoeState_en == DCM_DSP_ROE_CHECKPERMISSION)
    {   /* Copy event type and event window time to local variables */
        dataEventType_u8 = pMsgContext->reqData[DCM_DSP_ROE_POSEVENT];

        /* Clear the storage state bit in the local variable */
        dataEventType_u8 = (dataEventType_u8 & (uint8)(~DCM_DSP_ROE_STORAGEBIT_MSK));

        #if(DCM_CFG_ROE_WINTIMEINREPEVENTSREQ != DCM_CFG_OFF)
        /* Copy the event window time information from the request */
        dataEventWindowTime_u8 = pMsgContext->reqData[DCM_DSP_ROE_POSWINDOWTIME];
        #else
        /* Update the variable with infinite window time */
        dataEventWindowTime_u8 = DCM_ROE_INFINITETIME;
        #endif

        /* Check if the permission is given by application to process this event type */
        dataReturnVal_u8 = DcmAppl_DcmGetRoePermission( dataEventType_u8,
        										 Dcm_stDspRoeStorageState_b,
                                                 dataEventWindowTime_u8,
                                                 pMsgContext->dcmRxPduId,
                                                 &dataNegRespCode_u8);
        /* Check if error code was set by application */
        if(dataNegRespCode_u8 == 0x0)
        {   /* If permission was given by application */
            if(dataReturnVal_u8 == E_OK)
            {   /* EventType is a control eventType (Start/Stop/Clear event) */
                if((dataEventType_u8 == DCM_ROE_STOP) || \
                   (dataEventType_u8 == DCM_ROE_START)|| \
                   (dataEventType_u8 == DCM_ROE_CLEAR))
                {   /* Change the state to control the event */
                	Dcm_stDspRoeState_en = DCM_DSP_ROE_CONTROLEVENT;
                }
                /* EventType is OnDTCStatusChange or OnChangeOfDataIdentifier */
                else if((dataEventType_u8 == DCM_ROE_ONDTCSTATUSCHANGE)|| \
                        (dataEventType_u8 == DCM_ROE_ONCHANGEOFDID))
                {   /* Change the state to setup an event */
                	Dcm_stDspRoeState_en = DCM_DSP_ROE_SETUPEVENT;
                }
                /* EventType is ReportActivatedEvents */
                else if(dataEventType_u8 == DCM_ROE_REPORTACTIVEEVENTS)
                {   /* Change the state to read the events activated */
                	Dcm_stDspRoeState_en = DCM_DSP_ROE_REPORTEVENTS;
                }
                /* Incorrect Event type */
                else
                {   /* The code should not reach here - dummy else */
                }
            }
            else if (dataReturnVal_u8 == DCM_E_PENDING)
            {   /* Nothing to do. Service will be called again in next cycle */
            }
            else
            {   /*Set negative response code */
                dataNegRespCode_u8 = DCM_E_GENERALREJECT;
            }
        }
        else
        {   /* Error code is already set. Nothing to be done. */
        }
    }
    /* EventType is startROE, stopROE or clearROE */
    if(Dcm_stDspRoeState_en == DCM_DSP_ROE_CONTROLEVENT)
    {
        /* Copy event type and event window time to local variables */
        dataEventType_u8 = (pMsgContext->reqData[DCM_DSP_ROE_POSEVENT] & (uint8)(~DCM_DSP_ROE_STORAGEBIT_MSK));
        dataEventWindowTime_u8 = pMsgContext->reqData[DCM_DSP_ROE_POSWINDOWTIME];

        /* Call the DcmAppl API with eventType sent from the tester */
        dataReturnVal_u8 =  DcmAppl_DcmControlRoeEvents( dataEventType_u8, \
        										  Dcm_stDspRoeStorageState_b, \
                                                  dataEventWindowTime_u8, \
                                                  &dataNegRespCode_u8);

        /*Call the DcmAppl API to allow the application to store the Did and its state details in NvM
         * so that in case of restart the same can be retrieved for NvM with StorageStte set to TRUE*/

        if(dataNegRespCode_u8 == 0)
        {
            if(dataReturnVal_u8 == E_OK)
            {
#if(DCM_CFG_DSP_ROEDID_ENABLED!=DCM_CFG_OFF)
                /*Loop through all the ROE dids and obtain the RxPduID and RoeState from the application
                * Here the application can set the RoeState to ROE_ACTIVE if it wants to start the ROE without an Setup event*/
                for(idxRoeDid_u8=0;((idxRoeDid_u8<DCM_MAX_DIDROEEVENTS) && (dataReturnVal_u8==E_OK) && (dataNegRespCode_u8==0));idxRoeDid_u8++)
                {
                    /*If the requested event is StopResponseEvent, just invoke activate function since
                     *  it is possible to move to stopped state from both cleard and started state*/
                    if((dataEventType_u8 == DCM_ROE_STOP)&&((DCM_ROE_STOPPED==DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeEventStatus)  ||    \
                                                            (DCM_ROE_STARTED==DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeEventStatus)))
                    {
                        dataRoeEvtStatus_u8=DCM_ROE_STOPPED;
                        dataRoeActStatus_u8=DCM_ROE_UNACTIVE;
                        /*MR12 RULE VIOLATION: The is required for implementation*/
                        dataStatusflag_b=TRUE;
                        /*Trigger the activate event to the application*/
                        /*MR12 RULE 11.1 VIOLATION: Cast between a pointer to object and a pointer to function. MISRA C:2012 Rule-1.3, Rule-11.1 */
                      dataRetStartFunc_u8=(*(RoeActivateEvent_pfct)(DcmDspRoeDidEvents[idxRoeDid_u8].adrdcmDspDidRoeActivateFnc_pfct))   \
                                                      (DcmDspRoeDidEvents[idxRoeDid_u8].RoeEventId_u8,DCM_ROE_UNACTIVE);
                    }
                    /*If the requested event is StartResponseEvent, make sure the current state of event is either started or stopped*/
                    else if((dataEventType_u8 == DCM_ROE_START)&&((DCM_ROE_STOPPED==DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeEventStatus)  ||    \
                                                                 (DCM_ROE_STARTED==DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeEventStatus)))
                    {
                        dataRoeEvtStatus_u8=DCM_ROE_STARTED;
                        dataRoeActStatus_u8=DCM_ROE_ACTIVE;
                        /*MR12 RULE VIOLATION: The is required for implementation*/
                        dataStatusflag_b=TRUE;
                        /*MR12 RULE 11.1 VIOLATION: Cast between a pointer to object and a pointer to function. MISRA C:2012 Rule-1.3, Rule-11.1 */
                        dataRetStartFunc_u8=(*(RoeActivateEvent_pfct)(DcmDspRoeDidEvents[idxRoeDid_u8].adrdcmDspDidRoeActivateFnc_pfct))   \
                                                                     (DcmDspRoeDidEvents[idxRoeDid_u8].RoeEventId_u8,DCM_ROE_ACTIVE);
                    }
                    /*If the requested event is ClearResponseEvent, just invoke activate function since
                    *  it is possible to move to clear state from both cleard and started state*/
                    else if(dataEventType_u8 == DCM_ROE_CLEAR)
                    {
                        dataRoeEvtStatus_u8=DCM_ROE_CLEARED;
                        dataRoeActStatus_u8=DCM_ROE_UNACTIVE;
                        /*MR12 RULE VIOLATION: The is required for implementation*/
                        dataStatusflag_b=TRUE;
                        /*Trigger the activate event to the application*/
                        /*MR12 RULE 11.1 VIOLATION: Cast between a pointer to object and a pointer to function. MISRA C:2012 Rule-1.3, Rule-11.1 */
                       dataRetStartFunc_u8=(*(RoeActivateEvent_pfct)(DcmDspRoeDidEvents[idxRoeDid_u8].adrdcmDspDidRoeActivateFnc_pfct))   \
                                                       (DcmDspRoeDidEvents[idxRoeDid_u8].RoeEventId_u8,DCM_ROE_UNACTIVE);
                    }
                    else
                    {
						/*MR12 RULE VIOLATION: The is required for implementation*/
                        if((idxRoeDid_u8==(DCM_MAX_DIDROEEVENTS-1)) && (dataStatusflag_b==FALSE))
                        {
                            /*Request sequence error since a start or Stop requested for all cleared invents*/
                            dataNegRespCode_u8=0x24;
                            dataStatusflag_b=FALSE;
                        }
                    }

                    if(dataNegRespCode_u8==0x0)
                    {
                        if(dataRetStartFunc_u8==E_OK)
                        {
                            DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeState=dataRoeActStatus_u8;
                            DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeEventStatus=dataRoeEvtStatus_u8;
                            DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeRxPduId=pMsgContext->dcmRxPduId;
                            DcmDspRoeDidStateVariables[idxRoeDid_u8].stDspRoeStorageState_b=Dcm_stDspRoeStorageState_b;

                            dataReturnVal_u8=DcmAppl_DcmStoreRoeDidInfo( DcmDspRoeDidEvents[idxRoeDid_u8].RoeEventDid_u16,
                                                                            DcmDspRoeDidEvents[idxRoeDid_u8].RoeEventId_u8,
                                                                            DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeState,
                                                                            DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeRxPduId,
                                                                            DcmDspRoeDidStateVariables[idxRoeDid_u8].stDspRoeStorageState_b);
                        }
                        else
                        {
                            /*Set NRC 31 since activate event failed as per Dcm679: If the operation ActivateEvent() returns
                             * value E_NOT_OK, the DCM module shall send a negative response with NRC 0x31 (Request out of range)*/
                            dataNegRespCode_u8=0x31;
                        }
                    }
                }
#endif

#if(DCM_CFG_DSP_ROEONDTCSTATUSCHANGE_ENABLED != DCM_CFG_OFF)
                /*Make sure the stop request received for a roe event is already setup or started*/
               if((DCM_ROE_STOP==dataEventType_u8)&&((DCM_ROE_STOPPED==Dcm_stDspOnDTCStatusChange_st.RoeEventStatus)  ||    \
                                                     (DCM_ROE_STARTED==Dcm_stDspOnDTCStatusChange_st.RoeEventStatus)))
               {
                   /*Extract the DTC status mask from the request*/
                   Dcm_stDspOnDTCStatusChange_st.RoeRxPduId=pMsgContext->dcmRxPduId;
                   Dcm_stDspOnDTCStatusChange_st.RoeEventStatus=DCM_ROE_STOPPED;
                   Dcm_stDspOnDTCStatusChange_st.stDspRoeStorageState_b=Dcm_stDspRoeStorageState_b;
               }
               /*Make sure the start request received for a roe event is already setup or stopped*/
               else if((DCM_ROE_START==dataEventType_u8)&&((DCM_ROE_STOPPED==Dcm_stDspOnDTCStatusChange_st.RoeEventStatus)  ||    \
                                                           (DCM_ROE_STARTED==Dcm_stDspOnDTCStatusChange_st.RoeEventStatus)))
               {
                   /*Extract the DTC status mask from the request*/
                     Dcm_stDspOnDTCStatusChange_st.RoeRxPduId=pMsgContext->dcmRxPduId;
                     Dcm_stDspOnDTCStatusChange_st.RoeEventStatus=DCM_ROE_STARTED;
                     Dcm_stDspOnDTCStatusChange_st.stDspRoeStorageState_b=Dcm_stDspRoeStorageState_b;
               }
               else if(DCM_ROE_CLEAR==dataEventType_u8)
               {
                   /*Extract the DTC status mask from the request*/
                   Dcm_stDspOnDTCStatusChange_st.RoeRxPduId=pMsgContext->dcmRxPduId;
                   Dcm_stDspOnDTCStatusChange_st.RoeEventStatus=DCM_ROE_CLEARED;
                   Dcm_stDspOnDTCStatusChange_st.stDspRoeStorageState_b=Dcm_stDspRoeStorageState_b;
               }
               else
               {
                   /*Request sequence error since a start or Stop requested for all cleared invents*/
                   dataNegRespCode_u8=0x24;
               }
#endif
            }
        }

        /* Check if error code is set */
        if(dataNegRespCode_u8 == 0)
        {   /* The events are stopped */
            if(dataReturnVal_u8 == E_OK)
            {   /* Fill the response buffer */
                pMsgContext->resData[0x2] = dataEventWindowTime_u8;
                pMsgContext->resData[0x1] = 0x0; /* Number of Identified events are zero */
                pMsgContext->resData[0x0] = pMsgContext->reqData[DCM_DSP_ROE_POSEVENT];
                pMsgContext->resDataLen   = 0x03;
                /* Finish processing */
                Dcm_ProcessingDone (pMsgContext);
                /* Reset ROE state */
                Dcm_stDspRoeState_en = DCM_DSP_ROE_INIT;
            }
            else if(dataReturnVal_u8 == DCM_E_PENDING)
            {   /* Nothing to do. Service will be called again in next cycle */
            }
            else
            {   /* Set the negative response code */
                dataNegRespCode_u8 = DCM_E_GENERALREJECT;
            }
        }
    }
    /* Event Type is OnDTCStatusChange or OnChangeOfDataIdentifier */
    if(Dcm_stDspRoeState_en == DCM_DSP_ROE_SETUPEVENT)
    {
        /* Copy event type and event window time to local variables */
        dataEventType_u8       = (pMsgContext->reqData[DCM_DSP_ROE_POSEVENT] & (uint8)(~DCM_DSP_ROE_STORAGEBIT_MSK));
        dataEventWindowTime_u8 = pMsgContext->reqData[DCM_DSP_ROE_POSWINDOWTIME];
        /* Copy the event record length */
        nrEventRecordLen_u8  = DcmDspRoeEvents[Dcm_idxDspRoeEvent_u8].EventRecordLen_u8;
        /* Calculate the length of service parameter record */
        nrServiceRecordLen_u8 = (uint8)(pMsgContext->reqDataLen - (0x02 + nrEventRecordLen_u8));

        /* Calculate the position of the service parameter record in request */
        posnServiceRec_u8 = (DCM_ROE_POSEVENTRECORD + nrEventRecordLen_u8);

        /* Call the API to register the events */
        dataReturnVal_u8 = DcmAppl_DcmSetUpRoeEvent(dataEventType_u8, \
        									 Dcm_stDspRoeStorageState_b, \
                                             dataEventWindowTime_u8, \
                                             nrEventRecordLen_u8, \
                                             nrServiceRecordLen_u8, \
                                             &pMsgContext->reqData[DCM_ROE_POSEVENTRECORD], \
                                             &pMsgContext->reqData[posnServiceRec_u8], \
                                             &dataNegRespCode_u8 );


        /* Check if error code is set */
        if(dataNegRespCode_u8 == 0)
        {
            /* The events are stopped */
            if(dataReturnVal_u8 == E_OK)
            {
#if(DCM_CFG_DSP_ROEDID_ENABLED != DCM_CFG_OFF)
                if(DCM_ROE_ONCHANGEOFDID==dataEventType_u8)
                {
                    /*Extract the DID information from the request*/
                    /*MR12 RULE 10.8,12.2 VIOLATION: The is required for implementation*/
                    dataRoeDid_u16=(uint16)(((uint16)(pMsgContext->reqData[posnServiceRec_u8+1u]<<(uint8)8u))+pMsgContext->reqData[posnServiceRec_u8+2u]);

                    /*Check if the DID is enabled for ROE monitoring*/
                    for(idxRoeDid_u8=0;idxRoeDid_u8<DCM_MAX_DIDROEEVENTS;idxRoeDid_u8++)
                    {
                        if(idxRoeDid_u8==DcmDspRoeDidEvents[idxRoeDid_u8].RoeEventDid_u16)
                        {
                            /*DID is configured for ROE monitoring*/
                            break;
                        }
                    }
                    /*if the DID is configured for ROE monitoring*/
                    if((idxRoeDid_u8<DCM_MAX_DIDROEEVENTS)&&(DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeEventStatus!=DCM_ROE_STARTED))
                    {
                        /*Move the event status to DCM_ROE_STOPPED*/
                        DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeEventStatus=DCM_ROE_STOPPED;
                        DcmDspRoeDidStateVariables[idxRoeDid_u8].stDspRoeStorageState_b=Dcm_stDspRoeStorageState_b;
                    }
                    else
                    {
                        /*DID is not configured set NRC 31*/
                        dataNegRespCode_u8 = 0x31;
                    }
                }
#endif

#if(DCM_CFG_DSP_ROEONDTCSTATUSCHANGE_ENABLED != DCM_CFG_OFF)
                if(DCM_ROE_ONDTCSTATUSCHANGE==dataEventType_u8)
                {
                    /*Extract the DTC status mask from the request*/
                    Dcm_stDspOnDTCStatusChange_st.testerReqDTCStatusMask_u8=pMsgContext->reqData[DCM_ROE_POSEVENTRECORD];
                    Dcm_stDspOnDTCStatusChange_st.RoeRxPduId=pMsgContext->dcmRxPduId;
                    Dcm_stDspOnDTCStatusChange_st.RoeEventStatus=DCM_ROE_STOPPED;
                    Dcm_stDspOnDTCStatusChange_st.stDspRoeStorageState_b=Dcm_stDspRoeStorageState_b;
                }
#endif
            }
        }


        /* Check if error code is set */
        if(dataNegRespCode_u8 == 0u)
        {
            /* The events are stopped */
            if(dataReturnVal_u8 == E_OK)
            {
                /* Fill the response buffer with the event and service record parameters */
                for(idxLoop_qu8=(uint16)(pMsgContext->reqDataLen-1u); idxLoop_qu8 > 0u; idxLoop_qu8--)
                {   /* Fill the response buffer */
                    pMsgContext->resData[idxLoop_qu8+0x1u] = pMsgContext->reqData[idxLoop_qu8];
                }
                /* Fill the response buffer */
                pMsgContext->resData[0x1] = 0x0u;
                pMsgContext->resData[0x0] = pMsgContext->reqData[DCM_DSP_ROE_POSEVENT];
                pMsgContext->resDataLen   = (pMsgContext->reqDataLen+0x1u);
                /* Finish processing */
                Dcm_ProcessingDone (pMsgContext);
                /* Reset ROE state */
                Dcm_stDspRoeState_en = DCM_DSP_ROE_INIT;
            }
            else if(dataReturnVal_u8 == DCM_E_PENDING)
            {   /* Nothing to do, service will be called again */
            }
            else
            {   /* Set NRC */
                dataNegRespCode_u8 = DCM_E_GENERALREJECT;
            }
        }
    }
    /* Event Type is reportActiveEvents */
    if(Dcm_stDspRoeState_en == DCM_DSP_ROE_REPORTEVENTS)
    {   /* Copy the event type to local variable */
        dataEventType_u8 = (pMsgContext->reqData[DCM_DSP_ROE_POSEVENT] & (uint8)(~DCM_DSP_ROE_STORAGEBIT_MSK));

        #if(DCM_CFG_ROE_WINTIMEINREPEVENTSREQ != DCM_CFG_OFF)
        /* Copy the event window time information from the request */
        dataEventWindowTime_u8 = pMsgContext->reqData[DCM_DSP_ROE_POSWINDOWTIME];
        #else
        /* Update the variable with infinite window time */
        dataEventWindowTime_u8 = DCM_ROE_INFINITETIME;
        #endif
        /* Initialise the response length to zero */
        nrRespLen_u16 = 0x0;
        /* Call DcmAppl API to retrieve the activated events from application */
        dataReturnVal_u8 = DcmAppl_DcmReportActiveRoeEvents( dataEventType_u8, \
        											  Dcm_stDspRoeStorageState_b, \
                                                      dataEventWindowTime_u8, \
                                                      &pMsgContext->resData[0x1], \
                                                      &nrRespLen_u16, \
                                                      &dataNegRespCode_u8);
        /* Check if error code is set */
        if(dataNegRespCode_u8 == 0u)
        {
            /* The events are stopped */
            if(dataReturnVal_u8 == E_OK)
            {
                /* Fill the response buffer */
                pMsgContext->resData[0x0] = pMsgContext->reqData[DCM_DSP_ROE_POSEVENT];
                /* Update the response data length */
                pMsgContext->resDataLen   = (Dcm_MsgLenType)((Dcm_MsgLenType)nrRespLen_u16 + (Dcm_MsgLenType)0x1);
                /* Finish processing */
                Dcm_ProcessingDone (pMsgContext);
                /* Reset ROE state */
                Dcm_stDspRoeState_en = DCM_DSP_ROE_INIT;
            }
            else if(dataReturnVal_u8 == DCM_E_PENDING)
            {   /* Nothing to do, service will be called again */
            }
            else
            {   /* Set NRC */
                dataNegRespCode_u8 = DCM_E_GENERALREJECT;
            }
        }
    }

    /* Check if Negative response code is set */
    if(dataNegRespCode_u8 != 0x0u)
    {   /* Call function to set Negative response code */
        Dcm_SetNegResponse(pMsgContext, dataNegRespCode_u8);
        Dcm_ProcessingDone (pMsgContext);
        /* Reset ROE state */
        Dcm_stDspRoeState_en = DCM_DSP_ROE_INIT;
    }
}

/**
 **************************************************************************************************
 * Dcm_ResetRoeOnDtcevents:
 * This function is used to unactivate all the Roeevents which was started iin a particular session
 * before transistioning to new session.
 *
 * \parameters           None
 * \return value         None
 *
 **************************************************************************************************
 */
FUNC(void,DCM_CODE)Dcm_ResetRoeOnDtcevents(void)
{
#if(DCM_CFG_DSP_ROEONDTCSTATUSCHANGE_ENABLED!=DCM_CFG_OFF)
        Dcm_stDspOnDTCStatusChange_st.RoeRxPduId=0xFFu;
        Dcm_stDspOnDTCStatusChange_st.RoeEventStatus=DCM_ROE_CLEARED;
		/*MR12 RULE VIOLATION: The is required for implementation*/
        Dcm_stDspOnDTCStatusChange_st.stDspRoeStorageState_b=FALSE;
        Dcm_stDspOnDTCStatusChange_st.testerReqDTCStatusMask_u8=0x0u;
#endif
}

#if(DCM_CFG_DSP_ROEDID_ENABLED != DCM_CFG_OFF)
#if(DCM_CFG_DSP_ROE_INIT_ONSESSCHG_ENABLED!=DCM_CFG_OFF)
/**
 **************************************************************************************************
 * Dcm_ResetRoeDidevents:
 * This function is used to unactivate all the Roeevents which was started iin a particular session
 * before transistioning to new session.
 *
 * \parameters           None
 * \return value         None
 *
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_ResetRoeDidevents(void)
{

    VAR(uint16,AUTOMATIC) idxRoeDid_u8;
    VAR(Std_ReturnType,AUTOMATIC) dataRetStartFunc_u8;
    idxRoeDid_u8=0x0;
    dataRetStartFunc_u8=E_NOT_OK;

    /*Loop through all the ROE dids and invoke its Xxx_activate event indicating appication that the
     * ROE event is unactivated because of session transtion, it needs to send one start event to
     * activate the same now. */
   for(idxRoeDid_u8=0;idxRoeDid_u8<DCM_MAX_DIDROEEVENTS;idxRoeDid_u8++)
   {
       if((DCM_ROE_ACTIVE==DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeState)  && \
          (DCM_ROE_STARTED==DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeEventStatus))
       {
           /*If the application activates the ROE event for a particular DID, set the state machine of that
            * particular DID to start.*/
           /*Trigger the activate event to the application*/
           /*MR12 RULE 11.1 VIOLATION: Cast between a pointer to object and a pointer to function. MISRA C:2012 Rule-1.3, Rule-11.1 */
           dataRetStartFunc_u8=(*(RoeActivateEvent_pfct)(DcmDspRoeDidEvents[idxRoeDid_u8].adrdcmDspDidRoeActivateFnc_pfct))   \
                                           (DcmDspRoeDidEvents[idxRoeDid_u8].RoeEventId_u8,DCM_ROE_UNACTIVE);
           if(E_OK==dataRetStartFunc_u8)
           {
               /*activate event successful, move the state variables to stopped state, otherwise remain in the
                * old state since activate was not successful*/
               DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeState=DCM_ROE_UNACTIVE;
               DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeEventStatus=DCM_ROE_STOPPED;
           }
       }
   }
}
#endif
#endif
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 3     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 2     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 1     18.06.2015 PJR4KOR
*   CSCRM00857361
* 
* AR40.10.0.0; 0     24.04.2015 PJR4KOR
*   CSCRM00364395
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 1     12.09.2013 CRA4KOR
*   CSCRM00560418
*   
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 2     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.6.0.0; 1     15.02.2013 GET1COB
*   CSCRM00382205,CSCRM00494264
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
