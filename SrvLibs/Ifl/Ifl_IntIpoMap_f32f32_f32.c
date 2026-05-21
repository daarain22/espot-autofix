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
 * $Name______:Ifl_IntIpoMap_f32f32_f32$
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
 **********************************************************************************************************************
 * Ifl_IntIpoMap_f32f32_f32
 *
 * \brief Interpolation of an float32 map with float32 and float32 distrubutions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 * Record-Layout: MapR32
 *
 * Restrictions:
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 4294967295.
 *
 * Dependencies:
 *   - Calls function SrvX_SearchDistr
 *   - Calls function SrvX_IpoMapGroup
 *
 * Resources:
 *   - Minimum memory-usage of one map: 8 bytes + 4 bytes * Nx + 4 bytes * Ny + 4 bytes * Nx * Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 488 bytes are used; can be more depending on memory alignment
 *
 * \param     float32 Xin2              Inputvalue in X direction
 * \param     float32 Yin               Inputvalue in Y direction
 * \param     uint32 Nx                 Number of X distribution samples
 * \param     uint32 Ny                 Number of Y distribution samples
 * \param     const float32* X_array    X distribution
 * \param     const float32* Y_array    Y distribution
 * \param     const float32* Val_array  Map values of the (Nx,Ny)-map
 * \return    float32                   Interpolated value
 *
 **********************************************************************************************************************
 */
#if (IFL_CFG_INTIPOMAP_F32F32_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
    #define IFL_START_SEC_CODE
#elif (IFL_CFG_INTIPOMAP_F32F32_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
    #define IFL_START_SEC_CODE_SLOW
#elif (IFL_CFG_INTIPOMAP_F32F32_F32_LOCATION == IFL_CFG_LOCATION_FAST)
    #define IFL_START_SEC_CODE_FAST
#else
    #define IFL_START_SEC_CODE
#endif
#include "Ifl_MemMap.h"

float32 Ifl_IntIpoMap_f32f32_f32(float32 Xin, float32 Yin, uint32 Nx, uint32 Ny, const float32* X_array, 
                                 const float32* Y_array, const float32* Val_array)
{
    Ifl_DPResultF32_Type SResX_st,SResY_st;

    Ifl_DPSearch_f32(&SResX_st, Xin, Nx, X_array);
    Ifl_DPSearch_f32(&SResY_st, Yin, Ny, Y_array);

    return(Ifl_IpoMap_f32( &SResX_st, &SResY_st, Ny, Val_array));
}

#if (IFL_CFG_INTIPOMAP_F32F32_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
    #define IFL_STOP_SEC_CODE
#elif (IFL_CFG_INTIPOMAP_F32F32_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
    #define IFL_STOP_SEC_CODE_SLOW
#elif (IFL_CFG_INTIPOMAP_F32F32_F32_LOCATION == IFL_CFG_LOCATION_FAST)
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
 * AR40.5.0.0; 0     08.01.2013 VKA2FE
 *   Floating Point Interpolation Routines Library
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

