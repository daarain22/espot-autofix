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
* $Name______:Fee_Cancel$
* $Variant___:AR40.0.6.0$
* $Revision__:1$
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
#include "Fls.h"

#if (FEE_DEV_ERROR_DETECT == TRUE)
#include "Det.h"
/* Version check deactivated due to incompatabality with CC-AS (AR3.1)
 * #if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != FEE_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != FEE_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
*/
#endif


#if(FEE_PRESENT == 1)
/**
 *********************************************************************
 * Fee_Cancel(): Cancel the currently running NvM job
 *
 * This function cancels the currently ongoing NvM job.
 *
 * Hint: This interface is currently not supported!
 *
 * \param    none
 * \return
 * \retval   none
 * \seealso
 * \usedresources
 *********************************************************************
 */
FUNC(void, FEE_CODE) Fee_Cancel(void)
{
    /* This interface is currently not supported */
    #if (0)
    #if(FEE_DEV_ERROR_DETECT == TRUE)
    /* Check the FEE module status */
    if (Fee_GlobModuleState_st == MEMIF_UNINIT)
    {
        /* Report error to DET */
        Det_ReportError(FEE_MODULE_ID, FEE_INSTANCE_ID, FEE_SID_CANCEL, FEE_E_UNINIT);

        /* Leave this function */
        return;
    }
    /* FEE_DEV_ERROR_DETECT */
    #endif

    /* Check for the global module state */
    if(Fee_GlobModuleState_st == MEMIF_BUSY)
    {
        /* A read, write or invalidate order is currently being processed */

        /* Cancel the current Fls job (no HW suspend, read and write orders
         * are stopped right after the configured amount of bytes to read/write
         * within one Fls main function call is reached). If an order has to be
         * cancelled, the Fls_MainFunction has to be called in order to allow
         * a new order for the same user right away. */
        Fls_Cancel();

        /* Due to the fact that the Fee can handle different kinds of orders (internal jobs, NvM and adapter jobs),
         * the Fee_Cancel function should cancel only running or pending Nvm request. */
        if(Fee_idxActQueue_u8 == FEE_JOB_TYPE_NVM_E)
        {
            /* Reset all internal variables */
            //Fee_InitVarAndState();

            /* Global module state is only set in Fee_MainFunction, but this function is currently not used! */
            //Fee_GlobModuleState_st = MEMIF_IDLE;
        }
        else
        {
            /* Reset the queue entry of the NvM although this job is currently not being processed */
            //Fee_HLCancelQueueEntry(FEE_JOB_TYPE_NVM_E);
        }
    }
    else
    {
        /* Do nothing */
        ;
    }
    /* (0) */
    #endif
}

/* FEE_PRESENT == 1 */
#endif


/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
