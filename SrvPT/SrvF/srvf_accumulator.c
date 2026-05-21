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
 * Accumulator function.
 * Limited Accumulator that adds up its input value.
 *
 * \param           X       Input value
 * \param           Min     Minimum for accumulator value
 * \param           Max     Maximum for accumulator value
 * \param           Memory  Pointer to accumulator value
 * \return                  Accumulator value
 ***************************************************************************************************
 */
real32 SrvF_Accumulator(real32 X, real32 Min, real32 Max, real32 *Memory)
{
    real32 Temp;

    /* Add input value to accumulator value and store in temporary variable                       */
    Temp = *Memory + X;

    /* Limit accumulator value to given range                                                     */
    /* Cast is there only for MISRA, interpretation of the Macro is correct                       */
    Temp = (real32)SrvF_RangeLimiter_R32(Temp, Min, Max);


    /* Assign temporary value back to accumulator value                                           */
    *Memory = Temp;

    return *Memory;
}

