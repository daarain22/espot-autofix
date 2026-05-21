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
* $Name______:DcmAppl_DcmCheckWDBIReqLen$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Wdbi_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

/**
 * @ingroup DCM_TPL
 *  DcmAppl_DcmCheckWDBIReqLen :
 *  This function is used by the application to perform the exact length checkfor the request in case variable length signals are configured for the requested DID.\n
 *  As per the current implementation of WDBI service in Dcm, if there is one variable length signal configured, then no other signals are allowed to be configured for that DID.
 *  So, the passed length parameter to this callback function shall include the request length of only one variable length signal.
 *
 * @param[in]        nrDID_u16  : Received DID in the request \n
 * @param[in]        dataReqLen_u32 : Length of the received request excluding the DID(length of the variable length signal in the request).\n
 *
 * @retval           Std_ReturnType    : E_OK:     If the request length is correct.\n
 *                                       E_NOT_OK: If the request length is incorrect. \n
 *                                                 In this case, Dcm shall trigger NRC 0x13(DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT) in the response
 */


#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_WRITEDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmCheckWDBIReqLen(VAR(uint16,AUTOMATIC) nrDID_u16, VAR(uint32,AUTOMATIC) dataReqLen_u32)
{

    VAR(Std_ReturnType,AUTOMATIC) retVal = E_OK;
    (void)nrDID_u16;
    (void)dataReqLen_u32;

    /*TESTCODE-START
    retVal=DcmTest_DcmAppl_DcmCheckWDBIReqLen(nrDID_u16,dataReqLen_u32);
    TESTCODE-END*/

    return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /* #if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_WRITEDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF) */
