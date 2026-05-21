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
 * $Name______:Fls_Rb_GetSuspendStatus$
 * $Variant___:AR40.2.1.0$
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
#include "Fls_Prv.h"


#if (FLS_RB_SUSPEND_API != FALSE)
/**
 *********************************************************************
 * Fls_Rb_GetSuspendStatus():
 *
 * This function
 *
 * \param    none
 * \return   Fls suspend status
 * \retval   FLS_RB_ST_SUSPEND_IDLE_E:      No suspend or resume requested
 * \retval   FLS_RB_ST_SUSPEND_REQUESTED_E: Suspend requested
 * \retval   FLS_RB_ST_SUSPEND_DONE_E:      Current operation was suspended
 * \retval   FLS_RB_ST_SUSPEND_NOT_NECESSARY_E: Current operation finished
 *                                              before a suspend was necessary
 * \retval   FLS_RB_ST_SUSPEND_ACC_AND_EXEC_ORDERS_E: Accept and execute special
 *                                                    suspend orders
 * \retval   FLS_RB_ST_RESUME_REQUESTED_E:  Resume requested
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stSuspend_ten Fls_Rb_GetSuspendStatus(void)
{
    return Fls_Rb_stSuspend_en;
}

/* FLS_RB_SUSPEND_API */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
