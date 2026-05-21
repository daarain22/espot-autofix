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
 * $Name______:Mfl_Debounce$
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

#if (MFL_CFG_DEBOUNCE_U8_U8_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_START_SEC_CODE
#elif (MFL_CFG_DEBOUNCE_U8_U8_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_START_SEC_CODE_SLOW
#elif (MFL_CFG_DEBOUNCE_U8_U8_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_START_SEC_CODE_FAST
#else
    #define MFL_START_SEC_CODE
#endif
#include "Mfl_MemMap.h"

/* MISRA RULE 16.7 VIOLATION: The interface is defined with present prototye within AUTOSAR specification */
boolean Mfl_Debounce_u8_u8(boolean X, Mfl_DebounceState_Type* State, Mfl_DebounceParam_Type* Param, float32 dT)
{
    float32 timerval_f32;

    /* Check if input state is changed */
    if(X == State->XOld)
    {
        /* Input is not changed, reset timer */
        State->Timer = 0.0F;
    }
    else
    {
        /* Input is changed, check debounce via timer value */

        timerval_f32 = (float32)((X != FALSE) ?  Param->TimeLowHigh : Param->TimeHighLow);

        if(State->Timer >= timerval_f32)
        {
            State->XOld  = X;
            State->Timer = 0.0F;
        }
        else
        {
            State->Timer = State->Timer + dT;
        }
    }

    /* Return internal state = input value */
    return State->XOld;
}

#if (MFL_CFG_DEBOUNCE_U8_U8_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_STOP_SEC_CODE
#elif (MFL_CFG_DEBOUNCE_U8_U8_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_STOP_SEC_CODE_SLOW
#elif (MFL_CFG_DEBOUNCE_U8_U8_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_STOP_SEC_CODE_FAST
#else
    #define MFL_STOP_SEC_CODE
#endif
#include "Mfl_MemMap.h"

/*********************************************************************************************************************/

/*** MFL_CFG_DEBOUNCEINIT_LOCATION ***/
#if (MFL_CFG_DEBOUNCEINIT_LOCATION != MFL_CFG_LOCATION_INLINE)
    #if (MFL_CFG_DEBOUNCEINIT_LOCATION == MFL_CFG_LOCATION_NORMAL)
        #define MFL_START_SEC_CODE
    #elif (MFL_CFG_DEBOUNCEINIT_LOCATION == MFL_CFG_LOCATION_SLOW)
        #define MFL_START_SEC_CODE_SLOW
    #elif (MFL_CFG_DEBOUNCEINIT_LOCATION == MFL_CFG_LOCATION_FAST)
        #define MFL_START_SEC_CODE_FAST
    #else
        #define MFL_START_SEC_CODE
    #endif
    #include "Mfl_MemMap.h"

    void Mfl_DebounceInit(Mfl_DebounceState_Type* State, boolean X)
    {
        Mfl_Prv_DebounceInit_Inl(State, X);
    }

    #if (MFL_CFG_DEBOUNCEINIT_LOCATION == MFL_CFG_LOCATION_NORMAL)
        #define MFL_STOP_SEC_CODE
    #elif (MFL_CFG_DEBOUNCEINIT_LOCATION == MFL_CFG_LOCATION_SLOW)
        #define MFL_STOP_SEC_CODE_SLOW
    #elif (MFL_CFG_DEBOUNCEINIT_LOCATION == MFL_CFG_LOCATION_FAST)
        #define MFL_STOP_SEC_CODE_FAST
    #else
        #define MFL_STOP_SEC_CODE
    #endif
    #include "Mfl_MemMap.h"
/*** MFL_CFG_DEBOUNCEINIT_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** MFL_CFG_DEBOUNCESETPARAM_LOCATION ***/
#if (MFL_CFG_DEBOUNCESETPARAM_LOCATION != MFL_CFG_LOCATION_INLINE)
    #if (MFL_CFG_DEBOUNCESETPARAM_LOCATION == MFL_CFG_LOCATION_NORMAL)
        #define MFL_START_SEC_CODE
    #elif (MFL_CFG_DEBOUNCESETPARAM_LOCATION == MFL_CFG_LOCATION_SLOW)
        #define MFL_START_SEC_CODE_SLOW
    #elif (MFL_CFG_DEBOUNCESETPARAM_LOCATION == MFL_CFG_LOCATION_FAST)
        #define MFL_START_SEC_CODE_FAST
    #else
        #define MFL_START_SEC_CODE
    #endif
    #include "Mfl_MemMap.h"

    void Mfl_DebounceSetParam(Mfl_DebounceParam_Type* Param, float32 TimeHighLow, float32 TimeLowHigh)
    {
        Mfl_Prv_DebounceSetParam_Inl(Param, TimeHighLow, TimeLowHigh);
    }

    #if (MFL_CFG_DEBOUNCESETPARAM_LOCATION == MFL_CFG_LOCATION_NORMAL)
        #define MFL_STOP_SEC_CODE
    #elif (MFL_CFG_DEBOUNCESETPARAM_LOCATION == MFL_CFG_LOCATION_SLOW)
        #define MFL_STOP_SEC_CODE_SLOW
    #elif (MFL_CFG_DEBOUNCESETPARAM_LOCATION == MFL_CFG_LOCATION_FAST)
        #define MFL_STOP_SEC_CODE_FAST
    #else
        #define MFL_STOP_SEC_CODE
    #endif
    #include "Mfl_MemMap.h"
/*** MFL_CFG_DEBOUNCESETPARAM_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 1     03.04.2015 MRE1COB
 *   MISRA Comment added
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.8.3.0; 0     28.10.2014 MRE1COB
 *   Code Modification to remove -Os errors/warnings
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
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

