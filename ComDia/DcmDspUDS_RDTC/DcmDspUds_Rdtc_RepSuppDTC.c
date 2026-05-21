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
* $Name______:DcmDspUds_Rdtc_RepSuppDTC$
* $Variant___:AR40.10.0.0$
* $Revision__:4$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Rdtc_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdtc_Priv.h"

#if((DCM_CFG_DSP_RDTCSUBFUNC_0x02_ENABLED != DCM_CFG_OFF)|| \
    (DCM_CFG_DSP_RDTCSUBFUNC_0x0A_ENABLED != DCM_CFG_OFF)|| \
    (DCM_CFG_DSP_RDTCSUBFUNC_0x15_ENABLED != DCM_CFG_OFF)|| \
/* FC_VariationPoint_START */ \
    (DCM_CFG_DSP_RDTCSUBFUNC_0x13_ENABLED != DCM_CFG_OFF)|| \
/* FC_VariationPoint_END */ \
    (DCM_CFG_DSP_RDTCSUBFUNC_0x0F_ENABLED != DCM_CFG_OFF))

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_ReportSupportedDTC :
 *  This function is used to implement the following subfunctions:
 *  0x02( Report DTC By Status Mask       )
 *  0x0A( Report Supported DTCs           )
 *  0x15( Report DTC By Permanent Status  )
 *  0x0F( Report Mirror Memory DTC By StatusMask  )
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

#if((DCM_PAGEDBUFFER_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RDTCPAGEDBUFFERSUPPORT != DCM_CFG_OFF))


FUNC(void,DCM_CODE) Dcm_Dsp_ReportSupportedDTC (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR(uint32,                              AUTOMATIC) dataDTC_u32;       /* Variable to store DTC */
    VAR(uint8_least,                         AUTOMATIC) idxLoop_qu8;    /* Variable for loop counter */
    VAR(Dcm_MsgLenType,                      AUTOMATIC) nrRespLen_u32;   /* Local variable for response length */
    VAR(Dcm_MsgLenType,                      AUTOMATIC) nrResMaxDataLen_u32;  /* Variable to store max response length */
    VAR(uint16,                              AUTOMATIC) nrFltDTC_u16; /* Variable to store number of filtered DTCs */
    VAR(uint8,                               AUTOMATIC) nrReqLength_u8;  /*Variable to store request length */
    VAR(uint8,                               AUTOMATIC) dataStatusAvailMask_u8;
                                                                       /* Variable to store status availability mask */
    VAR(uint8,                               AUTOMATIC) stDTCStatus_u8;  /* Variable to store effective status mask */
    VAR(Dem_ReturnGetNextFilteredDTCType,    AUTOMATIC) dataRetGetNextFiltDTC_u8;
                                                                       /* Return type for Dem_GetNextFilteredDTC */
    VAR(Dem_ReturnGetNumberOfFilteredDTCType,AUTOMATIC) dataRetNumFltDTC_u8;
                                                                       /* Return type for Dem_GetNumberOfFilteredDTC */
    VAR(Dem_ReturnSetFilterType,             AUTOMATIC) dataRetSetDTCFilter_u8; /* Return type for Dem_SetDTCFilter */
    VAR(uint8,                               AUTOMATIC) dataSubfunc_u8;    /* Local variable to store the subfunction */
    VAR(Dem_DTCOriginType,                   AUTOMATIC) dataDemDTCOrigin_u8;  /* Local variable to store the memory type */
    VAR(Dem_DTCKindType,                     AUTOMATIC) dataDemDTCKind_u8;    /* Local variable to store the DTC Kind */

    /* Initialization of local variables */
    dataRetGetNextFiltDTC_u8 = DEM_FILTERED_OK;
    Dcm_DspNegResCode_u8     = 0x0;

    /* State machine for Report Supported DTC */

    /* Initialization state */
    if(Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFINIT)
    {
        /* Copy the subfunction parameter to the local variable */
        dataSubfunc_u8 = pMsgContext->reqData[0];
        /* Update the request length for sub functions 0xA and 0x15 */
        nrReqLength_u8 = DSP_RDTC_0A_15_REQLEN;

        #if((DCM_CFG_DSP_RDTCSUBFUNC_0x02_ENABLED != DCM_CFG_OFF)|| \
		/* FC_VariationPoint_START */ \
			(DCM_CFG_DSP_RDTCSUBFUNC_0x13_ENABLED != DCM_CFG_OFF)|| \
		/* FC_VariationPoint_END */ \
		(DCM_CFG_DSP_RDTCSUBFUNC_0x0F_ENABLED != DCM_CFG_OFF))
		/* Check if the subfunction is 0x02,0x13 or 0x0F */

		if(	(dataSubfunc_u8 == DSP_REPORT_DTC_BY_STATUS_MASK)||\
				/* FC_VariationPoint_START */ \
				(dataSubfunc_u8 == DSP_REPORT_OBD_DTC_BY_STATUS_MASK)||\
				/* FC_VariationPoint_END */ \
				(dataSubfunc_u8 == DSP_REPORT_MIRROR_MEMORY_DTC))
		{   /* Update the request length */
			nrReqLength_u8 = DSP_REPDTCBYSTMASK_REQLEN;
		}

#endif
		/* Check for request length */
		if(pMsgContext->reqDataLen == nrReqLength_u8)
		{
			/* If the available status mask is read successfully */
			if(Dem_GetDTCStatusAvailabilityMask(&dataStatusAvailMask_u8) == E_OK)
			{
				/* Initializing the filled response length in page and the total filled response length */
				Dcm_DspRDTCFilledRespLen_u32 = 0x00;
				Dcm_DspTotalRespLenFilled_u16 = 0x00;
				/* Set the variable to FALSE to indicate that the zero's should not be filled in page */
				/*MR12 RULE VIOLATION: The is required for implementation*/
				Dcm_DspFillZeroes_b     = FALSE;

                /* Fill the response bytes */
                pMsgContext->resData[0] = dataSubfunc_u8;
                pMsgContext->resData[1] = dataStatusAvailMask_u8;
                pMsgContext->resDataLen = 0x02;

                stDTCStatus_u8 = dataStatusAvailMask_u8;

                #if((DCM_CFG_DSP_RDTCSUBFUNC_0x02_ENABLED != DCM_CFG_OFF)|| \
		/* FC_VariationPoint_START */ \
					(DCM_CFG_DSP_RDTCSUBFUNC_0x13_ENABLED != DCM_CFG_OFF)|| \
		/* FC_VariationPoint_END */ \
                    (DCM_CFG_DSP_RDTCSUBFUNC_0x0F_ENABLED != DCM_CFG_OFF))
                /* Check if the subfunction is 0x02,0x13 or 0x0F */
                if((dataSubfunc_u8 == DSP_REPORT_DTC_BY_STATUS_MASK) || \
				/* FC_VariationPoint_START */ \
			(dataSubfunc_u8 == DSP_REPORT_OBD_DTC_BY_STATUS_MASK) || \
				/* FC_VariationPoint_END */ \
			(dataSubfunc_u8 == DSP_REPORT_MIRROR_MEMORY_DTC))
                {
                    stDTCStatus_u8 = pMsgContext->reqData[1];
                    /* Calculate the effective status mask */
                    stDTCStatus_u8 = (dataStatusAvailMask_u8 & stDTCStatus_u8);
                }
                #endif

                /* If the status mask is 0 */
                if(stDTCStatus_u8 != 0x0)
                {
                    /* Assign the DTC Origin as Primary memory */
                    dataDemDTCOrigin_u8 = DEM_DTC_ORIGIN_PRIMARY_MEMORY;
                    /* Assign the Dtc kind as all DTCs*/
                    dataDemDTCKind_u8 = DEM_DTC_KIND_ALL_DTCS;

                    #if((DCM_CFG_DSP_RDTCSUBFUNC_0x0A_ENABLED != DCM_CFG_OFF)|| \
                        (DCM_CFG_DSP_RDTCSUBFUNC_0x15_ENABLED != DCM_CFG_OFF))
                    /* If the subfunction sent is 0x0A or 0x15 */
                    if((dataSubfunc_u8 == DSP_REPORT_SUPPORTED_DTCS) ||
                       (dataSubfunc_u8 == DSP_REPORT_DTC_PERMANENT_STATUS))
                    {
                        /* Status Mask assigned 0x00 , to filter all DTCs */
                        stDTCStatus_u8 = DSP_REPORT_ALL_DTC;
                    }
                    /* If the sunfunction sent is 0x15 */
                    if(dataSubfunc_u8 == DSP_REPORT_DTC_PERMANENT_STATUS)
                    {
                        /* Assign the DTC Origin as Permanent memory */
                        dataDemDTCOrigin_u8 = DEM_DTC_ORIGIN_PERMANENT_MEMORY;
                    }
                    #endif

                    #if(DCM_CFG_DSP_RDTCSUBFUNC_0x0F_ENABLED != DCM_CFG_OFF)
                    /* Check if the subfunction is 0x0F */
                    if(dataSubfunc_u8 == DSP_REPORT_MIRROR_MEMORY_DTC)
                    {
                        /* Assign the DTC Origin as Mirror memory */
                        dataDemDTCOrigin_u8 = DEM_DTC_ORIGIN_MIRROR_MEMORY;
                    }
                    #endif
			/* FC_VariationPoint_START */
					#if(DCM_CFG_DSP_RDTCSUBFUNC_0x13_ENABLED != DCM_CFG_OFF)
                   /* Check if the subfunction is 0x13 */
                   if(dataSubfunc_u8 == DSP_REPORT_OBD_DTC_BY_STATUS_MASK)
                   {
                       /* Assign the DTC kind as emission related OBD */
                	   dataDemDTCKind_u8 = DEM_DTC_KIND_EMISSION_REL_DTCS;
                   }
                   #endif
			/* FC_VariationPoint_END */

                    /* Set the DTC Filter in DEM */
                    dataRetSetDTCFilter_u8 = Dem_SetDTCFilter( stDTCStatus_u8,
                    									   dataDemDTCKind_u8,
                    									   DEM_DTC_FORMAT_UDS,
                                                           dataDemDTCOrigin_u8,
                                                           DEM_FILTER_WITH_SEVERITY_NO,
                                                           DEM_SEVERITY_NO_SEVERITY,
                                                           DEM_FILTER_FOR_FDC_NO
                                                         );

                    /* If the Filter Mask sent is accepted by DEM */
                    if(dataRetSetDTCFilter_u8 == DEM_FILTER_ACCEPTED)
                    {
                        /* Move the state to fill the response */
                        Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFCALCNUMDTC;
                    }
                    /* Filter Mask not accepted by DEM */
                    else
                    {
                        /* Set Negative response */
                        Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                    }
                }
                else
                {
                    /* Do Nothing */
                }
            }
            /* Status mask is not read properly from DEM */
            else
            {
                /* Set Negative response */
                Dcm_DspNegResCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
            }
        }
        /* Request Length not correct */
        else
        {
            /* Set Negative response */
            Dcm_DspNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
        }
    }

    /* State to calculate the number of filtered DTC */
    if(Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFCALCNUMDTC)
    {
        /* Call the DEM API to get filtered number of DTC */
        dataRetNumFltDTC_u8 = Dem_GetNumberOfFilteredDTC(&nrFltDTC_u16);

        /* If filtered DTC number is obtained without error */
        if(dataRetNumFltDTC_u8 == DEM_NUMBER_OK)
        {
            /* Check if number of filtered DTCs is nonzero */
            if(nrFltDTC_u16 !=0)
            {
                /* Calculate total response length */
                /*MR12 RULE VIOLATION: An expression which is the result of a ~ or << operation has been cast to a wider type. MISRA C:2012 Rule-10.8 */
                pMsgContext->resDataLen = (Dcm_MsgLenType)((Dcm_MsgLenType)(nrFltDTC_u16 << 0x02u) + (Dcm_MsgLenType)0x02);
				/*MR12 RULE VIOLATION: The is required for implementation*/
                if(Dcm_Dsld_CheckTotalResponseLength(pMsgContext->resDataLen)!=FALSE)
                {
                    /* Set variable to FALSE to indicate that first page has not been sent */
					/*MR12 RULE VIOLATION: The is required for implementation*/
                    Dcm_DspFirstPageSent_b  = FALSE;

                    /* Move the state to next state */
                    Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFFILLRESP;

                    Dcm_adrUpdatePage_pfct = &Dcm_Dsp_RDTCUpdatePage;

                    /* Call the DCM API and start Paged processing */
                    Dcm_StartPagedProcessing(pMsgContext);

                    /* Update the filled response length variable and total response length filled */
                    Dcm_DspRDTCFilledRespLen_u32 = 0x02;
                    Dcm_DspTotalRespLenFilled_u16 = 0x02;
                }
                else
                {
                    /* Response buffer exceeded - set negative response code */
                    Dcm_DspNegResCode_u8     = DCM_E_RESPONSE_TOO_LONG;
                }
            }
            else
            {
                /* Move the state to default state */
                Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFINIT;
            }
        }
        /* If more time is needed for getting the number of filtered DTC */
        else if(dataRetNumFltDTC_u8 == DEM_NUMBER_PENDING)
        {
            /* Do nothing - remain in the same state and call the API again */
        }
        else
        {
            /* Set negative response */
            Dcm_DspNegResCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
        }
    }

    /* State to get the filtered DTC and status from DEM */
    else if(Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFFILLRESP)
    {
        idxLoop_qu8 = 0;
        /* Store the maximum response length in local variable */
        nrResMaxDataLen_u32 = Dcm_DspRDTCMaxRespLen_u32;

        /* loop till the maximum DTC's are read and the filtered DTC is read without error */
        do
        {
            idxLoop_qu8++;
            /* Call the DEM API and read DTC and its status */
            dataRetGetNextFiltDTC_u8 = Dem_GetNextFilteredDTC(&dataDTC_u32, &stDTCStatus_u8);

            /* If the DTC is filtered without error */
            if(dataRetGetNextFiltDTC_u8 == DEM_FILTERED_OK)
            {
                /* Copy the response length to local variable */
                nrRespLen_u32 = Dcm_DspRDTCFilledRespLen_u32;

                /* Fill the response buffer */
                Dcm_DspRDTCRespBufPtr_u8[nrRespLen_u32] = (uint8)(dataDTC_u32 >> 16u);
                nrRespLen_u32++;
                Dcm_DspRDTCRespBufPtr_u8[nrRespLen_u32] = (uint8)(dataDTC_u32 >> 8u);
                nrRespLen_u32++;
                Dcm_DspRDTCRespBufPtr_u8[nrRespLen_u32] = (uint8)(dataDTC_u32);
                nrRespLen_u32++;
                Dcm_DspRDTCRespBufPtr_u8[nrRespLen_u32] = stDTCStatus_u8;
                nrRespLen_u32++;

                /* Copy back the response length to static variable */
                Dcm_DspRDTCFilledRespLen_u32 = nrRespLen_u32;

                /* Update the total response length filled with the bytes filled in the response in this iteration*/
                Dcm_DspTotalRespLenFilled_u16 = (uint16)(Dcm_DspTotalRespLenFilled_u16 + 0x04u);

                /* Check if total response length filled is greater than actual response length calculated */
                if(Dcm_DspTotalRespLenFilled_u16 >=  pMsgContext->resDataLen)
                {
                    dataRetGetNextFiltDTC_u8 = DEM_FILTERED_NO_MATCHING_DTC;
                }

            }
            /* If more time is needed to get the filtered DTC */
            else if(dataRetGetNextFiltDTC_u8 == DEM_FILTERED_PENDING)
            {
                /* Nothing to do - Remain in the same state */
                break;
            }
            /* If all the filtered DTC's are read */
            else if(dataRetGetNextFiltDTC_u8 == DEM_FILTERED_NO_MATCHING_DTC)
            {

               /* Do nothing */
            }
            else
            {
                /* Check if first page is already sent or not */
				/*MR12 RULE VIOLATION: The is required for implementation*/
                if(Dcm_DspFirstPageSent_b == FALSE)
                {
                    /* Set Negative response */
                    Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;
                }
                /* First page is already sent so NRC cannot be set */
                else
                {
                    /* Call process page with zero length to stop the response transmission immediately */
                    Dcm_ProcessPage(0);

                    /* Move the state to default state */
                    Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFINIT;
                }
            }

            /* Check if the buffer overflow happens or all filtered DTC's are read */
            /* MR12 RULE VIOLATION: The right hand operand of '&&' or '||' has side effects - The statements inside needs to be executed only if all the conditions are satisfied */
            if((dataRetGetNextFiltDTC_u8 == DEM_FILTERED_NO_MATCHING_DTC) ||  (((Dcm_DspRDTCFilledRespLen_u32 + 0x04u) > nrResMaxDataLen_u32) && (Dcm_IsProtocolIPCanFD()!=FALSE))||((Dcm_DspRDTCFilledRespLen_u32>=7u)&&(FALSE == Dcm_IsProtocolIPCanFD())))
            {
                /* If first page is not sent yet */
				/*MR12 RULE VIOLATION: The is required for implementation*/
                if(Dcm_DspFirstPageSent_b == FALSE)
                {
                    /* Set the variable to TRUE indicating first page is sent */
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    Dcm_DspFirstPageSent_b = TRUE;
                }

                if(dataRetGetNextFiltDTC_u8 == DEM_FILTERED_NO_MATCHING_DTC)
                {
                    /* Calculating the number of remaining number of bytes to be filled in response */
                	nrRespLen_u32 = pMsgContext->resDataLen - Dcm_DspTotalRespLenFilled_u16;

                    Dcm_Dsp_RDTCFillZero(nrRespLen_u32);
                }

                /* Move the state to next state */
                Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFTXPAGE;

                /* Send the page for transmission */
                Dcm_ProcessPage(Dcm_DspRDTCFilledRespLen_u32);

                /* Reset the response length */
                Dcm_DspRDTCFilledRespLen_u32 = 0x0;

                /* Change the return so that the loop won't get executed again */
                dataRetGetNextFiltDTC_u8 = DEM_FILTERED_NO_MATCHING_DTC;
            }

        }while((idxLoop_qu8 < DCM_CFG_RDTC_MAXNUMDTCREAD) && (dataRetGetNextFiltDTC_u8 == DEM_FILTERED_OK));
    }
	else
	{
		/* Do nothing */
	}


    if(Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFTXPAGE)
    {
        /* Wait in this state for transmission of page */
    }

    /* State where zero's are filled in page if total response length filled is less than actual response length */
    if(Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFFILLZERO)
    {
        /* Calculating the number of remaining number of bytes to be filled in response */
    	nrRespLen_u32 = pMsgContext->resDataLen - Dcm_DspTotalRespLenFilled_u16;

        Dcm_Dsp_RDTCFillZero(nrRespLen_u32);

        /* Move the state to next state */
        Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFTXPAGE;

        /* Send the page for transmission */
        Dcm_ProcessPage(Dcm_DspRDTCFilledRespLen_u32);

        Dcm_DspRDTCFilledRespLen_u32 = 0;
    }
}

#else

FUNC(void,DCM_CODE) Dcm_Dsp_ReportSupportedDTC (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR(uint32,                           AUTOMATIC) dataDTC_u32;            /* Variable to store DTC */
    VAR(Dcm_MsgLenType,                   AUTOMATIC) nrRespLen_u32;        /* Local variable for response length */
    VAR(Dcm_MsgLenType,                   AUTOMATIC) nrResMaxDataLen_u32;  /* Variable to store max response length */
    VAR(uint8_least,                      AUTOMATIC) idxLoop_qu8;         /* Variable for loop counter */
    VAR(uint8,                            AUTOMATIC) nrReqLength_u8;       /*Variable to store request length */
    VAR(uint8,                            AUTOMATIC) stDTCStatus_u8;       /* Variable to store effective status mask */
    VAR(uint8,                            AUTOMATIC) dataStatusAvailMask_u8;
                                                                       /* Variable to store status availability mask */
    VAR(uint8,                            AUTOMATIC) dataSubfunc_u8;         /* Local variable to store the subfunction */
    VAR(Dem_DTCOriginType,                AUTOMATIC) dataDemDTCOrigin_u8;       /* Local variable to store the memory type */
    VAR(Dem_DTCKindType,                     AUTOMATIC) dataDemDTCKind_u8;    /* Local variable to store the DTC Kind */
    VAR(Dem_ReturnSetFilterType,       AUTOMATIC) dataRetSetDTCFilter_u8; /* Return type for Dem_SetDTCFilter */
    VAR(Dem_ReturnGetNextFilteredDTCType, AUTOMATIC) dataRetGetNextFiltDTC_u8; /* Return type for Dem_GetNextFilteredDTC */


    /* Initialization of local variables */
    Dcm_DspNegResCode_u8      = 0x0;

    /* State machine for Report Supported DTC */

        /* Initialization state */
    if(Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFINIT)
    {
        /* Copy the subfunction parameter to the local variable */
        dataSubfunc_u8 = pMsgContext->reqData[0];

        nrReqLength_u8 = DSP_RDTC_0A_15_REQLEN;

        #if((DCM_CFG_DSP_RDTCSUBFUNC_0x02_ENABLED != DCM_CFG_OFF)|| \
		/* FC_VariationPoint_START */ \
		    (DCM_CFG_DSP_RDTCSUBFUNC_0x13_ENABLED != DCM_CFG_OFF)|| \
		/* FC_VariationPoint_END */ \
            (DCM_CFG_DSP_RDTCSUBFUNC_0x0F_ENABLED != DCM_CFG_OFF))
        /* Check if the subfunction is 0x02,0x13 or 0x0F */
        if((dataSubfunc_u8 == DSP_REPORT_DTC_BY_STATUS_MASK) || \
				/* FC_VariationPoint_START */ \
           (dataSubfunc_u8 == DSP_REPORT_OBD_DTC_BY_STATUS_MASK) || \
				/* FC_VariationPoint_END */ \
           (dataSubfunc_u8 == DSP_REPORT_MIRROR_MEMORY_DTC))
        {   /* Update the request length */
            nrReqLength_u8 = DSP_REPDTCBYSTMASK_REQLEN;
        }
        #endif

        /* check for request length */
        if(pMsgContext->reqDataLen == nrReqLength_u8)
        {
            /* If the available status mask is read successfully */
            if(Dem_GetDTCStatusAvailabilityMask(&dataStatusAvailMask_u8) == E_OK)
            {
                /* Fill the response bytes */
                pMsgContext->resData[0] = dataSubfunc_u8;
                pMsgContext->resData[1] = dataStatusAvailMask_u8;
                pMsgContext->resDataLen = 0x02;

                /* Store Status Availability mask in stDTCStatus_u8 for S/F 0x0A and 0x15 */
                stDTCStatus_u8            = dataStatusAvailMask_u8;

                #if((DCM_CFG_DSP_RDTCSUBFUNC_0x02_ENABLED != DCM_CFG_OFF)|| \
		/* FC_VariationPoint_START */ \
		            (DCM_CFG_DSP_RDTCSUBFUNC_0x13_ENABLED != DCM_CFG_OFF)|| \
		/* FC_VariationPoint_END */ \
                    (DCM_CFG_DSP_RDTCSUBFUNC_0x0F_ENABLED != DCM_CFG_OFF))
                /* Check if the subfunction is 0x02, 0x13 or 0x0F */
                if((dataSubfunc_u8 == DSP_REPORT_DTC_BY_STATUS_MASK) || \
				/* FC_VariationPoint_START */ \
                   (dataSubfunc_u8 == DSP_REPORT_OBD_DTC_BY_STATUS_MASK) || \
				/* FC_VariationPoint_END */ \
                   (dataSubfunc_u8 == DSP_REPORT_MIRROR_MEMORY_DTC))
                {
                    stDTCStatus_u8 = pMsgContext->reqData[1];
                    /* Calculate the effective status mask */
                    stDTCStatus_u8 = (dataStatusAvailMask_u8 & stDTCStatus_u8);
                }
                #endif
                /* If the status mask is 0 */
                if(stDTCStatus_u8 != 0x0u)
                {
                    /* Assign the DTC Origin as Primary memory */
                    dataDemDTCOrigin_u8 = DEM_DTC_ORIGIN_PRIMARY_MEMORY;
                    /* Assign the DTC kind as ALL DTCs */
                    dataDemDTCKind_u8 = DEM_DTC_KIND_ALL_DTCS;

                    #if((DCM_CFG_DSP_RDTCSUBFUNC_0x0A_ENABLED != DCM_CFG_OFF)|| \
                        (DCM_CFG_DSP_RDTCSUBFUNC_0x15_ENABLED != DCM_CFG_OFF))
                    /* If subfunction sent is 0x0A or 0x15 */
                    if((dataSubfunc_u8 == DSP_REPORT_SUPPORTED_DTCS)||
                       (dataSubfunc_u8 == DSP_REPORT_DTC_PERMANENT_STATUS))
                    {
                        /* Status Mask assigned 0x00, to filter all DTCs */
                        stDTCStatus_u8 = DSP_REPORT_ALL_DTC;
                    }
                    /* If the sunfunction sent is to read the DTC status in Permanent memory (0x15) */
                    if(dataSubfunc_u8 == DSP_REPORT_DTC_PERMANENT_STATUS)
                    {
                        /* Assign the DTC Origin as Permanent memory */
                        dataDemDTCOrigin_u8 = DEM_DTC_ORIGIN_PERMANENT_MEMORY;
                    }
                    #endif

                    #if(DCM_CFG_DSP_RDTCSUBFUNC_0x0F_ENABLED != DCM_CFG_OFF)
                    /* Check if the subfunction is 0x0F */
                    if(dataSubfunc_u8 == DSP_REPORT_MIRROR_MEMORY_DTC)
                    {
                        /* Assign the DTC Origin as Mirror memory */
                        dataDemDTCOrigin_u8 = DEM_DTC_ORIGIN_MIRROR_MEMORY;
                    }
                    #endif
			/* FC_VariationPoint_START */
					#if(DCM_CFG_DSP_RDTCSUBFUNC_0x13_ENABLED != DCM_CFG_OFF)
                    /* Check if the subfunction is 0x13 */
                    if(dataSubfunc_u8 == DSP_REPORT_OBD_DTC_BY_STATUS_MASK)
                    {
                        /* Assign the DTC kind as emission related OBD*/
                    	dataDemDTCKind_u8 = DEM_DTC_KIND_EMISSION_REL_DTCS;
                    }
                    #endif
			/* FC_VariationPoint_END */

                    /* Set the DTC Filter in DEM */
                    dataRetSetDTCFilter_u8 = Dem_SetDTCFilter( stDTCStatus_u8,
                    									   dataDemDTCKind_u8,
                    									   DEM_DTC_FORMAT_UDS,
                                                           dataDemDTCOrigin_u8,
                                                           DEM_FILTER_WITH_SEVERITY_NO,
                                                           DEM_SEVERITY_NO_SEVERITY,
                                                           DEM_FILTER_FOR_FDC_NO
                                                         );
                    /* If the Filter Mask sent is accepted by DEM */
                    if(dataRetSetDTCFilter_u8 == DEM_FILTER_ACCEPTED)
                    {
                        /* Move the state to fill the response */
                        Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFFILLRESP;
                    }
                    /* Filter Mask not accepted by DEM */
                    else
                    {
                        /* Set Negative response */
                        Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                    }
                }
                else
                {
                    /* Do nothing. Response buffer already filled with subfunction and status availability mask */
                }
            }
            /* Status mask is not read properly from DEM */
            else
            {
                /* Set Negative response */
                Dcm_DspNegResCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
            }
        }
        /* Request Length not correct */
        else
        {
            /* Set Negative response */
            Dcm_DspNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
        }
    }

    /* State to get the filtered DTC and status from DEM */
    else if(Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFFILLRESP)
    {
        idxLoop_qu8 = 0x00;
        /* Copy the maximum response length */
        nrResMaxDataLen_u32 = pMsgContext->resMaxDataLen;

        /* Copy the response length */
        nrRespLen_u32 = pMsgContext->resDataLen;

        /* Loop for maximum number of DTC's to read in a cycle */
        do
        {
            idxLoop_qu8++;
            /* Get the DTC filtered and its status from DEM */
            dataRetGetNextFiltDTC_u8 = Dem_GetNextFilteredDTC(&dataDTC_u32, &stDTCStatus_u8);

            /* If the DTC was filtered without any error */
            if(dataRetGetNextFiltDTC_u8 == DEM_FILTERED_OK)
            {
                /* Check if the response buffer is available for filling the response */
                if((nrRespLen_u32 + 0x04u) <= nrResMaxDataLen_u32)
                {
                    /* Fill the response buffer with DTC and status */
                    pMsgContext->resData[nrRespLen_u32] = (uint8)(dataDTC_u32 >> 16u);
                    nrRespLen_u32++;
                    pMsgContext->resData[nrRespLen_u32] = (uint8)(dataDTC_u32 >> 8u);
                    nrRespLen_u32++;
                    pMsgContext->resData[nrRespLen_u32] = (uint8)(dataDTC_u32);
                    nrRespLen_u32++;
                    pMsgContext->resData[nrRespLen_u32] = stDTCStatus_u8;
                    nrRespLen_u32++;
                }
                else
                {
                    /* Response buffer exceeded - set negative response code */
                    Dcm_DspNegResCode_u8     = DCM_E_RESPONSE_TOO_LONG;
                }
            }
            /* If more time is needed to get the filtered DTC */
            else if(dataRetGetNextFiltDTC_u8 == DEM_FILTERED_PENDING)
            {
                /* Nothing to do - Remain in the same state */
                break;
            }
            /* If all the DTC's are read completely */
            else if(dataRetGetNextFiltDTC_u8 == DEM_FILTERED_NO_MATCHING_DTC)
            {

                /*Reset State to DSP_RDTC_SFINIT*/
                Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFINIT;
                idxLoop_qu8            = DCM_CFG_RDTC_MAXNUMDTCREAD;
            }
            else
            {
                /* Some problems has occurred in DEM while reading DTC */
                Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;
            }
        }while((idxLoop_qu8 < DCM_CFG_RDTC_MAXNUMDTCREAD) && (Dcm_DspNegResCode_u8==0));


        /* Update the message table with response data length */
        pMsgContext->resDataLen = nrRespLen_u32;
    }
	else
	{
		/* Do nothing */
	}
}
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
* AR40.10.0.0; 4     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 3     17.06.2015 GET1COB
*   CSCRM00765070
* 
* AR40.10.0.0; 2     19.04.2015 GET1COB
*   CSCRM00783074
* 
* AR40.10.0.0; 1     18.03.2015 GET1COB
*   CSCRM00783074
* 
* AR40.10.0.0; 0     17.03.2015 MER3KOR
*   CSCRM00783074
* 
* AR40.9.0.0; 0     15.11.2014 MER3KOR
*   CSCRM00730203
* 
* AR40.8.0.0; 0     03.04.2014 CRA4KOR
*   CSCRM00631437
* 
* AR40.7.0.0; 3     09.12.2013 CRA4KOR
*   CSCRM00606064
* 
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
