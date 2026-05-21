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
 * Proportional component with window function.
 *
 * Calculates Y(x) = Kp * X
 * The windowing functionality enables the P-element to distinguish between small signals,
 * positive large signals and negative large signals. Depending in which window area the Input
 * value X is, the corresponding K- factor is taken for the calculation.
 *
 * \param           X           Input value
 * \param           Param       Pointer to structure for application values
 *                      sint32 Kp       - Proportional factor Kp within window
 *                      sint32 KpPos    - Proportional factor Kp above positive window border
 *                      sint32 KpNeg    - Proportional factor Kp below negative window border
                            (all Kp values are quantized with 1/2^15 per bit)
 *                      sint32 WinPos   - Positive window border
 *                      sint32 WinNeg   - Negative window border
 * \return          Returns the signed 16 Bit value Y(x) = Kp * X
 *
 * \seealso         SrvX_PWinParam_t
 ***************************************************************************************************
 */
sint16 SrvX_PWinS16(sint32 X, const SrvX_PWinParam_t *Param)
{
    sint32 XWin;        /* temporary storage for the window border                                */
    sint32 KpWin;       /* temporary storage for the Kp factor                                    */
    sint16 RetVal;

    /* Window is active                                                                           */
    if (Param->WinPos > Param->WinNeg)
    {
        /* X is above positive window border                                                      */
        if (X > Param->WinPos)
        {
            XWin  = Param->WinPos;
            KpWin = Param->KpPos;
        }

        /* X is below negative window border                                                      */
        else if (X < Param->WinNeg)
        {
            XWin  = Param->WinNeg;
            KpWin = Param->KpNeg;
        }

        /* X is within window                                                                     */
        else
        {
            XWin  = 0;
            KpWin = Param->Kp;
        }

        /* Calculate Y(k) with formula                                                            */
        /* Y(k) = Kp(window) * XWin + (X - XWin)                                                  */
        /* No overflow protection for addition necessary!                                         */
        RetVal =  SrvB_Add16_inline(SrvB_MulShRight32_inline(Param->Kp, XWin, 15),
                             SrvB_MulShRight32_inline(KpWin, (X - XWin), 15));
    }

    /* Window is inactive                                                                         */
    else
    {
        /* Calculate Y(k) = Kp * X                                                                */
        RetVal =  SrvB_MulShRight16_inline(Param->Kp, X, 15);
    }

    return RetVal;
}
