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
 * UNSIGNED HIGHPASS FILTER
 *
 *
 *
 **********************************************************************************************************************
 */


#if (SRVX_HPFILTERUCALC_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_HpFilterUCalc(uint32 X0_u32, SrvX_HpFilterU_t *const State_cpst, uint16 Fac_u16)
    {
        SrvX_HpFilterUCalc_inline(X0_u32, State_cpst, Fac_u16);
    }
/* SRVX_HPFILTERUCALC_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_HPFILTERUOUT_U16_LOCATION != SRVX_LOCATION_INLINE)
    uint16 SrvX_HpFilterUOut_U16(const SrvX_HpFilterU_t *const State_cpcst)
    {
        return (SrvX_HpFilterUOut_U16_inline(State_cpcst));
    }
/* SRVX_HPFILTERUOUT_U16_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_HPFILTERUOUT_U8_LOCATION != SRVX_LOCATION_INLINE)
    uint8 SrvX_HpFilterUOut_U8(const SrvX_HpFilterU_t *const State_cpcst)
    {
        return (SrvX_HpFilterUOut_U8_inline(State_cpcst));
    }
/* SRVX_HPFILTERUOUT_U8_LOCATION != SRVX_LOCATION_INLINE */
#endif


#if (SRVX_HPFILTERUSETSTATE_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_HpFilterUSetState(SrvX_HpFilterU_t *const State_cpst, uint32 X1_u32, uint16 Y1_u16)
    {
        SrvX_HpFilterUSetState_inline(State_cpst, X1_u32, Y1_u16);
    }
/* SRVX_HPFILTERUSETSTATE_LOCATION != SRVX_LOCATION_INLINE */
#endif
