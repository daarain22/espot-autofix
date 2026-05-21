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
 * Service Library Implentation - MEMORY FUNCTIONS: Copy 16-Bit
 ***********************************************************************************************************************
 */

#include "common.h"
#include "srvb_inf.h"

#if (SRVB_MEMCOPYU16_LOCATION != SRVB_LOCATION_INLINE)
    void SrvB_MemCopyU16(uint16* Dest_pu16, const uint16* Src_pcu16, uint32 N_u32)
    {
        SrvB_MemCopyU16_inline(Dest_pu16, Src_pcu16, N_u32);
    }
/* SRVB_MEMCOPYU16_LOCATION != SRVB_LOCATION_INLINE */
#endif
