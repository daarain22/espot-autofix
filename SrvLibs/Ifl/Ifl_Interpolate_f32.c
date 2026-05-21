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
 * $Namespace_:\Comp\Ifl$
 * $Class_____:C$
 * $Name______:Ifl_Interpolate_f32$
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

#include "Ifl.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

/*** IFL_CFG_INTERPOLATE_F32_LOCATION ***/
#if (IFL_CFG_INTERPOLATE_F32_LOCATION != IFL_CFG_LOCATION_INLINE)
    #if (IFL_CFG_INTERPOLATE_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
        #define IFL_START_SEC_CODE
    #elif (IFL_CFG_INTERPOLATE_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
        #define IFL_START_SEC_CODE_SLOW
    #elif (IFL_CFG_INTERPOLATE_F32_LOCATION == IFL_CFG_LOCATION_FAST)
        #define IFL_START_SEC_CODE_FAST
    #else
        #define IFL_START_SEC_CODE
    #endif
    #include "Ifl_MemMap.h"

    float32 Ifl_Interpolate_f32(float32 Value1, float32 Value2, float32 Coef)
    {
        return (Ifl_Prv_Interpolate_f32_Inl(Value1, Value2, Coef));
    }

    #if (IFL_CFG_INTERPOLATE_F32_LOCATION == IFL_CFG_LOCATION_NORMAL)
        #define IFL_STOP_SEC_CODE
    #elif (IFL_CFG_INTERPOLATE_F32_LOCATION == IFL_CFG_LOCATION_SLOW)
        #define IFL_STOP_SEC_CODE_SLOW
    #elif (IFL_CFG_INTERPOLATE_F32_LOCATION == IFL_CFG_LOCATION_FAST)
        #define IFL_STOP_SEC_CODE_FAST
    #else
        #define IFL_STOP_SEC_CODE
    #endif
    #include "Ifl_MemMap.h"
/*** IFL_CFG_INTERPOLATE_F32_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker added
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Floating Point Interpolation Routines Library
 * 
 * AR40.2.0.0; 0     09.08.2011 VKA2FE
 *   Floating Point Interpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

