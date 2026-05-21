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
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "common.h"
#include "srvx_inf.h"


/*
 **********************************************************************************************************************
 *
 *
 *
 * UNSIGNED LOWPASS FILTER
 *
 *
 *
 **********************************************************************************************************************
 */


#if (SRVX_LPFILTERUCALC_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_LpFilterUCalc(uint32 X0_u32, uint32 *const State_cpu32, uint16 Fac_u16)
    {
        SrvX_LpFilterUCalc_inline(X0_u32, State_cpu32, Fac_u16);
    }
/* SRVX_LPFILTERUCALC_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_LPFILTERUOUT_U16_LOCATION != SRVX_LOCATION_INLINE)
    uint16 SrvX_LpFilterUOut_U16(const uint32 *const State_cpcu32)
    {
        return (SrvX_LpFilterUOut_U16_inline(State_cpcu32));
    }
/* SRVX_LPFILTERUOUT_U16_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_LPFILTERUOUT_U8_LOCATION != SRVX_LOCATION_INLINE)
    uint8 SrvX_LpFilterUOut_U8(const uint32 *const State_cpcu32)
    {
        return (SrvX_LpFilterUOut_U8_inline(State_cpcu32));
    }
/* SRVX_LPFILTERUOUT_U8_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_LPFILTERUSETSTATE_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_LpFilterUSetState(uint32 *const State_cpu32, uint16 Y1_u16)
    {
        SrvX_LpFilterUSetState_inline(State_cpu32, Y1_u16);
    }
/* SRVX_LPFILTERUSETSTATE_LOCATION != SRVX_LOCATION_INLINE */
#endif
