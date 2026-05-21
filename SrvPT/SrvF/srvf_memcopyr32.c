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
 * $Function__:                                                       $ 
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
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "srvf_inf.h"

/**
 ***************************************************************************************************
 * Copy memory in 32 bit uints
 *
 * brief Copy memory in 32 bit uints
 *
 *
 *
 *
 * \param           Dest_pr32 Input value Destination pointer
 * \param           Dest_pr32 Input value Source pointer
 * \param           N_u32     The number of bytes to be copied
 ***************************************************************************************************
 */
 #if (SRVF_MEMCOPYR32_LOCATION != SRVF_LOCATION_INLINE)
void SrvF_MemCopyR32(real32* Dest_pr32, const real32* Src_pcr32, uint32 N_u32)
{
    SrvF_MemCopyR32_inline(Dest_pr32,Src_pcr32,N_u32);
}
/* SRVF_MEMCOPYR32_LOCATION != SRVF_LOCATION_INLINE */
#endif

