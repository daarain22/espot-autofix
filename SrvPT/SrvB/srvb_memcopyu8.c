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
 * Service Library Implentation - MEMORY FUNCTIONS: Copy 8-Bit
 ***********************************************************************************************************************
 */

#include "common.h"
#include "srvb_inf.h"

#if (SRVB_MEMCOPYU8_LOCATION != SRVB_LOCATION_INLINE)
    void SrvB_MemCopyU8(uint8* Dest_pu8, const uint8* Src_pcu8, uint32 N_u32)
    {
        SrvB_MemCopyU8_inline(Dest_pu8, Src_pcu8, N_u32);
    }
/* SRVB_MEMCOPYU8_LOCATION != SRVB_LOCATION_INLINE */
#endif
