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
* $Class_____:C_TPL$
* $Name______:DcmAppl_DcmIgnoreNRC21AndResetS3Timer$
* $Variant___:AR40.7.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmIgnoreNRC21AndResetS3Timer : This API is called by DCM if the request which needs to be rejected with NRC 0x21 is a functional\n
 *  tester present request with suppress positive bit set (3E 80) in the request when there is a already some\n
 *  higher/same priority request under processing. User needs to analyse the protocol ID for action before return\n
 * \param  ProtocolId: Protocol ID of the received functional request\m
 *
 * @param[in]  ProtocolId            Protocol ID of the received functional request
 * @param[out] none
 *
 * @retval     Std_ReturnType E_OK:     Reject NRC 21 and Restart S3 Timer for Functional Tester present
 *                            E_NOT_OK: Respond to Functional Tester present with NRC 0x21
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmIgnoreNRC21AndResetS3Timer(VAR(Dcm_ProtocolType,AUTOMATIC) dataProtocolId_u8)
{
    VAR(Std_ReturnType,AUTOMATIC) retVal = E_NOT_OK;
    PARAM_UNUSED(dataProtocolId_u8);

	/*TESTCODE-START
	retVal = DcmTest_DcmAppl_DcmIgnoreNRC21AndResetS3Timer(dataProtocolId_u8);
	TESTCODE-END*/

	return (retVal);

}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

