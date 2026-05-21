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
* $Name______:DcmAppl_ConfirmationRespPend$
* $Variant___:AR40.8.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"


/**
 *  @ingroup DCM_TPL
 *  DcmAppl_ConfirmationRespPend :
 *  This function confirms the successful transmission of waitpend response.
 *
 *  @param[in]       status   A Status indication about confirmation\n
 *
 *  @retval          None
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_ConfirmationRespPend(
                                                    VAR(Dcm_ConfirmationStatusType,AUTOMATIC) status
                                                )
{
#if (DCM_CFG_DIAGADAPT_SUPPORT_ENABLED != DCM_CFG_OFF)
    DiagAdapt_ConfirmationRespPend(status);
#else
    PARAM_UNUSED(status);
#endif
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
