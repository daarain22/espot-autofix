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
 * $Name______:Mfl_Sqrt_f32$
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
 ***************************************************************************************************
 * Returns the square root of X.
 *
 * Computes from a positive float to a float its root square value.
 * Returns for negative arguments 0 as IEEE value.
 *
 * \param    X
 * \return   square root of X
 ***************************************************************************************************
 */
#if (MFL_CFG_SQRT_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_START_SEC_CODE
#elif (MFL_CFG_SQRT_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_START_SEC_CODE_SLOW
#elif (MFL_CFG_SQRT_F32_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_START_SEC_CODE_FAST
#else
    #define MFL_START_SEC_CODE
#endif
#include "Mfl_MemMap.h"

float32 Mfl_Sqrt_f32(float32 ValValue)
{
    Mfl_f32u32u    Xn_f32u32u;
    float32        Xhalf_f32;
    uint8_least    i_qu8;

    
    if (ValValue > 0.0F)
    {
        /* Algorithm to get the startup for NEWTON iteration of the square root 
           -------------------------------------------------------------------- */
        Xn_f32u32u.f32 = ValValue;
        Xn_f32u32u.u32 = 0x5f3759dfUL - (Xn_f32u32u.u32 >> 1uL);

        /* Algorithm for the Newton iteration of the inverse square root        
           -------------------------------------------------------------------- */
        Xhalf_f32 = 0.5F * ValValue;        

        for (i_qu8 = 0; i_qu8 < 3u; i_qu8++)
        {
            Xn_f32u32u.f32 = Xn_f32u32u.f32 * (1.5F - (Xhalf_f32 * Xn_f32u32u.f32 * Xn_f32u32u.f32));
        }

        /* Inversion of the Xn_f32u32u.f32 leads to the square root             
           -------------------------------------------------------------------- */
        Xn_f32u32u.f32 *= ValValue;
    }
    else
    {
        Xn_f32u32u.f32 = 0.0F;
    }

    return (Xn_f32u32u.f32);
}

#if (MFL_CFG_SQRT_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_STOP_SEC_CODE
#elif (MFL_CFG_SQRT_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_STOP_SEC_CODE_SLOW
#elif (MFL_CFG_SQRT_F32_LOCATION == MFL_CFG_LOCATION_FAST)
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
 * AR40.5.0.0; 0     08.01.2013 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.2.0.0; 0     09.08.2011 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

