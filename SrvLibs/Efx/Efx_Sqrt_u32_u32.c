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
 * $Name______:Efx_Sqrt_u32_u32$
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
/**
 ***********************************************************************************************************************
 * Efx_Sqrt_u32_u32
 *
 * \brief Square root of an scaled integer
 *
 * Input is scaled with scaling factor 2^32.
 * Input is in the ohysical range from [0, 1[
 * Algorithms: bitwise calcualtion
 *
 * Restrictions:
 * - The maximum number of elements is 255
 *
 * \param    uint32* const Array                  Pointer to array
 * \param    uint8         Num                    Number of elements in array
 * \return   void
 ***********************************************************************************************************************
 */
#if (EFX_CFG_SQRT_U32_U32_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_SQRT_U32_U32_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_SQRT_U32_U32_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

uint32 Efx_Sqrt_u32_u32(uint32 x_value)
{

    Efx_uint64 x_scaled;
    uint32     res_u32;
    uint32     mask_u32;
    uint32     tmp_u32;
    uint8      i;


    /* Square root, rounded up */
    /* Initialisation */
    res_u32   = 0x00000000UL;
    mask_u32  = 0x80000000UL;
    x_scaled  = ((Efx_uint64)x_value) << 32u;

    for (i = 0; i < 32u ; i++)
    {
        tmp_u32 = (res_u32 | mask_u32);

        if((((Efx_uint64) tmp_u32) * ((Efx_uint64) tmp_u32)) <= x_scaled)
        {
             res_u32 = tmp_u32;
        }
        mask_u32 >>= 1u;
    }

    /* Rounded off mechanism */
    if (res_u32 < EFX_MAXUINT32)
    {
        tmp_u32 = res_u32 + 1uL;

        if(((((Efx_uint64) tmp_u32) * ((Efx_uint64) tmp_u32)) - x_scaled) <
          (x_scaled - (((Efx_uint64) res_u32) * ((Efx_uint64) res_u32))))
        {
            res_u32 = tmp_u32;
        }
    }
    return (res_u32);
}

#if (EFX_CFG_SQRT_U32_U32_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_SQRT_U32_U32_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_SQRT_U32_U32_LOCATION == EFX_CFG_LOCATION_FAST)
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

