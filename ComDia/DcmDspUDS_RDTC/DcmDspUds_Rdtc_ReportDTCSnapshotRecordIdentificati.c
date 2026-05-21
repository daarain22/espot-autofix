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
* $Name______:DcmDspUds_Rdtc_ReportDTCSnapshotRecordIdentificati$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Rdtc_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdtc_Priv.h"


#if(DCM_CFG_DSP_RDTCSUBFUNC_0x03_ENABLED != DCM_CFG_OFF)

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_ReportDTCSnapshotRecordIdentification :
 * Report corresponding DTCs and Record numbers for all FreezeFrame records present in primary memory of ECU (0x03)
 * Response to this subfunction shall include the DTC followed by the Record number for all the records

 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_Dsp_ReportDTCSnapshotRecordIdentification (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA)
                                                                                                          pMsgContext)
{
    VAR(uint32,                          AUTOMATIC) dataDTC_u32;          /* Variable to store DTC */
    VAR(uint16,                          AUTOMATIC) nrFiltRec_u16;
														   /* Local variable to store the number of filtered records */
    VAR(Dcm_MsgLenType,                  AUTOMATIC) nrResDataLen_u32;   /* Local variable for response length */
    VAR(Dcm_MsgLenType,                  AUTOMATIC) nrResMaxDataLen_u32;/* Local variable to store max response length */
    VAR(uint8_least,                     AUTOMATIC) idxLoop_qu8;       /* Local variable for loop counter */
    VAR(uint8,                           AUTOMATIC) dataRecordNum_u8;           /* Variable to store Record Number */
    VAR(Dem_ReturnGetNextFilteredDTCType,AUTOMATIC) dataRetGetNextFiltRec_u8;
																	  /* Return Value for Dem_GetNextFilteredRecord */
    VAR(Dem_ReturnSetFilterType,         AUTOMATIC) dataRetSetDTCFilterForRec_u8; /* Return Value for Dem_SetDTCFilter */

	Dcm_DspNegResCode_u8 = 0;  /* Initialization to zero - No error */

    /* Initial state */
    if( Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFINIT )
    {
        /* check for request length */
        if(pMsgContext->reqDataLen == DSP_RDTC_03_REQUEST_LENGTH)
        {
            /* Set the DTC Filter for records in DEM */
            dataRetSetDTCFilterForRec_u8 = Dem_SetFreezeFrameRecordFilter(DEM_DTC_FORMAT_UDS,&nrFiltRec_u16);

            /* If the Filter is accepted by DEM */
            if(dataRetSetDTCFilterForRec_u8 == DEM_FILTER_ACCEPTED)
            {
				pMsgContext->resData[0] = DSP_REPORT_DTC_SNAPSHOT_RECORD;
                pMsgContext->resDataLen = 0x01;

                /* Move the state to fill the response */
                Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFFILLRESP;
            }
            /* If Filter is not accepted by DEM */
            else
            {
                /* Set Negative response */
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

    /* State to get the DTC and record number of filtered records from DEM */
    else if( Dcm_DspRDTCSubFunc_en == DSP_RDTC_SFFILLRESP )
    {
        /* Initialize idxLoop_qu8 to zero */
        idxLoop_qu8 = 0x00;
        dataRetGetNextFiltRec_u8 = DEM_FILTERED_OK;

        /* Copy the Maximum response length into local variable */
        nrResMaxDataLen_u32 = pMsgContext->resMaxDataLen;

        /* Copy the response data length to local variable */
        nrResDataLen_u32 = pMsgContext->resDataLen;

        /* Loop for maximum number of records to read in a cycle */
        while((idxLoop_qu8 < DCM_CFG_RDTC_MAXNUMRECREAD) &&(dataRetGetNextFiltRec_u8 == DEM_FILTERED_OK))
        {
            idxLoop_qu8++;
            /* Get the  DTC and record number of the filtered record from DEM */
            dataRetGetNextFiltRec_u8 = Dem_GetNextFilteredRecord(&dataDTC_u32, &dataRecordNum_u8);

            /* If the record was filtered without any error */
            if(dataRetGetNextFiltRec_u8 == DEM_FILTERED_OK)
            {
                /* Check if the response buffer is available for filling the response */
                if((nrResDataLen_u32 + 0x04u) <= nrResMaxDataLen_u32)
                {
                    /* Fill the response buffer with DTC and status */
                    pMsgContext->resData[nrResDataLen_u32] = (uint8)(dataDTC_u32 >> 16u);
                    nrResDataLen_u32++;
                    pMsgContext->resData[nrResDataLen_u32] = (uint8)(dataDTC_u32 >> 8u);
                    nrResDataLen_u32++;
                    pMsgContext->resData[nrResDataLen_u32] = (uint8)(dataDTC_u32);
                    nrResDataLen_u32++;
                    pMsgContext->resData[nrResDataLen_u32] = dataRecordNum_u8;
                    nrResDataLen_u32++;
                }
                else
                {
                    /* Response buffer exceeded - set negative response code */
                    Dcm_DspNegResCode_u8     = DCM_E_RESPONSE_TOO_LONG;
                }
            }
            /* If more time is needed to get the DTC number and record number of the filtered record */
            else if(dataRetGetNextFiltRec_u8 == DEM_FILTERED_PENDING)
            {
                /* Nothing to be done */
            }
            /* If all the records are read completely */
            else if(dataRetGetNextFiltRec_u8 == DEM_FILTERED_NO_MATCHING_DTC)
            {
                /* Reset the status to default state */
                Dcm_DspRDTCSubFunc_en = DSP_RDTC_SFINIT;
            }
            else
            {
                /* Some problems has occurred in DEM while reading DTC number and record number of filtered record */
                Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;
            }
        }

        /* Update the response length */
        pMsgContext->resDataLen = nrResDataLen_u32;
    }
	else
	{
		/* Do nothing */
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
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.9.0.0; 0     15.11.2014 MER3KOR
*   CSCRM00730203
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
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 1     16.05.2013 CRA4KOR
*   CSCRM00525978
*   Revert back the Comasso changes in Dcm
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.4.0.0; 1     12.11.2012 GIN9COB
*   CSCRM00442204
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
