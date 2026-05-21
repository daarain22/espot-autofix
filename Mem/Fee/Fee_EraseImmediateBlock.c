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
* $Name______:Fee_EraseImmediateBlock$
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
 * Fee_EraseImmediateBlock(): Service to erase a logical block
 *
 * The functionality of this interface is not supported. This is a
 * dummy function to ensure compatability with the MemIf and Ea.
 *
 * \param    BlockNumber:   Number of logical block(persistent ID)
 * \return   Function success
 * \retval   E_OK:          Order was successfully placed
 * \retval   E_NOT_OK:      Order was not placed because the
 *                          respective order queue entry is
 *                          not empty or the module has not been
 *                          initialized yet.
 * \seealso
 * \usedresources
 *********************************************************************
 */
FUNC(Std_ReturnType, FEE_CODE) Fee_EraseImmediateBlock(VAR(uint16, AUTOMATIC) BlockNumber)
{
    VAR(Std_ReturnType, AUTOMATIC) xRetVal = E_NOT_OK;      /* Default return value */
	VAR(uint16, AUTOMATIC) xPersID = 0;      				/* Dummy */

	/* Set dummies */
	xPersID = BlockNumber;
	BlockNumber = xPersID;

	return (xRetVal);
}

/* FEE_PRESENT == 1 */
#endif


/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
