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
 * Differential component with time delay and input gradient dependent window.
 *
 * Differential element with 1st order time delay and different K- factors for different input
 * ranges.
 *
 * \param               X       Input value
 * \param               Param   Pointer to parameter struct containing time delay T1, differential
 *                              factors Kd = Td/T1 and window borders
 * \param               State   Pointer to state struct
 * \param               Dt      Sample time
 * \return              Output value
 * \seealso             SrvF_DT1WinParam_t SrvF_DT1WinState_t
 ***************************************************************************************************
 */
real32 SrvF_DT1Win(real32 X, const SrvF_DT1WinParam_t *Param, SrvF_DT1WinState_t *State, real32 Dt)
{
    real32  Gradient;
    real32  Kd;
    real32  Win;
    real32  Q;

    /* Calculate Gradient of input value                                                          */
    Gradient = X - (State->X);

    /* Input Gradient dependent Parameter switching                                               */
    if (Gradient > (Param->WinPos) )
    {
        Kd  = (Param->KdPos);
        Win = (Param->WinPos);
    }
    else if (Gradient < (Param->WinNeg) )
    {
        Kd  = (Param->KdNeg);
        Win = (Param->WinNeg);
    }
    else
    {
        Kd  = (Param->Kd);
        Win = 0.0f;
    }

    /* Calculate the approximation of Q = exp(-Dt/T1)                                             */
    Q = SrvF_Exp(Dt / (Param->T1) );

    /* Calculate the new output value                                                             */
    /* y(k) = Q * y(k-1) + Kd * Win + KdWin * ([X(k) - X(k-1)] - Win)                             */
    /* MR12 RULE 1.3 VIOLATION:  It is a false positive warning */
    (State->Y) = (Q * (State->Y)) + ((Param->Kd) * Win) + (Kd * (Gradient - Win));
    (State->X) = X;

    return (State->Y);
}

