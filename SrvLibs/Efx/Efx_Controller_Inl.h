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
 * $Class_____:H$
 * $Name______:Efx_Controller_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_CONTROLLER_INL_H
#define EFX_CONTROLLER_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Efx_Prv_CalcTeQ_s32_Inl
 * Efx_Prv_CalcTeQApp_s32_Inl
 * Efx_Prv_CtrlSetLimits_Inl
 * Efx_Prv_DT1Typ1Calc_Inl
 * Efx_Prv_DT1Typ1Out_s16_Inl
 * Efx_Prv_DT1Typ1Out_s8_Inl
 * Efx_Prv_DT1Typ1SetState_Inl
 * Efx_Prv_DT1Typ2Calc_Inl
 * Efx_Prv_DT1Typ2Out_s16_Inl
 * Efx_Prv_DT1Typ2Out_s8_Inl
 * Efx_Prv_DT1Typ2SetState_Inl
 * Efx_Prv_IOut_s16_Inl
 * Efx_Prv_IOut_s8_Inl
 * Efx_Prv_ISetState_Inl
 * Efx_Prv_PCalc_Inl
 * Efx_Prv_PDCalc_Inl
 * Efx_Prv_PDOut_s16_Inl
 * Efx_Prv_PDOut_s8_Inl
 * Efx_Prv_PDSetParam_Inl
 * Efx_Prv_PDSetState_Inl
 * Efx_Prv_PIDOut_s16_Inl
 * Efx_Prv_PIDOut_s8_Inl
 * Efx_Prv_PIDSetParam_Inl
 * Efx_Prv_PIDSetState_Inl
 * Efx_Prv_PIOut_s16_Inl
 * Efx_Prv_PIOut_s8_Inl
 * Efx_Prv_PISetParam_Inl
 * Efx_Prv_PISetState_Inl
 * Efx_Prv_POut_s16_Inl
 * Efx_Prv_POut_s8_Inl
 * Efx_Prv_PSetState_Inl
 * Efx_Prv_PT1Out_s16_Inl
 * Efx_Prv_PT1Out_s8_Inl
 * Efx_Prv_PT1SetState_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint32 Efx_Prv_CalcTeQ_s32_Inl(sint32 T1rec_s32, sint32 dT_s32);
LOCAL_INLINE sint32 Efx_Prv_CalcTeQApp_s32_Inl(sint32 T1rec_s32, sint32 dT_s32);
LOCAL_INLINE void Efx_Prv_CtrlSetLimits_Inl(Efx_Limits_Type* const Limit_cpst, sint32 Min_s32, sint32 Max_s32);
LOCAL_INLINE void Efx_Prv_DT1Typ1Calc_Inl(sint32 X_s32, Efx_StateDT1Typ1_Type* const State_cpst, sint32 K_s32,
                                          sint32 TeQ_s32, sint32 dT_s32);
LOCAL_INLINE sint16 Efx_Prv_DT1Typ1Out_s16_Inl(const Efx_StateDT1Typ1_Type* const State_cpst);
LOCAL_INLINE sint8 Efx_Prv_DT1Typ1Out_s8_Inl(const Efx_StateDT1Typ1_Type* const State_cpst);
LOCAL_INLINE void Efx_Prv_DT1Typ1SetState_Inl(Efx_StateDT1Typ1_Type* const State_cpst, sint32 X1_s32, sint32 X2_s32,
                                          sint16 Y1_s16);
LOCAL_INLINE void Efx_Prv_DT1Typ2Calc_Inl(sint32 X_s32, Efx_StateDT1Typ2_Type* const State_cpst, sint32 K_s32,
                                      sint32 TeQ_s32, sint32 dT_s32);
LOCAL_INLINE sint16 Efx_Prv_DT1Typ2Out_s16_Inl(const Efx_StateDT1Typ2_Type* const State_cpst);
LOCAL_INLINE sint8 Efx_Prv_DT1Typ2Out_s8_Inl(const Efx_StateDT1Typ2_Type* const State_cpst);
LOCAL_INLINE void Efx_Prv_DT1Typ2SetState_Inl(Efx_StateDT1Typ2_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
LOCAL_INLINE sint16 Efx_Prv_IOut_s16_Inl(const Efx_StateI_Type* const State_cpst);
LOCAL_INLINE sint8 Efx_Prv_IOut_s8_Inl(const Efx_StateI_Type* const State_cpst);
LOCAL_INLINE void Efx_Prv_ISetState_Inl(Efx_StateI_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
LOCAL_INLINE void Efx_Prv_PCalc_Inl(sint32 X_s32, sint32* P_ps32, sint32 K_s32);
LOCAL_INLINE void Efx_Prv_PDCalc_Inl(sint32 X_s32, Efx_StatePD_Type*const State_cpst,
                                 const Efx_ParamPD_Type* const Param_cpst, sint32 dT_s32);
LOCAL_INLINE sint16 Efx_Prv_PDOut_s16_Inl(const Efx_StatePD_Type* const State_cpcst);
LOCAL_INLINE sint8 Efx_Prv_PDOut_s8_Inl(const Efx_StatePD_Type* const State_cpcst);
LOCAL_INLINE void Efx_Prv_PDSetParam_Inl(Efx_ParamPD_Type* const Param_cpst, sint32 K_s32, sint32 Tv_s32);
LOCAL_INLINE void Efx_Prv_PDSetState_Inl(Efx_StatePD_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
LOCAL_INLINE sint16 Efx_Prv_PIDOut_s16_Inl(const Efx_StatePID_Type* const State_cpst);
LOCAL_INLINE sint8 Efx_Prv_PIDOut_s8_Inl(const Efx_StatePID_Type* const State_cpct);
LOCAL_INLINE void Efx_Prv_PIDSetParam_Inl(Efx_ParamPID_Type* const Param_cpst, sint32 K_s32, sint32 Tv_s32,
                                      sint32 Tnrec_s32);
LOCAL_INLINE void Efx_Prv_PIDSetState_Inl(Efx_StatePID_Type* const State_cpst, sint32 X1_s32, sint32 X2_s32,
                                      sint16 Y1_s16);
LOCAL_INLINE sint16 Efx_Prv_PIOut_s16_Inl(const Efx_StatePI_Type* const State_cpst);
LOCAL_INLINE sint8 Efx_Prv_PIOut_s8_Inl(const Efx_StatePI_Type* const State_cpst);
LOCAL_INLINE void Efx_Prv_PISetParam_Inl(Efx_ParamPI_Type* const Param_cpst, sint32 K_s32, sint32 Tnrec);
LOCAL_INLINE void Efx_Prv_PISetState_Inl(Efx_StatePI_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
LOCAL_INLINE sint16 Efx_Prv_POut_s16_Inl(const sint32* const P_ps32);
LOCAL_INLINE sint8 Efx_Prv_POut_s8_Inl(const sint32* const P_ps32);
LOCAL_INLINE void Efx_Prv_PSetState_Inl(sint32* P_s32, sint16 Y_s16);
LOCAL_INLINE sint16 Efx_Prv_PT1Out_s16_Inl(const Efx_StatePT1_Type* const State_cpst);
LOCAL_INLINE sint8 Efx_Prv_PT1Out_s8_Inl(const Efx_StatePT1_Type* const State_cpst);
LOCAL_INLINE void Efx_Prv_PT1SetState_Inl(Efx_StatePT1_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);

/* Internal functions */
LOCAL_INLINE void Efx_Prv_PID_fixPart_Inl(Efx_sint64u *const res_s64u, sint32 X0_s32,
                                      Efx_StatePID_Type *const State_cpst,
                                      const Efx_ParamPID_Type *const Param_st, sint32 dT_s32);
LOCAL_INLINE void Efx_Prv_PIDTyp1_Inl(Efx_sint64u *const res_s64u, sint32 X0_s32,
                                  Efx_StatePID_Type *const State_cpst,
                                  const Efx_ParamPID_Type *const Param_st, sint32 dT_s32);
LOCAL_INLINE void Efx_Prv_PIDTyp2_Inl(Efx_sint64u *const res_s64u, sint32 X0_s32,
                                  Efx_StatePID_Type *const State_cpst,
                                  const Efx_ParamPID_Type *const Param_st, sint32 dT_s32);
LOCAL_INLINE boolean Efx_Prv_CtrlPID_B_Inl(sint32 *const Y1_cps32, sint32 tmpH_s32, sint32 Kp_s32,
                                       sint32 Min_s32, sint32 Max_s32);
LOCAL_INLINE void Efx_Prv_CtrlPID_Inl(sint32 *const Y1_cps32, Efx_sint64u res_s64u, sint32 Min_s32, sint32 Max_s32);


/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */


/**
 ***************************************************************************************************
 *
 * Efx_CalcTeQ_s32
 *
 * \brief Calculation of time equivalent TeQ.
 *
 * Calculates time equivalent: TeQ = exp (-dT / T1)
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
 * \param   sint32   T1rec_s32    reciprocal value of T1
 * \param   sint32   dT_s32       sample time dT
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_CalcTeQ_s32_Inl(sint32 T1rec_s32, sint32 dT_s32)
{
    /* Input of Exp function is scaled with 2^16 */
    return (Efx_Exp_s32_s32(Mfx_Prv_MulShRight_s32s32u8_s32_Inl(dT_s32, T1rec_s32, 16)));
}

/**
 **********************************************************************************************************************
 * Efx_CalcTeQApp_s32
 *
 * \brief Calculation of approximation of time equivalent TeQ.
 *
 * Calculates approximation of time equivalent: TeQ = 1 - dT / T1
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
 * \param   sint32   T1rec_s32    reciprocal value of T1
 * \param   sint32   dT_s32       sample time dT
 * \return  sint32                calculated approximated time equivalent
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_CalcTeQApp_s32_Inl(sint32 T1rec_s32, sint32 dT_s32)
{
    /* Calculation of TeQ = 1 - dT / T1                               
     1 corresponds to 65536 (because of scaling factor 2^16)        
     The dT / T1 is calculated as dT * T1rec */
    return (0x10000L - (Mfx_Prv_MulShRight_s32s32u8_s32_Inl(dT_s32, T1rec_s32, 16)));
}


/*
 **********************************************************************************************************************
 * Efx_CtrlSetLimit
 *
 * \brief Sets the Limits vor the Limited Controllers
 *
 * Checks if a given minimum is not smaller than EFX_MINSINT16
 * If the minimum is smaller than EFX_MINSINT16, the sclaled mimimum is set to (EFX_MINSINT16 << 16)
 * otherwise it is set to (minimum << 16)
 * Checks if a given maximum is not greater than EFX_MAXSINT16
 * If the m aximum is greater than EFX_MAXSINT16, the sclaled maximum is set to (EFX_MAXSINT16 << 16)
 * otherwise it is set to (maximum << 16)
 *
 * Equations:
 * Min_s32->Min_C = (MAX(minimum, EFX_MINSINT16)<<16)
 * Min_s32->Max_C = (MIN(maximum, EFX_MAXSINT16)<<16)
 *
 * \param   Efx_Limits_Type* const Limit_cpst  const pointer to the structure holding the scaled  min and max
 * \param   sint32                 Min_s32     unscaled minimum
 * \param   sint32                 Max_s32     unscaled maximum
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_CtrlSetLimits_Inl(Efx_Limits_Type* const Limit_cpst, sint32 Min_s32, sint32 Max_s32)
{
    uint32 temp_u32;
    if(Min_s32 >= EFX_MINSINT16)
    {
        temp_u32 = ((uint32)Min_s32 << 16u );
        Limit_cpst->Min_C = ((sint32)temp_u32);
    }
    else
    {
        Limit_cpst->Min_C = EFX_MINS16SHL16;
    }

    if(Max_s32 <= EFX_MAXSINT16)
    {
        temp_u32 = ((uint32)Max_s32 << 16u );
        Limit_cpst->Max_C = ((sint32)temp_u32);
    }
    else
    {
        Limit_cpst->Max_C = EFX_MAXS16SHL16;
    }
}

/**
 **********************************************************************************************************************
 * Efx_DT1Typ1Calc
 *
 * \brief Calculation service of DT1 Typ1 controller.
 *
 * Calculates the new internal state of DT1 controller
 * Yn = exp(- dT/T1) * Yn-1 + Kd * (1 - exp (-dT/T1)) * ((Xn-1 - Xn-2) / dT)
 * exp(- dT/T1) is the time equivalent TeQ
 * Yn = TeQ * Yn-1 + (Kd / dT) * (1 - TeQ) * (Xn-1 - Xn-2)
 *
 * The states Xn-1, Xn-2 and Yn-1 have an arbitrary physical unit.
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
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = Xn-1
 * Past calculation the old Xn-1 value is replaced by the current input value Xn.
 *
 * The state Xn-2
 * describes the input value, two time steps before the current time.
 * State_cpst->X2 holds Xn-2, unscaled: *State_cpst->X2 = Xn-2
 * Past calculation the old Xn-2 value is replaced by the value Xn-1.
 *
 * The parameter Kd
 * physical unit [s] describes the proportional factor, related to  the derived input
 * Kd has same quantization as dT and is scaled with 1000000
 *
 * The parameter TeQ
 * represents the time equivalent which is calculated from exp(-dT/T1)
 * With current implementation of expotential function follwing remarks are used for implementation:
 * Current return range of exp function is: e^-x quantized by 2^16 ( [1 .. 0.018316] = [e^0 .. e^-4] = [65536 .. 1200]
 * That means that TeQ is given as 32 bit value, but only 16 bits are currently used.
 * If expotential function is changed in an further step, calculation of PT1 controller must be adapted.
 *
 * The parameter dT,
 * physical unit [s] describes the sample time
 * dT is hold by the variable dT_s32.
 * dT is given by a scaled varriable with the scaling factor 1000000
 *
 * \param   sint32                        X_s32        current input value Xn
 * \param   Efx_StateDT1Typ1_Type* const  State_cpst   constant pointer to state structure
 * \param   sint32                        K_s32        Parameter for Kp (amplificatoin of input state)
 * \param   sint32                        TeQ_s32      Time equivalent (result of exp(-dt/T1)
 * \param   sint32                        dT_s32       sampling time dT
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_DT1Typ1Calc_Inl(sint32 X_s32, Efx_StateDT1Typ1_Type* const State_cpst, sint32 K_s32,
                                      sint32 TeQ_s32, sint32 dT_s32)
{
    sint32 tmp_s32;
    /* MISRA RULE 18.4 VIOLATION: A union is used, code has to be re-designed to use no union. */
    Efx_sint64u res_s64u1;
    Efx_sint64u res_s64u2;
    Efx_uint64 temp_u64;


    /* Caclulation Yn = (TeQ * Yn-1) + (Kd / dT) * (1 - TeQ) * (Xn-1 - Xn-2) 
     --------------------------------------------------------------------- 

     Yn    scaled with 2^16, max range is 32bit                  
     TeQ   scaled with 2^16, max range is 16bit [0; 0xFFFF]      
     Yn-1  scaled with 2^16, max range is 32bit                  
     Kd    scaled with 10^6, max range is 32bit                  
     dT    scaled with 10^6, max range is 32bit                  
     Kd/dt sacled with ----, max range is +/-[0.01;100] 8bits    
     Xn-1  scaled with ----, max range is 32bit                  
     Xn-2  scaled with ----, max range is 32bit                  
     Calculation of (Kd / dT)                                    
     ------------------------                                    
     If Kd is smaller than dT result of division should not be 0 
     Shift with 2^16 is done to fit range for results < 1        
     Result is scaled with 2^16, max range is 8+16bits           
     (A division with 64 bit is not possible cause not provided) */
    tmp_s32 = Mfx_Prv_MulDiv_s32s32s32_s32_Inl(K_s32, 65536L, dT_s32);

    /* Calculation of (Kd / dT) * (1 - TeQ)                        
     ------------------------------------                        
     Scaling is 2^32, range is 100 * 16bits * 16bits = 40bits    
     Shift up with 2^16 and use high word                        
     Result is scaled with 2^16, used range is 8+16bits */
    res_s64u1.s64 = (Efx_sint64)tmp_s32 * ((Efx_sint64)EFX_MAXUINT16 - (Efx_sint64)TeQ_s32);
    temp_u64 = (((Efx_uint64)res_s64u1.s64) << 16u);
    res_s64u1.s64 = ((Efx_sint64)temp_u64);

    /* Calculation of (Kd / dT) * (1 - TeQ) * (Xn-1 - Xn-2)        
     ----------------------------------------------------        
     Scaling of high word is 2^16, max range is 8+16bits         
     Difference of X values has no scaling, max range is 32bits  
     Result is scaled with 2^16, max range is 8+16+32bits */
    res_s64u1.s64 = (Efx_sint64)res_s64u1.s64s.h * ((Efx_sint64)State_cpst->X1 - (Efx_sint64)State_cpst->X2);

    /* Calculation of (TeQ * Yn-1)                                 
      ---------------------------                                 
      Scaling of (TeQ * Yn-1) is 2^16 * 2^16, range is 48bits     
      Shift up with 2^16 and use high word                        
      Result is scaled with 2^16 bits, used range is 32bits */
    res_s64u2.s64 = (Efx_sint64)TeQ_s32 * (Efx_sint64)State_cpst->Y1;
    temp_u64 = (((Efx_uint64)res_s64u2.s64) << 16u);
    res_s64u2.s64 = (Efx_sint64)temp_u64;

    /* Calculation of (TeQ * Yn-1) + (Kd / ...)                    
      ----------------------------------------                    
      (TeQ * Yn-1) is scaled with 2^16, max range is 32 bits      
      (Kd / dT ...) is scaled with 2^16, max range 56bits         
      Result is scaled with 2^16 */
    res_s64u1.s64 += (Efx_sint64)res_s64u2.s64s.h;

    /* Check for over/underflow of final result */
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

    /* Save new X value for next calculation */
    State_cpst->X2 = State_cpst->X1;
    State_cpst->X1 = X_s32;
}


/**
 **********************************************************************************************************************
 * Efx_DT1Typ1Out_s16
 *
 * \brief Gets the 16 bit result of a DT1Typ1 controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT16, MAXSINT16].
 *
 * \param   const Efx_StateDT1Typ1_Type* const  State_cpst   constant pointer to state structure
 * \return  sint16                                           unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_DT1Typ1Out_s16_Inl(const Efx_StateDT1Typ1_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) State_cpst->Y1) >> 16u);
    return ((sint16)temp_u32);
}


/**
 **********************************************************************************************************************
 * Efx_DT1Typ1Out_s8
 *
 * \brief Gets the 8 bit result of a DT1Typ1 controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT8, MAXSINT8].
 *
 * \param   const Efx_StateDT1Typ1_Type* const  State_cpst   constant pointer to state structure
 * \return  sint8                                            unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_DT1Typ1Out_s8_Inl(const Efx_StateDT1Typ1_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpst->Y1) >> 16u);
    return (Efx_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}


/**
 **********************************************************************************************************************
 * Efx_DT1Typ1SetState
 *
 * \brief Initialises the state structure of a DT1 Type 1 controller.
 *
 * The states Xn-2, Xn-1 and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn-2, Xn-1 and Yn-1.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Y1_s16.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = X1_s32
 *
 * The state Xn-2
 * describes the input value, twoe time steps before the current time.
 * State_cpst->X2 holds Xn-1, unscaled: *State_cpst->X2 = X2_s32
 *
 * \param   Efx_StateDT1Typ1_Type* const  State_cpst  constant pointer to state structure
 * \param   sint32                        X1_s32      input value Xn-1, unscaled, two time step before current time
 * \param   sint32                        X2_s32      input value Xn-2, unscaled, one time step before current time
 * \param   sint16                        Y1_s16      input value Yn-1 unscaled, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_DT1Typ1SetState_Inl(Efx_StateDT1Typ1_Type* const State_cpst, sint32 X1_s32, sint32 X2_s32,
                                          sint16 Y1_s16)
{
    uint32 temp_u32;
    State_cpst->X2 = X2_s32;
    State_cpst->X1 = X1_s32;
    temp_u32 = (((uint32)Y1_s16) << 16u);
    State_cpst->Y1 = (sint32)temp_u32;
}


/**
 **********************************************************************************************************************
 * Efx_DT1Typ2Calc
 *
 * \brief Calculation service of DT1 Typ2 controller.
 *
 * Calculates the new internal state of DT1 controller
 * Yn = exp(- dT/T1) * Yn-1 + Kd * (1 - exp (-dT/T1)) * ((Xn - Xn-1) / dT)
 * exp(- dT/T1) is the time equivalent TeQ
 * Yn = TeQ * Yn-1 + Kd * (1 - TeQ) * ((Xn - Xn-1) / dT)
 *
 * The states Xn-1 and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn-1 and Yn-1.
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
 * describes the current input value and is hold by the parameter X0_s32.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = Xn-1
 * Past calculation the old Xn-1 value is replaced by the current input value Xn.
 *
 * The parameter Kd
 * physical unit [s] describes the proportional factor, related to the derived input
 * Kd has same quantization as dT and is scaled with 1000000
 * Kd will be divided by dT

 * Kd is in the range of = [-100; 100] * 2^16
 * Kd is a sint32 bit variable, but only first 23 bits (16 for scaling, 7 for range) and signed bit is used.
 *
 * The parameter TeQ
 * represents the time equivalent which is calculated from exp(-dT/T1)
 * With current implementation of expotential function follwing remarks are used for implementation:
 * Current return range of exp function is: e^-x quantized by 2^16 ( [1 .. 0.018316] = [e^0 .. e^-4] = [65536 .. 1200]
 * That means that TeQ is given as 32 bit value, but only 16 bits are currently used.
 * If expotential function is changed in an further step, calculation of PT1 controller must be adapted.
 *
 * The parameter dT,
 * physical unit [s] describes the sample time
 * dT is hold by the variable dT_s32.
 * dT is given by a scaled varriable with the scaling factor 1000000
 *
 * \param   sint32                        X_s32        current input value Xn
 * \param   Efx_StateDT1Typ2_Type* const  State_cpst   constant pointer to state structure
 * \param   sint32                        K_s32        Parameter for Kp (amplificatoin of input state)
 * \param   sint32                        TeQ_s32      Time equivalent (result of exp(-dt/T1)
 * \param   sint32                        dT_s32       sampling time dT
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_DT1Typ2Calc_Inl(sint32 X_s32, Efx_StateDT1Typ2_Type* const State_cpst, sint32 K_s32,
                                      sint32 TeQ_s32, sint32 dT_s32)
{
    sint32 tmp_s32;
    /* MISRA RULE 18.4 VIOLATION: A union is used, code has to be re-designed to use no union. */
    Efx_sint64u res_s64u1;
    Efx_sint64u res_s64u2;
    Efx_uint64 temp_u64;


    /* Caclulation Yn = (TeQ * Yn-1) + (Kd / dT) * (1 - TeQ) * (Xn - Xn-1) 
       -------------------------------------------------------------------- 
       Yn    scaled with 2^16, max range is 32bit                  
       TeQ   scaled with 2^16, max range is 16bit [0; 0xFFFF]      
       Yn-1  scaled with 2^16, max range is 32bit                  
       Kd    scaled with 10^6, max range is 32bit                  
       dT    scaled with 10^6, max range is 32bit                  
       Kd/dt sacled with ----, max range is +/-[0.01;100] 8bits    
       Xn    scaled with ----, max range is 32bit                  
       Xn-1  scaled with ----, max range is 32bit                  
       Calculation of (Kd / dT)                                    
       ------------------------                                    
       If Kd is smaller than dT result of division should not be 0 
       Shift with 2^16 is done to fit range for results < 1        
       Result is scaled with 2^16, max range is 8+16bits           
       (A division with 64 bit is not possible cause not provided) */
    tmp_s32 = Mfx_Prv_MulDiv_s32s32s32_s32_Inl(K_s32, 65536L, dT_s32);

    /* Calculation of (Kd / dT) * (1 - TeQ)                        
       ------------------------------------                        
       Scaling is 2^32, range is 100 * 16bits * 16bits = 40bits    
       Shift up with 2^16 and use high word                        
       Result is scaled with 2^16, used range is 8+16bits */
    res_s64u1.s64 = (Efx_sint64)tmp_s32 * ((Efx_sint64)EFX_MAXUINT16 - (Efx_sint64)TeQ_s32);
    temp_u64 = (((Efx_uint64)res_s64u1.s64) << 16u);
    res_s64u1.s64 = (Efx_sint64)temp_u64;

    /* Calculation of (Kd / dT) * (1 - TeQ) * (Xn - Xn-1)          
       --------------------------------------------------          
       Scaling of high word is 2^16, max range is 8+16bits         
       Difference of X values has no scaling, max range is 32bits  
       Result is scaled with 2^16, max range is 8+16+32bits */
    res_s64u1.s64 = (Efx_sint64)res_s64u1.s64s.h * ((Efx_sint64)X_s32 - (Efx_sint64)State_cpst->X1);

    /* Calculation of (TeQ * Yn-1)                                 
       ---------------------------                                 
       Scaling of (TeQ * Yn-1) is 2^16 * 2^16, range is 48bits     
       Shift up with 2^16 and use high word                        
       Result is scaled with 2^16 bits, used range is 32bits */
    res_s64u2.s64 = (Efx_sint64)TeQ_s32 * (Efx_sint64)State_cpst->Y1;
    temp_u64 = (((Efx_uint64)res_s64u2.s64) << 16u);
    res_s64u2.s64 = (Efx_sint64)temp_u64;

    /* Calculation of (TeQ * Yn-1) + (Kd / ...)                    
      ----------------------------------------                    
      (TeQ * Yn-1) is scaled with 2^16, max range is 32 bits      
      (Kd / dT ...) is scaled with 2^16, max range 56bits         
      Result is scaled with 2^16 */
    res_s64u1.s64 += (Efx_sint64)res_s64u2.s64s.h;

    /* Check for over/underflow of final result */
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

    /* Save new X value for next calculation */
    State_cpst->X1 = X_s32;
}


/**
 **********************************************************************************************************************
 * Efx_DT1Typ2Out_s16
 *
 * \brief Gets the 16 bit result of a DT1Typ2 controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT16, MAXSINT16].
 *
 * \param   const Efx_StateDT1Typ2_Type* const  State_cpst   constant pointer to state structure
 * \return  sint16                                           unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_DT1Typ2Out_s16_Inl(const Efx_StateDT1Typ2_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) State_cpst->Y1) >> 16u);
    return ((sint16)temp_u32);
}


/**
 **********************************************************************************************************************
 * Efx_DT1Typ2Out_s8
 *
 * \brief Gets the 8 bit result of a DT1Typ2 controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT8, MAXSINT8].
 *
 * \param   const Efx_StateDT1Typ2_Type* const  State_cpst   constant pointer to state structure
 * \return  sint8                                            unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_DT1Typ2Out_s8_Inl(const Efx_StateDT1Typ2_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpst->Y1) >> 16u);
    return (Efx_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}


/**
 **********************************************************************************************************************
 * Efx_DT1Typ2SetState
 *
 * \brief Initialises the state structure of a PT1 controller.
 *
 * The states Xn-1 and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn-1 and Yn-1.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Y1_s16.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = X1_s32
 *
 * \param   Efx_StateDT1Typ2_Type* const  State_cpst  constant pointer to state structure
 * \param   sint32                        X1_s32      input value Xn-1, unscaled, one time step before current time
 * \param   sint16                        Y1_s16      input value Yn-1, unscaled, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_DT1Typ2SetState_Inl(Efx_StateDT1Typ2_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16)
{
    uint32 temp_u32;
    State_cpst->X1 = X1_s32;
    temp_u32 = (((uint32)Y1_s16) << 16u);
    State_cpst->Y1 = (sint32)temp_u32 ;
}


/**
 **********************************************************************************************************************
 * Efx_IOut_s16
 *
 * \brief Gets the 16 bit result of an I controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [EFX_MINSINT16, EFX_MAXSINT16].
 *
 * \param   Efx_StateI_Type *const  State_cpst   constant pointer to state structure
 * \return  sint16                               unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_IOut_s16_Inl(const Efx_StateI_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) State_cpst->Y1) >> 16u);
    return ((sint16)temp_u32);
}


/**
 **********************************************************************************************************************
 * Efx_IOut_s8
 *
 * \brief Gets the 8 bit result of an I controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [EFX_MINSINT8, EFX_MAXSINT8].
 *
 * \param   Efx_StateI_Type *const  State_cpst   constant pointer to state structure
 * \return  sint8                                unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_IOut_s8_Inl(const Efx_StateI_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpst->Y1) >> 16u);   
    return (Efx_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}


/**
 **********************************************************************************************************************
 * Efx_ISetState
 *
 * \brief Initialises the state structure of an I controller.
 *
 * The states Xn-1 and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn-1 and Yn-1.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Yn-1.
 * Thus, the input parametere Y1_s16 is scaled by a left shift of 16 bits.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = Xn-1
 *
 *
 * \param   Efx_StateI_Type *const  State_cpst   constant pointer to state structure
 * \param   sint32                  X1_s32       input value Xn-1, unscaled, one time step before current time
 * \param   sint16                  Y1_s16       input value Yn-1 unscaled, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_ISetState_Inl(Efx_StateI_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) Y1_s16) << 16u);   
    State_cpst->Y1 = (sint32)temp_u32;
    State_cpst->X1 = X1_s32;
}


/**
 **********************************************************************************************************************
 * Efx_PDCalc
 *
 * \brief Calculation service of a PD controller.
 *
 * Calculates the new internal state of PD controller
 * Yn = Kp * ((1 + Tv / dT) * Xn - (Tv / dT) * Xn-1)
 *
 * The rearranged equation used in the implementation becomes to:
 * Yn = Kp * (Xn + (Tv/dT) * (Xn - Xn-1))
 *
 * The states Xn and Xn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn, Xn-1, Xn-2, Yn and Yn-1.
 *
 * The state Yn,
 * Yn describes the current output value
 *
 * The state Xn,
 * X0 describes the current input value
 *
 * The state Xn-1,
 * Xn-1 describes the input value, one time step before the current time
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = Xn-1
 * Past calculation the old Xn-1 value is replaced by the current input value Xn.
 *
 * The parameter Kp,
 * physical unit [s] describes the amplification of of input state.
 * Kp is hold by a parameter structure of type Efx_ParamPID, component Efx_ParamPID->K_C.
 * Kp is given as a scaled variable named Param_cpcst->K_C with the scaling factor: 2^16:
 * Kp = 1,  Input: Param_cpcst->K_C = 2^16.
 *
 * The parameter Tv,
 * physical unit [s] describes the rate time
 * Tv is stored in the parameter structure of type ParamPD.
 * Tv is given by a scaled varriable with the scaling factor 2^8 * 1000000
 * Example: Tv = 10ms, Input value ParamPD->Tv_s32 = 2^8 * 10.000    = 2560.000    < EFX_MAXSINT32 = 4.294.967.295,
 *          Tv = 1s,   Input value ParamPD->Tv_s32 = 2^8 * 1.000.000 = 256.000.000 < EFX_MAXSINT32 = 4.294.967.295.
 * Rationale for the scaling factor
 * Scaling factor 2^16:
 * Tv is approximative = [0,01, 100] dT
 * Tv = 10ms, Input value ParamPD->Tv_s32 = 2^16 * 10.000    = 65.5360.000    < EFX_MAXSINT32 = 4.294.967.295,
 * Tv = 1s,   Input value ParamPD->Tv_s32 = 2^16 * 1.000.000 = 65.536.000.000 > EFX_MAXSINT32 = 4.294.967.295.
 * Consequence: Scaling factor 2^16 is to large
 *
 * The parameter dT,
 * physical unit [s] describes the sample time
 * dT is given by a scaled varriable with the scaling factor 1000000
 * Example: dT = 10ms, Input value dT_s32 = 10.000,
 *          dT = 1s,   Input value dT_s32 = 1.000.000
 * NOTE: dT > 0, otherwise, there is a zero divisor!
 *
 * \param         sint32                   X_s32       Current input value Xn
 * \param         Efx_StatePD_Type *const  State_cpst  Pointer to state structure
 * \param   const Efx_ParamPD_Type *const  Param_cpcst Pointer to parameter structure
 * \param         sint32                   dT_s32      Sample time
 * \return        void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PDCalc_Inl(sint32 X_s32, Efx_StatePD_Type*const State_cpst,
                                 const Efx_ParamPD_Type* const Param_cpst, sint32 dT_s32)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, code has to be re-designed to use no union. */
    Efx_sint64u res_s64u;
    sint32  tmp_s32;
    boolean    Limit;
    uint32 temp_u32;
    Efx_uint64 temp_u64;

    /* Calculate Kp * (Xn + (Tv/dT) * (Xn - Xn-1))                
       -------------------------------------------                
      
       Calculate (Tv/dT)                                          
       -----------------                                          
       Tv is scaled with 2^8 * 10^6, range is [0.01; 100] * dT    
       dT is scaled with 10^6                                     
       dT is always > 0 => no zero divisor                        
       Result is scaled with 2^8                                  
       Max. result of Tv/dT = 100 * 2^8 * 10^6 / 10^6 = 100 * 2^8 */
    tmp_s32 = (sint32)Mfx_Prv_Div_s32s32_s16_Inl(Param_cpst->Tv_C, dT_s32);

    /* Higher scaling to 2^16 */
    temp_u32 = (((uint32)tmp_s32) << 8u);
    tmp_s32 = (sint32)temp_u32;

    /* Calculate: (Tv/dT) * (Xn - Xn-1)                           
       --------------------------------                           
       Result is smaller than 100 * 2^16 * 2^32 < 2^55            
       Scaling factor is 2^16, 2^55 is maximum data range */
    res_s64u.s64 = (Efx_sint64)tmp_s32 * (((Efx_sint64) X_s32) - ((Efx_sint64)State_cpst->X1));

    /* Calculate Xn + (Tv/dT) * (Xn - Xn-1)                     
       ------------------------------------                       
       Scaling factor is still 2^16, 2^56 is maximum data range */
    temp_u64 = (((Efx_uint64)X_s32) << 16u);
    res_s64u.s64 += ((Efx_sint64)temp_u64);

    /* Calculate: Kp * [(Xn + (Tv/dT) * (Xn - Xn-1))]             
       ----------------------------------------------             
       Forcast if the result will be > (EFX_MAXSINT16 << 16) or < (EFX_MINSINT16 << 16) 
       Calculate only in case of result in the range of [(EFX_MINSINT16 << 16); (EFX_MAXSINT16 << 16] */
    Limit = Efx_Prv_CtrlPID_B_Inl(&(State_cpst->Y1), res_s64u.s64s.h, Param_cpst->K_C,
                                  EFX_MINS16SHL16, EFX_MAXS16SHL16);

    if (Limit == FALSE)
    {
        res_s64u.s64 *= Param_cpst->K_C;

        /* Res_s64u.s64, scaling factor is 2^32 
           Limitation of the result */
        Efx_Prv_CtrlPID_Inl(&(State_cpst->Y1), res_s64u, EFX_MINS16SHL16, EFX_MAXS16SHL16);
    }

    /* Reset States: X1 */
    State_cpst->X1 = X_s32;
}


/**
 **********************************************************************************************************************
 * Calculation service of P controller.
 *
 * Calculates the new internal state of a P controller by:
 * Yn = Kp * Xn
 *
 * \param   sint32         X_s32       Input value Xn, unscaled
 * \param   sint32  *const P_s32       Pointer to state structure
 * \param   real32         K_s32       Value for Kp, scaled by 2^16
 *                                     Example:  Kp = 0,01, Input: 0,01 * 2^16
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PCalc_Inl(sint32 X_s32, sint32* P_ps32, sint32 K_s32)
{
    *P_ps32 = Mfx_Prv_Mul_s32s32_s32_Inl(K_s32, X_s32);
}

/**
 **********************************************************************************************************************
 * Efx_PDOut_s16
 *
 * \brief Gets the 16 bit result of a PD controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [EFX_MINSINT16, EFX_MAXSINT16].
 *
 * \param   Efx_StatePD_Type *const  State_cpst    constant pointer to state structure
 * \return  sint16                                 unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_PDOut_s16_Inl(const Efx_StatePD_Type* const State_cpcst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) State_cpcst->Y1) >> 16u);
    return ((sint16)temp_u32);
}


/**
 **********************************************************************************************************************
 * Efx_PDOut_s8
 *
 * \brief Gets the 8 bit result of a PT1 controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [EFX_MINSINT8, EFX_MAXSINT8].
 *
 * \param   Efx_StatePD_Type *const   State_cpst   constant pointer to state structure
 * \return  sint8                                  unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_PDOut_s8_Inl(const Efx_StatePD_Type* const State_cpcst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpcst->Y1) >> 16u);
    return (Efx_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}


/**
 **********************************************************************************************************************
 * Efx_PDSetParam
 *
 * \brief Initialises the param structure of a PD controller.
 *
 * The parameter Kp,
 * physical unit [s] describes the amplification of of input state.
 * Kp is hold by a parameter structure, component Efx_ParamPD->Kp_C.
 * Kp has to be givem as a scaled variable named Param_st->Kp_C with the scaling factor: 2^16:
 * Kp is in the range of = [-100; 100] * 2^16
 * Example: For Kp = 1 the input has to be Param_st->Kp_C = 2^16 * 1.
 *
 * The parameter Tv,
 * physical unit [s] describes the rate time
 * Tv is hold by a parameter structure, component Efx_ParamPD->Tv_C.
 * Tv is in the range of = [0,01; 100] * dT,  with respect to [Tv_min, Tv_max]
 * The scaling factor is 2^8 *  1.000.000 or 2^8 * Tv in us per bit.
 * Example: For Tv = 2us, the input has to be ParamPD->Tv_s32 = 2 * 2^8 = 2^9
 *
 * \param   Efx_ParamPD_Type *const  Param_cpst   constant pointer to param structure
 * \param   sint32                   K_s32        scaled input for the proportional amplification factor
 * \param   sint32                   Tv_s32       scaled input for the time rate
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PDSetParam_Inl(Efx_ParamPD_Type* const Param_cpst, sint32 K_s32, sint32 Tv_s32)
{
    Param_cpst->K_C  = Mfx_Prv_Limit_s32_Inl(K_s32, (sint32)EFX_MINS8SHL16, (sint32)EFX_MAXS8SHL16);
    Param_cpst->Tv_C = Tv_s32;
}


/**
 **********************************************************************************************************************
 * Efx_PDSetState
 *
 * \brief Initialises the state structure of a PD controller.
 *
 * The states Xn-1 and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn-1 and Yn-1.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Yn-1.
 * Thus, the input parametere Y1_s16 is scaled by a left shift of 16 bits.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = Xn-1
 *
 *
 * \param   Efx_StatePT1_t *const  State_cpst   constant pointer to state structure
 * \param   sint32                 X1_s32       input value Xn-1, unscaled, one time step before current time
 * \param   sint16                 Y1_s16       input value Yn-1 unscaled, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PDSetState_Inl(Efx_StatePD_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16)
{
    uint32 temp_u32;
    State_cpst->X1 = X1_s32;
    temp_u32 = (((uint32) Y1_s16) << 16u);   
    State_cpst->Y1 = (sint32)temp_u32 ;
}


/**
 **********************************************************************************************************************
 * Efx_PIDOut_s16
 *
 * \brief Gets the 16 bit result of a PID, either Type 1 or Type 2, controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [EFX_MINSINT16, EFX_MAXSINT16].
 *
 * \param   Efx_StatePID_Type *const  State_cpst   constant pointer to state structure
 * \return  sint16                                 unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_PIDOut_s16_Inl(const Efx_StatePID_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) State_cpst->Y1) >> 16u);
    return ((sint16)temp_u32);
}


/**
 **********************************************************************************************************************
 * Efx_PIDOut_s8
 *
 * \brief Gets the 8 bit result of a PID, either Type 1 or Type 2, controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [EFX_MINSINT8, EFX_MAXSINT8].
 *
 * \param   Efx_StatePID_Type *const   State_cpst   constant pointer to state structure
 * \return  sint8                                   unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_PIDOut_s8_Inl(const Efx_StatePID_Type* const State_cpct)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpct->Y1) >> 16u);
    return (Efx_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}


/**
 **********************************************************************************************************************
 * Efx_PIDSetParam
 *
 * \brief Initialises the param structure of a PD controller.
 *
 * The parameter Kp,
 * physical unit [s] describes the amplification of of input state.
 * Kp is hold by a parameter structure, component Efx_ParamPID->Kp_C.
 * Kp has to be givem as a scaled variable named Param_st->Kp_C with the scaling factor: 2^16:
 * Kp is in the range of = [-100; 100] * 2^16
 * Example: For Kp = 1 the input has to be Param_sts->Kp_C = 2^16 * 1.
 *
 * The parameter Tn,
 * physical unit [s] describes the delay time.
 * Tn is hold by a parameter structure, component Efx_ParamPID->Tn_C.
 * Tn is in the range of  [0,01; 100] * dT, with respect to [Tn_min, Tn_max]
 * Tn is given by a reciprocal value to avoid a divison in the implementation.
 * Tn is additionally scaled by the factor 2^32.
 * Tn is and all together given by the equation: 2^32 / (1000000 * Tn) = 2^32 / Tn in us per bit.
 * Example: For Tn = 2us, the input has to be ParamPID->Tn_C = 2^32 / 2 = 2^31
 * Tn = 1s,  Input value ParamPID->Tv_s32 = 2^32 / 1.000.000 = 4.294
 *
 * The parameter Tv,
 * physical unit [s] describes the rate time
 * Tv is hold by a parameter structure, component Efx_ParamPID->Tv_C.
 * Tv is in the range of = [0,01; 100] * dT, with respect to [Tv_min, Tv_max]
 * The scaling factor is 2^8 *  1.000.000 or 2^8 * Tv in us per bit.
 * Example: For Tv = 2us, the input has to be ParamPID->Tv_s32 = 2 * 2^8 = 2^9
 *
 * \param   Efx_ParamPID_Type *const  Param_cpst   constant pointer to param structure
 * \param   sint32                    K_s32        scaled input for the proportional amplification factor
 * \param   sint32                    Tv_s32       scaled input for the time rate
 * \param   sint32                    Tnrec        scaled input for the delay time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PIDSetParam_Inl(Efx_ParamPID_Type* const Param_cpst, sint32 K_s32, sint32 Tv_s32,
                                      sint32 Tnrec_s32)
{
    Param_cpst->K_C     = Mfx_Prv_Limit_s32_Inl(K_s32, (sint32)EFX_MINS8SHL16, (sint32)EFX_MAXS8SHL16);
    Param_cpst->Tv_C    = Tv_s32;
    Param_cpst->Tnrec_C = Tnrec_s32;
}


/**
 **********************************************************************************************************************
 * Efx_PIDSetState
 *
 * \brief Initialises the state structure of a PID, either Type 1 or Type 2, controller.
 *
 * The states Xn-2, Xn-1 and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn-2, Xn-1 and Yn-1.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Y1_s16.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = X1_s32
 *
 * The state Xn-2
 * describes the input value, twoe time steps before the current time.
 * State_cpst->X2 holds Xn-1, unscaled: *State_cpst->X2 = X2_s32
 *
 * \param   Efx_StateDT1Typ1_t *const  State_cpst   constant pointer to state structure
 * \param   sint32                     X2_s32       input value Xn-2, unscaled, two time step before current time
 * \param   sint32                     X1_s32       input value Xn-1, unscaled, one time step before current time
 * \param   sint16                     Y1_s16       input value Yn-1 unscaled, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PIDSetState_Inl(Efx_StatePID_Type* const State_cpst, sint32 X1_s32, sint32 X2_s32,
                                          sint16 Y1_s16)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) Y1_s16) << 16u);
    State_cpst->X1 = X1_s32;
    State_cpst->X2 = X2_s32;
    State_cpst->Y1 = (sint32)temp_u32;
}


/**
 **********************************************************************************************************************
 * Efx_PIOut_s16
 *
 * \brief Gets the 16 bit result of a PI, either Type 1 or Type 2, controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [EFX_MINSINT16, EFX_MAXSINT16].
 *
 * \param   Efx_StatePI_Type *const   State_cpst   constant pointer to state structure
 * \return  sint16                                 unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_PIOut_s16_Inl(const Efx_StatePI_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) State_cpst->Y1) >> 16u);
    return ((sint16)temp_u32);
}


/**
 **********************************************************************************************************************
 * Efx_PIOut_s8
 *
 * \brief Gets the 8 bit result of a PI, either Type 1 or Type 2, controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [EFX_MINSINT8, EFX_MAXSINT8].
 *
 * \param   Efx_StatePT1_t *const    State_cpst   constant pointer to state structure
 * \return  sint8                                 unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_PIOut_s8_Inl(const Efx_StatePI_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpst->Y1) >> 16u);
    return (Efx_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}


/**
 **********************************************************************************************************************
 * Efx_PISetParam
 *
 * \brief Initialises the param structure of a PI, either Type 1 or Type 2, controller.
 *
 * The parameter Kp,
 * physical unit [s] describes the amplification of of input state.
 * Kp is hold by a parameter structure, component Efx_ParamPD->Kp_C.
 * Kp has to be givem as a scaled variable named Param_st->Kp_C with the scaling factor: 2^16:
 * Kp is in the range of = [-100; 100] * 2^16
 * Example: For Kp = 1 the input has to be Param_st->Kp_C = 2^16 * 1.
 *
 * The parameter Tn,
 * physical unit [s] describes the delay time.
 * Tn is hold by a parameter structure, component Efx_ParamPI->Tn_C.
 * Tn is in the range of  [0,01; 100] * dT, with respect to [Tn_min, Tn_max]
 * Tn is given by a reciprocal value to avoid a divison in the implementation.
 * Tn is additionally scaled by the factor 2^32.
 * Tn is and all together given by the equation: 2^32 / (1000000 * Tn) = 2^32 / Tn in us per bit.
 * Example: For Tn = 2us, the input has to be ParamPI->Tn_C = 2^32 / 2 = 2^31
 * Tn = 1s,  Input value ParamPD->Tv_s32 = 2^32 / 1.000.000 = 4.294
 *
 * \param   Efx_ParamPI_Type *const    Param_cpst  constant pointer to param structure
 * \param   sint32                     K_s32       scaled input for the proportional amplification factor
 * \param   sint32                     Tnrec       scaled input for the delay time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PISetParam_Inl(Efx_ParamPI_Type* const Param_cpst, sint32 K_s32, sint32 Tnrec)
{
    Param_cpst->K_C     = Mfx_Prv_Limit_s32_Inl(K_s32, (sint32)EFX_MINS8SHL16, (sint32)EFX_MAXS8SHL16);
    Param_cpst->Tnrec_C = Tnrec;
}


/**
 **********************************************************************************************************************
 * Efx_PISetState
 *
 * \brief Initialises the state structure of a PI either Type 1 or Type 2 controller.
 *
 * The states Xn-1 and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn-1 and Yn-1.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Yn-1.
 * Thus, the input parametere Y1_s16 is scaled by a left shift of 16 bits.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = Xn-1
 *
 *
 * \param   Efx_StatePI_Type *const   State_cpst   constant pointer to state structure
 * \param   sint32                    X1_s32       input value Xn-1, unscaled, one time step before current time
 * \param   sint16                    Y1_s16       input value Yn-1 unscaled, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PISetState_Inl(Efx_StatePI_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) Y1_s16) << 16u);
    State_cpst->X1 = X1_s32; 
    State_cpst->Y1 = (sint32)temp_u32;
}


/**
 **********************************************************************************************************************
 * Efx_POut_s16
 *
 * \brief Gets the 16 bit result of a P controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [EFX_MINSINT16, EFX_MAXSINT16].
 *
 * \param   const sint32 *const  P_ps32  constant pointer to state structure
 * \return  sint16                       unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_POut_s16_Inl(const sint32* const P_ps32)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) *P_ps32) >> 16u);
    return ((sint16)temp_u32);
}


/**
 **********************************************************************************************************************
 * Efx_POut_s8
 *
 * \brief Gets the 16 bit result of a P controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [EFX_MINSINT8, EFX_MAXSINT8].
 *
 * \param   const sint32 *const   P_ps32  constant pointer to state structure
 * \return  sint16                        unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_POut_s8_Inl(const sint32* const P_ps32)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)*P_ps32) >> 16u);
    return (Efx_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}


/**
 **********************************************************************************************************************
 * Efx_PSetState
 *
 * \brief Initialises the state structure of a P controller.
 *
 * The states Xn-1 and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn-1 and Yn-1.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Y1_s16.
 *
 *
 * \param   sint32 *const  P_s32     constant pointer to state structure
 * \param   sint16         Y1_s16    input value Yn-1 unscaled, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PSetState_Inl(sint32* P_s32, sint16 Y_s16)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) Y_s16) << 16u);
    *P_s32 = (sint32)temp_u32;
}


/**
 **********************************************************************************************************************
 * Efx_PT1Out_s16
 *
 * \brief Gets the 16 bit result of a PT1 controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT16, MAXSINT16].
 *
 * \param   const Efx_StatePT1_Type* const  State_cpst   constant pointer to state structure
 * \return  sint16                                       unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_PT1Out_s16_Inl(const Efx_StatePT1_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) State_cpst->Y1) >> 16u);
    return ((sint16)temp_u32);
}


/**
 **********************************************************************************************************************
 * Efx_PT1Out_s8
 *
 * \brief Gets the 8 bit result of a PT1 controller.
 *
 * The state State_cpst->Y1 describes the output value, at one time step before the current time.
 * It is scaled by the factor 2^16, the out method returns the unscaled result.
 * The result is limited to the range [MINSINT8, MAXSINT8].
 *
 * \param   const Efx_StatePT1_Type* const State_cpst   constant pointer to state structure
 * \return  sint8                                       unscaled result of Y1 = state Yn-1
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_PT1Out_s8_Inl(const Efx_StatePT1_Type* const State_cpst)
{
    uint32 temp_u32;
    temp_u32 = (((uint32)State_cpst->Y1) >> 16u);
    return (Efx_Prv_TypeLimiter_s32_s8_Inl((sint16)temp_u32));
}


/**
 **********************************************************************************************************************
 * Efx_PT1SetState
 *
 * \brief Initialises the state structure of a PT1 controller.
 *
 * The states Xn-1 and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn-1 and Yn-1.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * State_cpst->Y1 holds Yn-1, scaled by the factor 2^16: *State_cpst->Y1 = 2^16 * Y1_s16.
 *
 * The state Xn-1
 * describes the input value, one time step before the current time.
 * State_cpst->X1 holds Xn-1, unscaled: *State_cpst->X1 = X1_s32.
 *
 * \param   Efx_StatePT1_Type* const  State_cpst   constant pointer to state structure
 * \param   sint32                    X1_s32       input value Xn-1, unscaled, one time step before current time
 * \param   sint16                    Y1_s16       input value Yn-1 unscaled, one time step before calculation time
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PT1SetState_Inl(Efx_StatePT1_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16)
{
    uint32 temp_u32;
    temp_u32 = (((uint32) Y1_s16) << 16u);
    State_cpst->X1 = X1_s32;
    State_cpst->Y1 = (sint32)temp_u32;
}



/**
 **********************************************************************************************************************
 * Efx_PID_fixPart
 *
 * \brief Auxiliary funtion to calculate the service of both PID controllers.
 *
 * Implementation for the PID Type controllers:
 * Type 1: Yn = Yn-1 + Kp [ (1 + Tv/dT) * (Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn-1].
 * Type 2: Yn = Yn-1 + Kp [ (1 + Tv/dT) * (Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn].
 *                         |_________________________________________________|
 *
 * The function Efx_PID_fixPart calculates the part [(1 + Tv/dT)(Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1)].
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PID_fixPart_Inl(Efx_sint64u *const res_s64u, sint32 X0_s32,
                                          Efx_StatePID_Type *const State_cpst,
                                          const Efx_ParamPID_Type *const Param_st, sint32 dT_s32)
{
    Efx_sint64  tmp_s64;
    sint32  tmp_s32;
    Efx_uint64 temp_u64;

    /* Calculate (Tv / dT)                                                
       -------------------                                                  
       dT is scaled with 1.000.000 and is never 0 => no zero divisor        
       Tv is scaled with factor 2^8 *  1.000.000                            
       Result is scaled with 2^8 and in range of [0.01, 100] */
    tmp_s32 = Param_st->Tv_C / dT_s32;

    /* Calculate (Tv / dT) * (Xn-2 - Xn-1)                                  
      -----------------------------------                                  
      (Xn-2 - Xn-1) < 2^32 and (Tv / dT) < 2^8 * 100 */
    tmp_s64 = (Efx_sint64)tmp_s32 * (((Efx_sint64)State_cpst->X2) - ((Efx_sint64)State_cpst->X1));

    /* Shift with 2^8 that result is scaled with 100 * 2^16 * 2^32 < 2^55 */
    temp_u64 = (((Efx_uint64) tmp_s64) << 8u);
    tmp_s64 = (Efx_sint64)temp_u64;

    /* Calculate: Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn-1                      
      ----------------------------------------------- */
    res_s64u->s64 += tmp_s64;

    /* Calculate (1 + (Tv / dT))                                            
       -------------------------                                            
       Use temp result from above, scaling is still 2^8 * [0.01, 100] */
    tmp_s32 += (0x100L);

    /* Calculate (1 + (Tv / dT)) * (Xn - Xn-1) 
       ---------------------------------------                              
       (Xn - Xn-1) < 2^32 and (1 + (Tv / dT)) < 2^8 * 101 */
    tmp_s64  = (Efx_sint64) tmp_s32 * (((Efx_sint64) X0_s32) - ((Efx_sint64) State_cpst->X1));

    /* Shift with 2^8 that result is scaled with 100 * 2^16 * 2^32 < 2^55 */
    temp_u64 = (((Efx_uint64) tmp_s64) << 8u);
    tmp_s64  = (Efx_sint64)temp_u64;

    /* Calc [(1 + Tv/dT)(Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn-1] 
       -------------------------------------------------------------------- 
       Result is smaller than 3 * 2^55 < 2^57,                              
       Actual scaling is 2^16 * 2^32 */
    res_s64u->s64 += tmp_s64;

    /* Save X value: X2, X1 */
    State_cpst->X2 = State_cpst->X1;
    State_cpst->X1 = X0_s32;
}


/**
 **********************************************************************************************************************
 * Efx_PIDTyp1
 *
 * \brief Auxiliary funtion to calculate the service of PID Type 1 controller.
 *
 * Implementation for the PID Type 1 controllers:
 * Type 1: Yn = Yn-1 + Kp [ (1 + Tv/dT) * (Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn-1].
 *                        |_________________________________________________________________|
 *
 * The function Efx_PIDTyp1 calculates the part [(1 + Tv/dT) * (Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn-1].
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PIDTyp1_Inl(Efx_sint64u *const res_s64u, sint32 X0_s32,
                                      Efx_StatePID_Type *const State_cpst,
                                      const Efx_ParamPID_Type *const Param_st, sint32 dT_s32)
{
    Efx_uint64 temp_u64;
    /* Calculate the typical part for PID Type 1 controller: dT/Tn * Xn-1 
       ------------------------------------------------------------------ 
       The dT/Tn, range of the result is [0.01, 100] * 2^32 */
    res_s64u->s64 = ((Efx_sint64)dT_s32) * ((Efx_sint64)Param_st->Tnrec_C);

    /* Higher scaling to 2^48 */
    temp_u64 = (((Efx_uint64) res_s64u->s64) << 16u);
    res_s64u->s64 = (Efx_sint64)temp_u64;
    
    /* The dT/Tn * Xn-1 and reduce scaling to 2^16 by using only the highword 
       Result is smaller than 100 * 2^16 * 2^32 < 2^55 */
    res_s64u->s64 = (Efx_sint64)res_s64u->s64s.h * (Efx_sint64)State_cpst->X1;

    /* Add the fix part for both PID controllers                          
       ----------------------------------------- */
    Efx_Prv_PID_fixPart_Inl(res_s64u, X0_s32, State_cpst, Param_st, dT_s32);
}


/**
 **********************************************************************************************************************
 * Efx_PIDTyp2
 *
 * \brief Auxiliary funtion to calculate the service of PID Type 2 controller.
 *
 * Implementation for the PID Type 1 controllers:
 * Type 1: Yn = Yn-1 + Kp [ (1 + Tv/dT) * (Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn].
 *                        |_______________________________________________________________|
 *
 * The function Efx_PIDTyp1 calculates the part [(1 + Tv/dT) * (Xn - Xn-1) + Tv/dT * (Xn-2 - Xn-1) + dT/Tn * Xn].
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_PIDTyp2_Inl(Efx_sint64u *const res_s64u, sint32 X0_s32,
                                      Efx_StatePID_Type *const State_cpst,
                                      const Efx_ParamPID_Type *const Param_st, sint32 dT_s32)
{
    Efx_uint64 temp_u64;
    /* Calculate the typical part for PID Type 2 controller: dT/Tn * Xn   
       ----------------------------------------------------------------   
       The dT/Tn, range of the result is [0.01, 100] * 2^32 */
    res_s64u->s64  = ((Efx_sint64) dT_s32) * ((Efx_sint64) Param_st->Tnrec_C);

    /* Higher scaling to 2^48 */
    temp_u64 = (((Efx_uint64) res_s64u->s64) << 16u);
    res_s64u->s64 = (Efx_sint64)temp_u64;

    /* The dT/Tn * Xn-1 and reduce scaling to 2^16 by using only the highword 
       Result is smaller than 100 * 2^16 * 2^32 < 2^55 */
    res_s64u->s64 = ((Efx_sint64)res_s64u->s64s.h) * ((Efx_sint64) X0_s32);

    /* Add the fix part for both PID controllers                          
       ----------------------------------------- */
    Efx_Prv_PID_fixPart_Inl(res_s64u, X0_s32, State_cpst, Param_st, dT_s32);
}


/**
 **********************************************************************************************************************
 * Efx_CtrlPID_B
 *
 * \brief Conditioned Related limitation of a PI or PID controller
 *
 * Checks if a given result tmp_s64  = (tmpH_s32 * sint32 K_s32) is outside a range of +/- 2^16.
 * In this case, the endresult of the controller will exceedd the limitation.
 * As a consequnce the endresult is given without explicit calculation and the function returns TRUE for limitation.
 * Otherwise the function returns FALSE and the total calculation has to be done afterward.
 *
 * Equations:
 * tmp_s64 >  (1<<16)            => *Y1_cps32 = Limit_cpst   and TRUE is returned
 * tmp_s64 < ~(1<<16)            => *Y1_cps32 = Limit_cpst   and TRUE is returned
 * tmp_s64 C [~(1<<16), (1<<16)] => *Y1_cps32 = *Y1_cps32 and FALSE is returned
 *
 * \param   sint32      *const      Y1_cps32         const pointer to the changeable variable Y1
 * \param   sint                    tmpH_s32         input for the comparison
 * \param   sint                    K_s32            input for the comparison
 * \param   sint32                  Limit_cpst       Limit: Minimum
 * \param   sint32                  Limit_cpst       Limit: Maximum
 * \return  boolean
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_CtrlPID_B_Inl(sint32 *const Y1_cps32, sint32 tmpH_s32, sint32 Kp_s32,
                                           sint32 Min_s32, sint32 Max_s32)
{
    boolean    tmp_b;
    Efx_sint64  tmp_s64;

    if(tmpH_s32 < 0)
    {
        tmpH_s32 ++;
    }

    tmp_s64 = (Efx_sint64)tmpH_s32 * (Efx_sint64)Kp_s32;

    if (tmp_s64 > 0x10000LL)
    {
        *Y1_cps32 = Max_s32;
        tmp_b = TRUE;
    }
    else if (tmp_s64 < (Efx_sint64)0xFFFFFFFFFFFEFFFFULL)
    {
        *Y1_cps32 = Min_s32;
        tmp_b = TRUE;
    }
    else
    {
        tmp_b = FALSE;
    }

    return (tmp_b);
}


/**
 **********************************************************************************************************************
 * Efx_CtrlPID
 *
 * \brief Conditioned Related limitation of a PI or PID controller
 *
 * Checks if a given result res_s64u.s64 is outside a range of [Limit_cpst, Limit_cpst] * 2^16.
 * In this case, the end result of the controller will limited to [Limit_cpst, Limit_cpst].
 * As a consequnce the endresult is given without explicit calculation.
 * Otherwise the function will re-shift the input to scaling factor 2^16: res_s64u.s64 << 16.
 *
 * Equations:
 * tmp_s64 >  (1<<16)            => *Y1_cps32 = Limit_cpst   and TRUE is returned
 * tmp_s64 < ~(1<<16)            => *Y1_cps32 = Limit_cpst   and TRUE is returned
 * tmp_s64 C [~(1<<16), (1<<16)] => *Y1_cps32 = *Y1_cps32 and FALSE is returned
 *
 * \param   sint32      *const      Y1_cps32         const pointer to the changeable variable Y1
 * \param   sint                    tmpH_s32         input for the comparison
 * \param   sint                    K_s32            input for the comparison
 * \param   sint32                  Limit_cpst       Limit: Minimum
 * \param   sint32                  Limit_cpst       Limit: Maximum
 * \return  boolean
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_CtrlPID_Inl(sint32 *const Y1_cps32, Efx_sint64u res_s64u, sint32 Min_s32, sint32 Max_s32)
{
    Efx_uint64 temp_u64;
    /* Scaling factor of res_s64u is 2^32 
       Required scaling factor of the controller is 2^16 */
    temp_u64 = ((Efx_uint64)Max_s32 <<16u);   
    if (res_s64u.s64 > (Efx_sint64)temp_u64)
    {
        *Y1_cps32 = Max_s32;
    }
    else 
    {
        temp_u64 = ((Efx_uint64)Min_s32 << 16u );
        if (res_s64u.s64 < ((Efx_sint64)temp_u64))
        {
            *Y1_cps32 = Min_s32;
        }    
        else
        {
            /* (EFX_MAXSINT16 << 32) >= res_s64u.s64 >= (EFX_MINSINT16 << 32) 
                In spite of right shift, the return of the low Bytes will preserve the sign */
            temp_u64 = ((Efx_uint64)res_s64u.s64) >> 16u;
            res_s64u.s64 =  ((Efx_sint64)temp_u64);
            *Y1_cps32 = ((sint32) res_s64u.s64s.l);
        }
    }

}


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   modified for Polyspace and MISRA warnings
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.3.0.0; 0     19.12.2011 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Efx_Controller_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_CONTROLLER_INL_H */
#endif
