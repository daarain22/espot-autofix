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
 * $Name______:Efx_Debounce$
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

/*** EFX_CFG_DEBOUNCE_U8_U8_LOCATION ***/
#if (EFX_CFG_DEBOUNCE_U8_U8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_DEBOUNCE_U8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_DEBOUNCE_U8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_DEBOUNCE_U8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    uint8 Efx_Debounce_u8_u8(boolean X, Efx_DebounceState_Type* State, Efx_DebounceParam_Type* Param, sint32 dT)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_Debounce_u8_u8_Inl(X, State, Param, dT));
        #elif (EFX_CFG_OPTIMIZATION == EFX_CFG_MPCCUT2)
        return (rba_EfxMPCCut2_Prv_Debounce_u8_u8_Inl(X, State, Param, dT));
        #else
        return (Efx_Prv_Debounce_u8_u8_Inl(X, State, Param, dT));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_DEBOUNCE_U8_U8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_DEBOUNCE_U8_U8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_DEBOUNCE_U8_U8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_DEBOUNCE_U8_U8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_DEBOUNCEINIT_LOCATION ***/
#if (EFX_CFG_DEBOUNCEINIT_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_DEBOUNCEINIT_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_DEBOUNCEINIT_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_DEBOUNCEINIT_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_DebounceInit(Efx_DebounceState_Type* State, boolean X)
    {
        Efx_Prv_DebounceInit_Inl(State, X);
    }

    #if (EFX_CFG_DEBOUNCEINIT_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_DEBOUNCEINIT_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_DEBOUNCEINIT_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_DEBOUNCEINIT_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_DEBOUNCESETPARAM_LOCATION ***/
#if (EFX_CFG_DEBOUNCESETPARAM_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_DEBOUNCESETPARAM_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_DEBOUNCESETPARAM_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_DEBOUNCESETPARAM_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_DebounceSetParam(Efx_DebounceParam_Type* Param, sint32 TimeHighLow, sint32 TimeLowHigh)
    {
        Efx_Prv_DebounceSetParam_Inl(Param, TimeHighLow, TimeLowHigh);
    }

    #if (EFX_CFG_DEBOUNCESETPARAM_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_DEBOUNCESETPARAM_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_DEBOUNCESETPARAM_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_DEBOUNCESETPARAM_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.8.1.0; 0     25.08.2014 MRE1COB
 *   C file Modified for Configuration Updation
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
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

