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


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define CONST_1_0    0x10000   /* Representation of "1" */

/**
 ***************************************************************************************************
 * DT1Ctrl element.
 *
 * Differential element with 1st order time constant
 *
 * \param    X       Input value
 * \param    State   Pointer to status information of last call: (X and Y)
 * \param    Param   Pointer to structure with the necessary parameters Kd and T1Rec
 *                                             (Kd must be quantized like Dt)
 * \param    Dt      Sample time
 * \return           Returns Y(k) = exp(-(Dt*T1Rec)) * Y(k-1) +
 *                                  Kd * ((1 - exp(-(Dt*T1Rec))) / DT) * (X(k) - X(k-1))
 * \seealso  SrvX_DT1CtrlParam_t SrvX_DT1CtrlState_t
 ***************************************************************************************************
 */
sint16 SrvX_DT1CtrlS16(sint32 X, SrvX_DT1CtrlState_t *State, const SrvX_DT1CtrlParam_t *Param, sint32 Dt)
{
    sint32 Gradient_s32;
    sint32 RetVal;
    sint32 Q_s32;
    uint64 temp_ll;


    /* Calculate gradient of X value */
    Gradient_s32 = SrvB_Sub32_inline(X, State->X);

    temp_ll = (uint64)Dt * (uint64)Param->T1Rec;

    if((uint32)(temp_ll >> 48U) > 0UL)
    {
        /* If T1 << Dt, i.e. (Dt * T1Rec) is huge DT1Ctrl element creates an impulse */
        RetVal = SrvB_MulDiv32(Param->Kd, Gradient_s32, Dt);
    }
    else
    {
        /* Calculate Q = exp(- Dt/T0) */
        Q_s32 = SrvX_Exp_inline((sint32)(temp_ll >> 16U));

        /* Calculate the new output value */
        /* y(k) = exp(- Dt/T0) * y(k-1) + Kd * ((1 - exp(- Dt/T0)) / Dt) * (x(k) - x(k-1)) */
        RetVal  = SrvB_Add32_inline(SrvB_MulShRight32_inline(Q_s32, (State->Y), 16),
                                    SrvB_Mul32_inline(Gradient_s32,
                                                      SrvB_MulDiv32(Param->Kd,(CONST_1_0 - Q_s32),Dt)));
    }

    (State->X) = X;
    (State->Y) = RetVal;

    return (sint16)(RetVal / 65536L);

}
