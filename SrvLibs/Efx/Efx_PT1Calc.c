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
 * $Name______:Efx_PT1Calc$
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

#include "Efx.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Efx_PT1Calc
 *
 * \brief Calculation service of PT1 controller.
 *
 * Calculates the new internal state of PT1 controller
 * Yn = exp(- dT/T1) * Yn-1 + Kp * (1 - exp (-dT/T1)) * Xn-1
 * exp(- dT/T1) is the time equivalent TeQ
 * Yn = TeQ * Yn-1 + Kp * (1 - TeQ) * Xn-1
 *
 * The states Xn-1 and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn-1 and Yn-1.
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
 * describes the current input value and is hold by the parameter X0_s32.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = Xn-1
 * Past calculation the old Xn-1 value is replaced by the current input value Xn.
 *
 * The parameter Kp
 * parameter has no physical unit and describes the amplification of of input state.
 * Kp is given as a scaled parameter with the scaling factor: 2^16:
 * Kp is in the range of = [-100; 100] * 2^16
 * Kp = 1,  Input: Param_cpcst->Kp_C = 2^16.
 * Kp is a sint32 bit variable, but only first 23 bits (16 for scaling, 7 for range) and signed bit is used.
 * Kp is given by service parameter Kp_s32
 *
 * The parameter TeQ
 * represents the time equivalent which is calculated from exp(-dT/T1)
 * With current implementation of expotential function follwing remarks are used for implementation:
 * Current return range of exp function is: e^-x quantized by 2^16 ( [1 .. 0.018316] = [e^0 .. e^-4] = [65536 .. 1200]
 * That means that TeQ is given as 32 bit value, but only 16 bits are currently used.
 * If expotential function is changed in an further step, calculation of PT1 controller must be adapted.
 * TeQ is given by service parameter TeQ_s32
 *
 * \param   sint32                    X_s32        current input value Xn
 * \param   Efx_StatePT1_Type* const  State_cpst   constant pointer to state structure
 * \param   sint32                    K_s32        Parameter for Kp (amplificatoin of input state)
 * \param   sint32                    TeQ_s32      Time equivalent (result of exp(-dt/T1)
 * \return  void
 **********************************************************************************************************************
 */
#if (EFX_CFG_PT1CALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_PT1CALC_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_PT1CALC_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

void Efx_PT1Calc(sint32 X_s32, Efx_StatePT1_Type* const State_cpst, sint32 K_s32, sint32 TeQ_s32)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, code has to be re-designed to use no union. */
    Efx_sint64u res_s64u1;
    Efx_sint64u res_s64u2;
    Efx_uint64u temp_u64;


    /* Calculation Yn = TeQ * Yn-1 + Kp * (1 - TeQ) * Xn-1         */
    /* ---------------------------------------------------         */

    /* Yn   scaled with 2^16, max range is 32bit                   */

    /* Calculation of Kp * (1 - TeQ)                               */
    /* -----------------------------                               */
    /* Scaling is 2^32, range is 100 * 16bits * 16bits = 40bits    */
    /* Shift up with 2^16 and use high word                        */
    /* Result is scaled with 2^16, used range is 8+16bits          */
    res_s64u1.s64 = (Efx_sint64)K_s32 * ((Efx_sint64)EFX_MAXUINT16 - (Efx_sint64)TeQ_s32);
    temp_u64.u64 = (((Efx_uint64)res_s64u1.s64) << 16u);
    res_s64u1.s64 = (Efx_sint64)temp_u64.u64;

    /* Calculation of Kp * (1 - TeQ) * Xn-1                        */
    /* ------------------------------------                        */
    /* Scaling of high word is 2^16, max range is 8+16bits         */
    /* Result is scaled with 2^16, max range is 8+16+32bits        */
    res_s64u1.s64 = (Efx_sint64)res_s64u1.s64s.h * (Efx_sint64)State_cpst->X1;

    /* Calculation of (TeQ * Yn-1)                                 */
    /* ---------------------------                                 */
    /* Scaling of (TeQ * Yn-1) is 2^16 * 2^16, range is 48 bits    */
    /* Shift up with 2^16 and use high word                        */
    /* Result is scaled with 2^16 bits, used range is 32bits       */
    res_s64u2.s64 = (Efx_sint64)TeQ_s32 * (Efx_sint64)State_cpst->Y1;
    temp_u64.u64 = (((Efx_uint64)res_s64u2.s64) << 16u);
    res_s64u2.s64 = (Efx_sint64)temp_u64.u64;

    /* Calculation of (TeQ * Yn-1) + Kp * (1 - TeQ) * Xn-1         */
    /* ---------------------------------------------------         */
    /* (TeQ * Yn-1) is scaled with 2^16, max range is 32 bits      */
    /* (Kp * (1 - TeQ) * Xn-1) scaled with 2^16, max range 56bits  */
    /* Result is scaled with 2^16                                  */
    res_s64u1.s64 += (Efx_sint64)res_s64u2.s64s.h;

    /* Check for over/underflow of final result                    */
    if (res_s64u1.s64 > ((Efx_sint64)EFX_MAXSINT32))
    {
        State_cpst->Y1 = EFX_MAXS16SHL16;
    }
    else
    {
        if (res_s64u1.s64 < ((Efx_sint64)EFX_MINSINT32))
        {
            State_cpst->Y1 = EFX_MINS16SHL16;
        }
        else
        {
            State_cpst->Y1 = (sint32)res_s64u1.s64s.l;
        }
    }

    /* Save new X value for next calculation                       */
    State_cpst->X1 = X_s32;
}

#if (EFX_CFG_PT1CALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_PT1CALC_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_PT1CALC_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_STOP_SEC_CODE_FAST
#else
    #define EFX_STOP_SEC_CODE
#endif
#include "Efx_MemMap.h"

/*********************************************************************************************************************/

/*** EFX_CFG_PT1OUT_S16_LOCATION ***/
#if (EFX_CFG_PT1OUT_S16_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PT1OUT_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PT1OUT_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PT1OUT_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint16 Efx_PT1Out_s16(const Efx_StatePT1_Type* const State_cpst)
    {
        return (Efx_Prv_PT1Out_s16_Inl(State_cpst));
    }

    #if (EFX_CFG_PT1OUT_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PT1OUT_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PT1OUT_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PT1OUT_S16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PT1OUT_S8_LOCATION ***/
#if (EFX_CFG_PT1OUT_S8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PT1OUT_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PT1OUT_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PT1OUT_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint8 Efx_PT1Out_s8(const Efx_StatePT1_Type* const State_cpst)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_PT1Out_s8_Inl(State_cpst));
        #else
        return (Efx_Prv_PT1Out_s8_Inl(State_cpst));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_PT1OUT_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PT1OUT_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PT1OUT_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PT1OUT_S8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PT1SETSTATE_LOCATION ***/
#if (EFX_CFG_PT1SETSTATE_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PT1SETSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PT1SETSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PT1SETSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_PT1SetState(Efx_StatePT1_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16)
    {
        Efx_Prv_PT1SetState_Inl(State_cpst, X1_s32, Y1_s16);
    }

    #if (EFX_CFG_PT1SETSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PT1SETSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PT1SETSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PT1SETSTATE_LOCATION ***/
#endif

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


