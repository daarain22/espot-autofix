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
 * $Name______:Fls_GetStatus$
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
#if (FLS_DEV_ERROR_DETECT != FALSE)
    #include "Det.h"
#endif
#include "Fls_Prv.h"


#if (FLS_GET_STATUS_API != FALSE)
/**
 *********************************************************************
 * Fls_GetStatus(): Return module status
 *
 * The function returns the FLS module state synchronously.
 *
 * \param    none
 * MEMIF_UNINIT        :  Fls is un initialized
 * MEMIF_IDLE          :  Fls is currently idle
 * MEMIF_BUSY          :  Fls is currently busy in executing order
 * \retval
 * \seealso
 * \usedresources
 *********************************************************************
 */
MemIf_StatusType Fls_GetStatus(void)
{
    #if(FLS_DEV_ERROR_DETECT != FALSE)
    /* Check fls initialization status */
    if(Fls_stMain == MEMIF_UNINIT)
    {
        return (MEMIF_UNINIT);
    }
    /* FLS_DEV_ERROR_DETECT == STD_ON */
    #endif

    /* Return the fls module status */
    return (Fls_stMain);
}
/* FLS_GET_STATUS_API */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
