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
* $Name______:DcmAppl_DcmModifyResponse$
* $Variant___:AR40.8.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#include "DcmCore_DslDsd_Inf.h"

/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmModifyResponse :\n
 *  This function is provided to allow the application to conditionally modify the responses from all the services.
 *  a) For negative response, the application can modify only the NRC value.
    b) For positive response, application can add only the additional bytes to the response. But modification of the contents filled by the service is not allowed.
    c) Application is not allowed to transform the positive response to  the negative response and vice versa.\n
    d) If the project does not want the modification of the response, the Appl function need not be modified and can be retained as it is. But the *nrBufSize_pu32 (modified response length)
       has to be made zero explicitly.

 *
 * @param[in]           dataSid_u8			Active Service Identifier
 * @param[in]           dataNRC_u8          Negative response code to indicate application about the type of response
 * 											i.e. whether the response is positive or negative.
 * @param[inout]		adrBufPtr_pu8		Buffer provided to application for filling the additional information in case of positive response.
 * 											Buffer provided to application for modifying the NRC value alone in case of negative response.
 * @param[inout] 		nrBufSize_pu32		[in] Available response buffer length
 * 											[out] Response length filled by application
 *
 * @retval          	None
 */

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void, DCM_APPL_CODE) DcmAppl_DcmModifyResponse (
									VAR(uint8,AUTOMATIC) dataSid_u8,
									VAR(uint8,AUTOMATIC) dataNRC_u8,
									P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) adrBufPtr_pu8,
									P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) nrBufSize_pu32
							   		)
{
    /*mba2si: *nrBufSize_pu32 = 0 must be set or the transmit SduLength is to high an CanTp will not send a response*/
    PARAM_UNUSED(dataSid_u8);
    PARAM_UNUSED(dataNRC_u8);
    PARAM_UNUSED(adrBufPtr_pu8);
    *nrBufSize_pu32 = 0;
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
