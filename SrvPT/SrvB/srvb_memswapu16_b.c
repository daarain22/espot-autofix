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
 ***********************************************************************************************************************
 * Service Library Implentation - MEMORY FUNCTIONS: Swap 16-Bit
 ***********************************************************************************************************************
 */

#include "common.h"
#include "srvb_inf.h"

#if (SRVB_MEMSWAPU16_B_LOCATION != SRVB_LOCATION_INLINE)
    bool SrvB_MemSwapU16_B(uint16* Src1_pu16, uint16* Src2_pu16, uint32 N_u32)
    {
        return (SrvB_MemSwapU16_B_inline(Src1_pu16, Src2_pu16, N_u32));
    }
/* SRVB_MEMSWAPU16_B_LOCATION != SRVB_LOCATION_INLINE */
#endif
