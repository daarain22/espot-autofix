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
 * $Namespace_:\Comp\Efx$
 * $Class_____:C$
 * $Name______:Efx_Arccos_s8_u8$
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

#include "Efx.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * Returns the arc cosine of the input number(scaled by ((2^7)-1)) in radians.
 *
 * \param   sint8   x_value                The input argument value in range [-1,1] scaled by ((2^7)-1) whose arc 
 *                                         cosine is to be returned.
 * \return  uint8                          The arc cosine of the argument, in radians in the range of [0,PI] 
 *                                         scaled by (((2^8)-1)/PI).
 **********************************************************************************************************************
*/

#if (EFX_CFG_ARCCOS_S8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_ARCCOS_S8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_ARCCOS_S8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

uint8 Efx_Arccos_s8_u8(sint8 x_value)
{
    /* The input of Efx_Arccos_s8_u8 is scaled by ((2^7)-1). But Efx_Arccos_s32_u32 needs a scaling of 
       ((2^31)-1). Hence the input of this function is scaled up to ((2^31)-1) by multiplying it with 16909320. 
       The output of Efx_Arccos_s32_u32 is scaled by (((2^32)-1)/PI). But the scaling of required output is 
       (((2^8)-1)/PI). Hence it is divided by 16843009  */
    return((uint8)((Efx_Arccos_s32_u32(((sint32)x_value) * 16909320L)) / 16843009UL));
}

#if (EFX_CFG_ARCCOS_S8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_ARCCOS_S8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_ARCCOS_S8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_STOP_SEC_CODE_FAST
#else
    #define EFX_STOP_SEC_CODE
#endif
#include "Efx_MemMap.h"

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.7.0.0; 0     07.01.2014 MRE1COB
 *   AR412 Efx Delta Changes
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

