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
* $Name______:DcmAppl_StoreDelayCount$
* $Variant___:AR40.8.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Seca_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF) )

/**
 *  @ingroup DCM_TPL
 *  DcmAppl_StoreDelayCount :-\n
 *  This API stores the delay count value sent as input parameter in NVM (Non volatile memory).
 *  The storage of the delay count value has to be done with reference to the Security level sent.
 *	This function should return  Std_ReturnType based on the NVM updation ;ie,if the NVM updation is complete
 *  it should send E_OK ;if the NVM update is in progress or if it is not done due to some error, it should return DCM_E_PENDING.If the function
 *  returns DCM_E_PENDING, then in the coming rasters DCM will call the function with the same SecurityLevel
 *  and DelayCount_u8  untill it gets E_OK. So the api should  know the return value for the
 *  previous call to this function.
 *
 * @param[in]                 DelayCount_u8    Delay Count value
 * @param[in]                 SecurityLevel    Security Level
 *
 * @retval                    Std_ReturnType 
 *                              E_OK           NVM is updation is done.\n
 *                              DCM_E_PENDING  Nvm updation is in progress or NVM updation is not done properly due to some error\n 
 *
 */
 #define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_StoreDelayCount(VAR(Dcm_SecLevelType,AUTOMATIC) SecurityLevel,
                                            VAR(uint8,AUTOMATIC) DelayCount_u8)
{
	VAR(Std_ReturnType,AUTOMATIC) retVal = E_OK;
    /* dummy code to remove compiler warning */
    (void)(SecurityLevel);
    (void)(DelayCount_u8);
	
	/*TESTCODE-START
	retVal = DcmTest_DcmAppl_StoreDelayCount(SecurityLevel, DelayCount_u8);
	TESTCODE-END*/
	
    return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


#endif /*(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)*/
