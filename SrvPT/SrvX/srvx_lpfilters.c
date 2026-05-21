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
 * SIGNED LOWPASS FILTER
 *
 *
 *
 **********************************************************************************************************************
 */


#if (SRVX_LPFILTERSCALC_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_LpFilterSCalc(sint32 X0_s32, sint32 *const State_cps32, uint16 Fac_u16)
    {
        SrvX_LpFilterSCalc_inline(X0_s32, State_cps32, Fac_u16);
    }
/* SRVX_LPFILTERSCALC_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_LPFILTERSOUT_S16_LOCATION != SRVX_LOCATION_INLINE)
    sint16 SrvX_LpFilterSOut_S16(const sint32 *const State_cpcs32)
    {
        return (SrvX_LpFilterSOut_S16_inline(State_cpcs32));
    }
/* SRVX_LPFILTERSOUT_S16_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_LPFILTERSOUT_S8_LOCATION != SRVX_LOCATION_INLINE)
    sint8 SrvX_LpFilterSOut_S8(const sint32 *const State_cpcs32)
    {
        return (SrvX_LpFilterSOut_S8_inline(State_cpcs32));
    }
/* SRVX_LPFILTERSOUT_S8_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_LPFILTERSSETSTATE_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_LpFilterSSetState(sint32 *const State_cps32, sint16 Y1_s16)
    {
        SrvX_LpFilterSSetState_inline(State_cps32, Y1_s16);
    }
/* SRVX_LPFILTERSSETSTATE_LOCATION != SRVX_LOCATION_INLINE */
#endif
