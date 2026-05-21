/*<RBHead>
 ************************************************************************* 
 *                                                                       * 
 *                      ROBERT BOSCH GMBH                                * 
 *                          STUTTGART                                    * 
 *                                                                       * 
 *          Alle Rechte vorbehalten - All rights reserved                * 
 *                                                                       * 
 ************************************************************************* 
																		    
 ************************************************************************* 
 *    Administrative Information (automatically filled in by eASEE)      * 
 ************************************************************************* 
 *	
 * $Filename__:$ 
 * 
 * $Author____:$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
 * $Domain____:$ 
 * $User______:$ 
 * $Date______:$ 
 * $Class_____:$ 
 * $Name______:$ 
 * $Variant___:$ 
 * $Revision__:$ 
 * $Type______:$ 
 * $State_____:$ 
 * $Generated_:$ 
 ************************************************************************* 
 * 
 * $UniqueName:$ 
 * $Component_:$ 
 * 
 * 
 ************************************************************************* 
 * List Of Changes 
 * 
 * $History$ 
 * 
 ************************************************************************* 
 </RBHead>*/


/**
 ***************************************************************************************************
 * \moduledescription
 *  DSM Native fault check interface implementation.
 *
 *  This function gets the actual mask from the mask arrays.
 *
 * \scope           API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* no configuration headers are allowed here, because the lib can't be adopted to them             */
#include "common.h"         /* Project definitions                                              */
#include "dfc_inf.h"



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Interface function for query of the control mask
 *
 * Get the control mask of a DFC. Since the original function is inline, we have to write a
 * wrapper function.
 *
 * \param            DFC-Id (fault check number)
 * \return           control mask for requested DFC
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetDFCCtlMsk(uint numCheck)
{
    return DFC_GetCtlMsk(numCheck);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * Interface function for query of the disable mask
 *
 * Get the disable mask of a DFC. Since the original function is inline, we have to write a
 * wrapper function.
 *
 * \param            DFC-Id (fault check number)
 * \return           disable mask for requested DFC
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
 #if (DFC_DISBLMSKBYTES_SY < 4)     /* in case: disable mask of 1 or 2 byte(s) is supported */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetDFCDisblMsk(uint numCheck)
{
    return ((uint)DFC_GetDisblMsk(numCheck));
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/**
 ***************************************************************************************************
 * Interface function for query of the disable mask
 *
 * Get the disable mask of a DFC. Since the original function is inline, we have to write a
 * wrapper function.
 *
 * \param            DFC-Id (fault check number)
 * \return           disable mask for requested DFC
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
#if (DFC_DISBLMSKBYTES_SY == 4)        /* in case: disable mask of 4 bytes is supported */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint32 DSM_GetDFCDisblMsk2(uint numCheck)
{
    return (DFC_GetDisblMsk(numCheck));
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif
