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
* $Name______:DcmAppl_DcmGetPermissionForMemoryAccess_u8$
* $Variant___:AR40.7.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Uds_Prot.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if ((DCM_CFG_DSP_WRITEMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_READMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_DYNAMICALLYDEFINEIDENTIFIER_ENABLED != DCM_CFG_OFF)\
		|| (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF))

/**
 *@ingroup DCM_TPL
 * DcmAppl_DcmGetPermissionForMemoryAccess_u8: Appl function to check the address access permission
 *
 *
 *
 *  @param[in]	    adrMemoryAddress_u32	:	Starting address of the server memory address to be copied
 *  @param[in]	    dataDataLength_u32		:	Number of bytes in memory data
 *  @param[in]	    dataDirection_en		:	Read/Write Request
 *
 *  @retval   	    E_OK	: access to the address location permitted
 *		    E_NOT_OK    : access to the address location denied
 *
 */

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
 FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmGetPermissionForMemoryAccess_u8(
																	VAR(uint32,  AUTOMATIC) adrMemoryAddress_u32,
																	VAR(uint32,  AUTOMATIC) dataDataLength_u32,
																	VAR(Dcm_Direction_t,AUTOMATIC) dataDirection_en
																   )
 {
    VAR(Std_ReturnType,AUTOMATIC) retVal = E_OK;
	/* User / Application should add the necessary code to check the address location read and write access permissions */
    PARAM_UNUSED(adrMemoryAddress_u32);
    PARAM_UNUSED(dataDataLength_u32);
    PARAM_UNUSED(dataDirection_en);
	/*TESTCODE-START
	retVal =  DcmTest_DcmAppl_DcmGetPermissionForMemoryAccess_u8(adrMemoryAddress_u32,dataDataLength_u32,dataDirection_en);
	TESTCODE-END*/

    return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif

