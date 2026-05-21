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
* $Name______:DcmAppl_DcmRespWarmInit$
* $Variant___:AR40.7.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/


#include "DcmCore_DslDsd_Inf.h"

#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmRespWarmInit :This API will be called for every Jump To Boot transition.User needs to modify this API
 * only if User specific service is used for Jump to Boot.If the user specific service is used for Jump to Boot
 * using Warm Init, the necessary state changes for the service needs to be changed in this api to transmit 
 * the final response before performing the reset operation.\n
 *
 * @param           None
 *
 * @retval          None
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void, DCM_APPL_CODE) DcmAppl_DcmRespWarmInit(void)
{
	/* If the user specific service is used for Jump to Boot using Warm Init, the necessary
	 * state changes for the service needs to be changed here to transmit the final response
	 * before performing the reset operation.
	 */
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

