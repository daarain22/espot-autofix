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
 * SIGNED HIGHPASS FILTER
 *
 *
 *
 **********************************************************************************************************************
 */


#if (SRVX_HPFILTERSCALC_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_HpFilterSCalc(sint32 X0_s32, SrvX_HpFilterS_t *const State_cpst, uint16 Fac_u16)
    {
        SrvX_HpFilterSCalc_inline(X0_s32, State_cpst, Fac_u16);
    }
/* SRVX_HPFILTERSCALC_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_HPFILTERSOUT_S16_LOCATION != SRVX_LOCATION_INLINE)
    sint16 SrvX_HpFilterSOut_S16(const SrvX_HpFilterS_t *const State_cpcst)
    {
        return (SrvX_HpFilterSOut_S16_inline(State_cpcst));
    }
/* SRVX_HPFILTERSOUT_S16_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_HPFILTERSOUT_S8_LOCATION != SRVX_LOCATION_INLINE)
    sint8 SrvX_HpFilterSOut_S8(const SrvX_HpFilterS_t *const State_cpcst)
    {
        return (SrvX_HpFilterSOut_S8_inline(State_cpcst));
    }
/* SRVX_HPFILTERSOUT_S8_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_HPFILTERSSETSTATE_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_HpFilterSSetState(SrvX_HpFilterS_t *const State_cpst, sint32 X1_s32, sint16 Y1_s16)
    {
        SrvX_HpFilterSSetState_inline(State_cpst, X1_s32, Y1_s16);
    }
/* SRVX_HPFILTERSSETSTATE_LOCATION != SRVX_LOCATION_INLINE */
#endif
