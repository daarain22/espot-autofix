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
 *             DSM - predebouncing of fault checks: include of generated headerfile with
 *                                                   Ram structure definition.
 *
 * \scope      INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"           /* Project definitions                                            */
#include "ddrc_inf.h"           /* Interface header                                               */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
const uint16 * DDRC_adDebCal;          /* pointer to debounce calibration values                  */
const uint8  * DDRC_adDebRatioCal;     /* pointer to debounce ratio calibration values            */

/**
 ***************************************************************************************************
 * Process which provides two pointers to the predebouncing calibration data. This pointer must be
 * also provided within the init process!
 *
 *
 * \param            void
 * \return           void,
 * \seealso          -
 * \usedresources    -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DDRC_Proc (void)
{
    /* copy actual adresses of calibration paramters to pointers known by library */
	/* MISRA RULE 11.3 VIOLATION: For calibration a structure is necessary to have 
								  individual names for all elements                               */
    DDRC_adDebCal      = (const uint16 *)(&DDRC_DurDeb);
	/* MISRA RULE 11.3 VIOLATION: For calibration a structure is necessary to have 
								  individual names for all elements                               */
    DDRC_adDebRatioCal = (const uint8  *)(&DDRC_RatDeb);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
