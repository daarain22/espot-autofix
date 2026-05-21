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
 * $History___: 
 * 
 * 
 * $ 
 * 
 ************************************************************************* 
 </RBHead>*/

 /**
 *********************************************************************
 * \moduledescription
 *     Software switch service to read variant data
 *
 * \scope
 *********************************************************************
 */

#include "common.h"
#include "sswts_getswt_inf.h"

/**************************************************************************************************/
/* Function Name        : SSwtS_GetSwt()                                                          */
/* Function description : Software switch service to read switch value                            */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                        NumId                Switch identifier to reference the switch          */
/*                        SwtVal               pointer to switch value read from EEPRAM or dataset*/
/*                                                                                                */
/* Return value         : stErr                Error status of the read operation                 */
/**************************************************************************************************/

bool SSwtS_GetSwt(SSwtS_Id_t NumId, SSwtS_Val_t *SwtVal)
{
    bool   stErr;                   /* Error status of the switch read operation                  */
    SSwtS_Val_t Val;                /* Value of the switch                                        */

    /* Read the switch value either from Eep or application value */
    stErr = SSwtS_RdSwt(NumId, &Val);
    *SwtVal = Val;

    /* Return error status to the calling function */
    return(stErr);
}
