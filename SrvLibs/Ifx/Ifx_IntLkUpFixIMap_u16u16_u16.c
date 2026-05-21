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
 * $Name______:Ifx_IntLkUpFixIMap_u16u16_u16$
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
 **********************************************************************************************************************
 * Ifx_IntLkUpFixIMap_u16u16_u16
 *
 * \brief Lookup for maps with U16, U16 input and U16 output values.
 *
 * Lookup of an map with equidistant samples of distribution. The map is given by a uint16 array,
 * where the Y vlaues of one X value comes first:
 * Val(x,y) = { Val(1,1), Val(1,2), Val(1,3), ..., Val(1,Ny), Val(2,1), Val(2,2), Val(2,3), ... , Val(Nx,Ny) }
 *
 * The x-axis begins at OffsetX and has Nx samples in intervals of IntvX. Same with y-axis.
 * Example of a 5x4-map:
 *   Nx = 5, OffsetX = 20, IntvX = 10 then x-axis = {20, 30, 40, 50, 60}
 *   Ny = 4, OffsetY = 10, IntvY = 20 then x-axis = {10, 30, 50, 70}
 *
 * \param           uint16 Xin               Inputvalue in x direction
 * \param           uint16 Yin               Inputvalue in y direction
 * \param           uint16 Nx                Number of X distribution samples
 * \param           uint16 Ny                Number of Y distribution samples
 * \param           const uint16 *Val_array  Map values of the (Nx,Ny)-map
 * \param           uint16  OffsetX          Begin of X distribution
 * \param           uint16  IntervalX        Interval between two samples in X distribution
 * \param           uint16  OffsetY          Begin of Y distribution
 * \param           uint16  IntervalY        Interval between two samples in Y distribution
 * \return                                   returns the interpolated value in the map at X and Y
 **********************************************************************************************************************
 */
#if (IFX_CFG_INTLKUPFIXIMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_START_SEC_CODE
#elif (IFX_CFG_INTLKUPFIXIMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_START_SEC_CODE_SLOW
#elif (IFX_CFG_INTLKUPFIXIMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_FAST)
    #define IFX_START_SEC_CODE_FAST
#else
    #define IFX_START_SEC_CODE
#endif
#include "Ifx_MemMap.h"

uint16 Ifx_IntLkUpFixIMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array,
                                     uint16 OffsetX, uint16 IntervalX, uint16 OffsetY, uint16 IntervalY)
{
    uint32 IndexX_u32 = 0uL;
    uint32 IndexY_u32 = 0uL;
    sint32 RatioX_s32 = 0L;
    sint32 RatioY_s32 = 0L;
    sint32 BaseIndex_s32;
    uint16 result_u16;
    uint32 temp_u32;


    /* check if input is out of lower range of distruibution */
    if (Xin > OffsetX)
    {
        /* check if input is above last point */
        if (Xin < (OffsetX + (IntervalX * (Nx - 1))))
        {
            /* Calculation of index and ratio for X distribution */
            IndexX_u32 = (Xin - OffsetX) / IntervalX;

            /* Calculation of RatioX_s32, (OffsetX + (IntervalX * IndexX_u32) gives the value at current index position
            IntervalX will always be the difference between two index values */
            temp_u32 = (uint32)((Xin - (OffsetX + (IntervalX * IndexX_u32))) << 16u);
            RatioX_s32 = (((sint32)temp_u32) 
                          / ((sint32)IntervalX));
        }
        /* if input is above last point, set the index as last point */
        else
        {
            IndexX_u32 = (Nx - 1u);
        }   
    }

    /* check if input is out of lower range of distruibution */
    if (Yin > OffsetY)
    {
        /* check if input is above last point */
        if (Yin < (OffsetY + (IntervalY * (Ny - 1))))
        {       
            /* Calculation of index and ratio for Y distribution */
            IndexY_u32 = (Yin - OffsetY) / IntervalY;

            /* Calculation of RatioX_s32, (OffsetX + (IntervalX * IndexX_u32) gives the value at current index position
            IntervalX will always be the difference between two index values */
            temp_u32 = (uint32)((Yin - (OffsetY + (IntervalY * IndexY_u32))) << 16u);
            RatioY_s32 = (((sint32)temp_u32) 
                          / ((sint32)IntervalY));
        }
        /* if input is above last point, set the index as last point */
        else
        {
            IndexY_u32 = (Ny - 1u);
        }
    }
    
    /* Calculation of base index */
    temp_u32 = (IndexX_u32 * Ny) + IndexY_u32;
    BaseIndex_s32 = (sint32)temp_u32;

    /* Both RatioX_s32 and RatioY_s32 are lesser then 0.5 and the ratio is scaled up by 2^16 */
    if((RatioX_s32 < 32768L) && (RatioY_s32 < 32768L))
    {
        result_u16 = Val_array[BaseIndex_s32]; 
    } 
    /* RatioX_s32 is greater then 0.5 and RatioY_s32 is lesser then 0.5 */
    else if((RatioX_s32 >= 32768L) && (RatioY_s32 < 32768L)) 
    {
        result_u16 = Val_array[BaseIndex_s32 + (sint32)Ny]; 
    }
    /* RatioX_s32 is lesser then 0.5 and RatioY_s32 is greater then 0.5 */
    else if((RatioX_s32 < 32768L) && (RatioY_s32 >= 32768L)) 
    {
        result_u16 = Val_array[BaseIndex_s32 + 1L]; 
    } 
    /* Both RatioX_s32 and RatioY_s32 are greater then 0.5  */
    else
    {
        result_u16 = Val_array[BaseIndex_s32 + (sint32)Ny + 1L]; 
    } 

    return result_u16;
}

#if (IFX_CFG_INTLKUPFIXIMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_STOP_SEC_CODE
#elif (IFX_CFG_INTLKUPFIXIMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_STOP_SEC_CODE_SLOW
#elif (IFX_CFG_INTLKUPFIXIMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_FAST)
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
 * AR40.5.0.0; 1     08.01.2013 VKA2FE
 *   Fixed Point In-terpolation Routines Library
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

