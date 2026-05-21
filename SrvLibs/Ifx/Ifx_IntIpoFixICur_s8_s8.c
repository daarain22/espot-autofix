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
 * $Name______:Ifx_IntIpoFixICur_s8_s8$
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
 * Ifx_IntIpoFixICur_s8_s8
 *
 * \brief Interpolation of an sint8 curve with equidistant samples.
 *
 * Interpolation of an curve with equidistant samples. The cure is given by a sint8 array.
 * The x-axis begins at Offset and has N samples in intervals of Intv.
 * Example: N = 5, Offset = 20, Intv = 10 then x-axis = {20, 30, 40, 50, 60}
 *
 * \param   sint8           Xin          Input x-axis-point
 * \param   sint8           N            Number of samples
 * \param   const sint16*   Val_array    Pointer to array with curve data
 * \param   sint8           Offset       Begin of the x-axis
 * \param   sint8           Interval     Interval between two samples
 * \return  sint8                        Result of interpolation
 **********************************************************************************************************************
 */
#if (IFX_CFG_INTIPOFIXICUR_S8_S8_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_START_SEC_CODE
#elif (IFX_CFG_INTIPOFIXICUR_S8_S8_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_START_SEC_CODE_SLOW
#elif (IFX_CFG_INTIPOFIXICUR_S8_S8_LOCATION == IFX_CFG_LOCATION_FAST)
    #define IFX_START_SEC_CODE_FAST
#else
    #define IFX_START_SEC_CODE
#endif
#include "Ifx_MemMap.h"

sint8 Ifx_IntIpoFixICur_s8_s8(sint8 Xin, sint8 N, const sint8* Val_array, sint8 Offset, sint8 Interval)
{
    sint8_least i = 0;
    sint32 PointX_s32 = (sint32)Offset;
    sint8  result_s8  = Val_array[0];

    /* check if input is below the x-axis begin */
    if(Xin > Offset)
    {
        while((sint32)Xin >= PointX_s32)
        {
            i++;
            PointX_s32 += (sint32)Interval;
        }

        /* check if input is above the x-axis end */
        N--;
        if(i > (sint8_least)N)
        {
            result_s8 = Val_array[N];
        }
        else
        {
            result_s8 = (sint8)((sint32) Val_array[i]
                      - (((sint32)((sint32)Val_array[i] - (sint32)Val_array[i - 1])
                      * (PointX_s32-(sint32)Xin)) / (sint32)(Interval)));
        }
    }

    return (result_s8);
}

#if (IFX_CFG_INTIPOFIXICUR_S8_S8_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_STOP_SEC_CODE
#elif (IFX_CFG_INTIPOFIXICUR_S8_S8_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_STOP_SEC_CODE_SLOW
#elif (IFX_CFG_INTIPOFIXICUR_S8_S8_LOCATION == IFX_CFG_LOCATION_FAST)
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
 * AR40.5.0.0; 0     08.01.2013 VKA2FE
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

