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
 * $Name______:Fls_Rb_Suspend$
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
 * Fls_Rb_Suspend(): Suspend the currently ongoing flash operation
 *
 * This function suspends the currently ongoing flash operation. A successfull
 * suspend operation is indicated via the fls main state (MEMIF_IDLE).
 *
 * \param    TargetAddress: Address within device address area for
 *                          the subsequent Fls order
 * \return   Order acceptance status
 * \retval   E_OK:      Order was accepted
 * \retval   E_NOT_OK:  Order was not accepted
 * \seealso
 * \usedresources
 *********************************************************************
 */
Std_ReturnType Fls_Rb_Suspend(Fls_AddressType TargetAddress)
{
    uint8   Fls_DeviceIdx_u8;                       /* Device index */

    /* Get respective device with dummy length */
    Fls_DeviceIdx_u8 = Fls_Rb_GetDeviceIndex(TargetAddress, 1ul);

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
    /* FLS_DEV_ERROR_DETECT != FALSE */
    #endif

	/* Disable interrupts */
    SchM_Enter_Fls();

    /* Although nothing to suspend, suspend request is acceptable */
    if((Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_IDLE_E) &&
       (Fls_stMain != MEMIF_BUSY))
    {
        /* Set suspend request as there is nothing to suspend */
        Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_NOT_NECESSARY_E;
        
        /* Enable interrupts */
        SchM_Exit_Fls();
        
        return(E_OK);
    }
    else if(Fls_Rb_stSuspend_en != FLS_RB_ST_SUSPEND_IDLE_E)
	{
        /* Check whether there is still a suspend or resume action going on or not */
        /* Enable interrupts */
        SchM_Exit_Fls();

	    return (E_NOT_OK);
	}
	else
	{
		/* No code goes here; for MISRA compliance */
	}

	/* Set suspend request */
	Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_REQUESTED_E;

	/* Save device index for high prio order after suspend */
	Fls_Rb_DevIdxHighPrio_u8 = Fls_DeviceIdx_u8;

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
