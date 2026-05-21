/*<RBHead>
 ************************************************************************* 
 *                                                                       * 
 *                      ROBERT BOSCH GMBH                                * 
 *                          STUTTGART                                    * 
 *                                                                       * 
 *          Alle Rechte vorbehalten - All rights reserved                * 
 *                                                                       * 
 ************************************************************************* 
                                                                            
 ************************************************************************* 
 *    Administrative Information (automatically filled in by eASEE)      * 
 ************************************************************************* 
 *    
 * $Filename__:$ 
 * 
 * $Author____:$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
 * $Domain____:$ 
 * $User______:$ 
 * $Date______:$ 
 * $Class_____:$ 
 * $Name______:$ 
 * $Variant___:$ 
 * $Revision__:$ 
 * $Type______:$ 
 * $State_____:$ 
 * $Generated_:$ 
 ************************************************************************* 
 * 
 * $UniqueName:$ 
 * $Component_:$ 
 * 
 * 
 ************************************************************************* 
 * List Of Changes 
 * 
 * $History$ 
 * 
 ************************************************************************* 
 </RBHead>*/

#ifndef _SRVX_FILTER_INL_H
#define _SRVX_FILTER_INL_H


/*
 **********************************************************************************************************************
 * List of functions
 *
 * SrvX_CalcFilterK_S32_inline         SrvX_CalcFilterKApp_S32_inline
 *
 * SrvX_LpFilterSCalc_inline           SrvX_LpFilterSOut_S16_inline           SrvX_LpFilterSOut_S8_inline
 * SrvX_LpFilterSSetState_inline
 *
 * SrvX_LpFilterUCalc_inline           SrvX_LpFilterUOut_U16_inline           SrvX_LpFilterUOut_U8_inline
 * SrvX_LpFilterUSetState_inline
 *
 * SrvX_HpFilterSCalc_inline           SrvX_HpFilterSOut_S16_inline           SrvX_HpFilterSOut_S8_inline
 * SrvX_HpFilterSSetState_inline
 *
 * SrvX_HpFilterUCalc_inline           SrvX_HpFilterUOut_U16_inline           SrvX_HpFilterUOut_U8_inline
 * SrvX_HpFilterUSetState_inline
 *
 **********************************************************************************************************************
 */


/*
 **********************************************************************************************************************
 *
 *
 *
 * FACTOR K, PRECISE AND APPROXIMATIVE
 *
 *
 *
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 *
 * SrvX_FilterCalcK_U16
 *
 * \brief Calculation of filter factor K depending on T1 and dT.
 *
 * Calculates time equivalent: K = 1 - exp(-dT / T1)
 *
 * The parameter dT
 * physical unit [s] describes the sample time
 * dT is hold by the variable dT_s32 and is allways > 0
 * dT is given by a scaled varriable with the scaling factor 1000000 (1 us per bit)
 *
 * The parameter T1rec
 * physical unit [1/s] describes the reciprocal value of time constant T1
 * T1 has same unit and quantization like dT but value should be >> dT
 * Computation method of T1rec = 2^32 / (T1 * 10^6)
 *
 * \param   sint32   T1rec_s32    Reciprocal value of T1
 * \param   sint32   dT_s32       Sample time dT
 * \return  uint16                Calculated factor K, scaled with 2^16
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 SrvX_FilterCalcK_U16_inline(sint32 T1rec_s32, sint32 dT_s32)
{
    /* Calculate K = 1 - exp(-dT / T1)                                    */
    /* -------------------------------                                    */
    /* 1 corresponds to 65535 (because of scaling factor 2^16)            */
    /* dT / T1 is calculated as dT * T1rec                                */
    return (SrvB_TypeLimiter_S32_U16_inline((sint32)MAXUINT16 -
                                                    SrvX_Exp(SrvB_MulShRight_S32S32_S32_inline(dT_s32,
                                                                                               T1rec_s32, 16))));
}


/**
 **********************************************************************************************************************
 *
 * SrvX_FilterCalcKApp_U16
 *
 * \brief Calculation of filter factor K depending on T1 and dT.
 *
 * Calculates approximation of time equivalent: K = 1 - (1 - (dT / T1)) = (dT / T1)
 *
 * The parameter dT
 * physical unit [s] describes the sample time
 * dT is hold by the variable dT_s32.
 * dT is given by a scaled varriable with the scaling factor 1000000 (1 us per bit)
 *
 * The parameter T1rec
 * physical unit [1/s] describes the reciprocal value of time constant T1
 * T1 has same unit and quantization like dT
 * Computation method of T1rec = 2^32 / (T1 * 10^6)
 *
 * \param   sint32   T1rec_s32    Reciprocal value of T1
 * \param   sint32   dT_s32       Sample time dT
 * \return  uint16                Calculated factor K, scaled with 2^16
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 SrvX_FilterCalcKApp_U16_inline(sint32 T1rec_s32, sint32 dT_s32)
{
    /* Calculate K = (dT / T1)                                            */
    /* ------------------------                                           */
    /* dT / T1 is calculated as dT * T1rec                                */
    return (SrvB_MulShRight_S32S32_U16_inline(dT_s32, T1rec_s32, 16));
}


/*
 **********************************************************************************************************************
 *
 *
 *
 * SIGNED LOWPASS FILTER
 *
 *
 *
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * SrvX_LpFilterSCalc
 *
 * \brief Calculation service of signed lowpass filter.
 *
 * Calculates the new internal state of signed lowpass filter
 * Yn = Yn-1 + (Xn - Yn-1) * K
 *
 * The states Xn and Yn-1 have an arbitrary [°]physical unit.
 * But, the unit have to be identical for the states Xn-1, Xn-2 and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Yn-1.
 * Past calculation the old Yn-1 value is replaced by the current output value Yn.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter X0_s32.
 *
 * The parameter K
 * represents the time depended factor which is caluclated as (1 - exp(-dT/T1))
 * With current implementation of expotential function follwing remarks are used for implementation:
 * Current return range of exp function is: e^-x quantized by 2^16 [1 .. 0.018316] = [e^0 .. e^-4] = [65536 .. 1200]
 * K ist given with paramter Fac_u16
 *
 * \param   sint32        X0_s32         Current input value Xn
 * \param   sint32 *const State_cps32    Constant pointer to state value
 * \param   uint16        Fac_u16        Parameter for time dependent factor
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_LpFilterSCalc_inline(sint32 X0_s32, sint32 *const State_cps32, uint16 Fac_u16)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    sint32u tmp_u;


    tmp_u.s32 = *State_cps32;

    /* Calculate (Xn - Yn-1)                                              */
    /* ---------------------                                              */
    /* X0_s32 is unscaled                                                 */
    /* Yn-1 = *State_cps32 is scaled with 2^16                            */
    /* Division (shift 2^16) is done to subract both values               */
    /* Result (Xn - Yn-1) is unscaled                                     */
    tmp_u.s32 = SrvB_Sub_S32S32_S32_inline(X0_s32, tmp_u.s32s.h);

    /* Calculate  Yn = Yn-1 + (Xn - Yn-1) * K                             */
    /* --------------------------------------                             */
    /* Xn is unscaled                                                     */
    /* Yn, Yn-1 and K are scaled with 2^16                                */
    /* Yn = *State_cps32 (new value), Yn-1 = *State_cps32 (old value)     */
    *State_cps32 = SrvB_MulAdd_S32S32S32_S32_inline(tmp_u.s32, (sint32)Fac_u16, *State_cps32);
}


/**
 **********************************************************************************************************************
 * SrvX_LpFilterSOut_S16
 *
 * \brief Gets the 16 bit result of a signed lowpass filter.
 *
 * The state State_cpcs32 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT16, MAXSINT16].
 *
 * \param   const sint32 *const State_cps32    Constant pointer to state value
 * \return  sint16                             Unscaled result
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 SrvX_LpFilterSOut_S16_inline(const sint32 *const State_cpcs32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    sint32u tmp_u;

    tmp_u.s32 = *State_cpcs32;
    return (tmp_u.s32s.h);
}


/**
 **********************************************************************************************************************
 * SrvX_LpFilterSOut_S8
 *
 * \brief Gets the 8 bit result of a signed lowpass filter.
 *
 * The state State_cpcs32 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT8, MAXSINT8].
 *
 * \param   const sint32 *const State_cps32   Constant pointer to state value
 * \return  sint8                             Unscaled result
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 SrvX_LpFilterSOut_S8_inline(const sint32 *const State_cpcs32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    sint32u tmp_u;

    tmp_u.s32 = *State_cpcs32;
    return (SrvB_TypeLimiter_S32_S8_inline(tmp_u.s32s.h));
}


/**
 **********************************************************************************************************************
 * SrvX_LpFilterSSetState
 *
 * \brief Initialises the state structure of a signed lowpass filter.
 *
 * \param   sint32 *const State_cps32   Constant pointer to state value
 * \param   sint16 Y1_s16               Input value Yn-1 unscaled, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_LpFilterSSetState_inline(sint32 *const State_cps32, sint16 Y1_s16)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    sint32u tmp_u;

    tmp_u.s32s.h = Y1_s16;
    tmp_u.s32s.l = 0;
    *State_cps32 = tmp_u.s32;
}


/*
 **********************************************************************************************************************
 *
 *
 *
 * UNSIGNED LOWPASS FILTER
 *
 *
 *
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * SrvX_LpFilterUCalc
 *
 * \brief Calculation service of unsigned lowpass filter.
 *
 * Calculates the new internal state of signed lowpass filter
 * Yn = Yn-1 + (Xn - Yn-1) * K
 *
 * The states Xn and Yn-1 have an arbitrary [°]physical unit.
 * But, the unit have to be identical for the states Xn-1, Xn-2 and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Yn-1.
 * Past calculation the old Yn-1 value is replaced by the current output value Yn.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter X0_u32.
 *
 * The parameter K
 * represents the time depended factor which is caluclated as (1 - exp(-dT/T1))
 * With current implementation of expotential function follwing remarks are used for implementation:
 * Current return range of exp function is: e^-x quantized by 2^16 [1 .. 0.018316] = [e^0 .. e^-4] = [65536 .. 1200]
 * That means that K is given as 32 bit value, but only 16 bits are currently used.
 * K ist given with paramter Fac_u16
 *
 * \param   uint32        X0_u32       Current input value Xn
 * \param   uint32 *const State_cpu32  Constant pointer to state value
 * \param   sint32        Fac_s32      Parameter for time dependent factor
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_LpFilterUCalc_inline(uint32 X0_u32, uint32 *const State_cpu32, uint16 Fac_u16)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    uint32u tmp_u;


    tmp_u.u32 = *State_cpu32;

    /* Calculate  Yn = Yn-1 + (Xn - Yn-1) * K                             */
    /* --------------------------------------                             */
    /* Xn is unscaled                                                     */
    /* Yn, Yn-1 and K are scaled with 2^16                                */
    /* Yn = *State_cpu32 (new value), Yn-1 = *State_cpu32 (odl value)     */
    /* Yn-1 is scaled with 2^16, only high word is used in calculation.   */

    /* Check if Xn is greater than Yn-1. Is relevant for calculation:     */
    /* (Xn - Yn-1) will be calculated in unsigned context and result will */
    /* be added or substracted. This will reduce resource consumption.    */
    if (X0_u32 >= tmp_u.u32s.h)
    {
        /* Xn is >= 0, Yn-1 is >=0 and (Xn - Yn-1) is still >= 0          */
        /* Sub can be made without SrvB service in unsigned context.      */
        /* Finally result of (Xn -Yn-1) can be added.                     */
        *State_cpu32 = SrvB_MulAdd_U32U32U32_U32_inline(X0_u32 - (uint32)tmp_u.u32s.h, Fac_u16, *State_cpu32);
    }
    else
    {
        /* Xn is >= 0, Yn-1 is >=0 and (Yn-1 - X0) is still >= 0          */
        /* Sub can be made without SrvB service in unsigned context.      */
        /* Finally result must be substracted, result is negative         */
        *State_cpu32 = SrvB_Sub_U32U32_U32_inline(*State_cpu32,
                                                   SrvB_Mul_U32U32_U32_inline((uint32)tmp_u.u32s.h - X0_u32, Fac_u16));
    }
}


/**
 **********************************************************************************************************************
 * SrvX_LpFilterUOut_S16
 *
 * \brief Gets the 16 bit result of a unsigned lowpass filter.
 *
 * The state State_cpcu32 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT16, MAXSINT16].
 *
 * \param   const uint32 *const State_cpu32    Constant pointer to state value
 * \return  uint16                             Unscaled result
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 SrvX_LpFilterUOut_U16_inline(const uint32 *const State_cpcu32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    uint32u tmp_u;

    tmp_u.u32 = *State_cpcu32;
    return (tmp_u.u32s.h);
}


/**
 **********************************************************************************************************************
 * SrvX_LpFilterUOut_S8
 *
 * \brief Gets the 8 bit result of a unsigned lowpass filter.
 *
 * The state State_cpcu32 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT8, MAXSINT8].
 *
 * \param   const uint32 *const State_cpu32   Constant pointer to state value
 * \return  uint8                             Unscaled result
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 SrvX_LpFilterUOut_U8_inline(const uint32 *const State_cpcu32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    uint32u tmp_u;

    tmp_u.u32 = *State_cpcu32;
    return (SrvB_TypeLimiter_U32_U8_inline(tmp_u.u32s.h));
}


/**
 **********************************************************************************************************************
 * SrvX_LpFilterUSetState
 *
 * \brief Initialises the state structure of a signed lowpass filter.
 *
 * \param   uint32 *const State_cpu32  Constant pointer to state value
 * \param   uint16 Y1_u16               Input value Yn-1 unscaled, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_LpFilterUSetState_inline(uint32 *const State_cpu32, uint16 Y1_u16)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    uint32u tmp_u;

    tmp_u.u32s.h = Y1_u16;
    tmp_u.u32s.l = 0;
    *State_cpu32 = tmp_u.u32;
}


/*
 **********************************************************************************************************************
 *
 *
 *
 * SIGNED HIGHPASS FILTER
 *
 *
 *
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * SrvX_HpFilterSCalc
 *
 * \brief Calculation service of signed highpass filter.
 *
 * Calculates the new internal state of signed highpass filter
 * Yn = Yn-1 - K * Yn-1 + (Xn - Xn-1)
 *
 * The states Xn and Yn-1 have an arbitrary [°]physical unit.
 * But, the unit have to be identical for the states Xn-1, Xn-2 and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Yn-1.
 * Past calculation the old Yn-1 value is replaced by the current output value Yn.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter X0_s32.
 *
 * The state Xn-1
 * describes the input value one time step before the current time
 * State_cpst->X1 holds Xn-1
 *
 * The parameter K
 * represents the time depended factor which is caluclated as (1 - exp(-dT/T1))
 * With current implementation of expotential function follwing remarks are used for implementation:
 * Current return range of exp function is: e^-x quantized by 2^16 [1 .. 0.018316] = [e^0 .. e^-4] = [65536 .. 1200]
 * K ist given with paramter Fac_u16
 *
 * \param   sint32                  X0_s32       Current input value Xn
 * \param   SrvX_HpFilterS_t *const State_cpst   Constant pointer to state structure
 * \param   sint32                  Fac_s32      Parameter for time dependent factor
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_HpFilterSCalc_inline(sint32 X0_s32, SrvX_HpFilterS_t *const State_cpst,
                                                       uint16 Fac_u16)
{
    sint32 tmp_s32;


    /* Calculate (Yn-1 - K * Yn-1)                                        */
    /* ---------------------------                                        */
    /* (Yn-1 - K * Yn-1) = (1 - K) * Yn-1                                 */
    /* Yn, Yn-1 and K are scaled with 2^16                                */
    /* K represents values from 0...1. (0...0xFFFFh)                      */
    /* Result of (1 - K) * Yn-1 is in range [0, Yn-1]                     */
    /* Scaling factor of K (2^16) is shifted back                         */
    tmp_s32 = SrvB_MulShRight_S32S32_S32_inline((sint32)(MAXUINT16 - (sint32)Fac_u16), State_cpst->Y1, 16);

    /* Calculate Yn = Yn-1 - K * Yn-1 + (Xn - Xn-1)                       */
    /* --------------------------------------------                       */
    /* Calculation can be done in signed 32 bit context.                  */
    State_cpst->Y1 = SrvB_MulAdd_S32S32S32_S32_inline(SrvB_Sub_S32S32_S32_inline(X0_s32, State_cpst->X1),
                                                      65536L, tmp_s32);

    State_cpst->X1 = X0_s32;
}


/**
 **********************************************************************************************************************
 * SrvX_HpFilterSOut_S16
 *
 * \brief Gets the 16 bit result of a signed highpass filter.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT16, MAXSINT16].
 *
 * \param   const SrvX_HpFilterS_t *const State_cpst    Constant pointer to state structure
 * \return  sint16                                      Unscaled result
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 SrvX_HpFilterSOut_S16_inline(const SrvX_HpFilterS_t *const State_cpcst)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    sint32u tmp_u;

    tmp_u.s32 = State_cpcst->Y1;
    return (tmp_u.s32s.h);
}


/**
 **********************************************************************************************************************
 * SrvX_HpFilterSOut_S8
 *
 * \brief Gets the 8 bit result of a signed highpass filter.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT8, MAXSINT8].
 *
 * \param   const SrvX_HpFilterS_t *const State_cpst    Constant pointer to state structure
 * \return  sint8                                       Unscaled result
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 SrvX_HpFilterSOut_S8_inline(const SrvX_HpFilterS_t *const State_cpcst)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    sint32u tmp_u;

    tmp_u.s32 = State_cpcst->Y1;
    return (SrvB_TypeLimiter_S32_S8_inline(tmp_u.s32s.h));
}


/**
 **********************************************************************************************************************
 * SrvX_HpFilterSSetState
 *
 * \brief Initialises the state structure of a signed highpass filter.
 *
 * \param   SrvX_HpFilterS_t *const State_cpst  Constant pointer to state value structure
 * \param   sint32 X1_s32                       Input value Xn-1, one time step before calculation time
 * \param   sint16 Y1_s16                       Input value Yn-1, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_HpFilterSSetState_inline(SrvX_HpFilterS_t *const State_cpst,
                                                           sint32 X1_s32, sint16 Y1_s16)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    sint32u tmp_u;

    tmp_u.s32s.h = Y1_s16;
    tmp_u.s32s.l = 0;
    State_cpst->Y1 = tmp_u.s32;
    State_cpst->X1 = X1_s32;
}


/*
 **********************************************************************************************************************
 *
 *
 *
 * UNSIGNED HIGHPASS FILTER
 *
 *
 *
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * SrvX_HpFilterUCalc
 *
 * \brief Calculation service of unsigned highpass filter.
 *
 * Calculates the new internal state of signed highpass filter
 * Yn = Yn-1 - K * Yn-1 + (Xn - Xn-1)
 *
 * The states Xn and Yn-1 have an arbitrary [°]physical unit.
 * But, the unit have to be identical for the states Xn-1, Xn-2 and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Yn-1.
 * Past calculation the old Yn-1 value is replaced by the current output value Yn.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter X0_u32.
 *
 * The state Xn-1
 * describes the input value one time step before the current time
 * State_cpst->X1 holds Xn-1
 *
 * The parameter K
 * represents the time depended factor which is caluclated as (1 - exp(-dT/T1))
 * With current implementation of expotential function follwing remarks are used for implementation:
 * Current return range of exp function is: e^-x quantized by 2^16 [1 .. 0.018316] = [e^0 .. e^-4] = [65536 .. 1200]
 * K ist given with paramter Fac_u16
 *
 * \param   uint32                  X0_u32       Current input value Xn
 * \param   SrvX_HpFilterS_t *const State_cpst   Constant pointer to state structure
 * \param   uint16                  Fac_u16      Parameter for time dependent factor
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_HpFilterUCalc_inline(uint32 X0_u32, SrvX_HpFilterU_t *const State_cpst,
                                                       uint16 Fac_u16)
{
    uint32 tmp_u32;


    /* Calculate (Yn-1 - K * Yn-1)                                        */
    /* ---------------------------                                        */
    /* (Yn-1 - K * Yn-1) = (1 - K) * Yn-1                                 */
    /* Yn, Yn-1 and K are scaled with 2^16                                */
    /* K represents values from 0...1. (0...0xFFFFh)                      */
    /* Result of (1 - K) * Yn-1 is in range [0, Yn-1]                     */
    /* Scaling factor of K (2^16) is shifted back                         */
    tmp_u32 = SrvB_MulShRight_U32U32_U32_inline((uint32)(MAXUINT16 - (sint32)Fac_u16), State_cpst->Y1, 16);

    /* Calculate Yn = Yn-1 - K * Yn-1 + (Xn - Xn-1)                       */
    /* --------------------------------------------                       */
    /* Check if (Xn - Xn-1) can have a positive or negative result        */
    /* Calculation will be done in unsigned context to save runtime       */
    /* Result must fit in 16 bit context because scaling with 2^16 must   */
    /* be done. If result is bigger -> limitation.                        */
    /* (Mixed signed/unsigned calculation would need more resources)      */
    if (X0_u32 > State_cpst->X1)
    {
        /* (Xn - Xn-1) is a positive number */
        /* (Xn - Xn-1) can be added         */
        State_cpst->Y1 = SrvB_Add_U32U32_U32_inline(tmp_u32,
                                                    SrvB_Sub_U32U32_U16_inline(X0_u32, State_cpst->X1) * 65536UL);
    }
    else
    {
        /* (Xn - Xn-1) is a negative number */
        /* (Xn - Xn-1) must be substracted  */
        State_cpst->Y1 = SrvB_Sub_U32U32_U32_inline(tmp_u32,
                                                    SrvB_Sub_U32U32_U16_inline(State_cpst->X1, X0_u32) * 65536UL);
    }

    State_cpst->X1 = X0_u32;
}


/**
 **********************************************************************************************************************
 * SrvX_HpFilterUOut_U16
 *
 * \brief Gets the 16 bit result of a unsigned highpass filter.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT16, MAXSINT16].
 *
 * \param   const SrvX_HpFilterS_t *const State_cpst    Constant pointer to state structure
 * \return  sint16                                      Unscaled result
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 SrvX_HpFilterUOut_U16_inline(const SrvX_HpFilterU_t *const State_cpcst)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    uint32u tmp_u;

    tmp_u.u32 = State_cpcst->Y1;
    return (tmp_u.u32s.h);
}


/**
 **********************************************************************************************************************
 * SrvX_HpFilterUOut_U8
 *
 * \brief Gets the 8 bit result of a unsigned highpass filter.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT8, MAXSINT8].
 *
 * \param   const SrvX_HpFilterU_t *const State_cpcst   Constant pointer to state structure
 * \return  sint8                                       Unscaled result
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 SrvX_HpFilterUOut_U8_inline(const SrvX_HpFilterU_t *const State_cpcst)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    uint32u tmp_u;

    tmp_u.u32 = State_cpcst->Y1;
    return (SrvB_TypeLimiter_U32_U8_inline(tmp_u.u32s.h));
}


/**
 **********************************************************************************************************************
 * SrvX_HpFilterUSetState
 *
 * \brief Initialises the state structure of a signed highpass filter.
 *
 * \param   SrvX_HpFilterU_t *const State_cpst  Constant pointer to state value structure
 * \param   uint32 X1_u32                       Input value Xn-1, one time step before calculation time
 * \param   uint16 Y1_u16                       Input value Yn-1, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_HpFilterUSetState_inline(SrvX_HpFilterU_t *const State_cpst,
                                                           uint32 X1_u32, uint16 Y1_u16)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    uint32u tmp_u;

    tmp_u.u32s.h = Y1_u16;
    tmp_u.u32s.l = 0;
    State_cpst->Y1 = tmp_u.u32;
    State_cpst->X1 = X1_u32;
}

/**
 ***************************************************************************************************
 * FIR filter functionality.
 *
 * The function realizes FIR filter using the formula
 * y(n) = Summation(x(n - i) * h(i)) for i from 0 to (nH - 1)
 * nH is the total no of coefficients in the filter.
 *
 * \param           IBUF_st      Pointer to the structure containing the base address, index and
 *                               length of circular buffer of input
 * \param           OBUF_st      Pointer to the structure containing the base address, index and
 *                               length of cicular buffer of output
 * \param           numNewVal    The number of new inputs in the input circular buffer
 * \param           filPar_ps16  Pointer to the array of filter coefficient 
 * \param           filSize_u16  Total no of coefficients for filter(=8)
 * \seealso         SrvX_FirCircubuf_t
 ***************************************************************************************************
 */
LOCAL_INLINE void SrvX_FirFilterCalc8_TC27xx_S16_inline(SrvX_FirCircubuf_t* IBUF_st, 
        SrvX_FirCircubuf_t* OBUF_st, uint16 numNewVal_u16, sint16 *filPar_ps16, uint16 filSize_u16)
{
    SrvX_FirCircubuf_t temp_OBUF_st;
    SrvX_FirCircubuf_t temp_IBUF_st;
    sint64 Acc_s64;
    sint64 H0_s64;
    sint64 H1_s64;
    sint64 X0_s64;
    sint64 X1_s64;
    sint32 TapLoop_s32;
    sint32 dTmp_s32;
    sint32 loopcnt_s32;

    uint32 numNewVal_u32 = (uint32)numNewVal_u16;
    uint32 filSize_u32 = (uint32)filSize_u16;
    
    asm volatile(
    " add %[numNewVal],%[numNewVal],-1              # Unroll for the first implicit loop        \n\
      mov.a %[loopcnt], %[numNewVal]                # Copy the numNewVal to address register    \n\
      ld.da %[temp_IBUF_pt],[%[IBUF_st]]0           # load input structure(base,offset,length)  \n\
      mov.d %[dTmp_s32], %H[temp_IBUF_pt]           # Move size|index to temp variable          \n\
      sh.h %[dTmp_s32], %[dTmp_s32], 1              # Calculate size|index in bytes for IBUF    \n\
      mov.a %H[temp_IBUF_pt], %[dTmp_s32]           # Move the size|index in bytes back to IBUF \n\
      ld.w %[dTmp_s32], [%[temp_IBUF_pt]+c]-14      # Move IBUF offset to x[n-7]                \n\
      ld.da %[temp_OBUF_pt],[%[OBUF_st]]0           # load output structure(base,offset,length) \n\
      mov.d %[dTmp_s32], %H[temp_OBUF_pt]           # Move size|index to temp variable          \n\
      sh.h %[dTmp_s32], %[dTmp_s32], 1              # Calculate size|index in bytes for OBUF    \n\
      mov.a %H[temp_OBUF_pt], %[dTmp_s32]           # Move the size|index in bytes back to OBUF \n\
      ld.w %H[H0], [%[filPar]+]4                    # Load h[7], h[6]                           \n\
 10:                                                                                            \n\
      mov %L[Acc], 0                                # Clear Accumulator                         \n\
      ld.d %A[X0], [%[temp_IBUF_pt]+c]8             # Load x[n-7], x[n-6], x[n-5], x[n-4]       \n\
      mov %H[Acc], 0                                # Clear Accumulator                         \n\
      ld.d %A[H1], [%[filPar]+]8                    # Load h[5], h[4], h[3], h[2]               \n\
      maddm.h %A[Acc], %A[Acc], %L[X0], %H[H0]ul,1  # Acc = Acc + (h[7]*x[n-7] + h[6]*x[n-6])   \n\
      ld.d %A[X1], [%[temp_IBUF_pt]+c]-6            # Load x[n-3], x[n-2], x[n-1], x[n]         \n\
      maddm.h %A[Acc], %A[Acc], %H[X0], %L[H1]ul,1  # Acc = Acc + (h[5]*x[n-5] + h[4]*x[n-4])   \n\
      ld.w %L[H0], [%[filPar]+]-12                  # Load h[1], h[0]                           \n\
      maddm.h %A[Acc], %A[Acc], %L[X1], %H[H1]ul,1  # Acc = Acc + (h[3]*x[n-3] + h[2]*x[n-2])   \n\
      ld.w %H[H0], [%[filPar]+]4                    # Load h[7], h[6]                           \n\
      maddm.h %A[Acc], %A[Acc], %H[X1], %L[H0]ul,1  # Acc = Acc + (h[1]*x[n-1] + h[0]*x[n-0])   \n\
      shas %H[Acc], %H[Acc], 16                     # Format the filter output to 16-bit sat    \n\
      st.q [%[temp_OBUF_pt]+c]2, %H[Acc]            # Store the filter output to OBUF           \n\
      loop %[loopcnt], 10b                          # Loop for next input value                 \n\
            ":[TapLoop] "=&d" (TapLoop_s32),
              [loopcnt] "=&a" (loopcnt_s32),
              [temp_IBUF_pt] "=&a"(temp_IBUF_st),
              [temp_OBUF_pt] "=&a"(temp_OBUF_st),
              [Acc] "=&d" (Acc_s64),
              [X0] "=&d" (X0_s64),
              [X1] "=&d" (X1_s64),
              [H0] "=&d" (H0_s64),
              [H1] "=&d" (H1_s64),
              [dTmp_s32] "=&d"(dTmp_s32)
             :[numNewVal] "d" (numNewVal_u32),
              [filPar] "a" (filPar_ps16),
              [filSize] "d"(filSize_u32),
              [IBUF_st] "a"(IBUF_st),
              [OBUF_st] "a"(OBUF_st): "memory"
             );
}

/**
 ***************************************************************************************************
 * FIR filter functionality.
 *
 * The function realizes FIR filter using the formula
 * y(n) = Summation(x(n - i) * h(i)) for i from 0 to (nH - 1)
 * nH is the total no of coefficients in the filter.
 *
 * \param           IBUF_st      Pointer to the structure containing the base address, index and
 *                               length of circular buffer of input
 * \param           OBUF_st      Pointer to the structure containing the base address, index and
 *                               length of cicular buffer of output
 * \param           numNewVal    The number of new inputs in the input circular buffer
 * \param           filPar_ps16  Pointer to the array of filter coefficient 
 * \param           filSize_u16  Total no of coefficients for filter(>=16 and <= 100)
 * \seealso         SrvX_FirCircubuf_t
 ***************************************************************************************************
 */
 
LOCAL_INLINE void SrvX_FirFilterCalc_TC27xx_S16_inline(SrvX_FirCircubuf_t* IBUF_st, 
        SrvX_FirCircubuf_t* OBUF_st, uint16 numNewVal_u16, sint16 *filPar_ps16, uint16 filSize_u16)
{
    SrvX_FirCircubuf_t temp_OBUF_st;
    SrvX_FirCircubuf_t temp_IBUF_st;
    SrvX_FirCircubuf_t temp_HBUF_st;
    sint64 Acc_s64;
    sint64 H0_s64;
    sint64 H1_s64;
    sint64 X0_s64;
    sint64 X1_s64;
    sint32 TapLoop_s32;
    sint32 dTmp_s32;
    
    uint32 numNewVal_u32 = (uint32)numNewVal_u16;
    uint32 filSize_u32 = (uint32)filSize_u16;

    asm volatile(
    "add %[numNewVal],%[numNewVal],-1          # Unroll for the first implicit loop               \n\
     sh %[TapLoop],%[filSize],-3               # Divide by 8 as MAC operations are in blocks of 8 \n\
     add %[TapLoop],%[TapLoop],-2              # 16 MAC operation is implicit                     \n\
     mov.aa %L[temp_HBUF_st],%[filPar]         # Modify filPar addressing mode to circular        \n\
     sh %[dTmp_s32],%[filSize],17              # Bring adr of coefficien to LSB of temp           \n\
     mov.a %H[temp_HBUF_st],%[dTmp_s32]        # Bring filSize to MSB of temp                     \n\
                                                                                                  \n\
     ld.da %[temp_IBUF_pt],[%[IBUF_st]]0       # load input structure(base,offset,length)         \n\
     ld.da %[temp_OBUF_pt],[%[OBUF_st]]0       # load output structure(base,offset,length)        \n\
                                                                                                  \n\
     mov.d %[dTmp_s32], %H[temp_OBUF_pt]       # Move size|index to temp variable                 \n\
     sh.h %[dTmp_s32], %[dTmp_s32], 1          # Calculate size|index in bytes for OBUF           \n\
     mov.a %H[temp_OBUF_pt], %[dTmp_s32]       # Move the size|index in bytes back to OBUF        \n\
#-----------------------------------Decrement Handling of IBUF------------------------------------\n\
                                               # decrement the IBUF by filter size *2             \n\
                                               # required to calc taps from low to high adr       \n\
     sh %L[H0],%[filSize],1                    # total size in bytes. coefficient is 16bit        \n\
     mov.d %[dTmp_s32],%H[temp_IBUF_pt]        # Get the high 32bit [size|index] of IBUF          \n\
     sh.h %[dTmp_s32], %[dTmp_s32], 1          # Calculate size|index in bytes for IBUF           \n\
     extr.u %L[H1],%[dTmp_s32],0,16            # Extract index                                    \n\
     extr.u %H[H1],%[dTmp_s32],16,16           # Extract size                                     \n\
     sub %H[H0],%L[H1],%L[H0]                  # Decrement handling(input buffer index - filsize) \n\
     jgez %H[H0],40f                                                                              \n\
     add %H[H0],%H[H0],%H[H1]                  # Recalculating the index and insert it back       \n\
 40:                                                                                              \n\
     insert %[dTmp_s32],%[dTmp_s32],%H[H0],0,16                                                   \n\
#-------------------------------- Decrement handling of IBUF complete-----------------------------\n\
#-------------------------------------- FIR Filter Calculation------------------------------------\n\
     mov.d %[filSize],%[OBUF_st]               # Reuse OBUF_st by loading its value to filSize    \n\
     mov.a %[OBUF_st],%[TapLoop]               # init TapL iterations OBUF_st                     \n\
     ld.w %H[H0],[%[temp_HBUF_st]+c]4          # Load h[nH-1], h[nH-2]                            \n\
#--------------------------------- Loop for Input Buffer Starts ----------------------------------\n\
 10:                                                                                              \n\
     mov.a %H[temp_IBUF_pt],%[dTmp_s32]        # Update the size|index of the input buffer        \n\
     ld.w %L[X0],[%[temp_IBUF_pt]+c]2          # Move the offset of IBUF to x[nH-1]               \n\
     mov.d %[dTmp_s32],%H[temp_IBUF_pt]        # Move size|index of input buffer                  \n\
                                                                                                  \n\
     mov %L[Acc],0                             # Clear ls32bit of Acc (64bit)                     \n\
     ld.d %A[X0],[%[temp_IBUF_pt]+c]8          # Load x[n-nH+1], x[n-nH+2], x[n-nH+3], x[n-nH+4]  \n\
     mov %H[Acc],0                             # Clear ms32bit of Acc (64bit)                     \n\
     ld.d %A[H1],[%[temp_HBUF_st]+c]8          # Load h[nH-3], h[nH-4], h[nH-5], h[nH-6]          \n\
                                               #                                                  \n\
#-------------------------------------- Kernel 8 Taps/loop ---------------------------------------\n\
 20:                                           #                                                  \n\
     maddm.h %A[Acc],%A[Acc],%L[X0],%H[H0]ul,1 # Acc += (h[nH-1]*x[n-nH+1]+h[nH-2]*x[n-nH+2])     \n\
     ld.d %A[X1],[%[temp_IBUF_pt]+c]8          # Load x[n-nH+5],x[n-nH+6],x[n-nH+7],x[n-nH+8]     \n\
     maddm.h %A[Acc],%A[Acc],%H[X0],%L[H1]ul,1 # Acc += (h[nH-3]*x[n-nH+3]+h[nH-4]*x[n-nH+4])     \n\
     ld.d %A[H0],[%[temp_HBUF_st]+c]8          # Load h[nH-7],h[nH-8],h[nH-9],h[nH-10]            \n\
     maddm.h %A[Acc],%A[Acc],%L[X1],%H[H1]ul,1 # Acc += (h[nH-5]*x[n-nH+5]+h[nH-6]*x[n-nH+6])     \n\
     ld.d %A[X0],[%[temp_IBUF_pt]+c]8          # Load x[n-nH+9],x[n-nH+10],x[n-nH+11],x[n-nH+12]  \n\
     maddm.h %A[Acc],%A[Acc],%H[X1],%L[H0]ul,1 # Acc += (h[nH-7]*x[n-nH+7]+h[nH-8]*x[n-nH+8])     \n\
     ld.d %A[H1],[%[temp_HBUF_st]+c]8          # Load h[nH-11],h[nH-12],h[nH-13],h[nH-14]         \n\
     loop %[OBUF_st],20b                       # Loop back to 20 until the order becomes zero     \n\
#-------------------------------------------------------------------------------------------------\n\
     maddm.h %A[Acc],%A[Acc],%L[X0],%H[H0]ul,1 # Acc += (h[nH-9]*x[n-nH+9]+h[nH-10]*x[n-nH+10])   \n\
     ld.d %A[X1],[%[temp_IBUF_pt]+c]8          # Load x[n-nH+13],x[n-nH+14],x[n-nH+15],x[n-nH+16] \n\
     maddm.h %A[Acc],%A[Acc],%H[X0],%L[H1]ul,1 # Acc += h[nH-11]*x[n-nH+11]+h[nH-12]*x[n-nH+12]   \n\
     ld.w %L[H0],[%[temp_HBUF_st]+c]4          # Load h[nH-15], h[nH-16]                          \n\
     maddm.h %A[Acc],%A[Acc],%L[X1],%H[H1]ul,1 # Acc += (h[nH-13]*x[n-nH+13]+h[nH-14]*x[n-nH+14]) \n\
     ld.w %H[H0],[%[temp_HBUF_st]+c]4          # Load h[nH-1], h[nH-2]                            \n\
     maddm.h %A[Acc],%A[Acc],%H[X1],%L[H0]ul,1 # Acc += (h[nH-15]*x[n-nH+15]+h[nH-16]*x[n-nH+16]) \n\
     mov.a %[OBUF_st],%[TapLoop]               # Reload loop count                                \n\
     shas %H[Acc],%H[Acc],16                   # Format the filter output to 16-bit sat           \n\
     st.q [%[temp_OBUF_pt]+c]2,%H[Acc]         # Store the filter output to OBUF                  \n\
     jned %[numNewVal],0,10b                   # If not equal to zero jump to calculate next ouput\n\
#=================================================================================================\n\
     mov.a %[OBUF_st],%[filSize]               # Reload the address of out buffer                 \n\
            ":[TapLoop] "=&d" (TapLoop_s32),
              [temp_IBUF_pt] "=&a"(temp_IBUF_st),
              [temp_OBUF_pt] "=&a"(temp_OBUF_st),
              [temp_HBUF_st] "=&a"(temp_HBUF_st),
              [Acc] "=&d" (Acc_s64),
              [X0] "=&d" (X0_s64),
              [X1] "=&d" (X1_s64),
              [H0] "=&d" (H0_s64),
              [H1] "=&d" (H1_s64),
              [dTmp_s32] "=&d"(dTmp_s32)
             :[numNewVal] "d" (numNewVal_u32),
              [filPar] "a" (filPar_ps16),
              [filSize] "d"(filSize_u32),
              [IBUF_st] "a"(IBUF_st),
              [OBUF_st] "a"(OBUF_st): "memory"
             );
}

/**
 ***************************************************************************************************
 * FIR filter functionality.
 *
 * The function realizes FIR filter using the formula
 * y(n) = Summation(x(n - i) * h(i)) for i from 0 to (nH - 1)
 * nH is the total no of coefficients in the filter.
 *
 * \param           IBUF_st      Pointer to the structure containing the base address, index and
 *                               length of circular buffer of input(1Q15 format)
 * \param           OBUF_st      Pointer to the structure containing the base address, index and
 *                               length of cicular buffer of output(1Q15 format)
 * \param           numNewVal    The number of new inputs in the input circular buffer
 * \param           filPar_ps16  Pointer to the array of filter coefficient(1Q15 format) 
 * \param           filSize_u16  Total no of coefficients for filter(>=8 and <= 100)
 * \seealso         SrvX_FirCircubuf_t
 ***************************************************************************************************
 */
 
LOCAL_INLINE void SrvX_FirFilterCalc_MPCZ425_S16_inline(SrvX_FirCircubuf_t* IBUF_st, 
        SrvX_FirCircubuf_t* OBUF_st, uint16 numNewVal_u16, sint16 *filPar_ps16, uint16 filSize_u16)
{
    uint32 Work1_u32;
    uint32 Work2_u32;
    uint32 X_Circ_u32;
    uint32 O_Circ_u32;
    uint32 X_Ptr_u32;
    uint32 Out_Ptr_u32;
    sint32 Acc_s32;
    sint32 Acc2_s32;
    
    uint32 numNewVal_u32 = (uint32)numNewVal_u16;
    uint32 filSize_u32 = (uint32)filSize_u16;
    
    /* The registers are assigned during intialization to avoid incorrect assignment of registers at 
       compile time. An extra semicolon at the end of below lines are added to avoid CChecker 
       error(QAC_926).                                                                          	 */
    register sint64 X_Data_1_s64 __asm__("r10");;
    register sint64 X_Data_2_s64 __asm__("r8");;
    register sint64 Y_Data_1_s64 __asm__("r4");;
    register sint64 Y_Data_2_s64 __asm__("r6");;

    asm volatile("                                                                               \n\
#-------------------------------------input buffer processing------------------------------------\n\
                 e_lhz %[Work1], 6(%[PARAM_inpBuf])                     # get size of i/p buf    \n\
                 e_lis %[X_Circ], (0x80000000+(0x38<<23))@h             # put circ addr mode &   \n\
                                                                        # Offset -8 into X_Circ  \n\
                 e_lwz %[X_Ptr], 0(%[PARAM_inpBuf])                     # get base ptr of i/p    \n\
                 mr %[Work2], %[Work1]                                  # Copy for later use     \n\
                 subi %[Work1], %[Work1], 4                             # go back 4 values for   \n\
                                                                        # correct CIRC length    \n\
                 rlwimi %[X_Circ], %[Work1], 11, 9, 18                  # set_CIRC_Length        \n\
                 e_lhz %[Work1], 4(%[PARAM_inpBuf])                     # get current offset     \n\
#------------------------------------------------------------------------------------------------\n\
#-----------Thread_A----------------                                                             \n\
# calculate last data in the input Buffer                                                        \n\
# always do 64 bit data reads; we need to do first read 3 values (6 Bytes) before current value  \n\
# last = (index+num_new_value-3); if (last>bufsize), last-=bufsize                               \n\
#-----------Thread_B-----------------                                                            \n\
# PARAM_filPar += 2*PARAM_filSize -24                                                            \n\
# the FIR loop preloads 12 coefficients, thererfore we need to subtract 12 values (24 btes)      \n\
# interleave both threads to make best use of dual issue capability of the core                  \n\
#------------------------------------------------------------------------------------------------\n\
#                                                                                                \n\
# modified the next lines (JF, 2-May-2014)                                                       \n\
# the original subtract_of_4 did not take into account that a wrap_around might happen           \n\
# fixed by a ZCIRCINC instruction, which does the subrtract and cares about wrap-around          \n\
#                                                                                                \n\
                 add %[PARAM_filPar], %[PARAM_filPar], %[PARAM_filSize] # filPar += filSize      \n\
                 add %[Work1], %[Work1], %[PARAM_numNewVal]             # number of Values       \n\
                 add %[PARAM_filPar], %[PARAM_filPar], %[PARAM_filSize] # filPar += filSize      \n\
                 sub. %[Work2], %[Work1], %[Work2]                                               \n\
                 subi %[PARAM_filPar], %[PARAM_filPar], 24              # filPar -= 24           \n\
                 isellt %[Work2], %[Work1], %[Work2]                    # check for wrap around  \n\
                 rlwimi %[X_Circ], %[Work2], 1, 19, 31                  # insrt index to X_Circ  \n\
                 li %[Work1], -8                                        # go back 4 values       \n\
                 zcircinc %[X_Circ], %[X_Circ], %[Work1]                # go back 4 values       \n\
#----------------------------------input buffer processing ends----------------------------------\n\
                                                                                                 \n\
#------------------------------------output buffer processing------------------------------------\n\
                 e_lhz %[Work1], 6(%[PARAM_outpBuf])                    # get size of o/p buf    \n\
                 e_lis %[O_Circ], (0x80000000 + (0x3E << 23))@h         # put circ addr mode &   \n\
                                                                        # Offset -2 into O_Circ  \n\
                 mr %[Work2], %[Work1]                                  # for Offset calc        \n\
                 subi %[Work1], %[Work1], 4                             # subtract 4 values for  \n\
                                                                        # correct CIRC length    \n\
                 e_lwz %[Out_Ptr], 0(%[PARAM_outpBuf])                  # get base ptr of o/p    \n\
                 rlwimi %[O_Circ], %[Work1], 11, 9, 18                  # set_CIRC_Length        \n\
                 e_lhz %[Work1], 4(%[PARAM_outpBuf])                    # get current offset     \n\
#------------------------------------------------------------------------------------------------\n\
# calculate last data in the output Buffer                                                       \n\
# last = (index+num_new_value-1); if (last>bufsize), last-=bufsize                               \n\
#------------------------------------------------------------------------------------------------\n\
                 add %[Work1], %[Work1], %[PARAM_numNewVal]             # number of i/p Values   \n\
                 subi %[Work1], %[Work1], 1                             # one value before       \n\
                 srwi %[PARAM_filSize], %[PARAM_filSize], 3             # offset for Y_Ptr       \n\
                                                                        # 8 MAC per iteration    \n\
                 sub. %[Work2], %[Work1], %[Work2]                                               \n\
                 isellt %[Work2], %[Work1], %[Work2]                    # check for wrap around  \n\
                 subi %[PARAM_filSize], %[PARAM_filSize], 1             # sub 1 from no. of loops\n\
                                                                        # (unrol last iteration) \n\
                 rlwimi %[O_Circ], %[Work2], 1, 19, 31                  # insrt indx*2 to X_Circ \n\
#-------------------------------------output buffer processing ends------------------------------\n\
                                                                                                 \n\
                 li %[Work2], -2                                        # get constant -2        \n\
                 cmpwi %[PARAM_filSize], 0                              # check if order = 8     \n\
                 beq 30f                                                # spcl routine(Order=8)  \n\
        10:      mr %[PARAM_inpBuf], %[X_Circ]                          # copy for inner loop    \n\
                 zldd %H[Y_Data_1], 2*8(%[PARAM_filPar])                # get first 4 coeff      \n\
                 mr %[Work1], %[PARAM_filPar]                           # get working copy of ptr\n\
                 zlddmx %H[X_Data_1], %[PARAM_inpBuf], %[X_Ptr]         # load first X-Data      \n\
                 e_li %[ACC], 0                                         # clear Accu             \n\
                 mtctr %[PARAM_filSize]                                                          \n\
                 zlddmx %H[X_Data_2], %[PARAM_inpBuf], %[X_Ptr]         # load 2nd X-Data        \n\
                 e_li %[ACC2], 0                                        # clear Accu             \n\
        20:      zldd %H[Y_Data_2],1*8(%[Work1])                        # get 2nd 4 coefficients \n\
                 zvdotphgwasmfraa %[ACC], %L[X_Data_1], %L[Y_Data_1]    # ACC += X1*Y1 + X2*Y2   \n\
                 zvdotphgwasmfraa %[ACC2], %H[X_Data_1], %H[Y_Data_1]   # ACC2 += X3*Y3 + X4*Y4  \n\
                 zldd %H[Y_Data_1], 0*8(%[Work1])                       # get next four coeff    \n\
                 zlddmx %H[X_Data_1], %[PARAM_inpBuf], %[X_Ptr]         # load next four X-Data  \n\
                 zvdotphgwasmfraa %[ACC], %L[X_Data_2], %L[Y_Data_2]    # ACC += X5*Y5 + X6*Y6   \n\
                 zvdotphgwasmfraa %[ACC2], %H[X_Data_2], %H[Y_Data_2]   # ACC2 += X7*Y7 + X8*Y8  \n\
                 zlddmx %H[X_Data_2], %[PARAM_inpBuf], %[X_Ptr]         # load next four X-Data  \n\
                 subi %[Work1], %[Work1], 16                            # use next (previous) 8  \n\
                                                                        # values for coeff       \n\
                 bdnz 20b                                                                        \n\
#---------------------------------------- do last 8 MACs ----------------------------------------\n\
                 zvdotphgwasmfraa %[ACC], %L[X_Data_1], %L[Y_Data_1]    # ACC += X9*Y9 + X10*Y10 \n\
                 zldd %H[Y_Data_2], 1*8(%[Work1])                       # get last two coeff     \n\
                 zvdotphgwasmfraa %[ACC2], %H[X_Data_1], %H[Y_Data_1]   # ACC+=X11*Y11 + X12*Y12 \n\
                 zvdotphgwasmfraa %[ACC], %L[X_Data_2], %L[Y_Data_2]    # ACC+=X13*Y13 + X14*Y14 \n\
                 subi %[PARAM_numNewVal], %[PARAM_numNewVal], 1         # dcrmnt for outer loop  \n\
                 zvdotphgwasmfraa %[ACC2], %H[X_Data_2], %H[Y_Data_2]   # ACC+=X15*Y15 + X16*Y16 \n\
                 zcircinc %[X_Circ], %[X_Circ], %[Work2]                # use next value from i/p\n\
                 add %[ACC], %[ACC], %[ACC2]                            # add ACC & ACC2 in 9Q23 \n\
                 zslwiss %[ACC], %[ACC], 8                              # 9Q23 to 1Q31 format    \n\
                 zrndwhss %[ACC], %[ACC]                                # round result to 16-bit \n\
                 zsthemx %[ACC], %[O_Circ], %[Out_Ptr]                  # store it in o/p  buffer\n\
                 cmpwi %[PARAM_numNewVal], 0                                                     \n\
                 bne 10b                                                # loop based on numNewVal\n\
                 b 50f                                                  # End of code            \n\
#----------------------------- special routine for filter order = 8 -----------------------------\n\
        30:      zldd %H[Y_Data_1], 2*8(%[PARAM_filPar])                # get first 4 coeff      \n\
                 mtctr %[PARAM_numNewVal]                               # get loop counter       \n\
                 zldd %H[Y_Data_2], 1*8(%[PARAM_filPar])                # get next 4 coeff       \n\
                 mr %[PARAM_inpBuf], %[X_Circ]                          # get copy of X_Circ     \n\
                 zlddmx %H[X_Data_1], %[PARAM_inpBuf], %[X_Ptr]         # load first X-Data      \n\
                 e_li %[ACC],0                                          # clear Accu             \n\
                 zlddmx %H[X_Data_2], %[PARAM_inpBuf], %[X_Ptr]         # load 2nd X-Data        \n\
        40:      zvdotphgwasmfraa %[ACC], %L[X_Data_1], %L[Y_Data_1]    # ACC += X1*Y1 + X2*Y2   \n\
                 e_li %[ACC2],0                                         # clear Accu             \n\
                 zvdotphgwasmfraa %[ACC2], %H[X_Data_1], %H[Y_Data_1]   # ACC2 += X3*Y3 + X4*Y4  \n\
                 zcircinc %[X_Circ], %[X_Circ], %[Work2]                # use next value from i/p\n\
                 mr %[PARAM_inpBuf], %[X_Circ]                          # get copy of X_Circ     \n\
                 zvdotphgwasmfraa %[ACC], %L[X_Data_2], %L[Y_Data_2]    # ACC += X5*Y5 + X6*Y6   \n\
                 zvdotphgwasmfraa %[ACC2], %H[X_Data_2], %H[Y_Data_2]   # ACC2 += X7*Y7 + X8*Y8  \n\
                 zlddmx %H[X_Data_1], %[PARAM_inpBuf], %[X_Ptr]         # load first X-Data      \n\
                 zlddmx %H[X_Data_2], %[PARAM_inpBuf], %[X_Ptr]         # load 2nd X-Data        \n\
                 add %[ACC], %[ACC], %[ACC2]                            # add ACC & ACC2 in 9Q23 \n\
                 zslwiss %[ACC2], %[ACC], 8                             # 9Q23 to 1Q31 format    \n\
                 zrndwhss %[ACC2], %[ACC2]                              # round result to 16-bit \n\
                 e_li %[ACC], 0                                         # clear Accu             \n\
                 zsthemx %[ACC2], %[O_Circ], %[Out_Ptr]                 # store it into o/p buf  \n\
                 bdnz 40b                                                                        \n\
        50:                                                                                      \n\
                 ": [Work1] "=&b" (Work1_u32),
                    [Work2] "=&b" (Work2_u32),
                    [ACC] "=&b" (Acc_s32),
                    [ACC2] "=&b" (Acc2_s32),
                    [X_Circ] "=&b" (X_Circ_u32),
                    [O_Circ] "=&b" (O_Circ_u32),
                    [X_Ptr] "=&b" (X_Ptr_u32),
                    [Out_Ptr] "=&b" (Out_Ptr_u32),
                    [X_Data_1] "+&b" (X_Data_1_s64),
                    [X_Data_2] "+&b" (X_Data_2_s64),
                    [Y_Data_1] "+&b" (Y_Data_1_s64),
                    [Y_Data_2] "+&b" (Y_Data_2_s64)
                    :[PARAM_inpBuf] "b"(IBUF_st),
                    [PARAM_outpBuf] "b"(OBUF_st),
                    [PARAM_numNewVal] "b"(numNewVal_u32),
                    [PARAM_filPar] "b"(filPar_ps16),
                    [PARAM_filSize] "b"(filSize_u32) : "cc","memory");
}

/**
 ***************************************************************************************************
 * FIR filter functionality.
 *
 * The function realizes FIR filter using the formula
 * y(n) = Summation(x(n - i) * h(i)) for i from 0 to (nH - 1)
 * nH is the total no of coefficients in the filter.
 *
 * \param           IBUF_st      Pointer to the structure containing the base address, index and
 *                               length of circular buffer of input(1Q15 format)
 * \param           OBUF_st      Pointer to the structure containing the base address, index and
 *                               length of cicular buffer of output(1Q15 format)
 * \param           numNewVal    The number of new inputs in the input circular buffer
 * \param           filPar_ps16  Pointer to the array of filter coefficient(1Q15 format) 
 * \param           filSize_u16  Total no of coefficients for filter(>=8 and <= 100)
 * \seealso         SrvX_FirCircubuf_t
 ***************************************************************************************************
 */
 
LOCAL_INLINE void SrvX_FirFilterCalc_JDPAsm_S16_inline(SrvX_FirCircubuf_t* IBUF_st, 
        SrvX_FirCircubuf_t* OBUF_st, uint16 numNewVal_u16, sint16 *filPar_ps16, uint16 filSize_u16)
{
    uint32 X_bufsize_u32;
    uint32 X_offs_u32;
    sint32 tmp_s32;
    sint32 Acc_s32;
    uint32 Work1_u32;
    uint32 Work2_u32;
    uint32 loop_cnt1_u32;
    uint32 loop_cnt2_u32;
    uint32 X_Ptr_u32;
    uint32 Y_Ptr_u32;
    uint32 H_Ptr_u32;
    uint32 Xfirst_Ptr_u32;
    uint32 Ylast_Ptr_u32;
    uint32 Yfirst_Ptr_u32;
    uint32 Htmp_Ptr_u32;
    
    uint32 numNewVal_u32 = (uint32)numNewVal_u16;
    uint32 filSize_u32 = (uint32)filSize_u16;

    asm volatile("                                                                               \n\
#--------------------------------------output buffer processing----------------------------------\n\
      lwz    %[Yfirst_Ptr], 0(%[PARAM_outpBuf])         # get base ptr of o/p                    \n\
      lhz    %[Work1], 6(%[PARAM_outpBuf])              # get bufsize of o/p buf                 \n\
      addi   %[Yfirst_Ptr], %[Yfirst_Ptr], -2           # Decrement start ptr by 2 for storing   \n\
      add    %[Ylast_Ptr], %[Yfirst_Ptr], %[Work1]      # get end addr of o/p buf                \n\
      add    %[Ylast_Ptr], %[Ylast_Ptr], %[Work1]       #                                        \n\
      lhz    %[Work1], 4(%[PARAM_outpBuf])              # get offset of o/p buf                  \n\
      add    %[Y_Ptr], %[Yfirst_Ptr], %[Work1]          # Make Y_ptr to point to (offset-1) value\n\
      add    %[Y_Ptr], %[Y_Ptr], %[Work1]               #                                        \n\
#-----------------------------------coefficient buffer processing--------------------------------\n\
      mr     %[H_Ptr], %[PARAM_filPar]                  # copy of filter coeff                   \n\
      add    %[H_Ptr], %[H_Ptr], %[PARAM_filSize]       # Make H_Ptr to point to last coeff      \n\
      add    %[H_Ptr], %[H_Ptr], %[PARAM_filSize]       #                                        \n\
#---------------------------------------input buffer processing----------------------------------\n\
      lwz    %[Xfirst_Ptr], 0(%[PARAM_inpBuf])          # get base ptr of i/p                    \n\
      lhz    %[X_offs], 4(%[PARAM_inpBuf])              # get offset of i/p buf                  \n\
      addi   %[X_offs], %[X_offs], 1                    # 1 is added for loading adjustment      \n\
      lhz    %[X_bufsize], 6(%[PARAM_inpBuf])           # get length of i/p buf                  \n\
#------------------------------------Adjustment for inner loop-----------------------------------\n\
# if (offset+1) of i/p buffer >= filsize, MAC operation can be performed considering the i/p as  \n\
# linear array. Otherwise, circular buffer concept has to be considered.                         \n\
#------------------------------------------------------------------------------------------------\n\
   1: li     %[tmp], 64                                 # Load tmp with 2^6                      \n\
      li     %[Acc], 0                                  # Clear Acc                              \n\
      mr     %[Work1], %[X_offs]                        # offset of i/p                          \n\
      mr     %[Htmp_Ptr], %[H_Ptr]                      # copy of filter coeff                   \n\
      cmplw  cr0, %[X_offs], %[PARAM_filSize]           # compare i/p offset + 1, filsize        \n\
      isellt %[loop_cnt1], %[X_offs], %[PARAM_filSize]  # Select loop value                      \n\
      subf   %[loop_cnt2], %[X_offs], %[PARAM_filSize]  # Make loop_cnt2 as filsize - (offset+1) \n\
   2: add    %[X_Ptr], %[Xfirst_Ptr], %[Work1]          # Make X_Ptr to point to offset addr     \n\
      add    %[X_Ptr], %[X_Ptr], %[Work1]               #                                        \n\
      mtctr  %[loop_cnt1]                               # load loop_cnt1 to control register     \n\
#----------------------------------------Inner loop - FIR calculation----------------------------\n\
# nH is from 0..filsize - 1                                                                      \n\
# For each iteration, nH increases. n remains constant for inner loop                            \n\
# Since the coefficient buffer is in the order h(N), h(N-1)...h(0) the buffer is read from last  \n\
#------------------------------------------------------------------------------------------------\n\
   3: lhau   %[Work1], -2(%[X_Ptr])                     # Get the input value(X[n-nH])           \n\
      lhau   %[Work2], -2(%[Htmp_Ptr])                  # Get the coeff value(H[nH])             \n\
      mullw  %[Work1], %[Work1], %[Work2]               # Multiply X[n-nH] * H[nH]               \n\
      divw   %[Work1], %[Work1], %[tmp]                 # scale down the result by 2^6           \n\
      add    %[Acc], %[Acc], %[Work1]                   # Accumulate the product                 \n\
      bdnz   3b                                         #                                        \n\
      cmpwi  cr0, %[loop_cnt2], 1                       # Check for loop_cnt2                    \n\
      blt    4f                                         # branch                                 \n\
      mr     %[loop_cnt1], %[loop_cnt2]                 # copy of loop_cnt2 to loop_cnt1         \n\
      li     %[loop_cnt2], 0                            # Clear loop_cnt2                        \n\
      mr     %[Work1], %[X_bufsize]                     # copy of X_bufsize                      \n\
      b      2b                                         # branch                                 \n\
#--------------------------------------Saturation & Storing--------------------------------------\n\
   4: li     %[tmp], 512                                # Load tmp with 2^9                      \n\
      divw   %[Acc], %[Acc], %[tmp]                     # scale down the result by 2^9           \n\
      li     %[Work1], 0xffff8000                       # MINSINT16                              \n\
      cmpw   cr0, %[Acc], %[Work1]                      # Check for negative overflow            \n\
      isellt %[Acc], %[Work1], %[Acc]                   # Saturation                             \n\
      not    %[Work1], %[Work1]                         # MAXSINT16                              \n\
      cmpw   cr0, %[Acc], %[Work1]                      # Check for positive overflow            \n\
      iselgt %[Acc], %[Work1], %[Acc]                   # Saturation                             \n\
      sthu   %[Acc], 2(%[Y_Ptr])                        # Store the result to o/p buffer         \n\
      cmplw  cr0, %[Y_Ptr], %[Ylast_Ptr]                # circ buf realization of o/p buf        \n\
      iseleq %[Y_Ptr], %[Yfirst_Ptr], %[Y_Ptr]          # get offset of i/p buf                  \n\
#------------------------------------Adjustment for outer loop-----------------------------------\n\
      addi   %[X_offs], %[X_offs], 1                    # Incrt offset to point to next value    \n\
      cmpw   cr0, %[X_offs], %[X_bufsize]               # Compare the offset and length          \n\
      li     %[Work1], 1                                # Load 1 to Work1                        \n\
      iselgt %[X_offs], %[Work1], %[X_offs]             # Wrapping offset                        \n\
      addi   %[PARAM_numNewVal], %[PARAM_numNewVal], -1 # dcrmnt for outer loop                  \n\
      cmpwi  %[PARAM_numNewVal], 0                      # Comparison for outer loop              \n\
      bne    1b                                         # branch                                 \n\
      ": [X_bufsize] "=&b" (X_bufsize_u32),
         [X_offs] "=&b" (X_offs_u32),
         [tmp] "=&b" (tmp_s32),
         [Work1] "=&b" (Work1_u32),
         [Work2] "=&b" (Work2_u32),
         [X_Ptr] "=&b" (X_Ptr_u32),
         [Y_Ptr] "=&b" (Y_Ptr_u32),
         [H_Ptr] "=&b" (H_Ptr_u32),
         [Xfirst_Ptr] "=&b" (Xfirst_Ptr_u32),
         [Yfirst_Ptr] "=&b" (Yfirst_Ptr_u32),
         [Ylast_Ptr] "=&b" (Ylast_Ptr_u32),
         [Htmp_Ptr] "=&b" (Htmp_Ptr_u32),
         [Acc] "=&b" (Acc_s32),
         [loop_cnt1] "=&b" (loop_cnt1_u32),
         [loop_cnt2] "=&b" (loop_cnt2_u32)
       : [PARAM_inpBuf] "b"(IBUF_st),
         [PARAM_outpBuf] "b"(OBUF_st),
         [PARAM_numNewVal] "b"(numNewVal_u32),
         [PARAM_filPar] "b"(filPar_ps16),
         [PARAM_filSize] "b"(filSize_u32) : "cc", "memory" );
}


/**
 ***************************************************************************************************
 * IIR filter functionality.
 *
 * The function realizes IIR filter using the formula
 * Below formula is 2nd order direct form II filter (Bi-quad)
 * y(n) = n03 * ((n00 * x(n)) + (n01 * db01(n-1)) * (n02 * db02(n-2))) + 
          (n04 * db01(n-1)) + (n05 * db02(n-2)) 
 * n0x is the coefficients of the filter. x = 0...5
 * db0y is the delay Buffer. y = 0...2
 * Filter is designed that cascaded form, therefore above formula repeated to reach required filter
 * order (eg: Four times above formula repeated to achive filter order 8)
 *
 * \param           IBUF_st        Pointer to the structure containing the base address, index and
 *                                 length of circular buffer of input(1Q15 format)
 * \param           OBUF_st        Pointer to the structure containing the base address, index and
 *                                 length of cicular buffer of output(1Q15 format)
 * \param           NumNewVal_u16  The number of new inputs in the input circular buffer
 * \param           FilPar_ps16    Pointer to the array of filter coefficient(1Q15 format) 
 * \param           FilOrder_u16   Filter order(>=2 and <= 10)
 * \param           FilDelBuf_ps16 Pointer to the array of delay buffer(1Q15 format) 
 * \seealso         SrvX_IirCircubuf_t
 ***************************************************************************************************
 */
 
LOCAL_INLINE void SrvX_IirFilterCalc_MPCZ425_S16_inline(SrvX_IirCircubuf_t* IBUF_pst, 
                              SrvX_IirCircubuf_t* OBUF_pst, uint16 NumNewVal_u16, sint16 *FilPar_ps16, 
                              uint16 FilOrder_u16, sint16 *FilDelBuf_ps16)
{
    uint32 biQuad_u32;
    uint32 Work1_u32;
    uint32 X_Circ_u32;
    uint32 X_size_u32;
    uint32 O_Circ_u32;
    uint32 O_size_u32;
    uint32 X_Ptr_u32;
    uint32 Out_Ptr_u32;
    sint32 Acc_s32;
    sint32 X_Data_1_s32;    
    sint32 DelBuf_1_s32;        
    sint32 DelBuf_ptr_s32;
    sint32 FilPar_ptr_s32;
    uint32 FilOrder_u32 = (uint32)FilOrder_u16;
    uint32 NumNewVal_u32 = (uint32)NumNewVal_u16;

   asm volatile("                                                                                \n\
#-------------------------------------input buffer processing------------------------------------\n\
                 e_lhz %[Work1], 6(%[PARAM_inpBuf])                     # get size of i/p buf    \n\
                 e_slwi %[X_size], %[Work1], 1                          # Intex changed to byte  \n\
                 e_lwz %[X_Ptr], 0(%[PARAM_inpBuf])                     # get base ptr of i/p    \n\
                 e_lhz %[Work1], 4(%[PARAM_inpBuf])                     # get current offset     \n\
                 e_slwi %[X_Circ], %[Work1], 1                          # Intex changed to byte  \n\
#----------------------------------input buffer processing ends----------------------------------\n\
#------------------------------------output buffer processing------------------------------------\n\
                 e_lhz %[Work1], 6(%[PARAM_outpBuf])                    # get size of o/p buf    \n\
                 e_slwi %[O_size], %[Work1], 1                          # Intex changed to byte  \n\
                 e_lwz %[Out_Ptr], 0(%[PARAM_outpBuf])                  # get base ptr of o/p    \n\
                 e_lhz %[Work1], 4(%[PARAM_outpBuf])                    # get current offset     \n\
                 e_slwi %[O_Circ], %[Work1], 1                          # Intex changed to byte  \n\
#------------------------------------------------------------------------------------------------\n\
10:              cmpwi %[PARAM_numNewVal], 0                            # Check if new values = 0\n\
                 beq 30f                                                # Goto End of program    \n\
                 e_li %[ACC], 0                                         # Clear Accumulator      \n\
                 mr %[DelBuf_ptr], %[PARAM_filDelBuf]                   # Copy del buffer pointer\n\
                 mr %[FilPar_ptr], %[PARAM_filPar]                      # Copy co-eff pointer    \n\
#-------Get the Input value from Input Circular Buffer and increment Input Circular Buffer index \n\
                 zlhhoux %[ACC], %[X_Ptr], %[X_Circ]                   # load X-Data from Buffer \n\
                 e_addi %[X_Circ], %[X_Circ], 2                        # Increment by 2(sint)    \n\
                 cmpw %[X_Circ], %[X_size]                             # Compare Offset with size\n\
                 bltl 40f                                              # Branch if offset less   \n\
                                                                       # than size               \n\
                 sub %[X_Circ], %[X_Circ], %[X_size]                   # If greater than subtract\n\
40:                                                                    # with size   \n\
#------------------------------------------------------------------------------------------------\n\
#--------------Calculate number of Biquad for iteration; Biquad_count = filter_order >> 1--------\n\
                 e_srwi %[biQuad],%[PARAM_filSize],1                    # biQuad = filSize / 2   \n\
#----------------------------------Bi quad operation---------------------------------------------\n\
20:              e_lhz  %[Work1],0(%[FilPar_ptr])                       # Load first(n1) co-eff  \n\
                 zmhogwsmfr %[ACC], %[ACC], %[Work1]                    # Multiply with input    \n\
                 e_li %[Work1], 2                                       # Co-eff Buffer Increment\n\
                                                                        # Index 1 equal 2 bytes  \n\
                 zlwhx %[X_Data_1], %[Work1], %[FilPar_ptr]             # Load n1,n2 values      \n\
                 zlwh %[DelBuf_1], 0(%[DelBuf_ptr])                     # Load db0,db1 values    \n\
                 zvdotphgwasmfraa  %[ACC], %[X_Data_1], %[DelBuf_1]     # ACC += n1*db0 + n2*db1 \n\
                 zslwiss %[ACC], %[ACC], 8                              # Convert 9Q23 to 1Q31   \n\
                 e_lhz  %[Work1],6(%[FilPar_ptr])                       # Load forth(n3) co-eff  \n\
                 zrndwhss %[ACC], %[ACC]                                # round result to 16-bit \n\
#--------------Shift Delay Buffer Content  ;db[1] = db[0]; db[0] = db_temp-----------------------\n\
                 zsthe  %[DelBuf_1], 2(%[DelBuf_ptr])                   # Shift delay buffer     \n\
                                                                        # db00 --> db01          \n\
                 e_srwi  %[ACC],%[ACC],16                               # 1Q31 to 1Q15 format    \n\
                 e_sth  %[ACC], 0(%[DelBuf_ptr])                        # Store Result to db00   \n\
#-----------temp *= n[3]; temp += n[4] *db[0]; temp += n[5] *db[1]; Biquad output = temp --------\n\
                 zlwh %[X_Data_1], 8(%[FilPar_ptr])                     # Load n4,n5             \n\
                 zmhogwsmfr %[ACC], %[ACC], %[Work1]                    # Multiply with result   \n\
                 zvdotphgwasmfraa  %[ACC], %[X_Data_1], %[DelBuf_1]     # ACC += n4*db0+n5*db1   \n\
                 addi %[FilPar_ptr],%[FilPar_ptr],12                    # Incrmnt Co-eff pointer \n\
                                                                        # 6 co-eff / Biquad      \n\
                 zslwiss %[ACC], %[ACC], 8                              # 9Q23 to 1Q31 format    \n\
                 addi %[DelBuf_ptr],%[DelBuf_ptr],4                     # Incrmnt DelBuf pointer \n\
                                                                        # 2 delay buffer / Biquad\n\
                 zrndwhss %[ACC], %[ACC]                                # round result to 16-bit \n\
                 e_srwi  %[ACC],%[ACC],16                               # 1Q31 to 1Q15 format    \n\
#--------------------Continue Loop depend on Biquad and New value -------------------------------\n\
                 subi %[biQuad], %[biQuad], 1                           # dcrmnt for Biquad loop \n\
                 cmpwi %[biQuad], 0                                     # Check if biQuad = 0    \n\
                 bne 20b                                                # loop based on biquad   \n\
                 zsthox %[ACC], %[Out_Ptr], %[O_Circ]                   # store it into o/p buf  \n\
                 e_addi %[O_Circ], %[O_Circ], 2                         # Increment by 2(sint)   \n\
                 cmpw %[O_Circ], %[O_size]                             # Compare Offset with size\n\
                 bltl 50f                                              # Branch if offset less   \n\
                                                                       # than size               \n\
                 sub %[O_Circ], %[O_Circ], %[O_size]                   # If greater than subtract\n\
50:                                                                    # with size               \n\
                 subi %[PARAM_numNewVal], %[PARAM_numNewVal], 1         # dcrmnt for outer loop  \n\
                 b 10b                                                  # loop based on numNewVal\n\
30:                                                                                      \n\
                 ": [biQuad] "=&b" (biQuad_u32),
                    [Work1] "=&b" (Work1_u32),
                    [ACC] "=&b" (Acc_s32),
                    [X_Circ] "=&b" (X_Circ_u32),
                    [O_Circ] "=&b" (O_Circ_u32),
                    [X_size] "=&b" (X_size_u32),
                    [O_size] "=&b" (O_size_u32),                    
                    [X_Ptr] "=&b" (X_Ptr_u32),
                    [Out_Ptr] "=&b" (Out_Ptr_u32),
                    [X_Data_1] "=&b" (X_Data_1_s32),
                    [DelBuf_1] "=&b" (DelBuf_1_s32),
                    [DelBuf_ptr] "=&b" (DelBuf_ptr_s32),
                    [FilPar_ptr] "=&b" (FilPar_ptr_s32)
                  : [PARAM_inpBuf] "b"(IBUF_pst),
                    [PARAM_outpBuf] "b"(OBUF_pst),
                    [PARAM_numNewVal] "b"(NumNewVal_u32),
                    [PARAM_filPar] "b"(FilPar_ps16),
                    [PARAM_filSize] "b"(FilOrder_u32),
                    [PARAM_filDelBuf] "b"(FilDelBuf_ps16) : "cc", "memory" );
}

/* _SRVX_FILTER_INL_H */
#endif

