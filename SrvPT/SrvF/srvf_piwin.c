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
 * Proportional and integral component.
 *
 * Proportional and integral component with window (float implementation)
 * Integrator is frozen if sum value exceeds upper/lower limit and integrator value
 * is still rising/falling
 *
 * \param               X       Input value
 * \param               Pv      Precontrol value
 * \param               Pparam  Pointer to parameter struct containing proportional factors Kp
 * \param               Iparam  Pointer to parameter struct containing integral factors Ki
 * \param               Limits  Pointer to limits struct
 * \param               State   Pointer to state struct
 * \param               Dt      Sample time
 * \return              Output value
 * \seealso             SrvF_PWinParam_t SvrF_IWinParam_t SrvF_LimitParam_t SrvF_PIState_t
 ***************************************************************************************************
 */
real32 SrvF_PIWin(real32 X, real32 Pv, const SrvF_PWinParam_t *Pparam,
                                       const SrvF_IWinParam_t *Iparam,
                                       const SrvF_LimitParam_t *Limits,
                                       SrvF_PIWinState_t *State, real32 Dt)
{
    real32  Yi_old;
    real32  Sum;

    /* Calculate proportional part                                                                */
    State->Yp = SrvF_PWin(X, Pparam);

    /* Store and calculate integral part                                                          */
    Yi_old = State->Yi;
    /*    MISRA RULE 86 VIOLATION:
    function call is needed only to update  State.
    */
    (void)SrvF_IWin(X, Iparam, &(State->Yi), Dt);

    /* Calculate sum of proportional part, integral part and precontrol value                     */
    Sum = State->Yp + State->Yi + Pv;

    /* Limit sum and freeze integrator if necessary                                               */
    if (Sum > Limits->Max)
    {
        Sum = Limits->Max;
        if (State->Yi > Yi_old)
        {
            State->Yi = Yi_old;
        }
    }
    else if (Sum < Limits->Min)
    {
        Sum = Limits->Min;
        if (State->Yi < Yi_old)
        {
            State->Yi = Yi_old;
        }
    }
    else
    {
    }

    /* Return limited sum                                                                         */
    return Sum;
}
