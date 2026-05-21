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
 * $Name______:rba_EfxTCCommon_Control_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXTCCOMMON_CONTROL_INL_H
#define RBA_EFXTCCOMMON_CONTROL_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxTCCommon_Prv_Counter_u16_u16_Inl
 * rba_EfxTCCommon_Prv_Counter_u32_u32_Inl
 * rba_EfxTCCommon_Prv_Counter_u8_u8_Inl
 * rba_EfxTCCommon_Prv_Debounce_u8_u8_Inl
 * rba_EfxTCCommon_Prv_HystCenterHalfDelta_s32_u8_Inl
 * rba_EfxTCCommon_Prv_HystCenterHalfDelta_u32_u8_Inl
 * rba_EfxTCCommon_Prv_HystDeltaRight_s32_u8_Inl
 * rba_EfxTCCommon_Prv_HystDeltaRight_u32_u8_Inl
 * rba_EfxTCCommon_Prv_HystLeftDelta_s32_u8_Inl
 * rba_EfxTCCommon_Prv_HystLeftDelta_u32_u8_Inl
 * rba_EfxTCCommon_Prv_RampCalc_Inl
 * rba_EfxTCCommon_Prv_RampCalcJump_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE uint16 rba_EfxTCCommon_Prv_Counter_u16_u16_Inl(uint16* CounterVal);
LOCAL_INLINE uint32 rba_EfxTCCommon_Prv_Counter_u32_u32_Inl(uint32* CounterVal);
LOCAL_INLINE uint8 rba_EfxTCCommon_Prv_Counter_u8_u8_Inl(uint8* CounterVal);
LOCAL_INLINE uint8 rba_EfxTCCommon_Prv_Debounce_u8_u8_Inl(boolean X, Efx_DebounceState_Type* State,
                                                          Efx_DebounceParam_Type* Param, sint32 dT);
LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystCenterHalfDelta_s32_u8_Inl(sint32 X, sint32 center, sint32 halfDelta,
                                                                        boolean* State);
LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystCenterHalfDelta_u32_u8_Inl(uint32 X, uint32 center, uint32 halfDelta,
                                                                        boolean* State);
LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystDeltaRight_s32_u8_Inl(sint32 X, sint32 Delta, sint32 Rsp, boolean* State);
LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystDeltaRight_u32_u8_Inl(uint32 X, uint32 Delta, uint32 Rsp, boolean* State);
LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystLeftDelta_s32_u8_Inl(sint32 X, sint32 Lsp, sint32 Delta, boolean* State);
LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystLeftDelta_u32_u8_Inl(uint32 X, uint32 Lsp, uint32 Delta, boolean* State);
LOCAL_INLINE void rba_EfxTCCommon_Prv_RampCalc_Inl(sint32 X_s32, Efx_StateRamp_Type* const State_cpst, const
                                                   Efx_ParamRamp_Type* const Param_cpcst, sint32 dT_s32);
LOCAL_INLINE void rba_EfxTCCommon_Prv_RampCalcJump_Inl(sint32 X_s32, Efx_StateRamp_Type* const State_cpst);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
/* MISRA RULE 16.7 VIOLATION: The object is modified within the inline assembler code. */
LOCAL_INLINE uint16 rba_EfxTCCommon_Prv_Counter_u16_u16_Inl(uint16* CounterVal)
{
    uint32 tmp_u32;
    
    tmp_u32 = (uint32)(*CounterVal);
    
    asm volatile (" add    %0, %0, 1    \n\
                    sat.hu %0, %0       \n\
                  ": "+d"(tmp_u32));

     *CounterVal = (uint16)tmp_u32;
     
    return (*CounterVal);
}

/*********************************************************************************************************************/

/* MISRA RULE 16.7 VIOLATION: The object is modified within the inline assembler code. */
LOCAL_INLINE uint32 rba_EfxTCCommon_Prv_Counter_u32_u32_Inl(uint32* CounterVal)
{
    uint32 tmp_u32;
    
    tmp_u32 = *CounterVal;
    
    asm volatile("  adds.u %0, %0, 1    \n\
                 ": "+d"(tmp_u32) );

    *CounterVal = tmp_u32;
    
    return (*CounterVal);
}

/*********************************************************************************************************************/

/* MISRA RULE 16.7 VIOLATION: The object is modified within the inline assembler code. */
LOCAL_INLINE uint8 rba_EfxTCCommon_Prv_Counter_u8_u8_Inl(uint8* CounterVal)
{
    uint32 tmp_u32;
    
    tmp_u32 = (uint32)(*CounterVal);
    
    asm volatile (" add    %0, %0, 1    \n\
                    sat.bu %0, %0       \n\
                  ": "+d"(tmp_u32) );

    *CounterVal = (uint8)tmp_u32;
                  
    return (*CounterVal);
}

/*********************************************************************************************************************/

/* MISRA RULE 16.7 VIOLATION: The interface is defined with present prototye within AUTOSAR specification */
LOCAL_INLINE uint8 rba_EfxTCCommon_Prv_Debounce_u8_u8_Inl(boolean X, Efx_DebounceState_Type* State,
                                                          Efx_DebounceParam_Type* Param, sint32 dT)
{
    sint16 timerval_s16;

    /* Check if input state is changed */
    if(X == State->XOld)
    {
        /* Input is not changed, reset timer */
        State->Timer = 0L;
    }
    else
    {
        /* Input is changed, check debounce via timer value */

        timerval_s16 = (sint16)((X != FALSE) ?  Param->TimeLowHigh : Param->TimeHighLow);

        if(State->Timer >= (sint32)(timerval_s16 * 10000L))
        {
            State->XOld  = X;
            State->Timer = 0L;
        }
        else
        {
            State->Timer = rba_MfxTCCommon_Prv_Add_s32s32_s32_Inl(State->Timer, dT);
        }
    }

    /* Return internal state = input value */
    /* MR12 RULE 10.3 VIOLATION: The interface is defined with present prototype within AUTOSAR specification */
    return State->XOld;
}

/*********************************************************************************************************************/

LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystCenterHalfDelta_s32_u8_Inl(sint32 X, sint32 center, sint32 halfDelta,
                                                                        boolean* State)
{
    sint32 Lsp;
    sint32 Rsp;


    Lsp = rba_MfxTCCommon_Prv_Sub_s32s32_s32_Inl(center, halfDelta);
    Rsp = rba_MfxTCCommon_Prv_Add_s32s32_s32_Inl(center, halfDelta);

    return(Efx_Prv_HystLeftRight_s32_u8_Inl(X, Lsp, Rsp, State));
}

/*********************************************************************************************************************/

LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystCenterHalfDelta_u32_u8_Inl(uint32 X, uint32 center, uint32 halfDelta,
                                                                        boolean* State)
{
    uint32 Lsp;
    uint32 Rsp;


    Lsp = rba_MfxTCCommon_Prv_Sub_u32u32_u32_Inl(center, halfDelta);
    Rsp = rba_MfxTCCommon_Prv_Add_u32u32_u32_Inl(center, halfDelta);

    return(Efx_Prv_HystLeftRight_u32_u8_Inl(X, Lsp, Rsp, State));
}

/*********************************************************************************************************************/

LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystDeltaRight_s32_u8_Inl(sint32 X, sint32 Delta, sint32 Rsp, boolean* State)
{
    sint32 Lsp;


    Lsp = rba_MfxTCCommon_Prv_Sub_s32s32_s32_Inl(Rsp, Delta);

    return(Efx_Prv_HystLeftRight_s32_u8_Inl(X, Lsp, Rsp, State));
}

/*********************************************************************************************************************/

LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystDeltaRight_u32_u8_Inl(uint32 X, uint32 Delta, uint32 Rsp, boolean* State)
{
    uint32 Lsp;


    Lsp = rba_MfxTCCommon_Prv_Sub_u32u32_u32_Inl(Rsp, Delta);

    return(Efx_Prv_HystLeftRight_u32_u8_Inl(X, Lsp, Rsp, State));
}

/*********************************************************************************************************************/

LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystLeftDelta_s32_u8_Inl(sint32 X, sint32 Lsp, sint32 Delta, boolean* State)
{
    sint32 Rsp;


    Rsp = rba_MfxTCCommon_Prv_Add_s32s32_s32_Inl(Lsp, Delta);

    return(Efx_Prv_HystLeftRight_s32_u8_Inl(X, Lsp, Rsp, State));
}

/*********************************************************************************************************************/

LOCAL_INLINE boolean rba_EfxTCCommon_Prv_HystLeftDelta_u32_u8_Inl(uint32 X, uint32 Lsp, uint32 Delta, boolean* State)
{
    uint32 Rsp;


    Rsp = rba_MfxTCCommon_Prv_Add_u32u32_u32_Inl(Lsp, Delta);

    return(Efx_Prv_HystLeftRight_u32_u8_Inl(X, Lsp, Rsp, State));
}

/*********************************************************************************************************************/

LOCAL_INLINE void rba_EfxTCCommon_Prv_RampCalc_Inl(sint32 X_s32, Efx_StateRamp_Type* const State_cpst,
                                                   const Efx_ParamRamp_Type* const Param_cpcst, sint32 dT_s32)
{
    sint32  Dy;

    /* Input value is below end value */
    if (State_cpst->State < X_s32)
    {
        if (Param_cpcst->SlopePos > 0uL)
        {
            State_cpst->Dir = EFX_RAMPDIR_RISING;

            /* Calculation of Slope * dT + rounding mechanism constant is done in Efx_sint64 context */
            /* without checking an overrun because dT is always << EFX_MAXSINT32                     */
            Dy = rba_EfxTCCommon_Prv_Div_s64s32_s32_Inl(((Efx_sint64)Param_cpcst->SlopePos * dT_s32) + 32768000LL, 
                                                        65536000L);
            State_cpst->State = rba_MfxTCCommon_Prv_Add_s32s32_s32_Inl(State_cpst->State, 
                                                                       Mfx_Prv_Max_s32_Inl(Dy, 1L));
            State_cpst->State = Mfx_Prv_Min_s32_Inl(State_cpst->State, X_s32);
        }
    }
    else
    {
        if (State_cpst->State > X_s32)
        {
            if (Param_cpcst->SlopeNeg > 0uL)
            {
                State_cpst->Dir = EFX_RAMPDIR_FALLING;

                /* Calculation of Slope * dT + rounding mechanism constant is done in Efx_sint64 context */
                /* without checking an overrun because dT is always << EFX_MAXSINT32                     */
                Dy = rba_EfxTCCommon_Prv_Div_s64s32_s32_Inl(((Efx_sint64)Param_cpcst->SlopeNeg * dT_s32) + 32768000LL,
                                                            65536000L);
                State_cpst->State = rba_MfxTCCommon_Prv_Sub_s32s32_s32_Inl(State_cpst->State, 
                                                                           Mfx_Prv_Max_s32_Inl(Dy, 1L));
                State_cpst->State = Mfx_Prv_Max_s32_Inl(State_cpst->State, X_s32);
            }
        }
	}

    /* Input value is equal to new end value  */
    if (State_cpst->State == X_s32)
    {
        State_cpst->Dir = EFX_RAMPDIR_END;
    }
}

/*********************************************************************************************************************/

LOCAL_INLINE void rba_EfxTCCommon_Prv_RampCalcJump_Inl(sint32 X_s32, Efx_StateRamp_Type* const State_cpst)
{
    if ((rba_MfxTCCommon_Prv_Sub_s32s32_s32_Inl(X_s32, State_cpst->State) * State_cpst->Dir) < 0)
    {
        State_cpst->State = X_s32;
        State_cpst->Dir = EFX_RAMPDIR_END;
    }
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.7.0.0; 0     15.01.2014 MRE1COB
 *   Review Comments Incorporated
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library common TC specific implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_EfxTCCommon_Control_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXTCCOMMON_CONTROL_INL_H */
#endif
