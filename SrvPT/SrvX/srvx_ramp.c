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
 * Ramp functionality.
 *
 * The ramp increases or decreases a value with slope * dT depending if State > Target or
 * State < Target.
 * Direction of the ramp is stored so that a change of the target can be recognized and the
 * output will follow immediately to the new target value.
 *
 * \param           Target  Target value for the ramp to reach
 * \param           State   Actual value of the ramp
 * \param           Dir     Actual direction of the ramp
 * \param           Param   Structure which contains the positive and negative slope of the ramp
 *                            Slope values are stored mulitplied with 2^16
 * \return                  Returns the actual state of the ramp
 * \seealso         SrvX_RampParam_t
 ***************************************************************************************************
 */
sint32 SrvX_Ramp(sint32 Target, sint32 *State, sint16 *Dir, const SrvX_RampParam_t *Param,
                 sint32 Dt)
{
    sint32  Dy;

    /* value is below end value                                                                   */
    if ((*State < Target) && (Param->SlopePos != 0L))
    {
        /* ramp was previously falling                                                            */
        if (*Dir == RAMP_FALLING)
        {
            /* direction has changed => end value reached                                         */
            *State = Target;
            *Dir   = RAMP_END;
        }
        /* ramp was previously rising                                                             */
        else
        {
            /* modify value, rounding                                                             */
            /* Calculation of Slope * Dt + rounding mechanism constant is done in sint64 context
               without checking an overrun because Dt is always << MAXSINT32                      */
            Dy     = SrvB_Div64_inline(((sint64)Param->SlopePos * Dt) + 32768000LL, 65536000L);
            *State = SrvB_Add32_inline(*State,(sint32)SrvB_Max_S32(Dy, 1L));
            *State = SrvB_Min_S32(*State, Target);
            *Dir   = RAMP_RISING;
        }
    }
    /* value is above end value                                                                   */
    else if ((*State > Target) && (Param->SlopeNeg != 0L))
    {
        /* ramp was previously rising                                                             */
        if (*Dir == RAMP_RISING)
        {
            /* direction has changed => end value reached                                         */
            *State = Target;
            *Dir   = RAMP_END;
        }
        /* ramp was previously falling                                                            */
        else
        {
            /* modify value, rounding                                                             */
            /* Calculation of Slope * Dt + rounding mechanism constant is done in sint64 context
               without checking an overrun because Dt is always << MAXSINT32                      */
            Dy     = SrvB_Div64_inline(((sint64)Param->SlopeNeg * Dt) + 32768000LL, 65536000L);
            *State = SrvB_Sub32_inline(*State,(sint32)SrvB_Max_S32(Dy, 1L));
            *State = SrvB_Max_S32(*State, Target);
            *Dir   = RAMP_FALLING;
        }
    }
    else
    {
        /* Target has obviousliy been reached of slopes aren't matching ramp targets...           */
    }

    /* value is equal to end value                                                                */
    if (*State == Target)
    {
        *Dir = RAMP_END;
    }

    /* store state value and return state value                                                   */
    return(*State);
}
