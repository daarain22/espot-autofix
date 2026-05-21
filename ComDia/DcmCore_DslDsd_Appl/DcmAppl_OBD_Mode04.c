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
* $Name______:DcmAppl_OBD_Mode04$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspObd_Mode4_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if (DCM_CFG_DSPOBDSUPPORT_ENABLED != DCM_CFG_OFF)

/**
 * @ingroup DCM_TPL
 * DcmAppl_OBD_Mode04 :-\n
 * Appl functions for check conditions for OBD Service 0x04 :\n
 *     These functions are called by the OBD Service 0x04 clear all emission related diagnostic information
 *     in this function, conditions like ignition is ON, engine is not running is checked if the conditions are
 *     satisfied then returns E_OK state to service handler 0x04.
 *
 * @param[in]      None
 *
 * @retval        Return value type is: Std_ReturnType\n
 *                check the conditions 'ignition is ON' and 'Engine is not running 'then return E_OK.\n
 *                if any of the condition (ignition ON,engine is not running) fails then return E_NOT_OK.\n
 *                Return value: E_OK, E_NOT_OK\n
 */
#if(DCM_CFG_DSP_OBDMODE4_ENABLED != DCM_CFG_OFF)
#include "DcmDspObd_Mode4_Priv.h"
#include "DcmAppl.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_OBD_Mode04(void)
{
    VAR(Std_ReturnType,AUTOMATIC) retVal = E_OK;
	/*TESTCODE-START
	retVal = DcmTest_DcmAppl_OBD_Mode04();
	TESTCODE-END*/
	
	return retVal;
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#endif
