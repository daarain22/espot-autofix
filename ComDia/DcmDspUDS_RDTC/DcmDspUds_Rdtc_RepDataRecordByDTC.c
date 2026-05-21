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
* $Name______:DcmDspUds_Rdtc_RepDataRecordByDTC$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/


#include "DcmDspUds_Rdtc_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdtc_Priv.h"

#if((DCM_CFG_DSP_RDTCSUBFUNC_0x04_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_RDTCSUBFUNC_0x06_ENABLED != DCM_CFG_OFF) || \
    (DCM_CFG_DSP_RDTCSUBFUNC_0x10_ENABLED != DCM_CFG_OFF))

#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR(uint8,                   DCM_VAR) s_nrRDTCLoopEnd_u8; /* End value of loop*/
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint8,                  DCM_VAR) s_dataRDTCSubFunc_u8;     /* local variable to store sub function*/
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR(Dem_DTCOriginType,       DCM_VAR) s_dataDemDTCOrigin_u8;        /* Variable to store DTC origin */
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_ReportDataRecordByDTCNumber :
 * The following are done by this function
 *      Report one or all Snapshot Data Records for a particular DTC.
 *      If the tester sends a valid Record Number (0x00 to 0xFE) only that Record will be read
 *      If the tester sends a Record Number=0xff, all the Records for the DTC will be read.
 *
 *      Report one or all Extended Data Record for a particular DTC.
 *      If the tester sends a valid Record Number (0x01 to 0xEF) only that Record will be read
 *      If the tester sends a Record Number=0xFF all the Records for the DTC from 0x01 to 0xEF will be read
 *      If the tester sends a Record Number=0xFE all the Records for the DTC from 0x90 to 0xEF will be read
 *
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_Dsp_ReportDataRecordByDTCNumber (
                                                  P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext
                                                            )
{

    VAR(Dcm_MsgLenType,                 AUTOMATIC) dataRemainBuffer_u32;    /* Local variable for maximum response buffer available*/
    VAR(Dcm_MsgLenType,                 AUTOMATIC) dataFillRespLen_u32;     /* Local variable to store the response length filled*/
    VAR(uint8_least,                    AUTOMATIC) idxLoop_qu8;            /* Loop counter index for record numbers*/
#if(DCM_CFG_DSP_RDTCSUBFUNC_0x04_ENABLED != DCM_CFG_OFF)
    VAR (uint16,                         AUTOMATIC) nrSizeOfFreezeFrame_u16;
    VAR(Dem_ReturnGetFreezeFrameDataByDTCType,   AUTOMATIC) dataRetGetFFDataRecByDTC_u8;  /* Return type of
                                                                                   Dem_GetFreezeFrameDataByDTC*/
    VAR(Dem_ReturnGetSizeOfFreezeFrameByDTCType,   AUTOMATIC) dataRetGetFFDataRecSizeByDTC_u8;  /* Return type of
                                                                                    Dem_GetSizeOfFreezeFrameByDTC*/
#endif
    VAR(Dem_ReturnGetStatusOfDTCType,            AUTOMATIC) stRetGetStatusOfDTC_u8;    /* Return type of Dem_GetStatusOfDTC */
    VAR(  Dem_ReturnDisableDTCRecordUpdateType   ,     AUTOMATIC) stRetDisableDTCRecUpdate_u8; /*Return type from Dem_DisableDTCRecordUpdate*/
    VAR( uint8,                         AUTOMATIC) stDTCStatus_u8;        /* Variable to store the DTC status */
    VAR(Std_ReturnType,                          AUTOMATIC) dataRetEnableDTCRecUpdate_u8;/*Return Value of
                                                                                      Dem_EnableDTCRecordUpdate*/
#if((DCM_CFG_DSP_RDTCSUBFUNC_0x06_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_RDTCSUBFUNC_0x10_ENABLED != DCM_CFG_OFF))
    VAR(Dem_ReturnGetExtendedDataRecordByDTCType,AUTOMATIC) dataRetGetExtDataRecByDTC_u8; /* Return type of
                                                                                   Dem_GetExtendedDataRecordByDTC*/
#endif
    /* Variable to indicate if API Dem_GetExtendedDataRecordByDTC or Dem_GetFreezeFrameDataByDTC  returns Pending*/
    VAR(boolean,                        AUTOMATIC) isPendingReturned_b;
    /* Initialization of variables */
    Dcm_DspNegResCode_u8 = 0x00;
	/*MR12 RULE VIOLATION: The is required for implementation*/
    isPendingReturned_b = FALSE;
    dataFillRespLen_u32 = 0;
    /* State machine */
    /* Initialization state */
    if ( Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFINIT)
    {
        s_dataRDTCSubFunc_u8 = pMsgContext->reqData[DSP_RDTC_POSSUBFUNC];
        /* Check if request length is correct */
        if(DSP_RDTC_04_06_10_REQUEST_LENGTH == pMsgContext->reqDataLen)
        {
            /* copy the 3 byte DTC into Dsp_RdtcDTC_u32 from request*/
            Dsp_RdtcDTC_u32 =  ((((uint32) pMsgContext->reqData[0x01]) << DSP_RDTC_LSH_16BITS) |
                                 (((uint32) pMsgContext->reqData[0x02]) << DSP_RDTC_LSH_08BITS) |
                                  ((uint32) pMsgContext->reqData[0x03]));

            s_dataDemDTCOrigin_u8 = DEM_DTC_ORIGIN_PRIMARY_MEMORY;
#if(DCM_CFG_DSP_RDTCSUBFUNC_0x10_ENABLED != DCM_CFG_OFF)
            if(s_dataRDTCSubFunc_u8 == DSP_REPORT_EXTENDED_REC_MIRROR_MEM)
            {
                /* Set DTC origin to mirror memory if subfunction is 0x10 */
                s_dataDemDTCOrigin_u8 = DEM_DTC_ORIGIN_MIRROR_MEMORY;
            }
#endif

            /* Call DEM API to get the status of DTC sent from tester */
            stRetGetStatusOfDTC_u8 = Dem_GetStatusOfDTC( Dsp_RdtcDTC_u32,
                                                    DEM_DTC_KIND_ALL_DTCS,
                                                    s_dataDemDTCOrigin_u8,
                                                    &stDTCStatus_u8
                                                  );
            /* If the DTC is correct and valid status is available */
            if(DEM_STATUS_OK == stRetGetStatusOfDTC_u8)
            {
                /* Copy the record number from the request */
                Dcm_DspRDTCRecordNum_u8 = pMsgContext->reqData[0x04];

                /* Fill the response buffer */

                pMsgContext->resData[0x03] = pMsgContext->reqData[0x03];
                pMsgContext->resData[0x02] = pMsgContext->reqData[0x02];
                pMsgContext->resData[0x01] = pMsgContext->reqData[0x01];
                pMsgContext->resData[0x00] = pMsgContext->reqData[0x00];
                pMsgContext->resData[0x04] = stDTCStatus_u8;

                /* Update the Response data length information */
                pMsgContext->resDataLen = 0x05;
				if((s_dataRDTCSubFunc_u8 == DSP_REPORT_EXTENDED_DATA_RECORD) || (s_dataRDTCSubFunc_u8 == DSP_REPORT_EXTENDED_REC_MIRROR_MEM)|| (s_dataRDTCSubFunc_u8 == DSP_REPORT_SNAPSHOT_RECORD_BY_DTC))
				{
	            Dcm_DspRDTCSubFunc_en = DSP_RDTC_UPDATEDISABLED;
				}

            }
            /* If the DTC sent by the tester is not correct */
            else if(DEM_STATUS_WRONG_DTC == stRetGetStatusOfDTC_u8)
            {
                Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
            }

            /*If the DTC KIND or DTC Origin is not correct, or if the DTC Status is not read correctly
              or if DEM returns any other value */
            else
            {
                Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;
            }
        }
        /* Request Length not correct */
        else
        {
            Dcm_DspNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
        }
    }
	if(DSP_RDTC_UPDATEDISABLED==Dcm_DspRDTCSubFunc_en)
	{
	 stRetDisableDTCRecUpdate_u8 = Dem_DisableDTCRecordUpdate(Dsp_RdtcDTC_u32,s_dataDemDTCOrigin_u8);
	  /* Disable the Record Update */
                if ( DEM_DISABLE_DTCRECUP_OK == stRetDisableDTCRecUpdate_u8)
                {
#if(DCM_CFG_DSP_RDTCSUBFUNC_0x04_ENABLED != DCM_CFG_OFF)
                    if (s_dataRDTCSubFunc_u8 == DSP_REPORT_SNAPSHOT_RECORD_BY_DTC)
                    {
                        if(Dcm_DspRDTCRecordNum_u8 == 0xFF)
                        {   /*Change End value of loop to 0xFF */
                            s_nrRDTCLoopEnd_u8   = 0xFF;
                        }
                        else if(Dcm_DspRDTCRecordNum_u8 == 0xFE)
                        {
                            s_nrRDTCLoopEnd_u8 = Dcm_DspRDTCRecordNum_u8;
                        }
                        else
                        {
                            /*Loop end is pre-incremented so that the do-While loop end condition is correctly
                            implemented, when DEM API returns Pending*/
                            s_nrRDTCLoopEnd_u8 = Dcm_DspRDTCRecordNum_u8 + 0x01;
                        }
                    	Dcm_DspRDTCSubFunc_en = DSP_RDTC_GETFFSIZE;
                    }
#endif
#if((DCM_CFG_DSP_RDTCSUBFUNC_0x06_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_RDTCSUBFUNC_0x10_ENABLED != DCM_CFG_OFF))
                    if ((s_dataRDTCSubFunc_u8 == DSP_REPORT_EXTENDED_DATA_RECORD) || (s_dataRDTCSubFunc_u8 == DSP_REPORT_EXTENDED_REC_MIRROR_MEM))
                    {
                        if (Dcm_DspRDTCRecordNum_u8 == 0x00)
                        {
                        	/* FC_VariationPoint_START */
                            /*  0x00 is reserved for future OBD use */
                        	/* FC_VariationPoint_END */
                            Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                        }
                        else
                        {
                            Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFFILLRESP;
                            /* If the tester wants to read only one record of the DTC */
                            if(Dcm_DspRDTCRecordNum_u8 == 0xEF)
                            {
                                s_nrRDTCLoopEnd_u8 = Dcm_DspRDTCRecordNum_u8;
                            }
                            else if(Dcm_DspRDTCRecordNum_u8 < 0xF0)
                            {
                                /*Loop end is pre-incremented so that the do-While loop end condition is correctly
                                implemented, when DEM API returns Pending*/

                                s_nrRDTCLoopEnd_u8 = Dcm_DspRDTCRecordNum_u8 + 0x01;
                            }
                            else if (Dcm_DspRDTCRecordNum_u8 == 0xFE)
                            {
                            	/* FC_VariationPoint_START */
                            	/*Request is for the server to report legislated OBD DTC Extended Data records.
                                This is stored in Record Numbers 0x90 to 0xEF */
                            	/* FC_VariationPoint_END */
                            	/* Set the Record number to 0x90*/
                                Dcm_DspRDTCRecordNum_u8 = 0x90;
                                s_nrRDTCLoopEnd_u8   = 0xF0;
                            }
                            else if (Dcm_DspRDTCRecordNum_u8 == 0xFF)
                            {
                                /*Request is for the server to report all Extended Data records.
                                This is stored in Record Numbers 0x01 to 0xEF */
                                /* Set the Record number to 0x01 */
                                Dcm_DspRDTCRecordNum_u8 = 0x01;
                                s_nrRDTCLoopEnd_u8   = 0xF0;
                            }
                            else
                            {
                                Dcm_DspNegResCode_u8   = DCM_E_REQUESTOUTOFRANGE;
                            }
                        }
                    }
#endif
                }
				   else if (DEM_DISABLE_DTCRECUP_WRONG_DTC==stRetDisableDTCRecUpdate_u8)
       				{
       					/* Set Negative Response */
       					Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
       				}
                else if (DEM_DISABLE_DTCRECUP_PENDING == stRetDisableDTCRecUpdate_u8 )
       				{

       					/*remain in the same state*/
       				}
					else
       				{
       					/* Set Negative Response */
       					Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;

       				}

	}

	 /* State to read multiple records */
	else if (Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFFILLRESP)
	{
        idxLoop_qu8 = 0;
        /* Loop through the maximum number of records that can be read at a time */
        do
        {
            idxLoop_qu8++;
            /* Update the response length to local variable */
#if(DCM_CFG_DSP_RDTCSUBFUNC_0x04_ENABLED != DCM_CFG_OFF)
            if (s_dataRDTCSubFunc_u8 == DSP_REPORT_SNAPSHOT_RECORD_BY_DTC)
            {
                dataFillRespLen_u32 = (pMsgContext->resDataLen);
            }
#endif
#if((DCM_CFG_DSP_RDTCSUBFUNC_0x06_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_RDTCSUBFUNC_0x10_ENABLED != DCM_CFG_OFF))
            if ((s_dataRDTCSubFunc_u8 == DSP_REPORT_EXTENDED_DATA_RECORD) ||(s_dataRDTCSubFunc_u8 == DSP_REPORT_EXTENDED_REC_MIRROR_MEM))
            {
                /* To consider Record number */
                dataFillRespLen_u32 = (pMsgContext->resDataLen + 1u);
            }
#endif
            /* Calculate the remaining buffer length available */
            if (pMsgContext->resMaxDataLen > dataFillRespLen_u32)
            {
                dataRemainBuffer_u32 = (pMsgContext->resMaxDataLen - dataFillRespLen_u32);
            }
            else
            {
                dataRemainBuffer_u32 = 0x00;
            }
                /* Copy the existing buffer size */
                Dcm_DspMaxResDataLen_u16 = (uint16)dataRemainBuffer_u32;

#if(DCM_CFG_DSP_RDTCSUBFUNC_0x04_ENABLED != DCM_CFG_OFF)
            if (s_dataRDTCSubFunc_u8 == DSP_REPORT_SNAPSHOT_RECORD_BY_DTC)
            {
                /* Call the DEM API to get the Freeze frame for the record number */
                dataRetGetFFDataRecByDTC_u8 = Dem_GetFreezeFrameDataByDTC ( Dsp_RdtcDTC_u32,
                                                                     DEM_DTC_KIND_ALL_DTCS,
                                                                     s_dataDemDTCOrigin_u8,
                                                                     Dcm_DspRDTCRecordNum_u8,
                                                                     &pMsgContext->resData[dataFillRespLen_u32],
                                                                     &Dcm_DspMaxResDataLen_u16
                                                                   );
                /* If the Freeze frame is read without any error */
                if(DEM_GET_FFDATABYDTC_OK == dataRetGetFFDataRecByDTC_u8)
                {
                    /* If at least one byte of data is returned from DEM */
                    if(Dcm_DspMaxResDataLen_u16 > 0x00)
                    {
                        /* Calculate the total response length */
                        pMsgContext->resDataLen = (Dcm_DspMaxResDataLen_u16 + dataFillRespLen_u32);
                    }
                    Dcm_DspRDTCRecordNum_u8++;

                }
                /*If DEM requires more time to process the request*/
                else if (DEM_GET_FFDATABYDTC_PENDING == dataRetGetFFDataRecByDTC_u8)
                {
                    /*Change idxLoop_qu8 value to break out of the loop. DEM API has to be called in next raster*/
                    idxLoop_qu8 = DCM_CFG_RDTC_MAXNUMRECREAD;
                    /* Set the variable to TRUE */
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    isPendingReturned_b = TRUE;
                }
                /* If the record number is wrong */
                else if (DEM_GET_FFDATABYDTC_WRONG_RECORDNUMBER == dataRetGetFFDataRecByDTC_u8)
                {
                    if (s_nrRDTCLoopEnd_u8 != 0xFF)
                    {
                        /* If request is for a single Record, set Negative Response*/
                        Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                    }
                    else
                    {
                        /* Increment and continue with the next record number */
                        Dcm_DspRDTCRecordNum_u8++;
                    }
                }
                /* If the DTC number is wrong */
                else if(DEM_GET_FFDATABYDTC_WRONG_DTC == dataRetGetFFDataRecByDTC_u8)
                {
                    /* Set negative response code */
                    Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                }
                /* If there was no free space in buffer */
                else if(DEM_GET_FFDATABYDTC_WRONG_BUFFERSIZE == dataRetGetFFDataRecByDTC_u8)
                {
                    /* Response length is too long */
                    Dcm_DspNegResCode_u8 = DCM_E_RESPONSE_TOO_LONG;
                }
                /* If the DTC Origin or the DTC Kind is not correct or DEM returns any
                other return value */
                else
                {
                    /* Set Negative Response */
                    Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT ;
                }
            }
#endif
#if((DCM_CFG_DSP_RDTCSUBFUNC_0x06_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_RDTCSUBFUNC_0x10_ENABLED != DCM_CFG_OFF))
            if ((s_dataRDTCSubFunc_u8 == DSP_REPORT_EXTENDED_DATA_RECORD) ||(s_dataRDTCSubFunc_u8 == DSP_REPORT_EXTENDED_REC_MIRROR_MEM))
            {
                /* Call the DEM API to get the extended data for the record number */
                dataRetGetExtDataRecByDTC_u8 = Dem_GetExtendedDataRecordByDTC( Dsp_RdtcDTC_u32,
                                                                        DEM_DTC_KIND_ALL_DTCS,
                                                                        s_dataDemDTCOrigin_u8,
                                                                        Dcm_DspRDTCRecordNum_u8,
                                                                        &pMsgContext->resData[dataFillRespLen_u32],
                                                                        &Dcm_DspMaxResDataLen_u16
                                                                       );
                /* If the extended data record is read without any error */
                if(DEM_RECORD_OK == dataRetGetExtDataRecByDTC_u8)
                {
                    /* If at least one byte of data is returned from DEM */
                    if(Dcm_DspMaxResDataLen_u16 > 0x00)
                    {
                        /* Copy the response buffer with Record number */
                        pMsgContext->resData[pMsgContext->resDataLen] = Dcm_DspRDTCRecordNum_u8;

                        /* Calculate the total response length */
                        pMsgContext->resDataLen = (Dcm_DspMaxResDataLen_u16 + dataFillRespLen_u32);
                    }
                    Dcm_DspRDTCRecordNum_u8++;
                }
                /*If DEM requires more time to process the request*/
                else if (DEM_RECORD_PENDING == dataRetGetExtDataRecByDTC_u8)
                {
                    /*Change idxLoop_qu8 value to break out of the loop. DEM API has to be called in next raster*/
                    idxLoop_qu8 = DCM_CFG_RDTC_MAXNUMRECREAD;
                    /* Set the variable to TRUE */
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    isPendingReturned_b = TRUE;
                }
                /* If the record number is wrong */
                else if(DEM_RECORD_WRONG_NUMBER == dataRetGetExtDataRecByDTC_u8)
                {
                    if (s_nrRDTCLoopEnd_u8 != 0xF0)
                    {
                        /*If request is for a single Record, set Negative Response*/
                        Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                    }
                    else
                    {
                        /* Increment and continue with the next record number */
                        Dcm_DspRDTCRecordNum_u8++;
                    }
                }
                /* If the DTC number is wrong */
                else if(DEM_RECORD_WRONG_DTC == dataRetGetExtDataRecByDTC_u8)
                {
                    /* Set negative response code */
                    Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                }
                /* If there was no free space in buffer */
                else if(DEM_RECORD_WRONG_BUFFERSIZE == dataRetGetExtDataRecByDTC_u8)
                {
                    /* Response length is too long */
                    Dcm_DspNegResCode_u8 = DCM_E_RESPONSE_TOO_LONG;
                }
                /* If the DTC Origin or the DTC Kind is not correct or DEM returns any
                other return value */
                else
                {
                    /* Set Negative Response */
                    Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;

                }
            }
#endif
        }while ((idxLoop_qu8 < DCM_CFG_RDTC_MAXNUMRECREAD)             &&
                (0x00 == Dcm_DspNegResCode_u8)                         &&
                (Dcm_DspRDTCRecordNum_u8 < s_nrRDTCLoopEnd_u8));
		/*MR12 RULE VIOLATION: The is required for implementation*/
        if ((Dcm_DspRDTCRecordNum_u8 >= s_nrRDTCLoopEnd_u8) && (isPendingReturned_b == FALSE))
        {
            /* If all the requested record numbers are read, move the state machine to
               DSP_RDTC_SFINIT State */
            Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFINIT;
        }
        else
        {
            /*Max Number of records for a service call are read, or DEM_GET_FFDATABYDTC_PENDING is returned
              by DEM. Therefore, remain in the state DSP_RDTC_SFFILLRESP */
        }
    }
	else
	{
		/* Do nothing */
	}

#if(DCM_CFG_DSP_RDTCSUBFUNC_0x04_ENABLED != DCM_CFG_OFF)
	if (Dcm_DspRDTCSubFunc_en == DSP_RDTC_GETFFSIZE)
	{   /* Call the DEM API to get the size of the Freeze frame for the record number */
		dataRetGetFFDataRecSizeByDTC_u8=Dem_GetSizeOfFreezeFrameByDTC(Dsp_RdtcDTC_u32,
															   DEM_DTC_KIND_ALL_DTCS,
															   DEM_DTC_ORIGIN_PRIMARY_MEMORY,
															   Dcm_DspRDTCRecordNum_u8,
															   &nrSizeOfFreezeFrame_u16);
		if(DEM_GET_SIZEOFFF_OK == dataRetGetFFDataRecSizeByDTC_u8)
		{
			if(pMsgContext->resMaxDataLen >= (uint32)(nrSizeOfFreezeFrame_u16+0x5))
			{
				if(Dcm_DspRDTCRecordNum_u8 == 0xFF)
				{   /* Set the Record number to 0x00 */
					Dcm_DspRDTCRecordNum_u8 = 0x00;
				}
				/*If sufficient buffer size is available, go to next stage */
				Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFFILLRESP;
			}
			else
			{   /* Response length is too long */
				Dcm_DspNegResCode_u8 = DCM_E_RESPONSE_TOO_LONG;
			}
		}
		/*If DEM requires more time to process the request*/
		else if(DEM_GET_SIZEOFFF_PENDING == dataRetGetFFDataRecSizeByDTC_u8)
		{   /* Do nothing, wait for next call */
		}
		/*If the record number or DTC is wrong*/
		else if((DEM_GET_SIZEOFFF_WRONG_RNUM == dataRetGetFFDataRecSizeByDTC_u8)||
				(DEM_GET_SIZEOFFF_WRONG_DTC  == dataRetGetFFDataRecSizeByDTC_u8))
		{   /* set Negative Response*/
			Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
		}
		/* If DTC Origin or Kind is incorrect or any other return value */
		else
		{   /* Set Negative Response */
			Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT ;
		}
	}
#endif


	if(Dcm_DspNegResCode_u8 != 0)
	{
		Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFINIT;
	}

    /* If the state machine is in default state */
    if(DSP_RDTC_SFINIT == Dcm_DspRDTCSubFunc_en)
    {
        /* Call the API to Enable Record update */
        dataRetEnableDTCRecUpdate_u8 = Dem_EnableDTCRecordUpdate();
        (void)dataRetEnableDTCRecUpdate_u8;
        /*Response Data Length is updated while Filling the Response.
        Hence, it need not be updated here*/
    }
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.9.0.0; 0     15.11.2014 MER3KOR
*   CSCRM00730203
* 
* AR40.8.0.0; 2     17.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 1     14.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 0     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.7.0.0; 4     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 3     23.10.2013 MER3KOR
*   CSCRM00442110:[Diagnosis] Support Dem_DisableDTCRecordUpdate() as of AR4.0.3
* 
* AR40.7.0.0; 2     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 1     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
