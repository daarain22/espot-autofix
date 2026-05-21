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
 * Proportional and differential component.
 *
 * Proportional and differential component with time delay and input gradient
 * dependent window (float implementation).
 * PDT1Win is implemented as pure filter with amplification Kp = 1.
 *
 * \param           X       Input value
 * \param           Param   Pointer to parameter struct containing time delay T1, differential
 *                          factors Kd = Td/T1 and window borders
 * \param           State   Pointer to state struct
 * \param           Dt      Sample time
 * \return          Output value
 * \seealso         SrvF_PDT1WinParam_t SrvF_PDT1State_t
 ***************************************************************************************************
 */
real32 SrvF_PDT1Win(real32 X, const SrvF_PDT1WinParam_t *Param, SrvF_PDT1WinState_t *State,
                    real32 Dt)
{
    real32 Gradient;
    real32 Kd;
    real32 Q1;
    real32 Q2;

    /* Calculate Gradient of input value                                                          */
    Gradient = X - State->X;

    /* Input Gradient dependent Parameter switching                                               */
    if(Gradient > Param->WinPos)
    {
        Kd = Param->KdPos;
    }
    else if(Gradient < Param->WinNeg)
    {
        Kd = Param->KdNeg;
    }
    else
    {
        Kd = Param->Kd;
    }

    /* Calculate the approXimation of Q1 = eXp(-Dt/T1)                                            */
    Q1 = SrvF_Exp(Dt / Param->T1);

    /* Calculate Q2 = 1 - Q1 - Kd                                                                 */
    Q2 = 1.0f - Q1 - Kd;

    /* Calculate the new output value                                                             */
    /* y(k) = Q1 * y(k-1) + Kd * X(k) + Q2 * X(k-1)                                               */
    State->Y = (Q1 * State->Y) + (Kd * X) + (Q2 * State->X);
    State->X = X;

    return State->Y;
}
