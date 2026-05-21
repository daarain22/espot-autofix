/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Ifl$
 * $Class_____:C$
 * $Name______:Ifl_IntIpoCur_f32_f32$
 * $Variant___:AR40.9.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#define __SRVLIBS__

#include "Ifl.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */


/**
 ***********************************************************************************************************************
 * Ifl_IntIpoCur_f32_f32
 *
 * \brief Interpolation of a float32 curve with a float32 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: Curve
 *
 * Restrictions:
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 4294967295.
 *
 * Dependencies:
 *   - Calls function Ifl_DPSearch_f32
 *   - Calls function Ifl_IpoCur_f32
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 4 bytes + 8 bytes * N
 *     e.g. if N=10 then a minimum of 84 bytes are used
 *
 * \param       float32         X_in        Input to distribution
 * \param       uint32          N           Number of samples
 * \param       const float32*  X_array     Pointer to array with distribution
 * \param       const float32*  Val_array   Pointer to array with values
 * \return      float32                     Interpolated value
 *
 ***********************************************************************************************************************
 */
#if (IFL_CFG_INTIPOCUR_F32_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
    #define IFL_START_SEC_CODE
#elif (IFL_CFG_INTIPOCUR_F32_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
    #define IFL_START_SEC_CODE_SLOW
#elif (IFL_CFG_INTIPOCUR_F32_F32_LOCATION == IFL_CFG_LOCATION_FAST)
    #define IFL_START_SEC_CODE_FAST
#else
    #define IFL_START_SEC_CODE
#endif
#include "Ifl_MemMap.h"

float32 Ifl_IntIpoCur_f32_f32(float32 X_in, uint32 N, const float32* X_array, const float32* Val_array)
{
    Ifl_DPResultF32_Type SRes_st;

    Ifl_DPSearch_f32(&SRes_st, X_in, N, X_array);

    return Ifl_IpoCur_f32(&SRes_st, Val_array);
}

#if (IFL_CFG_INTIPOCUR_F32_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
    #define IFL_STOP_SEC_CODE
#elif (IFL_CFG_INTIPOCUR_F32_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
    #define IFL_STOP_SEC_CODE_SLOW
#elif (IFL_CFG_INTIPOCUR_F32_F32_LOCATION == IFL_CFG_LOCATION_FAST)
    #define IFL_STOP_SEC_CODE_FAST
#else
    #define IFL_STOP_SEC_CODE
#endif
#include "Ifl_MemMap.h"

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker added
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Floating Point Interpolation Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Floating Point Interpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

