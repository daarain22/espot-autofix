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
 * $Name______:Efx_PIDTyp1Calc$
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
 * Efx_PIDTyp1Calc
 *
 * \brief Calculation service of PID Type 1 controller.
 *
 * Calculates the new internal state of PID Typ1 controller
 * Yn = Yn-1 + Kp * ((1 + Tv / dT) * Xn - (1 - dT / Tn + 2Tv * dT) * Xn-1 + Tv / dT * Xn-2)
 *
 * The rearranged equation :
 * Yn = Yn-1 + Kp [ (1 + Tv/dT)(Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn-1].
 *
 * The states Xn, Xn-1, Xn-2, Yn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn, Xn-1, Xn-2, Yn and Yn-1.
 *
 * The state Yn
 * describes the current output valu. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Yn-1.
 * Past calculation the old Yn-1 value is replaced by the current output value Yn.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter X_s32.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = Xn-1
 * Past calculation the old Xn-1 value is replaced by the current input value Xn.
 *
 * The state Xn-2
 * describes the input value, two time steps before the current time.
 * State_cpst->X2 holds Xn-2, unscaled: *State_cpst->X2 = Xn-2
 * Past calculation the old Xn-2 value is replaced by the value Xn-1.
 *
 * The parameter Kp,
 * physical unit [s] describes the amplification of of input state.
 * Kp is hold by a parameter structure of type Efx_ParamPID, component Efx_ParamPID->K_C.
 * Kp is given as a scaled variable named Param_cpcst->K_C with the scaling factor: 2^16:
 * Kp is in the range of = [-100; 100] * 2^16
 * Kp = 1,  Input: Param_cpcst->K_C = 2^16.
 *
 * The parameter Tn,
 * physical unit [s] describes the delay time.
 * Tn is hold by a parameter structure of type Efx_ParamPID, component Efx_ParamPID->Tnrec_C.
 * Tn has approximative the range [0,01; 100] * dT, with respect to [Tn_min, Tn_max]
 * Tn is given by a reciprocal value to avoid a divison in the implementation.
 * Tn is additionally scaled by the factor 2^32.
 * Tn is and all together given by the equation: 2^32 / (1000000 * Tn)
 * Tn = 2us, Input value ParamPD->Tnrec_C = 2^32 /          2  = 2^31 ~ EFX_MAXSINT32 = 2^31 -1
 * Tn = 1s,  Input value ParamPD->Tv_s32 = 2^32 / 1.000.000 = 4.294
 * Tn min   =  0.003 906 us
 * Tn max   =  8.388 607 us ~ 8.4s , NOTE:  for Tn_max, dT * 100 doesn't hold!
 *
 * The parameter Tv,
 * physical unit [s] describes the rate time
 * Tv is hold by a parameter structure of type Efx_ParamPID, component Efx_ParamPID->Tv_C.
 * Tv is approximative = [0,01, 100] dT
 * Scaling factor 2^8 *  1.000.000:
 * Tv = 2us, Input value ParamPD->Tv_s32 = 2^8 *  2      = 2^9
 * Tv = 1s,  Input value ParamPD->Tv_s32 = 2^8 * 100.000 = 25.600.000 > EFX_MAXSINT32 = 2.147.483.647
 * Tv min   =  0.003 906 us
 * Tv max   =  8.388 607 us ~ 8.4s
 *
 * The parameter dT,
 * physical unit [s] describes the sample time
 * dT is hold by the variable dT_s32.
 * dT is given by a scaled varriable with the scaling factor 1000000
 * Example: dT = 1us, Input value dT_s32 = 1,
 *          dT = 1s,  Input value dT_s32 = 1.000.000 < 2.147.483.647 = EFX_MAXSINT32
 *                                 2^19 <  1.000.000 < 2^20
 * dT min   =  1.0 us
 * dT max   =  2 147 483 647 us ~ 2 147.5s
 * NOTE: dT > 0, otherwise, there is a zero divisor!
 *
 * \param   sint32                          X_s32        Input value Xn
 * \param   Efx_StatePI_Type *const         State_cpst   Pointer to state structure
 * \param   const Efx_ParamPI_Type *const   Param_cpcst  Pointer to parameter structure
 * \param   sint32                          dT_s32       dT value
 * \return  void
 **********************************************************************************************************************
 */
#if (EFX_CFG_PIDTYP1CALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_PIDTYP1CALC_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_PIDTYP1CALC_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

void Efx_PIDTyp1Calc(sint32 X_s32, Efx_StatePID_Type* const State_cpst, const Efx_ParamPID_Type* const Param_cpst, 
                     sint32 dT_s32)
{
    Efx_uint64 temp_u64;
    /* MISRA RULE 18.4 VIOLATION: A union is used, code has to be re-designed to use no union. */
    Efx_sint64u res_s64u;
    boolean    Limit;


    /* Efx_PIDTyp1 calculates: [(1 + Tv/dT)(Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn-1 ] */
    /* ----------------------------------------------------------------------------------------- */
    Efx_Prv_PIDTyp1_Inl(&res_s64u, X_s32, State_cpst, Param_cpst, dT_s32);
    /* result is scaled by 2^32 */

    /* Calculate: Yn-1 + Kp * [(1 + Tv/dT)(Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn-1] */
    /* -------------------------------------------------------------------------------------- */
    /* Forcast if the result will be > (EFX_MAXSINT16 << 16) or < (EFX_MINSINT16 << 16) */
    /* Calculate only in case of result in the range of [(EFX_MINSINT16 << 16); (EFX_MAXSINT16 << 16] */
    Limit = Efx_Prv_CtrlPID_B_Inl(&(State_cpst->Y1), res_s64u.s64s.h, Param_cpst->K_C, 
                                  EFX_MINS16SHL16, EFX_MAXS16SHL16);

    if (Limit == FALSE)
    {
        res_s64u.s64 *= Param_cpst->K_C;
        
        /* res_s64u.s64, scaling factor is 2^32 */
        /* State_cpst->Y1, scaling factor is 2^16 */
        temp_u64 = (((Efx_uint64)State_cpst->Y1) << 16u);
        res_s64u.s64 += ((Efx_sint64)temp_u64);

        /* Limitation of the result */
        Efx_Prv_CtrlPID_Inl(&(State_cpst->Y1), res_s64u, EFX_MINS16SHL16, EFX_MAXS16SHL16);
    }
}

#if (EFX_CFG_PIDTYP1CALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_PIDTYP1CALC_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_PIDTYP1CALC_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_STOP_SEC_CODE_FAST
#else
    #define EFX_STOP_SEC_CODE
#endif
#include "Efx_MemMap.h"

/*********************************************************************************************************************/

/*** EFX_CFG_PIDOUT_S16_LOCATION ***/
#if (EFX_CFG_PIDOUT_S16_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PIDOUT_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PIDOUT_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PIDOUT_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint16 Efx_PIDOut_s16(const Efx_StatePID_Type* const State_cpst)
    {
        return (Efx_Prv_PIDOut_s16_Inl(State_cpst));
    }

    #if (EFX_CFG_PIDOUT_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PIDOUT_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PIDOUT_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PIDOUT_S16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PIDOUT_S8_LOCATION ***/
#if (EFX_CFG_PIDOUT_S8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PIDOUT_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PIDOUT_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PIDOUT_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint8 Efx_PIDOut_s8(const Efx_StatePID_Type* const State_cpct)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_PIDOut_s8_Inl(State_cpct));
        #else
        return (Efx_Prv_PIDOut_s8_Inl(State_cpct));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_PIDOUT_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PIDOUT_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PIDOUT_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PIDOUT_S8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PIDSETPARAM_LOCATION ***/
#if (EFX_CFG_PIDSETPARAM_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PIDSETPARAM_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PIDSETPARAM_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PIDSETPARAM_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_PIDSetParam(Efx_ParamPID_Type* const Param_cpst, sint32 K_s32, sint32 Tv_s32, sint32 Tnrec_s32)
    {
        Efx_Prv_PIDSetParam_Inl(Param_cpst, K_s32, Tv_s32, Tnrec_s32);
    }

    #if (EFX_CFG_PIDSETPARAM_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PIDSETPARAM_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PIDSETPARAM_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PIDSETPARAM_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PIDSETSTATE_LOCATION ***/
#if (EFX_CFG_PIDSETSTATE_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PIDSETSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PIDSETSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PIDSETSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_PIDSetState(Efx_StatePID_Type* const State_cpst, sint32 X1_s32, sint32 X2_s32, sint16 Y1_s16)
    {
        Efx_Prv_PIDSetState_Inl(State_cpst, X1_s32, X2_s32, Y1_s16);
    }

    #if (EFX_CFG_PIDSETSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PIDSETSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PIDSETSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PIDSETSTATE_LOCATION ***/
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

