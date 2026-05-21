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
 * $Name______:Efx_Sqrt_u8_u8$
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

#include "Efx.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

#if (EFX_CFG_SQRT_U8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_SQRT_U8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_SQRT_U8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

uint8 Efx_Sqrt_u8_u8(uint8 x_value)
{
    uint16     x_scaled;
    uint8      res_u8;
    uint8      mask_u8;
    uint8      tmp_u8;
    uint8      i;


    /* Initialisation */
    res_u8    = 0x00U;
    mask_u8   = 0x80U;
    x_scaled  = ((uint16)x_value) << 8u;

    for (i = 0; i < 8u ; i++)
    {
        tmp_u8 = (res_u8 | mask_u8);

        if((((uint16) tmp_u8) * ((uint16) tmp_u8)) <= x_scaled)
        {
             res_u8 = tmp_u8;
        }
        mask_u8 >>= 1u;
    }

    /* Rounded off mechanism */
    if (res_u8 < EFX_MAXUINT8_U)
    {
        tmp_u8 = res_u8 + 1u;

        if (((((uint16)tmp_u8) * ((uint16)tmp_u8)) - x_scaled) <
           (x_scaled - (((uint16)res_u8) * ((uint16)res_u8))))
        {
            res_u8 = tmp_u8;
        }
    }

    return (res_u8);

}

#if (EFX_CFG_SQRT_U8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_SQRT_U8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_SQRT_U8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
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
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.2.0.0; 0     09.08.2011 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

