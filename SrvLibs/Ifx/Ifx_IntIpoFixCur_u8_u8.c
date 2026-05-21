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
 * $Name______:Ifx_IntIpoFixCur_u8_u8$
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
 * Ifx_IntIpoFixCur_u8_u8
 *
 * \brief Interpolation of an uint8 curve with equidistant samples.
 *
 * Interpolation of an curve with equidistant samples. The cure is given by a uint8 array.
 * The x-axis begins at Offset and has N samples in intervals of Intv.
 * Example: N = 5, Offset = 20, Shift = 2 then x-axis = {20, 24, 28, 32, 36}
 *
 * \param   uint8           Xin          Input x-axis-point
 * \param   uint8           N            Number of samples
 * \param   const sint16*   Val_array    Pointer to array with curve data
 * \param   uint8           Offset       Begin of the x-axis
 * \param   uint8           Shift        Shift of Interval between two samples
 * \return  uint8                        Result of interpolation
 **********************************************************************************************************************
 */
#if (IFX_CFG_INTIPOFIXCUR_U8_U8_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_START_SEC_CODE
#elif (IFX_CFG_INTIPOFIXCUR_U8_U8_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_START_SEC_CODE_SLOW
#elif (IFX_CFG_INTIPOFIXCUR_U8_U8_LOCATION == IFX_CFG_LOCATION_FAST)
    #define IFX_START_SEC_CODE_FAST
#else
    #define IFX_START_SEC_CODE
#endif
#include "Ifx_MemMap.h"

uint8 Ifx_IntIpoFixCur_u8_u8(uint8 Xin, uint8 N, const uint8* Val_array, uint8 Offset, uint8 Shift)
{
    return (Ifx_IntIpoFixICur_u8_u8(Xin, N, Val_array, Offset, (uint8)(1u << Shift)));
}

#if (IFX_CFG_INTIPOFIXCUR_U8_U8_LOCATION == IFX_CFG_LOCATION_NORMAL)
    #define IFX_STOP_SEC_CODE
#elif (IFX_CFG_INTIPOFIXCUR_U8_U8_LOCATION == IFX_CFG_LOCATION_SLOW)
    #define IFX_STOP_SEC_CODE_SLOW
#elif (IFX_CFG_INTIPOFIXCUR_U8_U8_LOCATION == IFX_CFG_LOCATION_FAST)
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

