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
 * $Namespace_:\Comp\rba_EfxTCCommon$
 * $Class_____:H$
 * $Name______:rba_EfxTCCommon_Controller_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXTCCOMMON_CONTROLLER_INL_H
#define RBA_EFXTCCOMMON_CONTROLLER_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxTCCommon_Prv_CalcTeQ_s32_Inl
 * rba_EfxTCCommon_Prv_CalcTeQApp_s32_Inl
 * rba_EfxTCCommon_Prv_DT1Typ1Calc_Inl
 * rba_EfxTCCommon_Prv_DT1Typ1Out_s8_Inl
 * rba_EfxTCCommon_Prv_DT1Typ2Calc_Inl
 * rba_EfxTCCommon_Prv_DT1Typ2Out_s8_Inl
 * rba_EfxTCCommon_Prv_IOut_s8_Inl
 * rba_EfxTCCommon_Prv_PCalc_Inl
 * rba_EfxTCCommon_Prv_PDCalc_Inl
 * rba_EfxTCCommon_Prv_PDOut_s8_Inl
 * rba_EfxTCCommon_Prv_PIDOut_s8_Inl
 * rba_EfxTCCommon_Prv_PIOut_s8_Inl
 * rba_EfxTCCommon_Prv_POut_s8_Inl
 * rba_EfxTCCommon_Prv_PT1Out_s8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_CalcTeQ_s32_Inl(sint32 T1rec_s32, sint32 dT_s32);
LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_CalcTeQApp_s32_Inl(sint32 T1rec_s32, sint32 dT_s32);
LOCAL_INLINE void rba_EfxTCCommon_Prv_DT1Typ1Calc_Inl(sint32 X_s32, Efx_StateDT1Typ1_Type* const State_cpst,
                                                      sint32 K_s32, sint32 TeQ_s32, sint32 dT_s32);
LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_DT1Typ1Out_s8_Inl(const Efx_StateDT1Typ1_Type* const State_cpst);
LOCAL_INLINE void rba_EfxTCCommon_Prv_DT1Typ2Calc_Inl(sint32 X_s32, Efx_StateDT1Typ2_Type* const State_cpst,
                                                      sint32 K_s32, sint32 TeQ_s32, sint32 dT_s32);
LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_DT1Typ2Out_s8_Inl(const Efx_StateDT1Typ2_Type* const State_cpst);
LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_IOut_s8_Inl(const Efx_StateI_Type* const State_cpst);
LOCAL_INLINE void rba_EfxTCCommon_Prv_PCalc_Inl(sint32 X_s32, sint32* P_ps32, sint32 K_s32);
LOCAL_INLINE void rba_EfxTCCommon_Prv_PDCalc_Inl(sint32 X_s32, Efx_StatePD_Type*const State_cpst,
                                                 const Efx_ParamPD_Type* const Param_cpst, sint32 dT_s32);
LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_PDOut_s8_Inl(const Efx_StatePD_Type* const State_cpcst);
LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_PIDOut_s8_Inl(const Efx_StatePID_Type* const State_cpct);
LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_PIOut_s8_Inl(const Efx_StatePI_Type* const State_cpst);
LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_POut_s8_Inl(const sint32* const P_ps32);
LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_PT1Out_s8_Inl(const Efx_StatePT1_Type* const State_cpst);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_CalcTeQ_s32_Inl(sint32 T1rec_s32, sint32 dT_s32)
{
    /* Input of Exp function is scaled with 2^16                      */
    return (Efx_Exp_s32_s32(rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s32_Inl(dT_s32, T1rec_s32, 16)));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_CalcTeQApp_s32_Inl(sint32 T1rec_s32, sint32 dT_s32)
{
    /* Calculation of TeQ = 1 - dT / T1                               */
    /* 1 corresponds to 65536 (because of scaling factor 2^16)        */
    /* dT / T1 is calculated as dT * T1rec                            */
    return (0x10000L - (rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s32_Inl(dT_s32, T1rec_s32, 16)));
}

/*********************************************************************************************************************/

LOCAL_INLINE void rba_EfxTCCommon_Prv_DT1Typ1Calc_Inl(sint32 X_s32, Efx_StateDT1Typ1_Type* const State_cpst,
                                                      sint32 K_s32, sint32 TeQ_s32, sint32 dT_s32)
{
    sint32 tmp_s32;
    /* MISRA RULE 18.4 VIOLATION: A union is used, code has to be re-designed to use no union. */
    Efx_sint64u res_s64u1;
    Efx_sint64u res_s64u2;
    Efx_uint64 temp_u64;


    /* Caclulation Yn = (TeQ * Yn-1) + (Kd / dT) * (1 - TeQ) * (Xn-1 - Xn-2) */
    /* --------------------------------------------------------------------- */

    /* Yn    scaled with 2^16, max range is 32bit                  */
    /* TeQ   scaled with 2^16, max range is 16bit [0; 0xFFFF]      */
    /* Yn-1  scaled with 2^16, max range is 32bit                  */
    /* Kd    scaled with 10^6, max range is 32bit                  */
    /* dT    scaled with 10^6, max range is 32bit                  */
    /* Kd/dt sacled with ----, max range is +/-[0.01;100] 8bits    */
    /* Xn-1  scaled with ----, max range is 32bit                  */
    /* Xn-2  scaled with ----, max range is 32bit                  */


    /* Calculation of (Kd / dT)                                    */
    /* ------------------------                                    */
    /* If Kd is smaller than dT result of division should not be 0 */
    /* Shift with 2^16 is done to fit range for results < 1        */
    /* Result is scaled with 2^16, max range is 8+16bits           */
    /* (A division with 64 bit is not possible cause not provided) */
    tmp_s32 = rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s32_Inl(K_s32, 65536L, dT_s32);

    /* Calculation of (Kd / dT) * (1 - TeQ)                        */
    /* ------------------------------------                        */
    /* Scaling is 2^32, range is 100 * 16bits * 16bits = 40bits    */
    /* Shift up with 2^16 and use high word                        */
    /* Result is scaled with 2^16, used range is 8+16bits          */
    res_s64u1.s64 = (Efx_sint64)tmp_s32 * ((Efx_sint64)EFX_MAXUINT16 - (Efx_sint64)TeQ_s32);
    temp_u64 = (((Efx_uint64)res_s64u1.s64) << 16u);
    res_s64u1.s64 = ((Efx_sint64)temp_u64);

    /* Calculation of (Kd / dT) * (1 - TeQ) * (Xn-1 - Xn-2)        */
    /* ----------------------------------------------------        */
    /* Scaling of high word is 2^16, max range is 8+16bits         */
    /* Difference of X values has no scaling, max range is 32bits  */
    /* Result is scaled with 2^16, max range is 8+16+32bits        */
    res_s64u1.s64 = (Efx_sint64)res_s64u1.s64s.h * ((Efx_sint64)State_cpst->X1 - (Efx_sint64)State_cpst->X2);

    /* Calculation of (TeQ * Yn-1)                                 */
    /* ---------------------------                                 */
    /* Scaling of (TeQ * Yn-1) is 2^16 * 2^16, range is 48bits     */
    /* Shift up with 2^16 and use high word                        */
    /* Result is scaled with 2^16 bits, used range is 32bits       */
    res_s64u2.s64 = (Efx_sint64)TeQ_s32 * (Efx_sint64)State_cpst->Y1;
    temp_u64 = (((Efx_uint64)res_s64u2.s64) << 16u);
    res_s64u2.s64 = (Efx_sint64)temp_u64;

    /* Calculation of (TeQ * Yn-1) + (Kd / ...)                    */
    /* ----------------------------------------                    */
    /* (TeQ * Yn-1) is scaled with 2^16, max range is 32 bits      */
    /* (Kd / dT ...) is scaled with 2^16, max range 56bits         */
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
    State_cpst->X2 = State_cpst->X1;
    State_cpst->X1 = X_s32;
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_DT1Typ1Out_s8_Inl(const Efx_StateDT1Typ1_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpst->Y1) >> 16u);
    return (rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}

/*********************************************************************************************************************/

LOCAL_INLINE void rba_EfxTCCommon_Prv_DT1Typ2Calc_Inl(sint32 X_s32, Efx_StateDT1Typ2_Type* const State_cpst,
                                                      sint32 K_s32, sint32 TeQ_s32, sint32 dT_s32)
{
    sint32 tmp_s32;
    /* MISRA RULE 18.4 VIOLATION: A union is used, code has to be re-designed to use no union. */
    Efx_sint64u res_s64u1;
    Efx_sint64u res_s64u2;
    Efx_uint64 temp_u64;


    /* Caclulation Yn = (TeQ * Yn-1) + (Kd / dT) * (1 - TeQ) * (Xn - Xn-1) */
    /* -------------------------------------------------------------------- */

    /* Yn    scaled with 2^16, max range is 32bit                  */
    /* TeQ   scaled with 2^16, max range is 16bit [0; 0xFFFF]      */
    /* Yn-1  scaled with 2^16, max range is 32bit                  */
    /* Kd    scaled with 10^6, max range is 32bit                  */
    /* dT    scaled with 10^6, max range is 32bit                  */
    /* Kd/dt sacled with ----, max range is +/-[0.01;100] 8bits    */
    /* Xn    scaled with ----, max range is 32bit                  */
    /* Xn-1  scaled with ----, max range is 32bit                  */


    /* Calculation of (Kd / dT)                                    */
    /* ------------------------                                    */
    /* If Kd is smaller than dT result of division should not be 0 */
    /* Shift with 2^16 is done to fit range for results < 1        */
    /* Result is scaled with 2^16, max range is 8+16bits           */
    /* (A division with 64 bit is not possible cause not provided) */
    tmp_s32 = rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s32_Inl(K_s32, 65536L, dT_s32);

    /* Calculation of (Kd / dT) * (1 - TeQ)                        */
    /* ------------------------------------                        */
    /* Scaling is 2^32, range is 100 * 16bits * 16bits = 40bits    */
    /* Shift up with 2^16 and use high word                        */
    /* Result is scaled with 2^16, used range is 8+16bits          */
    res_s64u1.s64 = (Efx_sint64)tmp_s32 * ((Efx_sint64)EFX_MAXUINT16 - (Efx_sint64)TeQ_s32);
    temp_u64 = (((Efx_uint64)res_s64u1.s64) << 16u);
    res_s64u1.s64 = (Efx_sint64)temp_u64;

    /* Calculation of (Kd / dT) * (1 - TeQ) * (Xn - Xn-1)          */
    /* --------------------------------------------------          */
    /* Scaling of high word is 2^16, max range is 8+16bits         */
    /* Difference of X values has no scaling, max range is 32bits  */
    /* Result is scaled with 2^16, max range is 8+16+32bits        */
    res_s64u1.s64 = (Efx_sint64)res_s64u1.s64s.h * ((Efx_sint64)X_s32 - (Efx_sint64)State_cpst->X1);

    /* Calculation of (TeQ * Yn-1)                                 */
    /* ---------------------------                                 */
    /* Scaling of (TeQ * Yn-1) is 2^16 * 2^16, range is 48bits     */
    /* Shift up with 2^16 and use high word                        */
    /* Result is scaled with 2^16 bits, used range is 32bits       */
    res_s64u2.s64 = (Efx_sint64)TeQ_s32 * (Efx_sint64)State_cpst->Y1;
    temp_u64 = (((Efx_uint64)res_s64u2.s64) << 16u);
    res_s64u2.s64 = (Efx_sint64)temp_u64;

    /* Calculation of (TeQ * Yn-1) + (Kd / ...)                    */
    /* ----------------------------------------                    */
    /* (TeQ * Yn-1) is scaled with 2^16, max range is 32 bits      */
    /* (Kd / dT ...) is scaled with 2^16, max range 56bits         */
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

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_DT1Typ2Out_s8_Inl(const Efx_StateDT1Typ2_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpst->Y1) >> 16u);
    return (rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_IOut_s8_Inl(const Efx_StateI_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpst->Y1) >> 16u); 
    return (rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}

/*********************************************************************************************************************/

LOCAL_INLINE void rba_EfxTCCommon_Prv_PCalc_Inl(sint32 X_s32, sint32* P_ps32, sint32 K_s32)
{
    *P_ps32 = rba_MfxTCCommon_Prv_Mul_s32s32_s32_Inl(K_s32, X_s32);
}

/*********************************************************************************************************************/

LOCAL_INLINE void rba_EfxTCCommon_Prv_PDCalc_Inl(sint32 X_s32, Efx_StatePD_Type*const State_cpst,
                                                 const Efx_ParamPD_Type* const Param_cpst, sint32 dT_s32)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, code has to be re-designed to use no union. */
    Efx_sint64u res_s64u;
    sint32  tmp_s32;
    boolean    Limit;
    uint32 temp_u32;
    Efx_uint64 temp_u64;

    /* Calculate Kp * (Xn + (Tv/dT) * (Xn - Xn-1))                */
    /* -------------------------------------------                */

    /* Calculate (Tv/dT)                                          */
    /* -----------------                                          */
    /* Tv is scaled with 2^8 * 10^6, range is [0.01; 100] * dT    */
    /* dT is scaled with 10^6                                     */
    /* dT is always > 0 => no zero divisor                        */
    /* Result is scaled with 2^8                                  */
    /* Max. result of Tv/dT = 100 * 2^8 * 10^6 / 10^6 = 100 * 2^8 */
    tmp_s32 = (sint32)rba_MfxTCCommon_Prv_Div_s32s32_s16_Inl(Param_cpst->Tv_C, dT_s32);

    /* Higher scaling to 2^16 */
    temp_u32 = (((uint32)tmp_s32) << 8u);
    tmp_s32 = (sint32)temp_u32;

    /* Calculate: (Tv/dT) * (Xn - Xn-1)                           */
    /* --------------------------------                           */
    /* Result is smaller than 100 * 2^16 * 2^32 < 2^55            */
    /* Scaling factor is 2^16, 2^55 is maximum data range         */
    res_s64u.s64 = (Efx_sint64)tmp_s32 * (((Efx_sint64) X_s32) - ((Efx_sint64) State_cpst->X1));

    /* Calculate Xn + (Tv/dT) * (Xn - Xn-1)                     
       ------------------------------------                       
       Scaling factor is still 2^16, 2^56 is maximum data range */
    temp_u64 = (((Efx_uint64)X_s32) << 16u);
    res_s64u.s64 += ((Efx_sint64)temp_u64);

    /* Calculate: Kp * [(Xn + (Tv/dT) * (Xn - Xn-1))]             */
    /* ----------------------------------------------             */
    /* Forcast if the result will be > (EFX_MAXSINT16 << 16) or < (EFX_MINSINT16 << 16) */
    /* Calculate only in case of result in the range of [(EFX_MINSINT16 << 16); (EFX_MAXSINT16 << 16] */
    Limit = Efx_Prv_CtrlPID_B_Inl(&(State_cpst->Y1), res_s64u.s64s.h, Param_cpst->K_C, 
                                  EFX_MINS16SHL16, EFX_MAXS16SHL16);

    if (Limit == FALSE)
    {
        res_s64u.s64 *= Param_cpst->K_C;
        /* res_s64u.s64, scaling factor is 2^32 */

        /* Limitation of the result */
        Efx_Prv_CtrlPID_Inl(&(State_cpst->Y1), res_s64u, EFX_MINS16SHL16, EFX_MAXS16SHL16);
    }
    /* reset States: X1 */
    State_cpst->X1 = X_s32;
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_PDOut_s8_Inl(const Efx_StatePD_Type* const State_cpcst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpcst->Y1) >> 16u);
    return (rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_PIDOut_s8_Inl(const Efx_StatePID_Type* const State_cpct)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpct->Y1) >> 16u);
    return (rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_PIOut_s8_Inl(const Efx_StatePI_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpst->Y1) >> 16u);
    return (rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_POut_s8_Inl(const sint32* const P_ps32)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)*P_ps32) >> 16u);
    return (rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_PT1Out_s8_Inl(const Efx_StatePT1_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpst->Y1) >> 16u);
    return (rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}

/*********************************************************************************************************************/


  
/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library common TC specific implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_EfxTCCommon_Controller_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXTCCOMMON_CONTROLLER_INL_H */
#endif
