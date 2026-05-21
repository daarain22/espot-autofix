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
#include "srvx_inf.h"


#if (SRVX_TRNONDLYBOOLEAN_B_LOCATION != SRVX_LOCATION_INLINE)
    bool SrvX_TrnOnDlyBoolean_B(bool Signal_b, sint32 * const Time_cps32, sint32 DelayTime_s32, sint32 dT_s32)
    {
        return (SrvX_TrnOnDlyBoolean_B_inline(Signal_b, Time_cps32, DelayTime_s32, dT_s32));
    }
/* SRVX_TRNONDLYBOOLEAN_B_LOCATION != SRVX_LOCATION_INLINE */
#endif

#if (SRVX_TRNONDLYBOOLEANINIT_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_TrnOnDlyBooleanInit(sint32 * const Time_cps32)
    {
        SrvX_TrnOnDlyBooleanInit_inline(Time_cps32);
    }
/* SRVX_TRNONDLYBOOLEANINIT_LOCATION != SRVX_LOCATION_INLINE */
#endif
