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
 *             DSM - DSQ Definition of constants with signal quality number
 *                    Status array definition for signal qualities
 * \scope      CONF
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dsq_inf.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
   Array with status information of all signal qualities.

    This array must be accessed DSM wide, so it must be a global variable.
    Access from outside DSM is only possible via Inhibit handler reaction.
*/

__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
uint8 DSQ_st[DSQ_NUM_MAX - DSM_NUM_DFC_MAX + 1u];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END
