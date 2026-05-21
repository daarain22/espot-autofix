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
 * DT1 element.
 *
 * Differential component with time delay (float implementation)
 *
 * \param           X       Input value
 * \param           Param   Pointer to parameter struct containing time delay T1 and differential
 *                          factor Kd = Td/T1
 * \param           State   Pointer to state struct
 * \param           Dt      Sample time
 * \return                  Returns Y(k) = exp(Dt * T1Rec) * Y(k-1) + Kd * (X - X(k-1))
 * \seealso         SrvF_DT1Param_t
 * \seealso         SrvF_DT1State_t
 ***************************************************************************************************
 */
real32 SrvF_DT1(real32 X, const SrvF_DT1Param_t *Param, SrvF_DT1State_t *State, real32 Dt)
{
    real32 Q;

    /* Calculate the approximation of Q = exp(-T0/T1) */
    Q = SrvF_Exp(Dt / Param->T1);

    /* Calculate the new output value           */
    /* y(k) = Q * y(k-1) + Kd * [x(k) - x(k-1)] */
    State->Y = (Q * State->Y) + (Param->Kd * (X - State->X));
    State->X = X;

    return State->Y;
}
