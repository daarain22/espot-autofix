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
 * PDT1 element.
 *
 * Proportional and differential component with time delay.
 * PDT1 is implemented as pure filter with amplification Kp = 1
 *
 * \param       X       Input value
 * \param       Param   Pointer to parameter struct containing time delay T1 and differential
 *                      factor Kd = Td/T1
 * \param       State   Pointer to state struct
 * \param       Dt      Sample time
 * \return              Output value
 * \seealso     SrvF_PDT1Param_t SvrF_PDT1State_t
 ***************************************************************************************************
 */
real32 SrvF_PDT1(real32 X, const SrvF_PDT1Param_t *Param, SrvF_PDT1State_t *State, real32 Dt)
{
    real32 Q1, Q2;

    /* Calculate the approximation of Q1 = exp(-Dt/T1)                                            */
    Q1 = SrvF_Exp(Dt / Param->T1);

    /* Calculate Q2 = 1 - Q1 - Kd                                                                 */
    Q2 = 1.0f - Q1 - Param->Kd;

    /* Calculate the new output value                                                             */
    /* y(k) = Q1 * y(k-1) + Kd * x(k) + Q2 * x(k-1)                                               */
    State->Y = (Q1 * State->Y) + (Param->Kd * X) + (Q2 * State->X);
    State->X = X;

    return State->Y;
}
