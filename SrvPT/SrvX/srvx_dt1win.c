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

/* Internal definitions for the PT1 element */
#define CONST_1_0       0x10000UL    /**< Representation of (1 * 2^16) for internal caluclation   */
#define CONST_0_333     0x5555UL     /**< Representation of (1/3 * 2^16) for internal caluclation */

/**
 ***************************************************************************************************
 * DT1 element with windowing mechanism.
 *
 * Differential element with 1st order time delay and different K- factors for different input
 * ranges.
 *
 * \param           X         Inputvalue
 * \param           State     Pointer to status informations of last call: (X and Y)
 * \param           Param     Pointer to structure with the necessary parameters Kd(also KdPos,
 *                            KdNeg), T1Rec and the window borders.
 *                            (Kdxxx is quantized with 1/2^16 per bit)
 * \param           Dt        Sample time
 * \return          Returns new state of differential element
 * \retval          Y = exp(Dt*T1Rec) * Y + Kd * (Inp - X) if (Inp - X) is within window
 * \retval          Y = exp(Dt*T1Rec) * Y + Kd * WinPos + KdPos * (Inp - X - WinPos) if
 *                  (Inp - X) is above window
 *
 * \retval          Y = exp(Dt*T1Rec) * Y + Kd * WinNeg + KdNeg * (Inp - X - WinNeg) if
 *                  (Inp - X) is below window
 *
 * \seealso         SrvX_DT1State_t SrvX_DT1WinParam_t
 ***************************************************************************************************
 */
sint16 SrvX_DT1WinS16(sint32 X, SrvX_DT1WinState_t *State, const SrvX_DT1WinParam_t *Param,
                      sint32 Dt)
{
    sint32 Gradient;
    sint32 Kd;
    sint32 Win;
    sint32 RetVal;
    uint32 Q;
    uint64 temp_ll;

    /* All Service Lib are forced to be inline to reduce call deepth to 1*/
    Gradient = SrvB_Sub32_inline(X, State->X);         /* Calculate Gradient of X value                  */

    /*
        Those are the default values for Kd and Win if either the gradient is within the window
        limits or the windowing mechanism is switched off (by setting WinPos < WinNeg)
    */
    Kd  = Param->Kd;
    Win = 0;

    /* Check wether the windowing mechanism is switched on and if gradient is outside the limits  */
    if(Param->WinPos > Param->WinNeg)
    {
        if(Gradient > Param->WinPos)                /* ut Gradient dependent Param. switching    */
        {
            Kd  = Param->KdPos;                      /* Gradient is above Window                  */
            Win = Param->WinPos;
        }
        if(Gradient < Param->WinNeg)
        {

            Kd  = Param->KdNeg;                      /* Gradient is below Window                  */
            Win = Param->WinNeg;
        }
    }
    /* If the windowing mechanism is switched off or the gradient is within the window limits,
       the default values are used                                                                */



    temp_ll = (uint64)Dt * (uint64)Param->T1Rec;

    /* MISRA RULE 44 VIOLATION: This cast is necessary for runtime optimization */
    if((uint32)(temp_ll >> 48U) > 0UL)
    {
        /* If T1 << Dt, i.e. (Dt * T1Rec) is huge, then the controller follows the input
           immediately */
        RetVal = SrvB_Mul32_inline(Kd, Gradient);
    }
    else
    {
        Q = (uint32)SrvX_Exp_inline((sint32)(temp_ll >> 16U));

        /* Else alculate the new output value                                                     */
        /* y(k) = Q * y(k-1) + Kd * Win + KdWin * ([x(k) - x(k-1)] - Win)                         */
        /* range for Kd, KdPos, KdNeg must be [-16.0...16.0]                                      */
        RetVal = SrvB_Add32_inline( SrvB_Add32_inline( SrvB_MulShRight32_inline((sint32)Q, (State->Y), 16 ),
                                         SrvB_Mul32_inline( (Param->Kd) , Win)),
                                         SrvB_Mul32_inline( Kd, Gradient - Win));
    }
    /* Save the actual X and Y states in the state structure                                      */
    (State->X) = X;
    (State->Y) = RetVal;

    return (sint16)(RetVal / 65536L);
}
