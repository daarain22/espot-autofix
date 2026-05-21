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
#include "srvf_inf.h"


/*
 **********************************************************************************************************************
 *
 *
 *
 * HIGHPASS FILTER
 *
 *
 *
 **********************************************************************************************************************
 */


#if (SRVF_HPFILTERCALC_LOCATION != SRVF_LOCATION_INLINE)
    void SrvF_HpFilterCalc(real32 X0_r32, SrvF_HpFilter_t *const State_cpst, real32 Fac_r32)
    {
        SrvF_HpFilterCalc_inline(X0_r32, State_cpst, Fac_r32);
    }
/* SRVF_HPFILTERCALC_LOCATION != SRVF_LOCATION_INLINE */
#endif


#if (SRVF_HPFILTEROUT_R32_LOCATION != SRVF_LOCATION_INLINE)
    real32 SrvF_HpFilterOut_R32(const SrvF_HpFilter_t *const State_cpcst)
    {
        return (SrvF_HpFilterOut_R32_inline(State_cpcst));
    }
/* SRVF_HPFILTEROUT_R32_LOCATION != SRVF_LOCATION_INLINE */
#endif


#if (SRVF_HPFILTERSETSTATE_LOCATION != SRVF_LOCATION_INLINE)
    void SrvF_HpFilterSetState(SrvF_HpFilter_t *const State_cpst, real32 X1_r32, real32 Y1_r32)
    {
        SrvF_HpFilterSetState_inline(State_cpst, X1_r32, Y1_r32);
    }
/* SRVF_HPFILTERSETSTATE_LOCATION != SRVF_LOCATION_INLINE */
#endif
