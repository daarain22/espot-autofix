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
 * I-element with windowing functionality.
 *
 * Calculates Y(k) = Y(k-1) + Ki * X * Dt
 * The windowing functionality enables the I-element to distinguish between small signals,
 * positive large signals and negative large signals. Depending in which window area the Input
 * value X is, the corresponding K- factor is taken for the calculation.
 *
 * \param           X           Input value
 * \param           State       Pointer to internal I-element state
 * \param           Param       Pointer to structure for application values
 *                      sint32  Ki      - Integration factor Ki within window
 *                      sint32  KiPos   - Integration factor Ki factor above window
 *                      sint32  KiNeg   - Integration factor Ki factor below window
 *                          (all Ki values are quantized with 1/2^31 per bit)
 *                      sint32  WinPos  - Upper window border
 *                      sint32  WinNeg  - Lower window border
 * \param           Dt          Sample time
 * \return          Returns the signed 16 Bit value of the integration result
 *
 * \seealso         SrvX_IWinParam_t
 ***************************************************************************************************
 */
sint16 SrvX_IWinS16(sint32 X, sint32 *State, const SrvX_IWinParam_t *Param, sint32 Dt)
{
    /* Store temporary values in sint32 to avoid sign extension                                   */
    sint32 Ki;

    /* Window is active                                                                           */
    if (Param->WinPos > Param->WinNeg)
    {
        if(X > Param->WinPos)
        {
            /* X is above window                                                                  */
            Ki = Param->KiPos;
        }
        else if(X < Param->WinNeg)
        {
            /* X is below window                                                                  */
            Ki = Param->KiNeg;
        }
        else
        {
            /* X is inside window                                                                 */
            Ki = Param->Ki;
        }

        /* Calculate of the new State value                                                       */
        /* *State(k) = *State(k-1) + K * X * Dt                                                   */
        *State = SrvB_Add32_inline(*State, SrvB_Mul32_inline(X, SrvB_MulShRight32_inline(Ki, Dt, 15)));
    }
    else
    {
        /* Window is inactive                                                                    */
        *State = SrvB_Add32_inline(*State, SrvB_Mul32_inline(X, SrvB_MulShRight32_inline(Param->Ki, Dt, 15)));
    }
    return(sint16)(*State / 65536L);
}
