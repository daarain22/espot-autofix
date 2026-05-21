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
 * $Name______:Ifx_IntIpoFixICur_u16_u16$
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
 * Ifx_IntIpoFixICur_s16_s16
 *
 * \brief Interpolation of an sint16 curve with equidistant samples.
 *
 * Interpolation of an curve with equidistant samples. The cure is given by a sint16 array.
 * The x-axis begins at Offset and has N samples in intervals of Intv.
 * Example: N = 5, Offset = 20, Intv = 10 then x-axis = {20, 30, 40, 50, 60}
 *
 * \param   sint16          Xin         Input x-axis-point
 * \param   sint16          N           Number of samples
 * \param   const sint16*   Val_array   Pointer to array with curve data
 * \param   sint16          Offset      Begin of the x-axis
 * \param   sint16          Interval    Interval between two samples
 * \return  sint16                      Result of interpolation
 **********************************************************************************************************************
 */
#if (IFX_CFG_INTIPOFIXICUR_U16_U16_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_START_SEC_CODE
#elif (IFX_CFG_INTIPOFIXICUR_U16_U16_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_START_SEC_CODE_SLOW
#elif (IFX_CFG_INTIPOFIXICUR_U16_U16_LOCATION == IFX_CFG_LOCATION_FAST)
    #define IFX_START_SEC_CODE_FAST
#else
    #define IFX_START_SEC_CODE
#endif
#include "Ifx_MemMap.h"

uint16 Ifx_IntIpoFixICur_u16_u16(uint16 Xin, uint16 N, const uint16* Val_array, uint16 Offset, uint16 Interval)
{
    uint16_least i = 0;
    sint32 temp_s32;
    sint32 PointX_s32=(sint32)Offset;
    uint16 result_u16 = Val_array[0];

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
        if(i > (uint16_least)N)
        {
            result_u16  = Val_array[N];
        }
        else
        {
            
            temp_s32  =    ((sint32) Val_array[i]
                          - (((sint32)((sint32)Val_array[i] - (sint32)Val_array[i - 1u])
                          * (PointX_s32-(sint32)Xin)) / (sint32)(Interval)));
            result_u16 = (uint16)(temp_s32);
        }
    }

    return (result_u16);
}

#if (IFX_CFG_INTIPOFIXICUR_U16_U16_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_STOP_SEC_CODE
#elif (IFX_CFG_INTIPOFIXICUR_U16_U16_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_STOP_SEC_CODE_SLOW
#elif (IFX_CFG_INTIPOFIXICUR_U16_U16_LOCATION == IFX_CFG_LOCATION_FAST)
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

