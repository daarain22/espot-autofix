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
* $Name______:DcmDspUds_Rdtc_RepSeverityOfDTC$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Rdtc_Inf.h"
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdtc_Priv.h"

#if(DCM_CFG_DSP_RDTCSUBFUNC_0x09_ENABLED != DCM_CFG_OFF)

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_ReportSeverityInfoOfDTC :
 * This function is used to read the Severity and Functional unit information of DTC.
 *
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_Dsp_ReportSeverityOfDTC (
                                            P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext
                                                            )
{
    VAR(uint32,AUTOMATIC)          dataDTC_u32;                 /* Local variable for getting DTC from request*/
    VAR(uint8,AUTOMATIC)           dataHighByte_u8;             /* Local variable to copy byte 1 of request */
    VAR(uint8,AUTOMATIC)           dataMiddleByte_u8;           /* Local variable to copy byte 2 of request */
    VAR(uint8,AUTOMATIC)           dataLowByte_u8;              /* Local variable to copy byte 3 of request */
    VAR( uint8,AUTOMATIC)		   stDTCStatus_u8;        /* Variable to store the DTC status */
	VAR(uint8,AUTOMATIC)           dataFunctionalUnit_u8;       /* Local variable to store functional unit information */
    VAR(Dem_ReturnGetStatusOfDTCType,AUTOMATIC)    dataRetGetStatusOfDTC_u8;    /* Return type of Dem_GetStatusOfDTC */
    VAR(Dem_ReturnGetSeverityOfDTCType,AUTOMATIC)  dataRetGetSeverityOfDTC_u8;  /*Return type of Dem_GetSeverityOfDTC */
	VAR(Dem_ReturnGetFunctionalUnitOfDTCType,AUTOMATIC) dataRetGetFuncUnitOfDTC_u8;
	                                                                     /*Return type of Dem_GetFunctionalUnitOfDTC */

    VAR(Dem_DTCSeverityType, AUTOMATIC) dataDTCSeverity_u8; /*Variable to get the severity of DTC */

    VAR(uint8,AUTOMATIC)  dataRDTC0x09StMask_u8;         /* variable to calculate available status mask */

    /* Initialization of variables */
    Dcm_DspNegResCode_u8 = 0x00;
    /* Check for the correct request length */
    if(pMsgContext->reqDataLen == DSP_RDTC_09_REQUEST_LENGTH)
    {
        /* copy the 3 byte DTC into Dsp_RdtcDTC_u32 from request*/
        dataHighByte_u8     =   pMsgContext->reqData[0x01];
        dataMiddleByte_u8   =   pMsgContext->reqData[0x02];
        dataLowByte_u8      =   pMsgContext->reqData[0x03];
        dataDTC_u32         =   dataHighByte_u8;
        dataDTC_u32         =   (dataDTC_u32 << 0x8u);
        dataDTC_u32         =   (dataDTC_u32 | dataMiddleByte_u8);
        dataDTC_u32         =   (dataDTC_u32 << 0x8u);
        dataDTC_u32         =   (dataDTC_u32 | dataLowByte_u8);

        /* Get the DTC Status Availability Mask */
        if(Dem_GetDTCStatusAvailabilityMask(&dataRDTC0x09StMask_u8) == E_OK)
        {
            /* Call DEM API to get the status of DTC sent from tester */
            dataRetGetStatusOfDTC_u8 = Dem_GetStatusOfDTC(dataDTC_u32,
                                                    DEM_DTC_KIND_ALL_DTCS,
                                                    DEM_DTC_ORIGIN_PRIMARY_MEMORY,
                                                    &stDTCStatus_u8
                                                  );

            /* If the available status mask is read successfully */
            if(dataRetGetStatusOfDTC_u8 == DEM_STATUS_OK)
            {
                /* Get the Severity of the DTC */
                dataRetGetSeverityOfDTC_u8 = Dem_GetSeverityOfDTC(dataDTC_u32,&dataDTCSeverity_u8);
                /* If the Severity of DTC was read without any errors OR */
                /* If the severity information is not available for this DTC */
                if((dataRetGetSeverityOfDTC_u8 == DEM_GET_SEVERITYOFDTC_OK)||
                   (dataRetGetSeverityOfDTC_u8 == DEM_GET_SEVERITYOFDTC_NOSEVERITY))
                {
					dataRetGetFuncUnitOfDTC_u8 = Dem_GetFunctionalUnitOfDTC(dataDTC_u32,&dataFunctionalUnit_u8);
					if(dataRetGetFuncUnitOfDTC_u8 == DEM_GET_SEVERITYOFDTC_OK)
					{
						/* Fill the response buffer */
						pMsgContext->resData[0x00] = pMsgContext->reqData[0x0]; /* Sub function */
						pMsgContext->resData[0x01] = dataRDTC0x09StMask_u8;      /* Availability Mask */

						/* If the return type is DEM_GET_SEVERITYOFDTC_NOSEVERITY then severity information is filled as 0x00*/
						if(dataRetGetSeverityOfDTC_u8 == DEM_GET_SEVERITYOFDTC_NOSEVERITY)
						{
							dataDTCSeverity_u8 = 0x00;
						}
						pMsgContext->resData[0x02] = dataDTCSeverity_u8;   /* DTC Severity */
						pMsgContext->resData[0x03] = dataFunctionalUnit_u8; /* Functional Unit */
						pMsgContext->resData[0x04] = dataHighByte_u8;            /* DTC High Byte */
						pMsgContext->resData[0x05] = dataMiddleByte_u8;          /* DTC Middle Byte */
						pMsgContext->resData[0x06] = dataLowByte_u8;             /* DTC Low Byte */
						pMsgContext->resData[0x07] = stDTCStatus_u8;  /* DTC Status */
						pMsgContext->resDataLen    = 0x08;
					}
					else
					{
						Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
					}
                }
                else if(dataRetGetSeverityOfDTC_u8 == DEM_GET_SEVERITYOFDTC_WRONG_DTC)
                {
                    Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                }
                else
                {
                    Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;
                }
            }
            /* If the DTC sent by the tester is not correct */
            else if(dataRetGetStatusOfDTC_u8 == DEM_STATUS_WRONG_DTC)
            {
                Dcm_DspNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
            }
            else
            {
                Dcm_DspNegResCode_u8 = DCM_E_GENERALREJECT;
            }
        }
        /* If the available status mask is not correct */
        else
        {
            Dcm_DspNegResCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
        }
    }
    else
    {
        /* Request Length not correct */
        Dcm_DspNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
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
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.3.0.0; 0     03.01.2012 GET1COB
*   Integration finding fix
* 
* AR40.1.0.0; 2     29.09.2011 GET1COB
*   Camel case for file names
* 
* AR40.1.0.0; 1     27.09.2011 OPI2KOR
*   Integration of AR40.1.0.0 changes from AR40.1.0.0_INT variant
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
