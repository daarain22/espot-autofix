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
* $Name______:DcmAppl_DDDI_Read_Memory_Condition$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Dddi_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#if (DCM_CFG_DSP_DYNAMICALLYDEFINEIDENTIFIER_ENABLED != DCM_CFG_OFF)

/**
 * @ingroup DCM_TPL
 * DcmAppl_DDDI_Read_Memory_Condition:-\n
 * This will check if it is permitted to read from the memory of the ECU as per the specification in a DynamicalDefinedID record.
 *
 * @param[in]       record      : The pointer to the Dcm_DDDI_DEF_MEM_t specifies from where this function shall read and how many bytes. \n
 * @param[out]      NegRespCode : A pointer to a NegRespCode which shall be returned in case the function returns E_NOT_OK.\n
 *                                NegRespCode stays unchanged if other return codes then E_NOT_OK are returned.\n
 *
 * @retval          E_OK        :  in case of success\n
 *                  DCM_E_PENDING: in case of more time is required and the function needs to be called again\n
 *                  E_NOT_OK    :  in case the memory is not accessible.In this case the NegRespCode to return to the tester is initialized.\n
 * @see             DcmAppl_DDDI_Read_Memory
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC (Std_ReturnType,DCM_APPL_CODE) DcmAppl_DDDI_Read_Memory_Condition (
    P2CONST (Dcm_DDDI_DEF_MEM_t,AUTOMATIC,DCM_INTERN_CONST) record,
    P2VAR (Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) NegRespCode
                                                                  )
{
    VAR(Std_ReturnType,AUTOMATIC) retVal = E_OK;
	*NegRespCode = 0;
	/* not supported by autosar 3.1 */
    /* fill in customer specific */
	PARAM_UNUSED(record);

	/*TESTCODE-START
	retVal = DcmTest_DcmAppl_DDDI_Read_Memory_Condition(record, NegRespCode);
	TESTCODE-END*/

    return retVal;
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif
