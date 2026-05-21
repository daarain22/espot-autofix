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
* $Name______:DcmAppl_DcmComModeError$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"


/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmComModeError :This api is called by DCM to inform application that DCM is not in FULL COMMUNICATION or unable to move to
 * FULL COMMUNICATION MODE for the channel which is having the passed NetworkId.\n
 *
 *  @param[in]         NetworkId Identifies the channel for which the error has ocured.\n
 *  @retval            None\n
 *
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_DcmComModeError (VAR(uint8, AUTOMATIC) NetworkId)
{
    /*DCM is not in FULL COMMUNICATION or unable to move to FULL COMMUNICATION MODE */
    PARAM_UNUSED(NetworkId);
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
