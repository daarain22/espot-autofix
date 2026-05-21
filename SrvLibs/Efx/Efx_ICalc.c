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
 * $Name______:Efx_ICalc$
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

/**
 **********************************************************************************************************************
 * Efx_ICalc
 *
 * \brief Calculation service of I controller.
 *
 * Calculates the new internal state of an I controller
 * Difference Equation:  Yn = Yn-1 + Ki * dT * Xn-1
 *
 * The states Xn, Xn-1, Yn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn, Xn-1, Yn and Yn-1.
 *
 * The paramter Yn,
 * physical unit arbitrary , but identical with the physical unit of Yn-1 and Xn-1,
 * Yn describes the current output value
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Yn-1.
 * Past calculation of the current state Yn, the old Yn-1 value is replaced by the current output value Yn.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter X_s32.
 * Past calculation, the paramer of the Xn-1 = *State_cpst->X1 is replaced by X_s32.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = Xn-1
 * Past calculation the old Xn-1 value is replaced by the current input value Xn.
 *
 * The paramter Ki,
 * physical unit [1/s] describes the amplification of the integral of input
 * Ki is given by a scaled variable K_s32 with the scaling factor: 2^16/us
 * Ki corresponds to Kp/Tn, the amplifaction factor of the integral input in the equation of the PID controller
 * Example: Ki = 1/us : Input value is K_s32 = 2^16, whereas K_s32 has to be in the range of [-100; 100]* 2^16.,
 *
 * The paramter dT,
 * physical unit [s] describes the sample time
 * dT is given by a scaled varriable with the scaling factor 1000000 or 1bit per us
 * Example: dT = 10ms, Input value dT_s32 = 10.000,
 *          dT = 1s,   Input value dT_s32 = 1.000.000
 *
 * \param   sint32                   X1_s32      input value Xn-1
 * \param   Efx_StateI_Type * const  State_cpst  constant pointer to state structure
 * \param   sint32                   K_s32       amplification factorfor the integral part of the input
 * \param   sint32                   dT_s32      Sample time
 * \return  void
 **********************************************************************************************************************
 */
#if (EFX_CFG_ICALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_ICALC_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_ICALC_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

void Efx_ICalc(sint32 X_s32, Efx_StateI_Type* const State_cpst, sint32 K_s32, sint32 dT_s32)
{
    Efx_Limits_Type  Limits_t;


    Efx_Prv_CtrlSetLimits_Inl(&Limits_t, (sint32)EFX_MINSINT16, (sint32)EFX_MAXSINT16);
    Efx_ILimCalc(X_s32, State_cpst, K_s32, &Limits_t, dT_s32);
}

#if (EFX_CFG_ICALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_ICALC_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_ICALC_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_STOP_SEC_CODE_FAST
#else
    #define EFX_STOP_SEC_CODE
#endif
#include "Efx_MemMap.h"

/*********************************************************************************************************************/

/*** EFX_CFG_IOUT_S16_LOCATION ***/
#if (EFX_CFG_IOUT_S16_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_IOUT_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_IOUT_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_IOUT_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint16 Efx_IOut_s16(const Efx_StateI_Type* const State_cpst)
    {
        return (Efx_Prv_IOut_s16_Inl(State_cpst));
    }

    #if (EFX_CFG_IOUT_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_IOUT_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_IOUT_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_IOUT_S16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_IOUT_S8_LOCATION ***/
#if (EFX_CFG_IOUT_S8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_IOUT_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_IOUT_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_IOUT_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint8 Efx_IOut_s8(const Efx_StateI_Type* const State_cpst)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_IOut_s8_Inl(State_cpst));
        #else
        return (Efx_Prv_IOut_s8_Inl(State_cpst));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_IOUT_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_IOUT_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_IOUT_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_IOUT_S8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_ISETSTATE_LOCATION ***/
#if (EFX_CFG_ISETSTATE_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_ISETSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_ISETSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_ISETSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_ISetState(Efx_StateI_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16)
    {
        Efx_Prv_ISetState_Inl(State_cpst, X1_s32, Y1_s16);
    }

    #if (EFX_CFG_ISETSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_ISETSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_ISETSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_ISETSTATE_LOCATION ***/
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

