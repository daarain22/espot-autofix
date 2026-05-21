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
* $Name______:DcmAppl_DcmGetNRCForMinLengthCheck$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmGetNRCForMinLengthCheck : The API is used by application to get the NRC to be returned\n
 * as minimum length check has failed for vendor specific service supporting sub function\n
 *
 * @param[in]  dataProtocolId_u8    Protocol identifier of the protocol on which the request was received
 * @param[in]  dataSid_u8           Service Identifier of the service in the request
 * @param[out] dataErrorCode_tpu8   Pointer to Negative Response Code, OUT Parameter
 *
 * @retval     void
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_DcmGetNRCForMinLengthCheck (
                                    VAR(Dcm_ProtocolType, AUTOMATIC) dataProtocolId_u8,
                                    VAR(uint8,AUTOMATIC) dataSid_u8,
                                    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) dataErrorCode_pu8
                                                                )
{
    PARAM_UNUSED(dataProtocolId_u8);
    PARAM_UNUSED(dataSid_u8);
	*dataErrorCode_pu8 =0x00;


	/*TESTCODE-START
	DcmTest_DcmAppl_DcmGetNRCForMinLengthCheck(dataProtocolId_u8,dataSid_u8,dataErrorCode_pu8);
	TESTCODE-END*/

}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
