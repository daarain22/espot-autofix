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
 * $Name______:Efx_PDCalc$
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

/*** EFX_CFG_PDCALC_LOCATION ***/
#if (EFX_CFG_PDCALC_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PDCALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PDCALC_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PDCALC_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_PDCalc(sint32 X_s32, Efx_StatePD_Type*const State_cpst, const Efx_ParamPD_Type* const Param_cpst, 
                    sint32 dT_s32)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        rba_EfxTCCommon_Prv_PDCalc_Inl(X_s32, State_cpst, Param_cpst, dT_s32);
        #else
        Efx_Prv_PDCalc_Inl(X_s32, State_cpst, Param_cpst, dT_s32);
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_PDCALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PDCALC_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PDCALC_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PDCALC_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PDOUT_S16_LOCATION ***/
#if (EFX_CFG_PDOUT_S16_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PDOUT_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PDOUT_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PDOUT_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint16 Efx_PDOut_s16(const Efx_StatePD_Type* const State_cpcst)
    {
        return (Efx_Prv_PDOut_s16_Inl(State_cpcst));
    }

    #if (EFX_CFG_PDOUT_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PDOUT_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PDOUT_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PDOUT_S16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PDOUT_S8_LOCATION ***/
#if (EFX_CFG_PDOUT_S8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PDOUT_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PDOUT_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PDOUT_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint8 Efx_PDOut_s8(const Efx_StatePD_Type* const State_cpcst)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_PDOut_s8_Inl(State_cpcst));
        #else
        return (Efx_Prv_PDOut_s8_Inl(State_cpcst));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_PDOUT_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PDOUT_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PDOUT_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PDOUT_S8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PDSETPARAM_LOCATION ***/
#if (EFX_CFG_PDSETPARAM_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PDSETPARAM_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PDSETPARAM_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PDSETPARAM_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_PDSetParam(Efx_ParamPD_Type* const Param_cpst, sint32 K_s32, sint32 Tv_s32)
    {
        Efx_Prv_PDSetParam_Inl(Param_cpst, K_s32, Tv_s32);
    }

    #if (EFX_CFG_PDSETPARAM_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PDSETPARAM_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PDSETPARAM_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PDSETPARAM_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PDSETSTATE_LOCATION ***/
#if (EFX_CFG_PDSETSTATE_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PDSETSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PDSETSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PDSETSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_PDSetState(Efx_StatePD_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16)
    {
        Efx_Prv_PDSetState_Inl(State_cpst, X1_s32, Y1_s16);
    }

    #if (EFX_CFG_PDSETSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PDSETSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PDSETSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PDSETSTATE_LOCATION ***/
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

