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
 *     Software switch service to write switch value
 *
 * \scope
 *********************************************************************
 */

#include "common.h"
#include "sswts_setswt_inf.h"


/**************************************************************************************************/
/* Function Name        : SSwtS_SetSwt()                                                          */
/* Function description : Software switch service to write switch value                           */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                        NumId                Switch identifier to reference the switch          */
/*                        SwtVal               Switch value to be written into EEPRAM             */
/*                                                                                                */
/* Return value         : stErr                Error status of the write operation                */
/**************************************************************************************************/

bool SSwtS_SetSwt(SSwtS_Id_t NumId, const SSwtS_Val_t *SwtVal)
{
    bool   stErr;                   /* Error status of the switch write operation                 */
    SSwtS_Val_t Val;
    Val = *SwtVal;

    /* Write the switch value */
    stErr = SSwtS_WrSwt(NumId, &Val);

    /* Return error status to the calling function */
    return(stErr);
}
