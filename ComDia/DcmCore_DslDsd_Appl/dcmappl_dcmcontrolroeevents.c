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
* $Name______:DcmAppl_DcmControlRoeEvents$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Roe_Inf.h"
#include "dsm2autosar_dem_types.h"
#include "dcmappl.h"
#include "cpu.h"

/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)

#if(DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)



 /**
  * @ingroup DCM_TPL
  * DcmAppl_DcmControlRoeEvents:\n
  *  This API will be called from ROE service after getting successful reception of startResponseOnEvent,
  *  stop ResponseOnEvent or clearResponseOnEvent event types from the tester and obtaining the
  *  permissions from application to execute the event sent from the tester.
  *  Application should perform the following operations after this API is called\n
  *  1. Start / Stop / Clear all the events which are active in application.\n
  *  2. Return E_OK if the events are started/stopped/cleared successfully.\n
  *  3. Return E_NOT_OK with appropriate ErrorCode if the events are not started/stopped/cleared.
  *     because of internal error. If there is no error code DCM will trigger NRC 0x22 (Conditions Not Correct).\n
  *  4. Return DCM_E_PENDING if more time in required to process the request.\n
  *  5. Start monitoring the event window time for all the events started depending on the applicable
  *     resolution for each event for event type startResponseOnEvent and stop monitoring for
  *     stopResponseOnEvent and clearResponseOnEvent.\n
  *
  * @param[in]         eventType: Event Type of the ROE request
  * @param[in]         storageState: Status of the storage bit
  * @param[in]         eventWindowTime: Value of the event window time
  *
  * @param[out]        ErrorCode: Reason for not setting up the requested event
  *
  * @retval            E_OK: Starting/Stopping/Clearing of events are successful\n
  *                    E_NOT_OK: The requested event type cannot be executed\n
  *                    DCM_E_PENDING: Need more time to execute the requested event\n
  */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#include "DcmDspUds_Roe_Priv.h"

static VAR(uint8,DCM_VAR) DcmAppl_stROEStart = DCMAPPL_ROE_NOTACTIVE;

 FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmControlRoeEvents (
                                       VAR(uint8,AUTOMATIC) eventType,
                                       VAR(boolean,AUTOMATIC) storageState,
                                       VAR(uint8,AUTOMATIC) eventWindowTime,
                                       P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode)
{
     VAR(Std_ReturnType,AUTOMATIC) retVal;
    PARAM_UNUSED(storageState);
     *ErrorCode = 0x0;
     retVal = E_OK;

    /* check if event is start request and atleasat one ROE event setup finished successfully */
	if((eventType == DCM_ROE_START) && (((DcmAppl_Roe_stEvent[1]) != 0x00) ||((DcmAppl_Roe_stEvent[0]) != 0x00)) )
    {
	   if(eventWindowTime == DCM_ROE_INFINITETIME)
	   {
	       /* Activate ROE */
	       DcmAppl_stROEStart = DCMAPPL_ROE_ACTIVE;
	       retVal = E_OK;
    }
	   else
	   {
           /* Setup not finished. Send negative response */
	       retVal = E_NOT_OK;
           /* Condition not correct only infinite time supported for test implementation*/
           *ErrorCode = DCM_E_CONDITIONSNOTCORRECT;
	   }

	}
	else if(eventType == DCM_ROE_STOP)
	{
	    DcmAppl_stROEStart = DCMAPPL_ROE_NOTACTIVE;
	    /* stop all ROE events */
	    DcmAppl_Roe_stEvent[ROE_EVENTTYPE_CHANGEOFDID] = 0x00 ;
	    DcmAppl_Roe_stEvent[ROE_EVENTTYPE_DTCSTCHANGE] = 0x00 ;
	    retVal = E_OK;
	}
	else
	{
        retVal = E_NOT_OK;
        *ErrorCode = DCM_E_CONDITIONSNOTCORRECT;
	}

	/* TESTCODE-START
	retVal = DcmTest_DcmAppl_DcmControlRoeEvents(eventType,storageState,eventWindowTime,ErrorCode);
	TESTCODE-END*/
    return(retVal);
}





static uint8 DcmAppl_ROE_DIDBuf_Prev[ROEDID_MAXBUFF_SIZE];
uint8 DcmAppl_stRoeEvntConfirm =0;
extern uint8 DFES_ctEntry;
void  Dcm_DslDsdRoeExtEventActivate(void);
void  Dcm_DslDsdRoeExtEventActivate(void)
{
    uint8 DcmAppl_ROE_DIDBuf[ROEDID_MAXBUFF_SIZE];
    static uint8 ctEntry_prev_u8;
    static uint8 count_u8;
    static uint8 timeoutcount_u8;
    count_u8 = (count_u8+1)%2;

    if (DcmAppl_stRoeEvntConfirm == 1)
    {
        timeoutcount_u8  += 1;
        if(timeoutcount_u8 == 3)
        {
            timeoutcount_u8 =0;
            DcmAppl_stRoeEvntConfirm =0;
        }
    }
    else
    {
        timeoutcount_u8=0;
    }
    if(DcmAppl_stROEStart == DCMAPPL_ROE_ACTIVE)
    {

       if( ((DcmAppl_Roe_stEvent[ROE_EVENTTYPE_CHANGEOFDID]) == SUCCESS) && (DcmAppl_stRoeEvntConfirm == 0) && (count_u8 ==0) )
       {

           if(Dcm_GetDIDData(&DcmAppl_Roe_cDidIndexType_st,(uint8*)&DcmAppl_ROE_DIDBuf) == E_OK)
            {
                if(Cpu_MemCompare8((const uint8*)&DcmAppl_ROE_DIDBuf,(const uint8*)&DcmAppl_ROE_DIDBuf_Prev,DcmAppl_RoeDIDCfgLen) == 1)
                {

                    DcmAppl_stRoeEvntConfirm =1;
                    Dcm_ResponseOnOneEvent(&(DcmAppl_Roe_srvToRspBuff[ROE_EVENTTYPE_CHANGEOFDID][0]),DcmAppl_Roe_srvToRspLen[ROE_EVENTTYPE_CHANGEOFDID],DcmAppl_RoeDcmRxPduId);

                }

                Cpu_MemCopy8(DcmAppl_ROE_DIDBuf_Prev,DcmAppl_ROE_DIDBuf,DcmAppl_RoeDIDCfgLen);
            }
       }

       if((DcmAppl_Roe_stEvent[ROE_EVENTTYPE_DTCSTCHANGE] == SUCCESS) && (DcmAppl_stRoeEvntConfirm == 0) && (count_u8 == 1))
       {

                  if(DFES_ctEntry != ctEntry_prev_u8)
                  {

                      DcmAppl_stRoeEvntConfirm =1;
                      Dcm_ResponseOnOneEvent(&(DcmAppl_Roe_srvToRspBuff[ROE_EVENTTYPE_DTCSTCHANGE][0]),DcmAppl_Roe_srvToRspLen[ROE_EVENTTYPE_DTCSTCHANGE],DcmAppl_RoeDcmRxPduId);


                  }
                  ctEntry_prev_u8 = DFES_ctEntry;
       }

    }
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif
#endif
