/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:C_TPL$
* $Name______:DcmAppl_DcmSetUpRoeEvent$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Roe_Inf.h"


#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if(DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)



/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmSetUpRoeEvent:-\n
 *  This API is called by ROE service for onDTCStatusChange and onChangeOfDataIdentifier events
 *  types received and getting permissions to process this event type.\n
 *  Application should perform the following operations after this API is called;\n
 *  1. Setting up the event type sent from the tester in application.\n
 *  2. Return E_OK if the event was set up successfully in application.\n
 *  3. Return E_NOT_OK with appropriate ErrorCode if the events are not setup because of internal error
 *     If there is no error code DCM will trigger NRC 0x22 (Conditions Not Correct).\n
 *  4. Return DCM_E_PENDING if more time in required to process the request.\n
 *  4. Process the status of the storage state and store event persistently is storage state is set.\n
 *
 * @param[in]            eventType                  : Event Type of the ROE request
 * @param[in]            storageState               : Status of the storage bit
 * @param[in]            eventWindowTime            : Value of the event window time
 * @param[in]            eventTypeRecordLen         : The length of eventTypeRecord in the request
 * @param[in]            serviceToRespondToRecordLen: The length of serviceToRespondToRecord in the request
 * @param[in]            eventTypeRecord            : The pointer to the buffer which contains the event record bytes
 * @param[in]            serviceToRespondToRecord   : The pointer to the buffer which contains the
 *                                                    service to respond to record bytes
 *
 * @param[out]           ErrorCode: Reason for not setting up the requested event
 *
 * @retval               E_OK: Setting up the requested Event type is successful\n
 *                             E_NOT_OK: The requested event type cannot be setup\n
 *                             DCM_E_PENDING: Need more time to setup the requested event\n
 */
 #define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#include "dcmappl.h"

static VAR(uint16,DCM_VAR) DcmAppl_RoeDIDConfigIdx;
VAR(uint8,DCM_VAR) DcmAppl_RoeDTCStatus_u8;
VAR(uint8,DCM_VAR) DcmAppl_Roe_srvToRspLen[ROE_EVENTTYPE_MAXNUM];
VAR(uint8,DCM_VAR) DcmAppl_Roe_stEvent[ROE_EVENTTYPE_MAXNUM] = {INIT,INIT};
VAR(uint8,DCM_VAR) DcmAppl_Roe_srvToRspBuff[ROE_EVENTTYPE_MAXNUM][MAX_ROE_SRVTORESP_LEN];
VAR(uint16,DCM_VAR) DcmAppl_RoeEvntDID;
VAR(uint32,DCM_VAR) DcmAppl_RoeDIDCfgLen;
VAR (Dcm_DIDIndexType_tst,DCM_VAR) DcmAppl_Roe_cDidIndexType_st;

 FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmSetUpRoeEvent (
                                  VAR(uint8,AUTOMATIC) eventType,
                                  VAR(boolean,AUTOMATIC) storageState,
                                  VAR(uint8,AUTOMATIC) eventWindowTime,
                                  VAR(uint8,AUTOMATIC) eventTypeRecordLen,
                                  VAR(uint8,AUTOMATIC) serviceToRespondToRecordLen,
                                  P2CONST(uint8,AUTOMATIC,DCM_INTERN_CONST) eventTypeRecord,
                                  P2CONST(uint8,AUTOMATIC,DCM_INTERN_CONST) serviceToRespondToRecord,
                                  P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode)
{
    VAR(uint16,AUTOMATIC) dcmAppl_RoeDTCStatusMask;
    VAR(Std_ReturnType,AUTOMATIC) retVal;
    VAR(uint8,AUTOMATIC) srvRecLoop;
    PARAM_UNUSED(storageState);
    PARAM_UNUSED(eventWindowTime);
    PARAM_UNUSED(eventTypeRecordLen);

    retVal = E_NOT_OK;
	*ErrorCode = 0x0;

	/* check if buffer is available to store the request */
    if(serviceToRespondToRecordLen <= MAX_ROE_SRVTORESP_LEN)
    {
        /* store the corresponding events in the respective buffer */
        if((eventType == DCM_ROE_ONCHANGEOFDID) && (eventTypeRecordLen == 0x2))
        {

                #if (CPU_BYTE_ORDER != HIGH_BYTE_FIRST)
                DcmAppl_RoeEvntDID = ((*(eventTypeRecord+1))<<8)|(*eventTypeRecord); // IFX endianess
                #else
                /* Read DID information */
                DcmAppl_RoeEvntDID = ((*(eventTypeRecord))<<8)|(*(eventTypeRecord+1)); // JDP
                #endif
                /* store the service for which roe response need to be send */
                for(srvRecLoop=0;srvRecLoop<serviceToRespondToRecordLen;srvRecLoop++)
                {
                    DcmAppl_Roe_srvToRspBuff[ROE_EVENTTYPE_CHANGEOFDID][srvRecLoop] = serviceToRespondToRecord[srvRecLoop];
                }
                DcmAppl_Roe_srvToRspLen[ROE_EVENTTYPE_CHANGEOFDID] = serviceToRespondToRecordLen;
                /* Call the function to get the idxIndex_u16 of the DID from Dcm_DIDConfig*/
               if(Dcm_GetIndexOfDID (DcmAppl_RoeEvntDID,&DcmAppl_Roe_cDidIndexType_st) == E_OK)
               {

                   DcmAppl_RoeDIDConfigIdx = DcmAppl_Roe_cDidIndexType_st.idxIndex_u16;

                   if(Dcm_GetLengthOfDIDIndex(DcmAppl_Roe_cDidIndexType_st,&DcmAppl_RoeDIDCfgLen,DcmAppl_RoeEvntDID) != E_OK)
                   {
                       retVal = E_NOT_OK;
                       /* Condition not correct.*/
                       *ErrorCode = DCM_E_CONDITIONSNOTCORRECT;
                   }
                   else
                   {
                       /* check if buffer is available to store data */
                       if(DcmAppl_RoeDIDCfgLen > ROEDID_MAXBUFF_SIZE )
                       {
                           retVal = E_NOT_OK;
                           /* Condition not correct.*/
                           *ErrorCode = DCM_E_CONDITIONSNOTCORRECT;
                       }
                       else
                       {
                           retVal = E_OK;
                           DcmAppl_Roe_stEvent[ROE_EVENTTYPE_CHANGEOFDID] = SUCCESS;

                       }
                   }
               }
               else
               {
                   retVal = E_NOT_OK;
                   *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
               }
        }
        else if(eventType == DCM_ROE_ONDTCSTATUSCHANGE)
        {
                dcmAppl_RoeDTCStatusMask = *(eventTypeRecord);
                /* only 0xFF currenlty implemented for ROE */
                if(dcmAppl_RoeDTCStatusMask == 0xFF)
                {
                    /* Store the request to respond to ROE*/
                   for(srvRecLoop=0;srvRecLoop<serviceToRespondToRecordLen;srvRecLoop++)
                   {
                       DcmAppl_Roe_srvToRspBuff[ROE_EVENTTYPE_DTCSTCHANGE][srvRecLoop] = serviceToRespondToRecord[srvRecLoop];
                   }
                   DcmAppl_Roe_srvToRspLen[ROE_EVENTTYPE_DTCSTCHANGE] = serviceToRespondToRecordLen;
                   DcmAppl_Roe_stEvent[ROE_EVENTTYPE_DTCSTCHANGE] = SUCCESS;

                   retVal = E_OK;
                }
                else
                {
                    /* not supported */
                    retVal = E_NOT_OK;
                    *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
                }

        }
        else
        {
            /* not supported */
            retVal = E_NOT_OK;
            *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
        }
    }
    else
    {
          retVal = E_NOT_OK;
          /* length of request wrong */
          *ErrorCode =  DCM_E_CONDITIONSNOTCORRECT;

    }
    return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif
#endif
