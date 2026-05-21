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
* $Name______:DcmAppl_FillPlantModeResponse$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/



/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "DcmDspUds_PlantModeActivation_Inf.h"
#include "DcmAppl.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if (DCM_CFG_DSP_PLANTMODEACTIVATION_ENABLED != DCM_CFG_OFF)

/**
 * @ingroup DCM_TPL
 * DcmAppl_FillPlantModeResponse:-After the successful plant mode activation,application can send a positive response value for the 
 * second request.This one byte response value should be returned from this API.
 * 
 * 
 * @param    None
 * @retval   Returns one byte positive response for the service 0x80
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(uint8,DCM_APPL_CODE) DcmAppl_FillPlantModeResponse(void)
{
	VAR(uint8,AUTOMATIC) retVal = 0x01;
	
	/*TESTCODE-START
	retVal = DcmTest_DcmAppl_FillPlantModeResponse();
	TESTCODE-END*/	
	
	/*Returns one byte positive response for service 0x80*/
	return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
