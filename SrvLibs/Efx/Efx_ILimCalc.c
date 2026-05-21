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
 * $Name______:Efx_ILimCalc$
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
 * Efx_ILimCalc
 *
 * \brief Calculation service of I controller.
 *
 * Calculates the new internal state of an I controller
 * Difference Equation:  Yn = Yn-1 + Ki * dT * Xn-1
 *
 * The result of the difference equation i limited to a range [Limit_cpst->Min, Limit_cpst->Max]:
 * If Yn < Limit_cpst->Min, the new state is set to Limit_cpst->Min,
 * If Yn > Limit_cpst->Max, the new state is set to Limit_cpst->Max.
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
 * \param   sint32                        X1_s32      input value Xn-1
 * \param   Efx_StateI_Type * const       State_cpst  constant pointer to state structure
 * \param   sint32                        K_s32       amplification factorfor the integral part of the input
 * \param   const Efx_Limits_Type *const  Limit_cpst  constant Pointer to the constant range of Yn
 * \param   sint32                        dT_s32      Sample time
 * \return  void
 **********************************************************************************************************************
 */
#if (EFX_CFG_ILIMCALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_ILIMCALC_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_ILIMCALC_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

void Efx_ILimCalc(sint32 X_s32, Efx_StateI_Type* const State_cpst, sint32 K_s32,
                  const Efx_Limits_Type* const Limit_cpst, sint32 dT_s32)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, code has to be re-designed to use no union. */
    Efx_sint64u  tmp_s64u;
    Efx_sint64u  tmp2_s64u;
    Efx_uint64 temp_u64;

    /* Calculate: Yn-1 + Ki * dT * Xn-1 */
    /* -------------------------------- */
    /* range is < (2^31 * 2^31) = 2^62, scale factor is 2^16 */
    tmp_s64u.s64 = ((Efx_sint64)K_s32) * ((Efx_sint64)dT_s32);

    /* Forcast if the result will be > Limit_cpst->Min_C or < Limit_cpst->Max_C */
    /* ---------------------------------------------------------------------------- */

    /* shift the temporary result tmp_s64u one position to the left: tmp2_s64u */
    temp_u64 = (((Efx_uint64)tmp_s64u.s64) << 1u);
    tmp2_s64u.s64 = (Efx_sint64)temp_u64;

    /* compare the High Bytes of tmp_s64u and tmp2_s64u */
    /* if tmp_s64u is in the range of [EFX_MINSINT32; EFX_MAXSINT32], the High Bytes would be identical */
    /* if tmp_s64u is in the range of [EFX_MINSINT32; EFX_MAXSINT32] claculate Yn-1 + Ki * dT * Xn-1 */
    if(tmp2_s64u.s64s.h == tmp_s64u.s64s.h)
    {
        /* result is < (2^31 * 2^31) = 2^62 */
        /* MISRA RULE 21.1 VIOLATION: Code is checked that expression is correct, see lines above. */
        tmp_s64u.s64 = tmp_s64u.s64 * ((Efx_sint64)State_cpst->X1);

        /* |result| is < (2^62 + 2^31) => is in the range of [MINSINT64; MAXSINT64] */
        tmp_s64u.s64  += ((Efx_sint64)State_cpst->Y1);
    }

    /* Limit the temporary result tmp_s64u.s64 to the limit */
    if (tmp_s64u.s64 < ((Efx_sint64)Limit_cpst->Min_C))
    {
         State_cpst->Y1 = Limit_cpst->Min_C;
    }
    else if (tmp_s64u.s64 > ((Efx_sint64)Limit_cpst->Max_C))
    {
         State_cpst->Y1 = Limit_cpst->Max_C;
    }
    else
    {
         State_cpst->Y1 = ((sint32) tmp_s64u.s64);
    }

    /* reset the X State */
    State_cpst->X1 = X_s32;
}

#if (EFX_CFG_ILIMCALC_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_ILIMCALC_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_ILIMCALC_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_STOP_SEC_CODE_FAST
#else
    #define EFX_STOP_SEC_CODE
#endif
#include "Efx_MemMap.h"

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
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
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

