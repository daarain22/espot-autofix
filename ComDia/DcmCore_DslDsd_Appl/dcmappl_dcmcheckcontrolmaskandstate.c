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
* $Name______:DcmAppl_DcmCheckControlMaskAndState$
* $Variant___:AR40.7.0.2$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Iocbi_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF) )

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmCheckControlMaskAndState :-\n
 * This api will be invoked from IOCBI service, if the control mask or control status bits are present in the request.
 * The application shall return E_OK, if the bits are valid.
 * Nrc 0x31 will be triggered to the tester, if E_OK is not returned from the application
 * @param[in]  nrDID_u16: Currently active DID
 * @param[in]  dataIoParam_u8: Requeste IO parameter value
 * @param[in]  adrCtlStateAndMask_pcst: Control state and control mask bytes received from tester
 * @param[in]  dataCtlStateAndMaskLen_u16: Control state and control mask byte length
 *
 * @retval     E_OK	:		if control mask and control status bytes are valid
 * @retval     E_NOT_OK :	if control mask and control status bytes are not valid
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC (Std_ReturnType, DCM_APPL_CODE) DcmAppl_DcmCheckControlMaskAndState(VAR(uint16,AUTOMATIC) nrDID_u16, VAR(uint8,AUTOMATIC) dataIoParam_u8,
													P2CONST(uint8, AUTOMATIC, DCM_APPL_DATA) adrCtlStateAndMask_pcst,VAR(uint16,AUTOMATIC) dataCtlStateAndMaskLen_u16
													)
{
    VAR(uint16,AUTOMATIC) dataControlMaskLen_u16;
    VAR (Dcm_DIDIndexType_tst,DCM_VAR) idxIocbiDidIndexType_st;
    VAR(Std_ReturnType,AUTOMATIC) retVal;
    PARAM_UNUSED(nrDID_u16);
    PARAM_UNUSED(dataIoParam_u8);
    PARAM_UNUSED(adrCtlStateAndMask_pcst);
    PARAM_UNUSED(dataCtlStateAndMaskLen_u16);
    retVal = E_OK;
	/*Customer specific code can be added here
	  Sample code for calculation of the size of control mask */
	if (Dcm_GetIndexOfDID (nrDID_u16,&idxIocbiDidIndexType_st) == E_OK)
	{
		dataControlMaskLen_u16 = (uint16)((uint16)((uint32)(Dcm_DIDConfig[idxIocbiDidIndexType_st.idxIndex_u16].nrSig_u16-1)/8)+1);
		PARAM_UNUSED(dataControlMaskLen_u16);
	}
	else
	{
		retVal = E_NOT_OK;
	}


	/* TESTCODE-START*/
	// retVal=DcmTest_DcmAppl_DcmCheckControlMaskAndState(nrDID_u16,dataIoParam_u8,adrCtlStateAndMask_pcst,dataCtlStateAndMaskLen_u16);
	/* TESTCODE-END */

	return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /* (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF) */

