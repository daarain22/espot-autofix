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
 *  This function sets the lock bit for a DFC in the status array.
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
 * Interface function which sets the lock bit in the status array.
 *
 *
 * \param            Name of check
 * \return           void
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_SetDFCFinal(DSM_DFCType CName)               /* Reference to check                       */
{
    uint32  stClbDisblMsk;  /* buffer for DFC specific disable mask (application value)       */
    uint16  numChk;         /* buffer for check number                                        */

    numChk = CName.id;
    /* get DFC specific mask with relevant disable conditions (calibration value) */
    stClbDisblMsk = DFC_GetCtlDisableMsk(numChk);

    if (  (numChk != 0u)
        /* ignore reports from static unused DFCs completely */
        &&(!SrvB_GetBit(stClbDisblMsk, DFC_DISBL_MSK_DFC_UNUSED_POS))
       )
    {
        DSM_LCK_START();
        DFC_setStFinal(CName.id);
        DSM_LCK_END();
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
