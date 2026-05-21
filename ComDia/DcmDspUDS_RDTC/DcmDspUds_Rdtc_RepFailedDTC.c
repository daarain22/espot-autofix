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
 * $Name______:DcmDspUds_Rdtc_RepFailedDTC$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/
#include "DcmDspUds_Rdtc_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdtc_Priv.h"


#if((DCM_CFG_DSP_RDTCSUBFUNC_0x0B_ENABLED != DCM_CFG_OFF)|| \
		(DCM_CFG_DSP_RDTCSUBFUNC_0x0C_ENABLED != DCM_CFG_OFF)|| \
		(DCM_CFG_DSP_RDTCSUBFUNC_0x0D_ENABLED != DCM_CFG_OFF)|| \
		(DCM_CFG_DSP_RDTCSUBFUNC_0x0E_ENABLED != DCM_CFG_OFF))

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_ReportFailedDTC :
 *  This function is used to implement the  subfunctions 0x0B,0x0C,0x0D,0x0E(reportFirstTestFailedDTC, reportFirstConfirmedDTC, reportMostRecentTestFailedDTC,
 *  reportMostRecentConfirmedDTC).
 *  From this, function  Dem_GetDTCStatusAvailabilityMask is called to get  the status availability mask.
 *  Dem_GetDTCByOccurrenceTime is called to get the FirstTestFailedDTC(DTCRequest param set to DEM_FIRST_FAILED_DTC)/
 *  FirstConfirmedDTC(DTCRequest param set to DEM_FIRST_DET_CONFIRMED_DTC)/MostRecentTestFailedDTC(DEM_MOST_RECENT_FAILED_DTC)/
 *  MostRecentConfirmedDTC(DEM_MOST_REC_DET_CONFIRMED_DTC).Then Dem_GetStatusOfDTC is called to get the status of the DTC
 *  which received by calling the Dem_GetDTCByOccurrenceTime.
 *
 *
 *
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_Dsp_ReportFailedDTC (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR(uint32,                      AUTOMATIC)    dataDTC_u32;            /* Variable to store DTC */
	VAR(Dem_ReturnGetDTCByOccurrenceTimeType,AUTOMATIC)    dataRetGetDTCByOccurTime_u8;    /* Return type of Dem_GetDTCByOccurrenceTime */
	VAR(Dem_ReturnGetStatusOfDTCType,AUTOMATIC)    dataRetGetStatusOfDTC_u8;    /* Return type of Dem_GetStatusOfDTC */
	VAR(uint8,AUTOMATIC)		                   stDTCStatus_u8;        /* Variable to store the DTC status */
	VAR(uint8,                       AUTOMATIC)    dataStatusAvailMask_u8;  /* Variable to store status availability mask */
	VAR(uint8,AUTOMATIC)                           dataRDTCSubFunc_u8;        /* Local variable to store the subfunction */
	VAR(boolean,          AUTOMATIC) flgSubFnSupp_b;

	/* Initialization of  variables */
	Dcm_DspNegResCode_u8      =0x00;
	dataDTC_u32 = 0x00;
	/*MR12 RULE VIOLATION: The is required for implementation*/
	flgSubFnSupp_b = TRUE;
	dataRetGetDTCByOccurTime_u8 = DEM_OCCURR_FAILED;
	/* Copy the subfunction parameter to local variable */
	dataRDTCSubFunc_u8 = pMsgContext->reqData[DSP_RDTC_POSSUBFUNC];


	/* check for request length */
	if(pMsgContext->reqDataLen == DSP_RDTC_B_C_D_E_REQLEN)
	{

		/* Request for status avilabilty mask */
		if(Dem_GetDTCStatusAvailabilityMask(&dataStatusAvailMask_u8) == E_OK)
		{
			/* Update the subfunction in the response buffer */
			pMsgContext->resData[0]=pMsgContext->reqData[DSP_RDTC_POSSUBFUNC];
			/* Update the response length */
			pMsgContext->resDataLen=1;
			if(dataRDTCSubFunc_u8 == DSP_REPORT_FIRST_TEST_FAILED_DTC)
			{
				/*call Dem_GetDTCByOccurrenceTime to get the  first failed DTC*/
				dataRetGetDTCByOccurTime_u8 = Dem_GetDTCByOccurrenceTime(DEM_FIRST_FAILED_DTC,DEM_DTC_KIND_ALL_DTCS,&dataDTC_u32);
			}
			else if(dataRDTCSubFunc_u8 == DSP_REPORT_FIRST_CONFIRMED_DTC)
			{
				/*call Dem_GetDTCByOccurrenceTime to get the  first confirmed DTC*/
				dataRetGetDTCByOccurTime_u8 = Dem_GetDTCByOccurrenceTime(DEM_FIRST_DET_CONFIRMED_DTC,DEM_DTC_KIND_ALL_DTCS,&dataDTC_u32);
			}
			else if(dataRDTCSubFunc_u8 == DSP_REPORT_MOST_RECENT_TEST_FAILED_DTC)
			{
				/*call Dem_GetDTCByOccurrenceTime to get the most recent failed DTC*/
				dataRetGetDTCByOccurTime_u8 = Dem_GetDTCByOccurrenceTime(DEM_MOST_RECENT_FAILED_DTC,DEM_DTC_KIND_ALL_DTCS,&dataDTC_u32);
			}
			else if(dataRDTCSubFunc_u8 == DSP_REPORT_MOST_RECENT_CONFIRMED_DTC)
			{
				/*call Dem_GetDTCByOccurrenceTime to get the most recent confirmed DTC*/
				dataRetGetDTCByOccurTime_u8 = Dem_GetDTCByOccurrenceTime(DEM_MOST_REC_DET_CONFIRMED_DTC,DEM_DTC_KIND_ALL_DTCS,&dataDTC_u32);
			}
			else
			{
				/*Set the flag flgSubFnSupp_b to FALSE*/
				/*MR12 RULE VIOLATION: The is required for implementation*/
				flgSubFnSupp_b = FALSE;

			}
			/*MR12 RULE VIOLATION: The is required for implementation*/
			if (flgSubFnSupp_b != FALSE)
			{
				if((DEM_OCCURR_OK == dataRetGetDTCByOccurTime_u8) && (Dcm_DspNegResCode_u8 == 0x00))
				{
					/*Received the DTC from Dem_GetDTCByOccurrenceTime correctly.Now request for the DTC's status */
					dataRetGetStatusOfDTC_u8 = Dem_GetStatusOfDTC(dataDTC_u32,DEM_DTC_KIND_ALL_DTCS,DEM_DTC_ORIGIN_PRIMARY_MEMORY,&stDTCStatus_u8);
					if(DEM_STATUS_OK == dataRetGetStatusOfDTC_u8)
					{
						/*Fill the response, status availability mask,DTC and DTC status*/
						pMsgContext->resData[1] = dataStatusAvailMask_u8;
						pMsgContext->resData[2] = (uint8)(dataDTC_u32>>16u);
						pMsgContext->resData[3] = (uint8)(dataDTC_u32>>8u);
						pMsgContext->resData[4] = (uint8)(dataDTC_u32);
						pMsgContext->resData[5] = stDTCStatus_u8;
						/* Update the message table with response data length */
						pMsgContext->resDataLen = 6;
					}
					else
					{
						Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;
					}
				}
				/*There is no failed /confirmed DTC available after the last CDI request.So send positive response with only status availability mask.*/

				else if (DEM_OCCURR_FAILED == dataRetGetDTCByOccurTime_u8)
				{
					pMsgContext->resData[1] = dataStatusAvailMask_u8;
					pMsgContext->resDataLen = 2;
				}
				else
				{
					Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;
				}
			}
		}
		else
		{
			Dcm_DspNegResCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
		}
	}
	else
	{
		Dcm_DspNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
	}

}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif
#endif


