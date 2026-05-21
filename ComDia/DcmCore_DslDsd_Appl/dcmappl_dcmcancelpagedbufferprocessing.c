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
* $Name______:DcmAppl_DcmCancelPagedBufferProcessing$
* $Variant___:AR40.8.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"


/**
 * @ingroup DCM_TPL
 *  DcmAppl_DcmCancelPagedBufferProcessing :This function indicates the service to stop paged buffer transmission.\n
 *  Api has to call ini function of the service.
 *  @param           idContext      SID of the service which is running.\n
 *  @retval          None
 */
#if(DCM_PAGEDBUFFER_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_DcmCancelPagedBufferProcessing(VAR(Dcm_IdContextType,AUTOMATIC) idContext)
{

#if (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#if ((DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF))
    /* If RDBI service is active */
    if(idContext == DCM_DSP_SID_READDATABYIDENTIFIER)
    {
        /* Call the RDBI Ini function */
        Dcm_Dsp_RdbiIni();
    }

#endif
#if ((DCM_CFG_DSP_READDTCINFORMATION_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RDTCPAGEDBUFFERSUPPORT != DCM_CFG_OFF))
    /* If RDTC service is active */
    if(idContext == DCM_DSP_SID_READDTCINFORMATION)
    {
        /* Call the RDTC Ini function */
        Dcm_Dsp_ReadDTCInfo_Ini();
    }
#else
    PARAM_UNUSED(idContext);
#endif
#else
    PARAM_UNUSED(idContext);
#endif
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

