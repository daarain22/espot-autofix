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
 * $Namespace_:\Comp\Ifx$
 * $Class_____:C$
 * $Name______:Ifx_IntLkUpMap_s8s8_s8$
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

#include "Ifx.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * Ifx_IntLkUpMap_s8s8_s8
 *
 * \brief Lookup of an sint8 map with sint8 and sint8 distrubutions at a given position.
 *
 * Looks-up between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the lookup a value of a single map.
 *
 * Calculation:
 *   Result = Val[0] if X-Ratio < 0,5 and Y-Ratio < 0,5
 *   Result = Val[1] if X-Ratio < 0,5 and Y-Ratio >= 0,5
 *   Result = Val[2] if X-Ratio >= 0,5 and Y-Ratio < 0,5
 *   Result = Val[3] if X-Ratio >= 0,5 and Y-Ratio => 0,5
 *
 * If the input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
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
 * Record-Layout: Map_S8S8_S8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples Nx,Ny. Behaviour is not specified.
 *   - The minimum allowed value of Nx,Ny is 1. The maximum allowed value of Nx,Ny is 127.
 *
 * Dependencies:
 *   - Calls function Ifx_DPSearch_s8
 *   - Calls function Ifx_LkUpMap_s8
 *
 * Resources:
 *   - Minimum memory-usage of one map: 2 bytes + 1 bytes * Nx + 1 bytes * Ny + 1 bytes * Nx *Ny
 *     e.g. if Nx=10, Ny=10 then a minimum of 122 bytes are used; can be more depending on memory alignment
 *
 * \param           sint8           Xin              Input to X distribution
 * \param           sint8           Yin              Input to Y distribution
 * \param           sint8           Nx               Number of X distribution samples
 * \param           sint8           Ny               Number of Y distribution samples
 * \param           const sint8 *   X_array          Pointer to array withX distribution
 * \param           const sint8 *   Y_array          Pointer to array withY distribution
 * \param           const sint8 *   Val_array        Pointer to array with values of the (Nx,Ny)-map
 * \return          sint8                            Looked-up value
 **********************************************************************************************************************
 */
#if (IFX_CFG_INTLKUPMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_START_SEC_CODE
#elif (IFX_CFG_INTLKUPMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_START_SEC_CODE_SLOW
#elif (IFX_CFG_INTLKUPMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_FAST)
    #define IFX_START_SEC_CODE_FAST
#else
    #define IFX_START_SEC_CODE
#endif
#include "Ifx_MemMap.h"

sint8 Ifx_IntLkUpMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny,
                             const sint8* X_array, const sint8* Y_array, const sint8* Val_array)
{
    Ifx_DPResultU16_Type TmpSResX_st, TmpSResY_st;
    Ifx_DPSearch_s8(&TmpSResX_st, Xin, Nx, X_array);
    Ifx_DPSearch_s8(&TmpSResY_st, Yin, Ny, Y_array);

    return(Ifx_LkUpMap_s8(&TmpSResX_st, &TmpSResY_st, (uint16)Ny, Val_array));
}

#if (IFX_CFG_INTLKUPMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_STOP_SEC_CODE
#elif (IFX_CFG_INTLKUPMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_STOP_SEC_CODE_SLOW
#elif (IFX_CFG_INTLKUPMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_FAST)
    #define IFX_STOP_SEC_CODE_FAST
#else
    #define IFX_STOP_SEC_CODE
#endif
#include "Ifx_MemMap.h"

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

