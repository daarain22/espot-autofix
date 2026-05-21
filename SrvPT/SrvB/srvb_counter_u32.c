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


#if (SRVB_COUNTERU32SET_LOCATION != SRVB_LOCATION_INLINE)
    void SrvB_CounterU32Set(uint32* const Counter_cpu32, uint32 Val_u32)
    {
        SrvB_CounterU32Set_inline(Counter_cpu32, Val_u32);
    }
/* SRVB_COUNTERU32SET_LOCATION != SRVB_LOCATION_INLINE */
#endif
