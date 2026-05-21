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
#include "srvx_inf.h"


/**
 ***************************************************************************************************
 * Proportional and integral controller
 *
 * Proportional and integral controller with window (sint16 implementation)
 * Integrator is frozen if sum value exceeds upper/lower limit and integrator value
 * is still rising/falling
 *
 * \param     X       Input value
 * \param     Pv      Precontrol value
 * \param     Pparam  Pointer to parameter struct containing proportional factors Kp
 * \param     Iparam  Pointer to parameter struct containing integral factors Ki
 * \param     Limits  Pointer to limits struct
 * \param     State   Pointer to state struct
 * \param     Dt      Sample time
 * \return    Output value
 * \seealso   SrvX_PWinSetKp, SrvX_PWinSetWin, SrvX_IWinSetKi, SrvX_IWinSetWin, SrvX_PIWinSetLimit,
 *            SrvX_PIWinSetState
 ***************************************************************************************************
 */
sint16 SrvX_PIWinS16(sint32 X, sint32 Pv,
                     const SrvX_PWinParam_t  *Pparam,
                     const SrvX_IWinParam_t  *Iparam,
                     const SrvX_LimitParam_t *Limits,
                     SrvX_PIWinState_t *State,
                     sint32 Dt
                    )
{
    sint32  Yi_old;
    sint32  Sum;

    /* Calculate proportional part */
    State->Yp = SrvX_PWinS16(X, Pparam);

    /* Store and calculate integral part */
    Yi_old = State->Yi;

    /* Calculate integral part */
    /* MISRA RULE 86 VIOLATION: Function call is needed only to update State. */
    (void)SrvX_IWinS16(X, &(State->Yi), Iparam, Dt);

    /* Calculate sum of proportional part, integral part and precontrol value */
    Sum = State->Yp + (State->Yi / 65536) + Pv;

    /* Limit sum and freeze integrator if necessary */
    if (Sum > Limits->Max)
    {
        Sum = Limits->Max;
        if (State->Yi > Yi_old)
        {
            State->Yi = Yi_old;
        }
    }
    else
    {
        if (Sum < Limits->Min)
        {
            Sum = Limits->Min;
            if (State->Yi < Yi_old)
            {
                State->Yi = Yi_old;
            }
        }
    }


    /* Return limited sum */
    return (sint16)Sum;
}
