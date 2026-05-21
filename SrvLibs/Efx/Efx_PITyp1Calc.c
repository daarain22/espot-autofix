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
 * $Name______:Efx_PITyp1Calc$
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
 **********************************************************************************************************************
 * Efx_PITyp1Calc
 *
 * \brief Calculation service of PI Typ1 controller.
 *
 * Calculates the new internal state of PI Typ1 controller
 * Yn = Yn-1 + Kp * (Xn - (1 - (dT / Tn)) * Xn-1)
 *
 * The states Xn, Xn-1, Yn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn, Xn-1, Yn and Yn-1.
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
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = Xn-1
 * Past calculation the old Xn-1 value is replaced by the current input value Xn.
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
 * Tn has approximative the range [0,01, 100] * dT, with respect to [Tn_min, Tn_max]
 * Tn is given by a reciprocal value to avoid a divison in the implementation.
 * Tn is additionally scaled by the factor 2^32.
 * Tn is and all together given by the equation: 2^32 / (1000000 * Tn)
 * Tn = 2us, Input value ParamPD->Tnrec_C = 2^32 /          2  = 2^31 ~ EFX_MAXSINT32 = 2^31 -1
 * Tn = 1s,  Input value ParamPD->Tv_s32 = 2^32 / 1.000.000 = 4.294
 * Tn min   =  0.003 906 us
 * Tn max   =  8.388 607 us ~ 8.4s , NOTE:  for Tn_max, dT * 100 doesn't hold!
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
 * \param   sint32                          X_s32        input value Xn
 * \param   Efx_StatePI_Type *const         State_cpst   constant pointer to the state structure
 * \param   const Efx_ParamPI_Type *const   Param_cpcst  constant pointer to the parameter structure
 * \param   sint32                          dT_s32       sample time
 * \return  void
 **********************************************************************************************************************
 */
#if (EFX_CFG_PITYP1CALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_PITYP1CALC_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_PITYP1CALC_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

void Efx_PITyp1Calc(sint32 X_s32, Efx_StatePI_Type* const State_cpst, const Efx_ParamPI_Type* const Param_cpst, 
                    sint32 dT_s32)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, code has to be re-designed to use no union. */
    Efx_sint64u res_s64u;
    boolean    Limit;
    Efx_uint64 temp_u64;
    
    /* Calucalte Yn-1 + Kp * (Xn - (1 - (dT/Tn)) * Xn-1)          */
    /* -------------------------------------------------          */

    /* Calculate (1 - (dT/Tn))                                    */
    /* -----------------------                                    */
    /* dT is scaled with 10^6                                     */
    /* Tnrec_C = 2^32 / (10^6 * Tn)                                  */
    /* Result of dT / Tn is scaled with 2^32                      */
    res_s64u.s64  = 0x100000000LL;
    res_s64u.s64 -= ((Efx_sint64)Param_cpst->Tnrec_C) * ((Efx_sint64) dT_s32);

    /* higher scaling to 2^48, because high word will be used     */
    temp_u64 = (((Efx_uint64)res_s64u.s64) << 16u);
    res_s64u.s64 = (Efx_sint64)temp_u64;

    /* Calculate - (1 - (dT/Tn)) * Xn-1)                          */
    /* ---------------------------------                          */
    /* Result is smaller than 100 * 2^16 * 2^32 < 2^55            */
    /* Scaling factor is still 2^16, 2^55 is maximum data range   */
    res_s64u.s64 = (Efx_sint64)res_s64u.s64s.h * ((Efx_sint64)-State_cpst->X1);

    /* Calculate Xn - (1 - (dT/Tn)) * Xn-1)                       */
    /* ------------------------------------                       */
    /* Scaling factor is still 2^16, 2^56 is maximum data range   */
    temp_u64 = (((Efx_uint64)X_s32) << 16u);
    res_s64u.s64 += ((Efx_sint64)temp_u64);

    /* Calculate: Yn-1 + Kp * [Xn - (1 - (dT/Tn)) * Xn-1)]       */
    /* ---------------------------------------------------       */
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
    /* reset States: X1 */
    State_cpst->X1 = X_s32;
}

#if (EFX_CFG_PITYP1CALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_PITYP1CALC_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_PITYP1CALC_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_STOP_SEC_CODE_FAST
#else
    #define EFX_STOP_SEC_CODE
#endif
#include "Efx_MemMap.h"

/*** EFX_CFG_PIOUT_S16_LOCATION ***/
#if (EFX_CFG_PIOUT_S16_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PIOUT_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PIOUT_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PIOUT_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint16 Efx_PIOut_s16(const Efx_StatePI_Type* const State_cpst)
    {
        return (Efx_Prv_PIOut_s16_Inl(State_cpst));
    }

    #if (EFX_CFG_PIOUT_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PIOUT_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PIOUT_S16_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PIOUT_S16_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PIOUT_S8_LOCATION ***/
#if (EFX_CFG_PIOUT_S8_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PIOUT_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PIOUT_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PIOUT_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    sint8 Efx_PIOut_s8(const Efx_StatePI_Type* const State_cpst)
    {
        /*** EFX_CFG_OPTIMIZATION ***/
        #if ((EFX_CFG_OPTIMIZATION == EFX_CFG_TCCOMMON) || (EFX_CFG_OPTIMIZATION == EFX_CFG_TC27XX))
        return (rba_EfxTCCommon_Prv_PIOut_s8_Inl(State_cpst));
        #else
        return (Efx_Prv_PIOut_s8_Inl(State_cpst));
        /*** EFX_CFG_OPTIMIZATION ***/
        #endif
    }

    #if (EFX_CFG_PIOUT_S8_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PIOUT_S8_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PIOUT_S8_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PIOUT_S8_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PISETPARAM_LOCATION ***/
#if (EFX_CFG_PISETPARAM_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PISETPARAM_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PISETPARAM_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PISETPARAM_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_PISetParam(Efx_ParamPI_Type* const Param_cpst, sint32 K_s32, sint32 Tnrec)
    {
        Efx_Prv_PISetParam_Inl(Param_cpst, K_s32, Tnrec);
    }

    #if (EFX_CFG_PISETPARAM_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PISETPARAM_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PISETPARAM_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PISETPARAM_LOCATION ***/
#endif

/*********************************************************************************************************************/

/*** EFX_CFG_PISETSTATE_LOCATION ***/
#if (EFX_CFG_PISETSTATE_LOCATION != EFX_CFG_LOCATION_INLINE)
    #if (EFX_CFG_PISETSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_START_SEC_CODE
    #elif (EFX_CFG_PISETSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_START_SEC_CODE_SLOW
    #elif (EFX_CFG_PISETSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_START_SEC_CODE_FAST
    #else
        #define EFX_START_SEC_CODE
    #endif
    #include "Efx_MemMap.h"

    void Efx_PISetState(Efx_StatePI_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16)
    {
        Efx_Prv_PISetState_Inl(State_cpst, X1_s32, Y1_s16);
    }

    #if (EFX_CFG_PISETSTATE_LOCATION == EFX_CFG_LOCATION_NORMAL)
        #define EFX_STOP_SEC_CODE
    #elif (EFX_CFG_PISETSTATE_LOCATION == EFX_CFG_LOCATION_SLOW)
        #define EFX_STOP_SEC_CODE_SLOW
    #elif (EFX_CFG_PISETSTATE_LOCATION == EFX_CFG_LOCATION_FAST)
        #define EFX_STOP_SEC_CODE_FAST
    #else
        #define EFX_STOP_SEC_CODE
    #endif
    #include "Efx_MemMap.h"
/*** EFX_CFG_PISETSTATE_LOCATION ***/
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

