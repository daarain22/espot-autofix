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
 * $Name______:Ifx_IntIpoFixIMap_s8s8_s8$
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
 * Ifx_IntIpoFixIMap_s8s8_s8
 *
 * \brief Interpolation for maps with S8, S8 input and S8 output values.
 *
 * Interpolation of an map with equidistant samples of distribution. The map is given by a sint8 array,
 * where the Y vlaues of one X value comes first:
 * Val(x,y) = { Val(1,1), Val(1,2), Val(1,3), ..., Val(1,Ny), Val(2,1), Val(2,2), Val(2,3), ... , Val(Nx,Ny) }
 *
 * The x-axis begins at OffsetX and has Nx samples in intervals of IntvX. Same with y-axis.
 * Example of a 5x4-map:
 *   Nx = 5, OffsetX = 20, IntvX = 10 then x-axis = {20, 30, 40, 50, 60}
 *   Ny = 4, OffsetY = 10, IntvY = 20 then x-axis = {10, 30, 50, 70}
 *
 * \param           sint8 Xin                Inputvalue in x direction
 * \param           sint8 Yin                Inputvalue in y direction
 * \param           sint8 Nx                 Number of X distribution samples
 * \param           sint8 Ny                 Number of Y distribution samples
 * \param           const sint8 *Val_array   Map values of the (Nx,Ny)-map
 * \param           sint8  OffsetX           Begin of X distribution
 * \param           sint8  IntervalX         Interval between two samples in X distribution
 * \param           sint8  OffsetY           Begin of Y distribution
 * \param           sint8  IntervalY         Interval between two samples in Y distribution
 * \return                                   returns the interpolated value in the map at X and Y
 ***********************************************************************************************************************
 */
#if (IFX_CFG_INTIPOFIXIMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_START_SEC_CODE
#elif (IFX_CFG_INTIPOFIXIMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_START_SEC_CODE_SLOW
#elif (IFX_CFG_INTIPOFIXIMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_FAST)
    #define IFX_START_SEC_CODE_FAST
#else
    #define IFX_START_SEC_CODE
#endif
#include "Ifx_MemMap.h"

sint8 Ifx_IntIpoFixIMap_s8s8_s8(sint8 Xin, sint8 Yin, sint8 Nx, sint8 Ny, const sint8* Val_array,
                                sint8 OffsetX, sint8 IntervalX, sint8 OffsetY, sint8 IntervalY)
{
    sint32 IndexX_s32 = 0;
    sint32 RatioX_s32 = 0;
    sint32 IndexY_s32 = 0;
    sint32 RatioY_s32 = 0;
    sint32 BaseIndex_s32;
    sint8 tmp1_s8;
    sint8 tmp2_s8;
    sint8 result_s8;
    sint32 temp_s32;
    uint32 temp_u32;

    /* check if input is out of lower range of distruibution */
    if (Xin > OffsetX)
    {
        /* check if input is above last point */
        if (Xin < (OffsetX + (IntervalX * (Nx - 1L))))
        {
            /* Calulation of index and ratio for Y distribution */
            IndexX_s32 = (Xin - OffsetX)/ IntervalX;
            /* Calculation of RatioX_s32, (OffsetX + (IntervalX * IndexX_s32) gives the value at current index position
            IntervalX will always be the difference between two index values*/
            temp_s32 = (Xin - (OffsetX + (IntervalX * IndexX_s32)));
            temp_u32 = ((uint32)(temp_s32) << 16u);
            RatioX_s32 = (((sint32)temp_u32) 
                          / ((sint32)IntervalX));
        }
        /* if input is above last point, set the index as last point */
        else
        {
            IndexX_s32 = (Nx - 1);
        }   
    }

    /* check if input is out of lower range of distruibution */
    if (Yin > OffsetY)
    {
        /* check if input is above last point */
        if (Yin < (OffsetY + (IntervalY * (Ny - 1L))))
        {       
            /* Calulation of index and ratio for Y distribution */
            IndexY_s32 = (Yin - OffsetY)/ IntervalY;
            /* Calculation of RatioY_s32, (OffsetY + (IntervalY * IndexY_s32) gives the value at current index position
            IntervalX will always be the difference between two index values*/
            temp_s32 = (Yin - (OffsetY + (IntervalY * IndexY_s32)));
            temp_u32 = ((uint32)temp_s32 << 16u);
            RatioY_s32 = (((sint32)temp_u32) 
                          / ((sint32)IntervalY));
        }
        /* if input is above last point, set the index as last point */
        else
        {
            IndexY_s32 = (Ny - 1);
        }
    }
    
    /* Calculation of base index */
    BaseIndex_s32 = (IndexX_s32 * Ny) + IndexY_s32;

    /* Both the inputs are  out of range of distruibution, it may be above (or) below the range of distribution*/
    if((RatioX_s32 == 0L) && (RatioY_s32 == 0L))
    {
        result_s8 = Val_array[BaseIndex_s32];
    }
    /* Xin is out of range of distruibution, it may be above (or) below the range of distribution*/
    else if((RatioX_s32 == 0L) && (RatioY_s32 > 0L))
    {
        result_s8 = (sint8)Ifx_Prv_IpoCalc_S32_Inl(Val_array[BaseIndex_s32],
                                                   Val_array[BaseIndex_s32 + 1], RatioY_s32);
    }   
    /* Yin is out of range of distruibution, it may be above (or) below the range of distribution*/
    else if((RatioX_s32 > 0L) && (RatioY_s32 == 0L))
    {
        result_s8 = (sint8)Ifx_Prv_IpoCalc_S32_Inl(Val_array[BaseIndex_s32],
                                                   Val_array[BaseIndex_s32 + Ny], RatioX_s32);
    }   
    /*Normal IPO calculation*/
    else 
    { 
        /* calculate 2 virtual points on one X between two Y */
        tmp1_s8 = (sint8)Ifx_Prv_IpoCalc_S32_Inl(Val_array[BaseIndex_s32],
                                                 Val_array[BaseIndex_s32 + 1], RatioY_s32);
        tmp2_s8 = (sint8)Ifx_Prv_IpoCalc_S32_Inl(Val_array[BaseIndex_s32 + Ny],
                                                 Val_array[BaseIndex_s32 + Ny + 1], RatioY_s32);

        /* interpolate between the 2 virtual points */
        result_s8 = (sint8)Ifx_Prv_IpoCalc_S32_Inl(tmp1_s8, tmp2_s8, RatioX_s32);  
    }

    return  (result_s8); 
}

#if (IFX_CFG_INTIPOFIXIMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_STOP_SEC_CODE
#elif (IFX_CFG_INTIPOFIXIMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_STOP_SEC_CODE_SLOW
#elif (IFX_CFG_INTIPOFIXIMAP_S8S8_S8_LOCATION == IFX_CFG_LOCATION_FAST)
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
 * AR40.7.0.0; 0     08.01.2014 MRE1COB
 *   AR412 DeltaChanges in spec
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

