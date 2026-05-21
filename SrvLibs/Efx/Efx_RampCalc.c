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
 * $Name______:Efx_RampCalc$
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

/*** EFX_CFG_RAMPCALC_LOCATION ***/
#if (EFX_CFG_RAMPCALC_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_RAMPCALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_RAMPCALC_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPCALC_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_RampCalc(sint32 X_s32, Efx_StateRamp_Type* const State_cpst, const Efx_ParamRamp_Type* const Param_cpcst,
                      sint32 dT_s32)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        rba_EfxTCCommon_Prv_RampCalc_Inl(X_s32, State_cpst, Param_cpcst, dT_s32);
        #else
        Efx_Prv_RampCalc_Inl(X_s32, State_cpst, Param_cpcst, dT_s32);
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_RAMPCALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_RAMPCALC_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPCALC_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_RAMPCALC_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_RAMPCALCJUMP_LOCATION ***/
#if (EFX_CFG_RAMPCALCJUMP_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_RAMPCALCJUMP_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_RAMPCALCJUMP_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPCALCJUMP_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_RampCalcJump(sint32 X_s32, Efx_StateRamp_Type* const State_cpst)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        rba_EfxTCCommon_Prv_RampCalcJump_Inl(X_s32, State_cpst);
        #else
        Efx_Prv_RampCalcJump_Inl(X_s32, State_cpst);
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_RAMPCALCJUMP_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_RAMPCALCJUMP_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPCALCJUMP_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_RAMPCALCJUMP_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_RAMPCALCSWITCH_LOCATION ***/
#if (EFX_CFG_RAMPCALCSWITCH_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_RAMPCALCSWITCH_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_RAMPCALCSWITCH_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPCALCSWITCH_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint32 Efx_RampCalcSwitch(sint32 Xa_s32, sint32 Xb_s32, boolean Switch_B, Efx_StateRamp_Type* const State_cpst)
    {
        return (Efx_Prv_RampCalcSwitch_Inl(Xa_s32, Xb_s32, Switch_B, State_cpst));
    }

    #if (EFX_CFG_RAMPCALCSWITCH_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_RAMPCALCSWITCH_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPCALCSWITCH_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_RAMPCALCSWITCH_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_RAMPCHECKACTIVITY_LOCATION ***/
#if (EFX_CFG_RAMPCHECKACTIVITY_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_RAMPCHECKACTIVITY_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_RAMPCHECKACTIVITY_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPCHECKACTIVITY_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_RampCheckActivity(Efx_StateRamp_Type* const State_cpst)
    {
        return (Efx_Prv_RampCheckActivity_Inl(State_cpst));
    }

    #if (EFX_CFG_RAMPCHECKACTIVITY_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_RAMPCHECKACTIVITY_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPCHECKACTIVITY_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_RAMPCHECKACTIVITY_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_RAMPGETSWITCHPOS_LOCATION ***/
#if (EFX_CFG_RAMPGETSWITCHPOS_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_RAMPGETSWITCHPOS_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_RAMPGETSWITCHPOS_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPGETSWITCHPOS_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    boolean Efx_RampGetSwitchPos(Efx_StateRamp_Type* const State_cpst)
    {
        return (Efx_Prv_RampGetSwitchPos_Inl(State_cpst));
    }

    #if (EFX_CFG_RAMPGETSWITCHPOS_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_RAMPGETSWITCHPOS_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPGETSWITCHPOS_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_RAMPGETSWITCHPOS_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_RAMPINITSTATE_LOCATION ***/
#if (EFX_CFG_RAMPINITSTATE_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_RAMPINITSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_RAMPINITSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPINITSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_RampInitState(Efx_StateRamp_Type* const State_cpst, sint32 Val_s32)
    {
        Efx_Prv_RampInitState_Inl(State_cpst, Val_s32);
    }

    #if (EFX_CFG_RAMPINITSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_RAMPINITSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPINITSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_RAMPINITSTATE_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_RAMPOUT_S32_LOCATION ***/
#if (EFX_CFG_RAMPOUT_S32_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_RAMPOUT_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_RAMPOUT_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPOUT_S32_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint32 Efx_RampOut_s32(const Efx_StateRamp_Type* const State_cpcst)
    {
        return (Efx_Prv_RampOut_s32_Inl(State_cpcst));
    }

    #if (EFX_CFG_RAMPOUT_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_RAMPOUT_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPOUT_S32_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_RAMPOUT_S32_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_RAMPSETPARAM_LOCATION ***/
#if (EFX_CFG_RAMPSETPARAM_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_RAMPSETPARAM_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_RAMPSETPARAM_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPSETPARAM_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_RampSetParam(Efx_ParamRamp_Type* const Param_cpst, uint32 SlopePosVal_u32, uint32 SlopeNegVal_u32)
    {
        Efx_Prv_RampSetParam_Inl(Param_cpst, SlopePosVal_u32, SlopeNegVal_u32);
    }

    #if (EFX_CFG_RAMPSETPARAM_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_RAMPSETPARAM_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_RAMPSETPARAM_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_RAMPSETPARAM_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.7.0.0; 0     10.01.2014 MRE1COB
 *   Configuration for Cut2 Controller Added
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 1     07.01.2013 VKA2FE
 *   Extended Fixed Point Routines Library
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

