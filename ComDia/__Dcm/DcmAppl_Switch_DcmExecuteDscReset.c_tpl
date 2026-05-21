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
* $Name______:DcmAppl_Switch_DcmExecuteDscReset$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/


#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED != DCM_CFG_OFF) && (DCM_CFG_STORING_ENABLED != DCM_CFG_OFF) )
 /**
 *  @ingroup DCM_TPL
 *  DcmAppl_Switch_DcmExecuteDscReset :-\n
 *  Inform the application to execute reset where the reset is triggered due to DSC service
 *  when used for jump to boot
 *
 * @SessionLevel_u8      Session level used for jump
 *
 * @retval     None
 *
 */

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
 FUNC(void,DCM_APPL_CODE)  DcmAppl_Switch_DcmExecuteDscReset(VAR(uint8,AUTOMATIC) SessionLevel_u8)
 {
    (void)SessionLevel_u8;
	/*TESTCODE-START
	//DcmTest_DcmAppl_Switch_DcmExecuteEcuReset();
	TESTCODE-END*/
 }

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif
