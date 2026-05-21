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
* $Name______:DcmDspUds_Rdtc_ReportDTCBySevMaskRec$
* $Variant___:AR40.10.0.0$
* $Revision__:4$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Rdtc_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdtc_Priv.h"

#if(DCM_CFG_DSP_RDTCSUBFUNC_0x08_ENABLED != DCM_CFG_OFF)

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
 /**
 **************************************************************************************************
 * Dcm_Dsp_ReportDTCBySeverityMaskRecord :
 *  This function is used to read a list of DTC severity and functional unit information,
 *  which satisfies a client-defined severity mask record
 *
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

#if((DCM_PAGEDBUFFER_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RDTCPAGEDBUFFERSUPPORT != DCM_CFG_OFF))


FUNC(void,DCM_CODE) Dcm_Dsp_ReportDTCBySeverityMaskRecord
                                  (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{

    VAR(uint32,                          AUTOMATIC)  dataDTC_u32;               /* Variable to store DTC */
    VAR(Dcm_MsgLenType,                  AUTOMATIC)  nrResDataLen_u32;        /* Local variable for response length */
    VAR(Dcm_MsgLenType,                  AUTOMATIC)  nrResMaxDataLen_u32;     /* Variable to store max response length */
    VAR(uint16,                          AUTOMATIC)  nrFltDTC_u16;     /* Variable to store number of filtered DTCs */
    VAR(uint8_least,                     AUTOMATIC)  idxLoop_qu8;            /* Variable for loop counter */
    VAR(uint8,                           AUTOMATIC)  dataDTCFunctionalUnit_u8;  /* Variable to store DTC functional unit */
    VAR(uint8,                           AUTOMATIC)  dataStatusAvailMask_u8;
                                                                       /* Variable to store status availability mask */
    VAR(uint8,                           AUTOMATIC)  stDTCStatus_u8;     /* Variable for storing effective status mask */
    VAR(Dem_ReturnSetFilterType,         AUTOMATIC)  dataRetSetDTCFilter_u8;    /* Return value for Dem_SetDTCFilter */
    VAR(Dem_ReturnGetNumberOfFilteredDTCType,AUTOMATIC) dataRetNumFltDTC_u8;
                                                                       /* Return type for Dem_GetNumberOfFilteredDTC */
    VAR(Dem_ReturnGetNextFilteredDTCType,AUTOMATIC)  dataretGetNextFiltDTC_u8;  /* Return from Dem_GetNextFilteredDTC */
    VAR(Dem_DTCSeverityType,             AUTOMATIC)  dataDTCSeverity_u8;        /* Variable to store DTC Severity Mask */

    /* Initialization of local variables */
    Dcm_DspNegResCode_u8     = 0x00;
    dataretGetNextFiltDTC_u8 = DEM_FILTERED_OK;

    /* State machine for Report DTC By Severity Mask */
    /* Initialization state */
    if(Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFINIT)
    {
        /* check for request length */
        if(pMsgContext->reqDataLen == DSP_REPDTCBYSEVMASK_REQLEN )
        {
            /* Store the severity mask to local variable */
            dataDTCSeverity_u8 = pMsgContext->reqData[1] ;

            /*Check for any invalid Severity Bits set*/
            if ((dataDTCSeverity_u8 & 0x1Fu) == 0x00u)
            {
                /* If the available status mask is read successfully */
                if(Dem_GetDTCStatusAvailabilityMask(&dataStatusAvailMask_u8) == E_OK)
                {
                    /* Initializing the filled response length in page and the total filled response length */
                    Dcm_DspRDTCFilledRespLen_u32 = 0x0;
                    Dcm_DspTotalRespLenFilled_u16 = 0x0;

                    /* Set the variable to FALSE to indicate that the zero's should not be filled in page */
					/*MR12 RULE VIOLATION: The is required for implementation*/
                    Dcm_DspFillZeroes_b     = FALSE;

                    /* Copy the status mask to the local variable */
                    stDTCStatus_u8 = pMsgContext->reqData[2];

                    /* Fill the response bytes */
                    pMsgContext->resData[0] = DSP_REPORT_DTC_BY_SEVERITY_MASK;
                    pMsgContext->resData[1] = dataStatusAvailMask_u8;
                    pMsgContext->resDataLen = 0x02;

                    /*Get the effective status mask*/
                    stDTCStatus_u8 = (stDTCStatus_u8 & dataStatusAvailMask_u8);

                    if(stDTCStatus_u8 != 0x0)
                    {
                        /*Call API to set the DTC Filter */
                        dataRetSetDTCFilter_u8 = Dem_SetDTCFilter(   stDTCStatus_u8,
                                                                 DEM_DTC_KIND_ALL_DTCS,
                                                                 DEM_DTC_FORMAT_UDS,
                                                                 DEM_DTC_ORIGIN_PRIMARY_MEMORY,
                                                                 DEM_FILTER_WITH_SEVERITY_YES,
                                                                 dataDTCSeverity_u8,
                                                                 DEM_FILTER_FOR_FDC_NO
                                                             );
                        if (dataRetSetDTCFilter_u8 == DEM_FILTER_ACCEPTED)
                        {
                            /* Move the state to fill the response */
                            Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFCALCNUMDTC;
                        }
                        else
                        {
                            /*Set Negative Response*/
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
            else
            {
                /*Set Negative Response*/
                Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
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

            if(nrFltDTC_u16 !=0)
            {
                /* Calculate total response length */
                pMsgContext->resDataLen = (Dcm_MsgLenType)((Dcm_MsgLenType)(nrFltDTC_u16 * 0x06u) + (Dcm_MsgLenType)0x02);
				/*MR12 RULE VIOLATION: The is required for implementation*/
                if((Dcm_Dsld_CheckTotalResponseLength(pMsgContext->resDataLen)!=FALSE) && (pMsgContext->resMaxDataLen > 7u))
                {
                    /* Set the variable to FALSE to indicate that the first page is not sent */
					/*MR12 RULE VIOLATION: The is required for implementation*/
                    Dcm_DspFirstPageSent_b  = FALSE;

                    /* Move the state to next state */
                    Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFFILLRESP;

                    Dcm_adrUpdatePage_pfct = &Dcm_Dsp_RDTCUpdatePage;

                    /* Call the DCm API and start Paged processing */
                    Dcm_StartPagedProcessing(pMsgContext);

                    /* Update the response length variables */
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

    /* State to get the filtered DTC, severity, status and functional unit information from DEM */
    else if( Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFFILLRESP)
    {
        idxLoop_qu8 = 0;

        /* Store the maximum response length in local variable */
        nrResMaxDataLen_u32 = Dcm_DspRDTCMaxRespLen_u32;

        /* Loop for maximum number of DTC's to read in a cycle */
        do
        {
            idxLoop_qu8++;
            /* Get the DTC, severity, status and functional unit from DEM */
            dataretGetNextFiltDTC_u8 = Dem_GetNextFilteredDTCAndSeverity(&dataDTC_u32,
                                                                     &stDTCStatus_u8,
                                                                     &dataDTCSeverity_u8,
                                                                     &dataDTCFunctionalUnit_u8);
            /* If the DTC was filtered without any error */
            if(dataretGetNextFiltDTC_u8 == DEM_FILTERED_OK)
            {
                /* Copy the response length to local variable */
                nrResDataLen_u32 = Dcm_DspRDTCFilledRespLen_u32;

                /* Fill the response buffer with DTC and status */
                Dcm_DspRDTCRespBufPtr_u8[nrResDataLen_u32] = dataDTCSeverity_u8;
                nrResDataLen_u32++;
                Dcm_DspRDTCRespBufPtr_u8[nrResDataLen_u32] = dataDTCFunctionalUnit_u8;
                nrResDataLen_u32++;
                Dcm_DspRDTCRespBufPtr_u8[nrResDataLen_u32] = (uint8)(dataDTC_u32>>16u);
                nrResDataLen_u32++;
                Dcm_DspRDTCRespBufPtr_u8[nrResDataLen_u32] = (uint8)(dataDTC_u32>>8u);
                nrResDataLen_u32++;
                Dcm_DspRDTCRespBufPtr_u8[nrResDataLen_u32] = (uint8)(dataDTC_u32);
                nrResDataLen_u32++;
                Dcm_DspRDTCRespBufPtr_u8[nrResDataLen_u32] = stDTCStatus_u8;
                nrResDataLen_u32++;

                /* Copy back the response length to static variable */
                Dcm_DspRDTCFilledRespLen_u32 = nrResDataLen_u32;

                /* Update the total response length filled with the bytes filled in the response in this iteration*/
                Dcm_DspTotalRespLenFilled_u16 = (uint16)(Dcm_DspTotalRespLenFilled_u16 + 0x06);

                /* Check if total response length filled is greater than actual response length calculated */
                if(Dcm_DspTotalRespLenFilled_u16 >=  pMsgContext->resDataLen)
                {
                    dataretGetNextFiltDTC_u8 = DEM_FILTERED_NO_MATCHING_DTC;
                }
            }
            /* If more time is needed to get the filtered DTC */
            else if(dataretGetNextFiltDTC_u8 == DEM_FILTERED_PENDING)
            {
                break;
            }
            /* If all the DTC's are read completely */
            else if(dataretGetNextFiltDTC_u8 == DEM_FILTERED_NO_MATCHING_DTC)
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
			/*MR12 RULE VIOLATION: The is required for implementation*/
            if((dataretGetNextFiltDTC_u8 == DEM_FILTERED_NO_MATCHING_DTC) || (((Dcm_DspRDTCFilledRespLen_u32 + 0x06u) > nrResMaxDataLen_u32) && (Dcm_IsProtocolIPCanFD()!=FALSE))|| ((Dcm_DspRDTCFilledRespLen_u32>=7u)&&(Dcm_IsProtocolIPCanFD()==FALSE)))
            {

                /* If first page is not sent yet */
				/*MR12 RULE VIOLATION: The is required for implementation*/
                if(Dcm_DspFirstPageSent_b == FALSE)
                {
                    /* Set the variable to TRUE indicating first page is sent */
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    Dcm_DspFirstPageSent_b = TRUE;
                }


                if(dataretGetNextFiltDTC_u8 == DEM_FILTERED_NO_MATCHING_DTC)
                {
                    /* Calculating the number of remaining number of bytes to be filled in response */
                    nrResDataLen_u32 = pMsgContext->resDataLen - Dcm_DspTotalRespLenFilled_u16;

                    Dcm_Dsp_RDTCFillZero(nrResDataLen_u32);
                }

                /* Move the state to next state */
                Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFTXPAGE;

                /* Send the page for transmission */
                Dcm_ProcessPage(Dcm_DspRDTCFilledRespLen_u32);

                /* Reset the response length */
                Dcm_DspRDTCFilledRespLen_u32 = 0x0;

                /* Change the return so that the loop won't get executed again */
                dataretGetNextFiltDTC_u8 = DEM_FILTERED_NO_MATCHING_DTC;
            }

        }while((idxLoop_qu8 < DCM_CFG_RDTC_MAXNUMDTCREAD) && (dataretGetNextFiltDTC_u8 == DEM_FILTERED_OK));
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
        nrResDataLen_u32 = pMsgContext->resDataLen - Dcm_DspTotalRespLenFilled_u16;

        Dcm_Dsp_RDTCFillZero(nrResDataLen_u32);

        /* Move the state to next state */
        Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFTXPAGE;

        /* Send the page for transmission */
        Dcm_ProcessPage(Dcm_DspRDTCFilledRespLen_u32);

        Dcm_DspRDTCFilledRespLen_u32 = 0;
    }
}

#else

FUNC(void,DCM_CODE) Dcm_Dsp_ReportDTCBySeverityMaskRecord
                                  (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{

    VAR(uint32,                          AUTOMATIC)  dataDTC_u32;               /* Variable to store DTC */
    VAR(Dcm_MsgLenType,                  AUTOMATIC)  nrResDataLen_u32;        /* Local variable for response length */
    VAR(Dcm_MsgLenType,                  AUTOMATIC)  nrResMaxDataLen_u32;     /* Variable to store max response length */
    VAR(uint8_least,                     AUTOMATIC)  idxLoop_qu8;            /* Variable for loop counter */
    VAR(uint8,                           AUTOMATIC)  dataDTCFunctionalUnit_u8;  /* Variable to store DTC functional unit */
    VAR(uint8,                           AUTOMATIC)  dataStatusAvailMask_u8; /* Variable to fill status availability mask*/
    VAR(Dem_ReturnSetFilterType,      AUTOMATIC)     dataRetSetDTCFilter_u8;    /* Return value for Dem_SetDTCFilter */
    VAR(Dem_ReturnGetNextFilteredDTCType,AUTOMATIC)  dataretGetNextFiltDTC_u8;  /* Return from Dem_GetNextFilteredDTC */
    VAR(uint8,                           AUTOMATIC)  stDTCStatus_u8;          /* Variable for available status mask */
    VAR(Dem_DTCSeverityType,             AUTOMATIC)  dataDTCSeverity_u8;        /* Variable to store DTC Severity Mask */


    /* Initialization of local variables */
    Dcm_DspNegResCode_u8     = 0x00;

    /* State machine for Report DTC By Severity Mask  */
    /* Initialization state */
    if(Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFINIT)
    {
        /* check for request length */
        if(pMsgContext->reqDataLen == DSP_REPDTCBYSEVMASK_REQLEN )
        {
            /* Store the severity mask to local variable */
            dataDTCSeverity_u8 = pMsgContext->reqData[1] ;

            /*Check for any invalid Severity Bits set*/
            if ((dataDTCSeverity_u8 & 0x1Fu) == 0x00u)
            {
                /* If the available status mask is read successfully */
                if(Dem_GetDTCStatusAvailabilityMask(&dataStatusAvailMask_u8) == E_OK)
                {
                    /* Copy the status mask to the local variable */
                    stDTCStatus_u8 = pMsgContext->reqData[2];

                    /* Fill the response bytes */
                    pMsgContext->resData[0] = DSP_REPORT_DTC_BY_SEVERITY_MASK;
                    pMsgContext->resData[1] = dataStatusAvailMask_u8;
                    pMsgContext->resDataLen = 0x02;

                    /*Get the effective status mask*/
                    stDTCStatus_u8 = (stDTCStatus_u8 & dataStatusAvailMask_u8);

                    if(stDTCStatus_u8 != 0x0)
                    {
                        /*Call API to set the DTC Filter */
                        dataRetSetDTCFilter_u8 = Dem_SetDTCFilter(   stDTCStatus_u8,
                                                                 DEM_DTC_KIND_ALL_DTCS,
                                                                 DEM_DTC_FORMAT_UDS,
                                                                 DEM_DTC_ORIGIN_PRIMARY_MEMORY,
                                                                 DEM_FILTER_WITH_SEVERITY_YES,
                                                                 dataDTCSeverity_u8,
                                                                 DEM_FILTER_FOR_FDC_NO
                                                             );
                        if (dataRetSetDTCFilter_u8 == DEM_FILTER_ACCEPTED)
                        {
                            /* Move the state to fill the response */
                            Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFFILLRESP;
                        }
                        else
                        {
                            /*Set Negative Response*/
                            Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                        }
                    }
                    else
                    {
                        /* Do nothing. Response buffer is already filled with subfunction and availability status */
                    }

                }
                /* Status mask is not read properly from DEM */
                else
                {
                    /* Set Negative response */
                    Dcm_DspNegResCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
                }
            }
            else
            {
                /*Set Negative Response*/
                Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
            }
        }

        /* Request Length not correct */
        else
        {
            /* Set Negative response */
            Dcm_DspNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
        }
    }
    /* State to get the filtered DTC , severity , status and functional unit information from DEM */
    else if( Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFFILLRESP)
    {
        idxLoop_qu8 = 0;

        /* Copy the maximum response length */
        nrResMaxDataLen_u32 = pMsgContext->resMaxDataLen;

        /* Copy the response length */
        nrResDataLen_u32 = pMsgContext->resDataLen;

        /* Loop for maximum number of DTC's to read in a cycle */
        do
        {
            idxLoop_qu8++;
            /* Get the DTC, severity, status and functional unit from DEM */
            dataretGetNextFiltDTC_u8 = Dem_GetNextFilteredDTCAndSeverity(&dataDTC_u32,
                                                                     &stDTCStatus_u8,
                                                                     &dataDTCSeverity_u8,
                                                                     &dataDTCFunctionalUnit_u8);
            /* If the DTC was filtered without any error */
            if(dataretGetNextFiltDTC_u8 == DEM_FILTERED_OK)
            {
                /* Check if the response buffer is available for filling the response */
                if((nrResDataLen_u32 + 0x06u) <= nrResMaxDataLen_u32)
                {
                    /* Fill the response buffer with DTC and status */
                    pMsgContext->resData[nrResDataLen_u32] = dataDTCSeverity_u8;
                    nrResDataLen_u32++;
                    pMsgContext->resData[nrResDataLen_u32] = dataDTCFunctionalUnit_u8;
                    nrResDataLen_u32++;
                    pMsgContext->resData[nrResDataLen_u32] = (uint8)(dataDTC_u32>>16u);
                    nrResDataLen_u32++;
                    pMsgContext->resData[nrResDataLen_u32] = (uint8)(dataDTC_u32>>8u);
                    nrResDataLen_u32++;
                    pMsgContext->resData[nrResDataLen_u32] = (uint8)(dataDTC_u32);
                    nrResDataLen_u32++;
                    pMsgContext->resData[nrResDataLen_u32] = stDTCStatus_u8;
                    nrResDataLen_u32++;
                }
                else
                {
                    /* Response buffer exceeded - set negative response code */
                    Dcm_DspNegResCode_u8 = DCM_E_RESPONSE_TOO_LONG;
                }
            }
            /* If more time is needed to get the filtered DTC */
            else if(dataretGetNextFiltDTC_u8 == DEM_FILTERED_PENDING)
            {
                break;
            }
            /* If all the DTC's are read completely */
            else if(dataretGetNextFiltDTC_u8 == DEM_FILTERED_NO_MATCHING_DTC)
            {
                /*Reset State to DSP_RDTC_SFINIT*/
                Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFINIT;
                idxLoop_qu8            = DCM_CFG_RDTC_MAXNUMDTCREAD;
            }
            /* If DEM returns DEM_FILTERED_WRONG_DTCKIND */
            else
            {
                Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;
            }
        }while((idxLoop_qu8 < DCM_CFG_RDTC_MAXNUMDTCREAD) && (Dcm_DspNegResCode_u8==0));

        /* Update the message table with response data length */
        pMsgContext->resDataLen = nrResDataLen_u32;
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
