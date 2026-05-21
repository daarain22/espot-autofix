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
 * Service Library Implentation - MEMORY FUNCTIONS: Copy 32-Bit
 ***********************************************************************************************************************
 */

#include "common.h"
#include "srvb_inf.h"

#if (SRVB_MEMCOPYU32_LOCATION != SRVB_LOCATION_INLINE)
    void SrvB_MemCopyU32(uint32* Dest_pu32, const uint32* Src_pcu32, uint32 N_u32)
    {
        SrvB_MemCopyU32_inline(Dest_pu32, Src_pcu32, N_u32);
    }
/* SRVB_MEMCOPYU32_LOCATION != SRVB_LOCATION_INLINE */
#endif
