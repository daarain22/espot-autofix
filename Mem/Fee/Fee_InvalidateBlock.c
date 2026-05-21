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
* $Name______:Fee_InvalidateBlock$
* $Variant___:AR40.0.4.0$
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
 * Fee_InvalidateBlock(): Place an invalidation order
 *
 * This function places an invalidation order to the FEE order queue.
 * If Development Error Detection is enabled, the function checks
 * the FEE module status additionaly.
 *
 * \param    Blocknumber:   Auto generated Fee block number which
 *                          corresponds to the respective persistent ID
 *
 * \return   Function success
 * \retval   E_OK:              Order was successfully placed
 * \retval   E_NOT_OK:          Order was not placed because the
 *                              respective order queue entry is
 *                              not empty
 * \seealso
 * \usedresources
 *********************************************************************
 */
FUNC(Std_ReturnType, FEE_CODE) Fee_InvalidateBlock(VAR(uint16, AUTOMATIC) Blocknumber)
{
    VAR(Std_ReturnType, AUTOMATIC) xRetVal = E_NOT_OK;          /* Default return value */

    #if (FEE_DEV_ERROR_DETECT == TRUE)
    /* Check the FEE module status and the user's block number */
    if((Fee_DetCheckModuleSt(FEE_SID_INVALIDATE) != E_OK) ||
       (Fee_DetCheckBlockCfg(FEE_SID_INVALIDATE, Blocknumber) != E_OK))
    {
        /* Return with an error */
        return (E_NOT_OK);
    }
    #endif

    /* Hint: if the queue entry is not empty, E_NOT_OK will be returned independent from the DET setting */
    xRetVal = Fee_HLPlaceOrder(Blocknumber, 0, NULL_PTR, 0, FEE_INVALIDATE_ORDER);

    return (xRetVal);
}

/* FEE_PRESENT */
#endif


/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
