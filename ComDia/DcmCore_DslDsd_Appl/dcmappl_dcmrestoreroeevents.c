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
* $Name______:DcmAppl_DcmRestoreRoeEvents$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"



#if(DCM_ROE_ENABLED != DCM_CFG_OFF)
/**
 *  @ingroup DCM_TPL
 *  DcmAppl_DcmRestoreRoeEvents:-
 *  This API is called by Dcm_Init function during power on as an indication to application to restore all the persistent
 *  ROE events.So integrator has to add the logic to restore all the persistent events information.If customer specific ROE 
 *  service is not used then user should start all the persistent events.If DSP ROE service is  used user need not 
 *  start the events immediately as the API DcmAppl_DcmControlRoeEvents will be called to start the events. 
      
 *
 * @param[in]       None
 *
 * @param[out]      None
 *
 * @retval          None
 *
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_DcmRestoreRoeEvents (void)
{
    /* User will add the logic to restore all the persistent events information */
    /* If customer specific ROE service is not used then user should start all the persitent events
       If DSP ROE service is used user need not start the events immediately as the API
       DcmAppl_DcmControlRoeEvents will be called to start the events */
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif


