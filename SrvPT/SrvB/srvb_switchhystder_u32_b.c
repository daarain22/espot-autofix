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
 * SrvB_SwitchHystDER_U32_B
 *
 * \brief Hysteresis 32bit with right switching point and delta to left switching point
 *
 * Hysteresis with right switching point and delta to left switching point.
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than or equal to right switching point minus delta.
 * Return value is former state value if input is between right switching points and right minus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta_u32 > 0
 * - Delta_u32 < Rsp_u32
 *
 * Dependencies:
 *  -
 *
 * Resources:
 *  -
 *
 * \param     uint32   X_u32        Input value
 * \param     uint32   Delta_u32    Left switching point = rsp - delta
 * \param     uint32   Rsp_u32      Right switching point
 * \param     bool*    State_pb     Pointer to internal state
 * \return    bool                  Returns TRUE or FALSE depending on input value and state.
 ***********************************************************************************************************************
 */
#if (SRVB_SWITCHHYSTDER_U32_B_LOCATION != SRVB_LOCATION_INLINE)
bool SrvB_SwitchHystDER_U32_B(uint32 X_u32, uint32 Delta_u32, uint32 Rsp_u32, bool * State_pb)
{
    return (SrvB_SwitchHystDER_U32_B_inline(X_u32, Delta_u32, Rsp_u32, State_pb));
}
#endif

