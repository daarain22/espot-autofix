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
 * Proportional component with window mechanism.
 *
 * Returns X * Kp, whereby Kp changes depending if X is within, above or below the window ranges.
 *
 * \param       X       Input value
 * \param       Param   Pointer to parameter struct containing proportional factors Kp and
 *                      window borders
 * \return      Output value
 * \seealso     SrvF_PWinParam_t
 ***************************************************************************************************
 */
real32 SrvF_PWin(real32 X, const SrvF_PWinParam_t *Param)
{
    real32 Y;
    real32 Xwin;
    real32 Kpwin;

    /* Window is active                                                                           */
    if (Param->WinPos > Param->WinNeg)
    {
        /* Input is above positive window border                                                  */
        if (X > Param->WinPos)
        {
            /* Set Parameters for formula Y(k) = Kp * WinPos + KpPos * (X(k) - WinPos)            */
            Xwin  = Param->WinPos;
            Kpwin = Param->KpPos;
        }

        /* Input is below negative window border                                                  */
        else if (X < Param->WinNeg)
        {
            /* Set Parameters for formula Y(k) = Kp * WinNeg + KpNeg * (X(k) - WinNeg)            */
            Xwin  = Param->WinNeg;
            Kpwin = Param->KpNeg;
        }

        /* Input is within window                                                                 */
        else
        {
            /* Set Parameters for formula Y(k) = Kp * X(k)                                        */
            Xwin  = X;
            Kpwin = 0.0f;
        }

        /* Calculate Y(k) with formula                                                            */
        Y = (Param->Kp * Xwin) + (Kpwin * (X - Xwin));
    }

    /* Window is inactive                                                                         */
    else
    {
        /* Calculate Y(k) = Kp * X(k)                                                             */
        Y = Param->Kp * X;
    }

    return Y;
}
