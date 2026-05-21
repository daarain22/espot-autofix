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
 * $Name______:Efx_Exp_s32_s32$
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


static const uint16 Efx_ExpValues_cau16[] =        /* usage of 66 Byte */
{
    65535,             /* x = 0.000, y = 1,000 */
    57836,             /* x = 0.125, y = 0,882 */
    51040,             /* x = 0.250, y = 0,779 */
    45042,             /* x = 0.375, y = 0,687 */
    39750,             /* x = 0.500, y = 0,607 */
    35078,             /* x = 0.625, y = 0,535 */
    30958,             /* x = 0.750, y = 0,472 */
    27320,             /* x = 0.875, y = 0,417 */
    24110,             /* x = 1.000, y = 0,368 */
    21276,             /* x = 1.125, y = 0,325 */
    18776,             /* x = 1.250, y = 0,287 */
    16570,             /* x = 1.375, y = 0,253 */
    14624,             /* x = 1.500, y = 0,223 */
    12904,             /* x = 1.625, y = 0,197 */
    11388,             /* x = 1.750, y = 0,174 */
    10050,             /* x = 1.875, y = 0,153 */
     8870,             /* x = 2.000, y = 0,135 */
     7828,             /* x = 2.125, y = 0,119 */
     6908,             /* x = 2.250, y = 0,105 */
     6096,             /* x = 2.375, y = 0,093 */
     5380,             /* x = 2.500, y = 0,082 */
     4748,             /* x = 2.625, y = 0,072 */
     4190,             /* x = 2.750, y = 0,064 */
     3698,             /* x = 2.875, y = 0,056 */
     3262,             /* x = 3.000, y = 0,050 */
     2880,             /* x = 3.125, y = 0,044 */
     2542,             /* x = 3.250, y = 0,039 */
     2242,             /* x = 3.375, y = 0,034 */
     1980,             /* x = 3.500, y = 0,030 */
     1746,             /* x = 3.625, y = 0,027 */
     1542,             /* x = 3.750, y = 0,024 */
     1360,             /* x = 3.875, y = 0,021 */
     1200              /* x = 4.000, y = 0,018 */
};


#define EFX_EXP_DX 13UL                    /**< dx = 0.125 => DX = 0x2000 = 2^13                          */
#define EFX_EXP_LIMIT_ABSOLUTE 0x40000UL   /**< 4 Limit for interpolation                                 */

/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

#if (EFX_CFG_EXP_S32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_EXP_S32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_EXP_S32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

sint32 Efx_Exp_s32_s32(sint32 Value1)
{
    uint32 Ind, temp_u32;
    sint32 RetVal;

    /* limit input value to range [0, 4] */
    if(((uint32)Value1 >> 16u) < (EFX_EXP_LIMIT_ABSOLUTE >> 16u))
    {
        Ind  = (uint32)Value1 >> EFX_EXP_DX;        /* calculate index and interpolate */
        
        temp_u32 =    ((uint32)Efx_ExpValues_cau16[Ind] -
                          ((((uint32)Value1 - (Ind << EFX_EXP_DX)) *
                           (uint32)(Efx_ExpValues_cau16[Ind] - Efx_ExpValues_cau16[Ind + 1UL])) >> EFX_EXP_DX));
        RetVal = (sint32)temp_u32;
    }
    else
    {
        RetVal = (sint32)(Efx_ExpValues_cau16[(EFX_EXP_LIMIT_ABSOLUTE >> EFX_EXP_DX)]);
    }
    return RetVal;
}

#if (EFX_CFG_EXP_S32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_EXP_S32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_EXP_S32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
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
 * AR40.4.0.0; 1     04.07.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

