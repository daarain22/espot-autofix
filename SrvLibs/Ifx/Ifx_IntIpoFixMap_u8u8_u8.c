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
 * $Name______:Ifx_IntIpoFixMap_u8u8_u8$
 * $Variant___:AR40.10.0.0$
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
 ***********************************************************************************************************************
 * Ifx_IntIpoFixMap_u8u8_u8
 *
 * \brief Interpolation for maps with U8, U8 input and U8 output values.
 *
 * Interpolation of an map with equidistant samples of distribution. The map is given by a uint8 array,
 * where the Y vlaues of one X value comes first:
 * Val(x,y) = { Val(1,1), Val(1,2), Val(1,3), ..., Val(1,Ny), Val(2,1), Val(2,2), Val(2,3), ... , Val(Nx,Ny) }
 *
 * The x-axis begins at OffsetX and has Nx samples in intervals of 2^ShiftX. Same with y-axis.
 * Example of a 5x4-map:
 *   Nx = 5, OffsetX = 20, ShiftX = 2 then x-axis = {20, 24, 28, 32, 26}
 *   Ny = 4, OffsetY = 10, ShiftY = 3 then x-axis = {10, 18, 26, 34}
 *
 * \param           uint8 Xin                Inputvalue in x direction
 * \param           uint8 Yin                Inputvalue in y direction
 * \param           uint8 Nx                 Number of X distribution samples
 * \param           uint8 Ny                 Number of Y distribution samples
 * \param           const uint8 *Val_array   Map values of the (Nx,Ny)-map
 * \param           uint8 OffsetX            Begin of X distribution
 * \param           uint8 ShiftX             Exponent with basis of 2 to calculate the interval between two samples
 *                                           in X distribution
 * \param           uint8 OffsetY            Begin of Y distribution
 * \param           uint8 ShiftY             Exponent with basis of 2 to calculate the interval between two samples
 *                                           in Y distribution
 * \return                                   returns the interpolated value in the map at X and Y
 ***********************************************************************************************************************
 */
#if (IFX_CFG_INTIPOFIXMAP_U8U8_U8_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_START_SEC_CODE
#elif (IFX_CFG_INTIPOFIXMAP_U8U8_U8_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_START_SEC_CODE_SLOW
#elif (IFX_CFG_INTIPOFIXMAP_U8U8_U8_LOCATION == IFX_CFG_LOCATION_FAST)
    #define IFX_START_SEC_CODE_FAST
#else
    #define IFX_START_SEC_CODE
#endif
#include "Ifx_MemMap.h"

uint8 Ifx_IntIpoFixMap_u8u8_u8(uint8 Xin, uint8 Yin, uint8 Nx, uint8 Ny, const uint8* Val_array,
                               uint8 OffsetX, uint8 ShiftX, uint8 OffsetY, uint8 ShiftY)
{
    return (Ifx_IntIpoFixIMap_u8u8_u8(Xin, Yin, Nx, Ny, Val_array,
                                      OffsetX, (uint8)((1uL << ShiftX)),
                                      OffsetY, (uint8)((1uL << ShiftY))));
}

#if (IFX_CFG_INTIPOFIXMAP_U8U8_U8_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_STOP_SEC_CODE
#elif (IFX_CFG_INTIPOFIXMAP_U8U8_U8_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_STOP_SEC_CODE_SLOW
#elif (IFX_CFG_INTIPOFIXMAP_U8U8_U8_LOCATION == IFX_CFG_LOCATION_FAST)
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
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point In-terpolation Routines Library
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

