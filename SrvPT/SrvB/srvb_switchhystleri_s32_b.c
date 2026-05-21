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

#include "common.h"
#include "srvb_inf.h"


/**
 ***********************************************************************************************************************
 * SrvB_SwitchHystLERI_S32_B
 *
 * \brief Hysteresis 32bit with left and right switching point
 *
 * Hysteresis with left and right switching point.
 *
 * Return value is FALSE if input is greater than right switching point.
 * Return value is TRUE if input is less than or equal to left switching point.
 * Return value is former state value if input is between left and right switching points.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Lsp_u32 < Rsp_s32
 *
 * Dependencies:
 *  -
 *
 * Resources:
 *  -
 *
 * \param     sint32   X_s32        Input value
 * \param     sint32   Lsp_s32      Left switching point
 * \param     sint32   Rsp_s32      Right switching point
 * \param     bool *   State_pb     Pointer to internal state
 * \return    bool                  Returns TRUE or FALSE depending on input value and state.
 ***********************************************************************************************************************
 */
#if (SRVB_SWITCHHYSTLERI_S32_B_LOCATION != SRVB_LOCATION_INLINE)
bool SrvB_SwitchHystLERI_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb)
{
    return (SrvB_SwitchHystLERI_S32_B_inline(X_s32, Lsp_s32, Rsp_s32, State_pb));
}
#endif

