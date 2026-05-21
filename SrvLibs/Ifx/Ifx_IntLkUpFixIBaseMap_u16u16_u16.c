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
 * $Name______:Ifx_IntLkUpFixIBaseMap_u16u16_u16$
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
 * Ifx_IntLkUpFixIBaseMap_u16u16_u16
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
#if (IFX_CFG_INTLKUPFIXIBASEMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_START_SEC_CODE
#elif (IFX_CFG_INTLKUPFIXIBASEMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_START_SEC_CODE_SLOW
#elif (IFX_CFG_INTLKUPFIXIBASEMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_FAST)
    #define IFX_START_SEC_CODE_FAST
#else
    #define IFX_START_SEC_CODE
#endif
#include "Ifx_MemMap.h"

uint16 Ifx_IntLkUpFixIBaseMap_u16u16_u16(uint16 Xin, uint16 Yin, uint16 Nx, uint16 Ny, const uint16* Val_array,
                                         uint16 OffsetX, uint16 IntervalX, uint16 OffsetY, uint16 IntervalY)
{
    uint32 IndexX = 0uL;
    uint32 IndexY = 0uL;
    uint32 BaseIndex;


    /* check if input is out of lower range of distruibution */
    if (Xin > OffsetX)
    {
        /* check if input is above last point */
        if (Xin < (OffsetX + (IntervalX * (Nx - 1))))
        {
            /* Calculation of index and ratio for X distribution */
            IndexX = (Xin - OffsetX) / IntervalX;
        }
        /* if input is above last point, set the index as last point */
        else
        {
            IndexX = (Nx - 1);
        }   
    }

    /* check if input is out of lower range of distruibution */
    if (Yin > OffsetY)
    {
        /* check if input is above last point */
        if (Yin < (OffsetY + (IntervalY * (Ny - 1))))
        {       
            /* Calculation of index and ratio for Y distribution */
            IndexY = (Yin - OffsetY) / IntervalY;
        }
        /* if input is above last point, set the index as last point */
        else
        {
            IndexY = (Ny - 1);
        }
    }
    
    /* Calculation of base index */
    BaseIndex = (IndexX * Ny) + IndexY;

    /* return result */
    return (Val_array[BaseIndex]);
}

#if (IFX_CFG_INTLKUPFIXIBASEMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_STOP_SEC_CODE
#elif (IFX_CFG_INTLKUPFIXIBASEMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_STOP_SEC_CODE_SLOW
#elif (IFX_CFG_INTLKUPFIXIBASEMAP_U16U16_U16_LOCATION == IFX_CFG_LOCATION_FAST)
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
 * AR40.5.0.0; 1     08.01.2013 VKA2FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

