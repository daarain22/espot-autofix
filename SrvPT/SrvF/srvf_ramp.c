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
 * Ramp function
 *
 * Ramp function with direction information. If the target X changes whilst calculating the ramp,
 * then the ramp will "jump" immediately to the new target.
 *
 * \param               X          End value of ramp
 * \param               Param      Pointer to parameter struct containing ramp slopes
 * \param               State      Pointer to state value
 * \param               Direction  Pointer to direction of ramp
 *                                   (1 => rising, -1 => falling, 0 => end value reached)
 * \param               Dt         Sample time
 * \return              Returns a boolean value about the state of the ramp
 * \retval              TRUE  if ramp has reached its end value
 * \retval              FALSE if ramp has not reached its end value
 * \seealso             SrvF_RampParam_t
 ***************************************************************************************************
 */
bool SrvF_Ramp(real32 X, const SrvF_RampParam_t *Param, real32 *State, sint8 *Direction, real32 Dt)
{
    real32 Y;
    sint32 Dir;
    uint32 X_u32;
    uint32 Y_u32;    

    /* load state value and ramp direction                                                        */
    Y   = *State;
    Dir = *Direction;
    
     /* Extract the bit pattern of the target X value*/
     X_u32 = SrvF_FloatBitPatternExtract_U32_inline(X);

    /* value is below end value                                                                   */
    if (SrvF_IsLower_R32R32_B(Y, X))
    {
        /* ramp was previously falling                                                            */
        if (Dir == SRVF_RAMP_FALLING)
        {
            /* direction has changed => end value reached                                         */
            Y   = X;
            Dir = SRVF_RAMP_END;
        }
        /* ramp was previously rising                                                             */
        else
        {
            /* modify value                                                                       */
            Y  += Param->SlopePos * Dt;
            Y   = (SrvF_IsLower_R32R32_B(Y, X) ? Y : X);
            Dir = SRVF_RAMP_RISING;
        }
    }
    /* value is above end value                                                                   */
    else if (SrvF_IsGreater_R32R32_B(Y, X))
    {
        /* ramp was previously rising                                                             */
        if (Dir == SRVF_RAMP_RISING)
        {
            /* direction has changed => end value reached                                         */
            Y   = X;
            Dir = SRVF_RAMP_END;
        }
        /* ramp was previously falling                                                            */
        else
        {
            /* modify value                                                                       */
            Y  -= Param->SlopeNeg * Dt;
            Y   = (SrvF_IsGreater_R32R32_B(Y, X) ? Y : X);
            Dir = SRVF_RAMP_FALLING;
        }
    }
    else
    {
    }
    /* value is equal to end value. Extract the bit pattern of the current state Y value */
    
    Y_u32 = SrvF_FloatBitPatternExtract_U32_inline(Y);
    if (Y_u32 == X_u32)
    {
        Dir = SRVF_RAMP_END;
    }

    /* store state value and ramp direction                                                       */
    *State     = Y;
    *Direction = (sint8)Dir;

    /* return condition of ramp                                                                   */
    return (bool)(Dir == SRVF_RAMP_END);
}
