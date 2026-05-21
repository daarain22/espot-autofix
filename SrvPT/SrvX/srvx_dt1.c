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

/* Internal definitions for the DT1 element                                                       */
#define CONST_1_0         0x10000UL   /**< Representation of (1 * 2^16) for internal calculation  */
#define CONST_0_333       0x5555UL    /**< Representation of (1/3 * 2^16) for internal calculation*/

/**
 ***************************************************************************************************
 * DT1 element.
 *
 * Differential element with 1st order time delay.
 *
 * \param           X       Inputvalue
 * \param           State   Pointer to status information of last call: (X and Y)
 * \param           Param   Pointer to structure with the necessary parameters Kd and T1Rec
 *                                                    (Kd is quantized with 1/2^16 per bit)
 * \param           Dt      Sample time
 * \return                  Returns Y(k) = exp(Dt * T1Rec) * Y(k-1) + Kd * (X - X(k-1))
 * \seealso         SrvX_DT1Param_t SrvX_DT1State_t
 ***************************************************************************************************
 */
sint16 SrvX_DT1S16(sint32 X, SrvX_DT1State_t *State, const SrvX_DT1Param_t *Param, sint32 Dt)
{
    sint32 Gradient;
    sint32 RetVal;
    uint32 Q;
    uint64 temp_ll;

    /* All Service Lib are forced to be inline to reduce call deepth to 1*/

    Gradient = SrvB_Sub32_inline(X, State->X);       /* Calculate Gradient of X value             */

    temp_ll = (uint64)Dt * (uint64)Param->T1Rec;
    /* MISRA RULE 44 VIOLATION: This cast is necessary for runtime optimization */
    if((uint32)(temp_ll >> 48U) > 0UL)
    {
        /* If T1 << Dt, i.e. (Dt * T1Rec) is huge, then the controller follows
           the input immediately */
        RetVal = SrvB_Mul32_inline(Param->Kd, Gradient);
    }
    else
    {
        /* Else calculate Q = exp(-1 * Dt / T0)                                                   */
        Q = (uint32)SrvX_Exp_inline((sint32)(temp_ll >> 16U));

        /* Calculate the new output value                                                         */
        /* y(k) = Q * y(k-1) + Kd *(x(k) - x(k-1))                                                */
        RetVal  = SrvB_Add32_inline(SrvB_MulShRight32_inline((sint32)Q, (State->Y), 16),
                             SrvB_Mul32_inline((Param->Kd), Gradient));
    }

    (State->X) = X;
    (State->Y) = RetVal;

    return (sint16)(RetVal / 65536L);
}
