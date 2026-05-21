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
 * $Namespace_:\Comp\Fls$
 * $Class_____:C$
 * $Name______:Fls_Cancel$
 * $Variant___:AR40.5.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FLS
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"
#include "SchM_Fls.h"
#if (FLS_DEV_ERROR_DETECT != FALSE)
    #include "Det.h"
#endif
#include "Fls_Prv.h"


#if (FLS_CANCEL_API != FALSE)
/**
 *********************************************************************
 * Fls_Cancel(): Cancels an ongoing job
 *
 * This function cancels an ongoing FLS job. The read, write and compare
 * functionality will be stopped after the configured number of bytes for one
 * main function call have been written or read
 * (FlsMaxReadFastMode/FlsMaxReadNormalMode,
 * FlsMaxWriteFastMode/FlsMaxWriteNormalMode).
 * An ongoing erase order will not be aborted (the suspend/resume feature
 * must be used instead).
 * Nevertheless, the FLS will be able to accept new orders immediately.
 * A new job (read, write, compare, ...) is only accepted immediately for users
 * that do not have an already existing order in the queue or if the
 * currently running order was being cancelled. A MEMIF_BUSY is returned
 * to all other devices until the underlying HW has finished its operation.
 *
 * \param	none
 * \return
 * \retval	none
 * \seealso
 * \usedresources
 *********************************************************************
 */
void Fls_Cancel(void)
{
    #if(FLS_DEV_ERROR_DETECT != FALSE)
    /* Check user parameters and fls readiness */
    if(Fls_Rb_DetCheckInit(FLS_SID_CANCEL) != E_OK)
    {
        return;
    }
    /* FLS_DEV_ERROR_DETECT == STD_ON */
    #endif

	/* Disable interrupts */
    SchM_Enter_Fls();

	/* Cancellation of an order during a suspend or resume operation is not supported */
	if(Fls_Rb_stSuspend_en != FLS_RB_ST_SUSPEND_IDLE_E)
	{
	    /* Enable interrupts */
	    SchM_Exit_Fls();

	    return;
	}

	/* Set cancel request status */
	Fls_Rb_stCancel_u8 = FLS_RB_ST_CANCEL_REQUESTED;

	/* Check the fls job result */
    if(Fls_JobResult == MEMIF_JOB_PENDING)
	{
		/* Reset the fls job result */
		Fls_JobResult = MEMIF_JOB_CANCELED;
	}

	/* Reset fls main state */
    Fls_stMain = MEMIF_IDLE;

	/* Enable interrupts */
    SchM_Exit_Fls();

	/* Call job error notification, if configured */
    if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].
            Fls_ProgDescriptor_pcst->Fls_JobErrorNotification_pfn != NULL_PTR)
    {
        Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].
            Fls_ProgDescriptor_pcst->Fls_JobErrorNotification_pfn();
    }
}

/* FLS_CANCEL_API */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
