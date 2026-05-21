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
 * $Name______:Efx_MovingAverage_s32_s32$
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

/*** EFX_CFG_MOVINGAVERAGE_S32_S32_LOCATION ***/
#if (EFX_CFG_MOVINGAVERAGE_S32_S32_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_MOVINGAVERAGE_S32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_MOVINGAVERAGE_S32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_MOVINGAVERAGE_S32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint32 Efx_MovingAverage_s32_s32(Efx_MovingAvrgS32_Type* const state, sint32 value)
    {
        return (Efx_Prv_MovingAverage_s32_s32_Inl(state, value));
    }

    #if (EFX_CFG_MOVINGAVERAGE_S32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_MOVINGAVERAGE_S32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_MOVINGAVERAGE_S32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_MOVINGAVERAGE_S32_S32_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.7.0.0; 0     07.01.2014 MRE1COB
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

