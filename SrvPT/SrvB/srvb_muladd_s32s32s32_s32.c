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
 * Includes
 ***********************************************************************************************************************
 */

#include "common.h"
#include "srvb_inf.h"

#if (SRVB_MULADD_S32S32S32_S32_LOCATION != SRVB_LOCATION_INLINE)
    sint32 SrvB_MulAdd_S32S32S32_S32(sint32 X_s32, sint32 Y_s32, sint32 Z_s32)
    {
        return (SrvB_MulAdd_S32S32S32_S32_inline(X_s32, Y_s32, Z_s32));
    }
/* SRVB_MULADD_S32S32S32_S32_LOCATION != SRVB_LOCATION_INLINE */
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#if (SRVB_Z425_MULADD_S32S32S32_S32_LOCATION != SRVB_LOCATION_INLINE)
    sint32 SrvB_z425_MulAdd_S32S32S32_S32(sint32 X_s32, sint32 Y_s32, sint32 Z_s32)
    {
		return (SrvB_z425_MulAdd_S32S32S32_S32_inline(X_s32, Y_s32, Z_s32));   
    }
/* SRVB_Z425_MULADD_S32S32S32_S32_LOCATION != SRVB_LOCATION_INLINE */
#endif
#endif
