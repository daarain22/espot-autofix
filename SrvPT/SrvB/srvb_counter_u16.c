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

/*
 *********************************************************************
 * Includes
 *********************************************************************
 */

#include "common.h"
#include "srvb_inf.h"


#if (SRVB_COUNTERU16SET_LOCATION != SRVB_LOCATION_INLINE)
    void SrvB_CounterU16Set(uint16* const Counter_cpu16, uint16 Val_u16)
    {
        SrvB_CounterU16Set_inline(Counter_cpu16, Val_u16);
    }
/* SRVB_COUNTERU16SET_LOCATION != SRVB_LOCATION_INLINE */
#endif
