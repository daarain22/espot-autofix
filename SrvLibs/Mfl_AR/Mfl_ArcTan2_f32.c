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
 * $Name______:Mfl_ArcTan2_f32$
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

/**
 **********************************************************************************************************************
 * Returns the arc tangens of an angle, in the range of [-PI, PI].
 *
 * \param   float32 X1_f32                 Input value 1
 * \param   float32 X2_f32                 Input value 2
 * \return  float32                        Returns arc tangent for inputs X1_f32 & X2_f32
 **********************************************************************************************************************
 */
#if (MFL_CFG_ARCTAN2_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_START_SEC_CODE
#elif (MFL_CFG_ARCTAN2_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_START_SEC_CODE_SLOW
#elif (MFL_CFG_ARCTAN2_F32_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_START_SEC_CODE_FAST
#else
    #define MFL_START_SEC_CODE
#endif
#include "Mfl_MemMap.h"

float32 Mfl_ArcTan2_f32(float32 X1_f32, float32 X2_f32)
{
    Mfl_f32u32u    tmp_f32u32u;
    float32        z_f32;
    float32        tmp_f32;


    z_f32 = 0.0f;
    tmp_f32u32u.f32 = X1_f32;

    /* MISRA RULE 13.3 VIOLATION: Comparision is needed. This check could be replaced if a service is available */
    if (tmp_f32u32u.u32 == 0x0UL)
    {
        z_f32 = X1_f32;
    }
    else
    {
        /* Implementation of the ArcTan2 functionality:
           Z = X2_f32 / X1_f32 
           if (Z > 1) Then Result = Z / (1.0 + (0.28 * Z^2)) 
           if (Z < 1) Then Result = (pi / 2) - (Z / (Z^2 + 0.28)) */
        z_f32 = X2_f32 / X1_f32;
        tmp_f32 = z_f32 * z_f32;

        if (z_f32 > 1.0f)
        {
            z_f32 = z_f32 / (1.0f + (0.28f * tmp_f32));
        }
        else 
        {
            if (z_f32 < 1.0f)
            {
                z_f32 = 1.5707964f - (z_f32 / (tmp_f32 + 0.28f));    
            }
        }
    }

    return z_f32;
}

#if (MFL_CFG_ARCTAN2_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_STOP_SEC_CODE
#elif (MFL_CFG_ARCTAN2_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_STOP_SEC_CODE_SLOW
#elif (MFL_CFG_ARCTAN2_F32_LOCATION == MFL_CFG_LOCATION_FAST)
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
 * AR40.5.0.0; 1     08.01.2013 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

