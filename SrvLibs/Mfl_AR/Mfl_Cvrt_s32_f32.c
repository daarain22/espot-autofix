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
 * $Namespace_:\Comp\Mfl$
 * $Class_____:C$
 * $Name______:Mfl_Cvrt_s32_f32$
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

#include "Mfl.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * Mfl_Cvrt_s32_f32
 *
 * Returns the floating-point result of the conversion, determined according to the following equation.
 *
 * \param   sint32   ValFixedInteger     Integer value of the fixed-point quantity to be converted
 * \param   sint16   ValFixedExponent    Exponent of the fixed-point quantity to be converted
 * \return  float32                      The floating-point result of the conversion
 **********************************************************************************************************************
 */
#if (MFL_CFG_CVRT_S32_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_START_SEC_CODE
#elif (MFL_CFG_CVRT_S32_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_START_SEC_CODE_SLOW
#elif (MFL_CFG_CVRT_S32_F32_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_START_SEC_CODE_FAST
#else
    #define MFL_START_SEC_CODE
#endif
#include "Mfl_MemMap.h"

float32 Mfl_Cvrt_s32_f32(sint32 ValFixedInteger, sint16 ValFixedExponent)
{
    Mfl_f32u32u    res_f32u32u;
    uint32         tmp_u32;
    uint32         sign_u32 = 0UL;
    
    /* Remove the sign of ValFixedInteger */
    if(ValFixedInteger < 0L)
    {
        sign_u32 = 1UL;
        tmp_u32 = (uint32)(-ValFixedInteger);
    }
    else
    {
        tmp_u32 = (uint32)(ValFixedInteger);
    }
    
    res_f32u32u.f32 = Mfl_Cvrt_u32_f32(tmp_u32, ValFixedExponent);
    
    /* Place the sign bit at the 31st bit position */
    res_f32u32u.u32 = res_f32u32u.u32 | (sign_u32 << 31u);
    
    return(res_f32u32u.f32);
}

#if (MFL_CFG_CVRT_S32_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_STOP_SEC_CODE
#elif (MFL_CFG_CVRT_S32_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_STOP_SEC_CODE_SLOW
#elif (MFL_CFG_CVRT_S32_F32_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_STOP_SEC_CODE_FAST
#else
    #define MFL_STOP_SEC_CODE
#endif
#include "Mfl_MemMap.h"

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
 * AR40.7.0.0; 0     24.12.2013 MRE1COB
 *   check-in
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 1     08.01.2013 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

