/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Fee$
* $Class_____:C$
* $Name______:Fee_GetJobResult$
* $Variant___:AR40.6.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FEE
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fee.h"
#include "Fee_Prv.h"

#if (FEE_DEV_ERROR_DETECT == TRUE)
#include "Det.h"
/* Version check deactivated due to incompatabality with CC-AS (AR3.1)
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != FEE_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != FEE_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
*/
#endif


#if (FEE_PRESENT == 1)
/**
 *********************************************************************
 * Fee_GetJobResult(): Return the job result of the last accepted job coming from NvM layer.
 *
 * This function returns the job result of the last job coming from NvM layer.
 *
 * \return   FEE job result
 * \retval   MEMIF_JOB_OK:       The last job has been finished successfully
 * \retval   MEMIF_JOB_PENDING:  The last job is still pending
 * \retval   MEMIF_JOB_CANCELED: The last job has been canceled
 * \retval   MEMIF_JOB_FAILED:   The last job failed
 * \retval   MEMIF_BLOCK_INCONSISTENT: The requested block is inconsistent
 *                                     and may contain corrupt data
 * \retval   MEMIF_BLOCK_INVALID: The requested block has been invalidated,
 *                                the requested read operation can not
 *                                be performed.
 * \seealso
 * \usedresources
 *********************************************************************
 */
FUNC(MemIf_JobResultType, FEE_CODE) Fee_GetJobResult(void)
{
    VAR(MemIf_JobResultType, AUTOMATIC) xRetVal = Fee_JobResult[FEE_NVM_JOB];   /* Function return */

    #if(FEE_DEV_ERROR_DETECT == TRUE)
    /* Check the FEE module status */
    if (Fee_GlobModuleState_st == MEMIF_UNINIT)
    {
        /* Report error to DET */
        Det_ReportError(FEE_MODULE_ID, FEE_INSTANCE_ID, FEE_SID_GETJOBRESULT, FEE_E_UNINIT);

        /* Set return value */
        xRetVal = MEMIF_JOB_FAILED;
    }
    /* FEE_DEV_ERROR_DETECT */
    #endif

    return(xRetVal);
}

/**
 *********************************************************************
 * Fee_Rb_GetAdapterJobResult(): Return the job result of the last accepted job coming from Adapter layer (ex. DGS adapter).
 *
 * This function returns the job result of the last job coming from Adapter layer.
 * The AUTOSAR interface Fee_GetJobResult() could not be used by adapter layer,
 * as it is not possible for Adapter layer to know if the last job completed by FEE was NvM, adapter or internal job.
 *
 * \return   FEE job result
 * \retval   MEMIF_JOB_OK:       The last job has been finished successfully
 * \retval   MEMIF_JOB_PENDING:  The last job is still pending
 * \retval   MEMIF_JOB_CANCELED: The last job has been canceled
 * \retval   MEMIF_JOB_FAILED:   The last job failed
 * \retval   MEMIF_BLOCK_INCONSISTENT: The requested block is inconsistent
 *                                     and may contain corrupt data
 * \retval   MEMIF_BLOCK_INVALID: The requested block has been invalidated,
 *                                the requested read operation can not
 *                                be performed.
 * \seealso
 * \usedresources
 *********************************************************************
 */
FUNC(MemIf_JobResultType, FEE_CODE) Fee_Rb_GetAdapterJobResult(void)
{
    VAR(MemIf_JobResultType, AUTOMATIC) xRetVal = Fee_JobResult[FEE_ADAPTER_JOB];   /* Function return */

    #if(FEE_DEV_ERROR_DETECT == TRUE)
    /* Check the FEE module status */
    if (Fee_GlobModuleState_st == MEMIF_UNINIT)
    {
        /* Report error to DET */
        Det_ReportError(FEE_MODULE_ID, FEE_INSTANCE_ID, FEE_SID_RB_ADAPTERGETJOBRESULT, FEE_E_UNINIT);

        /* Set return value */
        xRetVal = MEMIF_JOB_FAILED;
    }
    /* FEE_DEV_ERROR_DETECT */
    #endif

    return(xRetVal);
}
/* FEE_PRESENT == 1 */
#endif


/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
