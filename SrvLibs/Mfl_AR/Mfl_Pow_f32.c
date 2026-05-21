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
 * $Name______:Mfl_Pow_f32$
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

#include "Mfl.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

#if (MFL_CFG_POW_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_START_SEC_CODE
#elif (MFL_CFG_POW_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_START_SEC_CODE_SLOW
#elif (MFL_CFG_POW_F32_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_START_SEC_CODE_FAST
#else
    #define MFL_START_SEC_CODE
#endif
#include "Mfl_MemMap.h"

float32 Mfl_Pow_f32(float32 ValBase, float32 ValExp)
{
    Mfl_f32u32u    tmp1_f32u32u;
    Mfl_f32u32u    tmp2_f32u32u;
    float32        res_f32;

    tmp1_f32u32u.f32 = ValBase;
    tmp2_f32u32u.f32 = ValExp;
    
    /* If ValBase and ValExp are zero, then the result is one.
       If ValBase is zero and ValExp is a non zero number, then the result is zero
       Check for zero is done in terms of bit pattern of float as floating point 
       values shall not be tested for equality and unequality as per MISRA RULE 13.3 */
    if(tmp1_f32u32u.u32 == 0UL)
    {
        if(tmp2_f32u32u.u32 == 0UL)
        {
            res_f32 = 1.0F;
        }
        else
        {
            res_f32 = 0.0F;
        }
    }
    else
    {
        /* pow(x, y) = exp(y * log(x)) */
        res_f32 = (Mfl_Exp_f32(Mfl_Log_f32(ValBase) * ValExp));
    }
    
    return(res_f32);
}

#if (MFL_CFG_POW_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_STOP_SEC_CODE
#elif (MFL_CFG_POW_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_STOP_SEC_CODE_SLOW
#elif (MFL_CFG_POW_F32_LOCATION == MFL_CFG_LOCATION_FAST)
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
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.7.0.0; 0     24.12.2013 MRE1COB
 *   check-in
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 1     09.01.2013 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

