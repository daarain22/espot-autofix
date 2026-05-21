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
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "srvf_inf.h"

/**
 ***************************************************************************************************
 * Proportional component with time delay.
 *
 * Proportional component with time delay.
 * PT1 is implemented as pure filter with amplification Kp = 1
 * T1 = 0 leads to input being directly passed through
 *
 * \param               X       Input value
 * \param               Param   Pointer to parameter struct containing time delay T1
 * \param               State   Pointer to state value
 * \param               Dt      Sample time
 * \return              Output value
 * \seealso             SrvF_PT1Param_t
 ***************************************************************************************************
 */
real32 SrvF_PT1(real32 X, const SrvF_PT1Param_t *Param, real32 *State, real32 Dt)
{
    real32 Q;
    uint32 T1_bit_pattern_u32;
 
    T1_bit_pattern_u32 = SrvF_FloatBitPatternExtract_U32_inline(Param->T1);
    
    /*  MISRA RULE 50 VIOLATION:  Comparaison with Zero is not problematic                       .*/
    if (T1_bit_pattern_u32 != 0UL)
    {
        /* Calculate the approximation of Q = exp(-T0/T1)                                         */
        Q = SrvF_Exp(Dt / Param->T1);

        /* Calculate the new state value                                                          */
        /* state(k) = Q * state(k-1) + (1 - Q) * x(k)                                             */
        *State = (Q * (*State)) + ((ONE_R32 - Q) * X);
    }
    else
    {
        /* Pass through input for T1 = 0                                                          */
        *State = X;
    }

    /* y(k) = state(k)                                                                            */
    return *State;
}
