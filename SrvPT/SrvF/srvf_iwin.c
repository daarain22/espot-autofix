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
 * I-element with windowing functionality.
 *
 * Calculates Y(k) = Y(k-1) + Ki * X * Dt
 * The windowing functionality enables the I-element to distinguish between small signals,
 * positive large signals and negative large signals. Depending in which window area the Input
 * value X is, the corresponding K- factor is taken for the calculation.
 *
 * \param           X       Input value
 * \param           Param   Pointer to parameter struct containing integral factors Ki and
 *                          window borders
 * \param           State   Pointer to state value
 * \param           Dt      Sample time
 * \return          Output value
 * \seealso         SrvF_IWinParam_t
 ***************************************************************************************************
 */
real32 SrvF_IWin(real32 X, const SrvF_IWinParam_t *Param, real32 *State, real32 Dt)
{
    real32 Ki;
    real32 Q;

    if (Param->WinPos > Param->WinNeg)
    {
        /* Window is active                                                                       */
        if (X > Param->WinPos)
        {
            /* Input is above positive window border                                              */
            Ki = Param->KiPos;
        }
        else if (X < Param->WinNeg)
        {
            /* Input is below negative window border                                              */
            Ki = Param->KiNeg;
        }
        else
        {
            /* Input is within window                                                             */
            Ki = Param->Ki;
        }
    }
    else
    {
       /* Window is inactive                                                                      */
        Ki = Param->Ki;
    }

    /* Calculate Q = Ki * Dt                                                                      */
    Q = Ki * Dt;

    /* Calculate the new State value                                                              */
    /* State(k) = State(k-1) + Q * X(k)                                                           */
    *State = *State + (Q * X);

    /* y(k) = State(k)                                                                            */
    return *State;
}
