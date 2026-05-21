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
 * $Name______:Fls_Rb_Resume$
 * $Variant___:AR40.4.0.0$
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


#if (FLS_RB_SUSPEND_API != FALSE)
/**
 *********************************************************************
 * Fls_Rb_Resume(): Resume of a formerly suspended flash operation
 *
 * This function resumes a formerly suspended flash operation. A successfull
 * resume operation is indicated via the fls main state (MEMIF_IDLE).
 *
 * \param    TargetAddress: Address within device address area formerly
 *                          given to the Fls_Suspend() interface
 * \return   Order acceptance status
 * \retval   E_OK:      Order was accepted
 * \retval   E_NOT_OK:  Order was not accepted
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Rb_Resume (Fls_AddressType TargetAddress)
{
    uint8   Fls_DeviceIdx_u8;                       /* Device index */

    /* Get respective device with dummy length */
    Fls_DeviceIdx_u8 = Fls_Rb_GetDeviceIndex(TargetAddress, 1ul);

     /* Check for DET errors if FLS_DEV_ERROR_DETECT == STD_ON */
    #if(FLS_DEV_ERROR_DETECT != FALSE)
    /* Check user parameters and fls readiness */
    if((Fls_Rb_DetCheckAdrRange(FLS_SID_WRITE, Fls_DeviceIdx_u8) != E_OK) ||
       (Fls_Rb_DetCheckInit(FLS_SID_WRITE) != E_OK))
    {
        return (E_NOT_OK);
    }
    #else
    /* Check at least for invalid user parameters to avoid critical array accesses */
    if(Fls_DeviceIdx_u8 == FLS_RB_ST_ADDR_ERR_E)
    {
        return (E_NOT_OK);
    }
    /* FLS_DEV_ERROR_DETECT == STD_ON */
    #endif

    /* Disable interrupts */
    SchM_Enter_Fls();

	/* Check whether there is still a suspend or resume action going on */
    /* and whether the suspended device has to be resumed or not */
	if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_NOT_NECESSARY_E)
	{
	    /* reset the state of suspend to IDLE since there is nothing to resume */
        Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_IDLE_E;
        
        /* Enable interrupts */
        SchM_Exit_Fls();

        return(E_OK);
	}
	else if((Fls_Rb_stSuspend_en != FLS_RB_ST_SUSPEND_ACC_AND_EXEC_ORDERS_E) ||
	      (Fls_DeviceIdx_u8 != Fls_Rb_DevIdxHighPrio_u8))
	{
	    /* Enable interrupts */
	    SchM_Exit_Fls();

	    return (E_NOT_OK);
	}
	else
	{
		/* No code goes here; for MISRA compliance */
	}

	/* Check if the order to be resumed was already finished due to the suspend */
	/* -> high priority feature was used */
	if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_Backup_u8].OrderType_en == FLS_RB_NO_ORDER_E)
	{
	    /* Indicate end of resume and allow switch over to next order via Fls_Rb_Upd_Order_Idx() */
	    Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_IDLE_E;

        /* Only one user is allowed to use the Fls_JobResult functionality. All other users have to use callbacks instead */
        if(Fls_ConfigTypes_cast[Fls_Rb_Order_Idx_Backup_u8].Fls_ProgDescriptor_pcst->
                                                                Fls_JobEndNotification_pfn == NULL_PTR)
        {
            /* No Suspended order to Finish */
            Fls_JobResult = MEMIF_JOB_OK;
        }
	}
	else
	{
	    /* Set resume request */
	    Fls_Rb_stSuspend_en = FLS_RB_ST_RESUME_REQUESTED_E;

        /* Only one user is allowed to use the Fls_JobResult functionality. All other users have to use callbacks instead */
        if(Fls_ConfigTypes_cast[Fls_Rb_Order_Idx_Backup_u8].Fls_ProgDescriptor_pcst->
                                                                Fls_JobEndNotification_pfn == NULL_PTR)
        {
            /* Set status pending for the Suspended job to be resumed */
            Fls_JobResult = MEMIF_JOB_PENDING;
        }
	}

    /* Reset the formerly active order index */
    Fls_Rb_Order_Idx_u8 = Fls_Rb_Order_Idx_Backup_u8;

    /* Reset device index for high prio order after suspend */
    Fls_Rb_DevIdxHighPrio_u8 = 0xFF;

	/* Enable interrupts */
    SchM_Exit_Fls();

    return (E_OK);
}
/* FLS_RB_SUSPEND_API */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
