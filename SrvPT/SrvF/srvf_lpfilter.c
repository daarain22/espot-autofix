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
 * LOWPASS FILTER
 *
 *
 *
 **********************************************************************************************************************
 */


#if (SRVF_LPFILTERCALC_LOCATION != SRVF_LOCATION_INLINE)
    void SrvF_LpFilterCalc(real32 X0_r32, real32 *const State_cpr32, real32 Fac_r32)
    {
        SrvF_LpFilterCalc_inline(X0_r32, State_cpr32, Fac_r32);
    }
/* SRVF_LPFILTERCALC_LOCATION != SRVF_LOCATION_INLINE */
#endif


#if (SRVF_LPFILTEROUT_R32_LOCATION != SRVF_LOCATION_INLINE)
    real32 SrvF_LpFilterOut_R32(const real32 *const State_cpcr32)
    {
        return (SrvF_LpFilterOut_R32_inline(State_cpcr32));
    }
/* SRVF_LPFILTEROUT_R32_LOCATION != SRVF_LOCATION_INLINE */
#endif


#if (SRVF_LPFILTERSETSTATE_LOCATION != SRVF_LOCATION_INLINE)
    void SrvF_LpFilterSetState(real32 *const State_cpr32, real32 Y1_r32)
    {
        SrvF_LpFilterSetState_inline(State_cpr32, Y1_r32);
    }
/* SRVF_LPFILTERSETSTATE_LOCATION != SRVF_LOCATION_INLINE */
#endif
