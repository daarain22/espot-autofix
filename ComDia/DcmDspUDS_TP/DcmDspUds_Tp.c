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
* $Name______:DcmDspUds_Tp$
* $Variant___:AR40.10.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Tp_Inf.h"
#include "DcmCore_DslDsd_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Tp_Priv.h"


#if(DCM_CFG_DSP_TESTERPRESENT_ENABLED != DCM_CFG_OFF)

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_DcmTesterPresent :
 *  This service is used to keep one or multiple servers in a diagnostic session being different than
 *  the defaultSession. Dcm_DcmTesterPresent() function is called by DSD, when TesterPresent service
 *  is recognised (SID set to 0x3E), this service provided in DSP module and configured in DCM
 *  identifier table.
 *
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_DcmTesterPresent (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegRespCode_u8;   /* Local variable to get Negative response code */
    dataNegRespCode_u8 = 0x0u;


	 /* Check if the request Data Length is greater than zero(Minimum Length Check) */
	if(pMsgContext->reqDataLen > 0uL)
	{
       if(pMsgContext->reqData[DCM_TPR_POSITION_SUBFUNC] == DCM_TPR_RESP_REQUIRED)
       {
               /* Check if the request Data Length is equal to 1(Exact length check) */
		       if(pMsgContext->reqDataLen == DCM_TPR_REQ_LEN)
		        {
                  pMsgContext->resDataLen = DCM_TPR_POSITIVE_RESP_LEN;
                  pMsgContext->resData[DCM_TPR_POSITION_SUBFUNC] = 0x00u;
                }
		             /* Incorrect message length */
		        else
		        {
            		/*Set Negative response code */
		          dataNegRespCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
		        }
	   }
            /* sub function not supported */
       else
       {
               /*Set Negative response code */
               dataNegRespCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTED;
       }
    }

	else
	{
		dataNegRespCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
	}


	if(dataNegRespCode_u8 != 0x0u)
    {
        /* Call function to set Negative response code */
        Dcm_SetNegResponse(pMsgContext, dataNegRespCode_u8);
    }

    /* Call function Processing_done to finish processing */
    Dcm_ProcessingDone (pMsgContext);
    return;
}


#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#if(DCM_CFG_DSP_TESTERPRESENTSB_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_DcmTesterPresentSB is a variant of UDS 14229 Tester present which is used for DGS SB reprogramming
 * This tester present gives responses for both 3e and 3e 00 requests. The request without sub function byte
 * being used for DGS SB re-programming.
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_DcmTesterPresentSB (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegRespCode_u8;   /* Local variable to get Negative response code */
    dataNegRespCode_u8 = 0x0u;
    /* Check if the request Data Length is equal to 1 ; UDS Tester Present Case which has Subfunction Byte */
    if(pMsgContext->reqDataLen == DCM_TPR_REQ_LEN)
    {
        /* check whether Subfunction is correct */
        if(pMsgContext->reqData[DCM_TPR_POSITION_SUBFUNC] == DCM_TPR_RESP_REQUIRED)
        {
            /* Set length of response: */
            pMsgContext->resDataLen = DCM_TPR_POSITIVE_RESP_LEN;
            pMsgContext->resData[DCM_TPR_POSITION_SUBFUNC] = 0x00u;
        }
        /* subfunction not supported */
        else
        {
            /*Set Negative response code */
            dataNegRespCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTED;
        }
    }
    /* Request Length Zero Check DGS SB Tester Present Case which does not have SubFunction Byte */
    else if(pMsgContext->reqDataLen == 0x00u)
    {
        /* Set length of response as zero since this is a DGS SB Tester Present */
        pMsgContext->resDataLen = 0x00u;
    }
    else
    {
        /*Set Negative response code */
        dataNegRespCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
    }

    if(dataNegRespCode_u8 != 0x0u)
    {
        /* Call function to set Negative response code */
        Dcm_SetNegResponse(pMsgContext, dataNegRespCode_u8);
    }

    /* Call function Processing_done to finish processing */
    Dcm_ProcessingDone (pMsgContext);
    return;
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
* AR40.10.0.0; 2     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 1     15.06.2015 SUL8KOR
*   CSCRM00881374
* 
* AR40.10.0.0; 0     15.06.2015 SUL8KOR
*   CSCRM00881374
* 
* AR40.8.0.0; 1     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.8.0.0; 0     13.03.2014 CRA4KOR
*   CSCRM00626780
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
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
