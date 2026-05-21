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
 ***********************************************************************************************************************
 * Service Library Implentation - MEMORY FUNCTIONS: Fill 32-Bit
 ***********************************************************************************************************************
 */

#include "common.h"
#include "srvb_inf.h"

#if (SRVB_MEMFILLU32_LOCATION != SRVB_LOCATION_INLINE)
    void SrvB_MemFillU32(uint32* Dest_pu32, uint32 Pattern_u32, uint32 N_u32)
    {
        SrvB_MemFillU32_inline(Dest_pu32, Pattern_u32, N_u32);
    }
/* SRVB_MEMFILLU32_LOCATION != SRVB_LOCATION_INLINE */
#endif
