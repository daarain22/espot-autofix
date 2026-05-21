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
 * $Name______:Efx_Control_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_CONTROL_INL_H
#define EFX_CONTROL_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Efx_Prv_Counter_u16_u16_Inl
 * Efx_Prv_Counter_u32_u32_Inl
 * Efx_Prv_Counter_u8_u8_Inl
 * Efx_Prv_CounterSet_u16_Inl
 * Efx_Prv_CounterSet_u32_Inl
 * Efx_Prv_CounterSet_u8_Inl
 * Efx_Prv_Debounce_u8_u8_Inl
 * Efx_Prv_DebounceInit_Inl
 * Efx_Prv_DebounceSetParam_Inl
 * Efx_Prv_EdgeBipol_u8_u8_Inl
 * Efx_Prv_EdgeFalling_u8_u8_Inl
 * Efx_Prv_EdgeRising_u8_u8_Inl
 * Efx_Prv_HystCenterHalfDelta_s16_u8_Inl
 * Efx_Prv_HystCenterHalfDelta_s32_u8_Inl
 * Efx_Prv_HystCenterHalfDelta_s8_u8_Inl
 * Efx_Prv_HystCenterHalfDelta_u16_u8_Inl
 * Efx_Prv_HystCenterHalfDelta_u32_u8_Inl
 * Efx_Prv_HystCenterHalfDelta_u8_u8_Inl
 * Efx_Prv_HystDeltaRight_s16_u8_Inl
 * Efx_Prv_HystDeltaRight_s32_u8_Inl
 * Efx_Prv_HystDeltaRight_s8_u8_Inl
 * Efx_Prv_HystDeltaRight_u16_u8_Inl
 * Efx_Prv_HystDeltaRight_u32_u8_Inl
 * Efx_Prv_HystDeltaRight_u8_u8_Inl
 * Efx_Prv_Hysteresis_s16_s16_Inl
 * Efx_Prv_Hysteresis_s32_s32_Inl
 * Efx_Prv_Hysteresis_s8_s8_Inl
 * Efx_Prv_Hysteresis_u16_u16_Inl
 * Efx_Prv_Hysteresis_u32_u32_Inl
 * Efx_Prv_Hysteresis_u8_u8_Inl
 * Efx_Prv_HystLeftDelta_s16_u8_Inl
 * Efx_Prv_HystLeftDelta_s32_u8_Inl
 * Efx_Prv_HystLeftDelta_s8_u8_Inl
 * Efx_Prv_HystLeftDelta_u16_u8_Inl
 * Efx_Prv_HystLeftDelta_u32_u8_Inl
 * Efx_Prv_HystLeftDelta_u8_u8_Inl
 * Efx_Prv_HystLeftRight_s16_u8_Inl
 * Efx_Prv_HystLeftRight_s32_u8_Inl
 * Efx_Prv_HystLeftRight_s8_u8_Inl
 * Efx_Prv_HystLeftRight_u16_u8_Inl
 * Efx_Prv_HystLeftRight_u32_u8_Inl
 * Efx_Prv_HystLeftRight_u8_u8_Inl
 * Efx_Prv_RampCalc_Inl
 * Efx_Prv_RampCalcJump_Inl
 * Efx_Prv_RampCalcSwitch_Inl
 * Efx_Prv_RampCheckActivity_Inl
 * Efx_Prv_RampGetSwitchPos_Inl
 * Efx_Prv_RampInitState_Inl
 * Efx_Prv_RampOut_s32_Inl
 * Efx_Prv_RampSetParam_Inl
 * Efx_Prv_RSFlipFlop_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE uint16 Efx_Prv_Counter_u16_u16_Inl(uint16* CounterVal);
LOCAL_INLINE uint32 Efx_Prv_Counter_u32_u32_Inl(uint32* CounterVal);
LOCAL_INLINE uint8 Efx_Prv_Counter_u8_u8_Inl(uint8* CounterVal);
LOCAL_INLINE void Efx_Prv_CounterSet_u16_Inl(uint16* const CounterVal, uint16 Val);
LOCAL_INLINE void Efx_Prv_CounterSet_u32_Inl(uint32* const CounterVal, uint32 Val);
LOCAL_INLINE void Efx_Prv_CounterSet_u8_Inl(uint8* const CounterVal, uint8 Val);
LOCAL_INLINE uint8 Efx_Prv_Debounce_u8_u8_Inl(boolean X, Efx_DebounceState_Type* State, Efx_DebounceParam_Type* Param, 
                                              sint32 dT);
LOCAL_INLINE void Efx_Prv_DebounceInit_Inl(Efx_DebounceState_Type* State, boolean X);
LOCAL_INLINE void Efx_Prv_DebounceSetParam_Inl(Efx_DebounceParam_Type* Param, sint32 THighLow, sint32 TLowHigh);
LOCAL_INLINE boolean Efx_Prv_EdgeBipol_u8_u8_Inl(boolean Inp_Val, boolean* Old_Val);
LOCAL_INLINE boolean Efx_Prv_EdgeFalling_u8_u8_Inl(boolean Inp_Val, boolean* Old_Val);
LOCAL_INLINE boolean Efx_Prv_EdgeRising_u8_u8_Inl(boolean Inp_Val, boolean* Old_Val);
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_s16_u8_Inl(sint16 X, sint16 center, sint16 halfDelta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_s32_u8_Inl(sint32 X, sint32 center, sint32 halfDelta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_s8_u8_Inl(sint8 X, sint8 center, sint8 halfDelta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_u16_u8_Inl(uint16 X, uint16 center, uint16 halfDelta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_u32_u8_Inl(uint32 X, uint32 center, uint32 halfDelta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_u8_u8_Inl(uint8 X, uint8 center, uint8 halfDelta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_s16_u8_Inl(sint16 X, sint16 Delta, sint16 Rsp, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_s32_u8_Inl(sint32 X, sint32 Delta, sint32 Rsp, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_s8_u8_Inl(sint8 X, sint8 Delta, sint8 Rsp, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_u16_u8_Inl(uint16 X, uint16 Delta, uint16 Rsp, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_u32_u8_Inl(uint32 X, uint32 Delta, uint32 Rsp, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_u8_u8_Inl(uint8 X, uint8 Delta, uint8 Rsp, boolean* State);
LOCAL_INLINE sint16 Efx_Prv_Hysteresis_s16_s16_Inl(sint16 input, sint16 thresholdLow, sint16 thresholdHigh, 
                                                   sint16 Out_Val, sint16 Out_LowThresholdVal, 
                                                   sint16 Out_HighThresholdVal);
LOCAL_INLINE sint32 Efx_Prv_Hysteresis_s32_s32_Inl(sint32 input, sint32 thresholdLow, sint32 thresholdHigh, 
                                                   sint32 Out_Val, sint32 Out_LowThresholdVal, 
                                                   sint32 Out_HighThresholdVal);
LOCAL_INLINE sint8 Efx_Prv_Hysteresis_s8_s8_Inl(sint8 input, sint8 thresholdLow, sint8 thresholdHigh, sint8 Out_Val, 
                                                sint8 Out_LowThresholdVal, sint8 Out_HighThresholdVal);
LOCAL_INLINE uint16 Efx_Prv_Hysteresis_u16_u16_Inl(uint16 input, uint16 thresholdLow, uint16 thresholdHigh, 
                                                   uint16 Out_Val, uint16 Out_LowThresholdVal, 
                                                   uint16 Out_HighThresholdVal);
LOCAL_INLINE uint32 Efx_Prv_Hysteresis_u32_u32_Inl(uint32 input, uint32 thresholdLow, uint32 thresholdHigh, 
                                                   uint32 Out_Val, uint32 Out_LowThresholdVal, 
                                                   uint32 Out_HighThresholdVal);
LOCAL_INLINE uint8 Efx_Prv_Hysteresis_u8_u8_Inl(uint8 input, uint8 thresholdLow, uint8 thresholdHigh, 
                                                uint8 Out_Val, uint8 Out_LowThresholdVal, 
                                                uint8 Out_HighThresholdVal);
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_s16_u8_Inl(sint16 X, sint16 Lsp, sint16 Delta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_s32_u8_Inl(sint32 X, sint32 Lsp, sint32 Delta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_s8_u8_Inl(sint8 X, sint8 Lsp, sint8 Delta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_u16_u8_Inl(uint16 X, uint16 Lsp, uint16 Delta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_u32_u8_Inl(uint32 X, uint32 Lsp, uint32 Delta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_u8_u8_Inl(uint8 X, uint8 Lsp, uint8 Delta, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_s16_u8_Inl(sint16 X, sint16 Lsp, sint16 Rsp, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_s32_u8_Inl(sint32 X, sint32 Lsp, sint32 Rsp, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_s8_u8_Inl(sint8 X, sint8 Lsp, sint8 Rsp, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_u16_u8_Inl(uint16 X, uint16 Lsp, uint16 Rsp, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_u32_u8_Inl(uint32 X, uint32 Lsp, uint32 Rsp, boolean* State);
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_u8_u8_Inl(uint8 X, uint8 Lsp, uint8 Rsp, boolean* State);
LOCAL_INLINE void Efx_Prv_RampCalc_Inl(sint32 X_s32, Efx_StateRamp_Type* const State_cpst, 
                                       const Efx_ParamRamp_Type* const Param_cpcst, sint32 dT_s32);
LOCAL_INLINE void Efx_Prv_RampCalcJump_Inl(sint32 X_s32, Efx_StateRamp_Type* const State_cpst);
LOCAL_INLINE sint32 Efx_Prv_RampCalcSwitch_Inl(sint32 Xa_s32, sint32 Xb_s32, boolean Switch_B, 
                                               Efx_StateRamp_Type* const State_cpst);
LOCAL_INLINE boolean Efx_Prv_RampCheckActivity_Inl(Efx_StateRamp_Type* const State_cpst);
LOCAL_INLINE boolean Efx_Prv_RampGetSwitchPos_Inl(Efx_StateRamp_Type* const State_cpst);
LOCAL_INLINE void Efx_Prv_RampInitState_Inl(Efx_StateRamp_Type* const State_cpst, sint32 Val_s32);
LOCAL_INLINE sint32 Efx_Prv_RampOut_s32_Inl(const Efx_StateRamp_Type* const State_cpcst);
LOCAL_INLINE void Efx_Prv_RampSetParam_Inl(Efx_ParamRamp_Type* const Param_cpst, 
                                           uint32 SlopePosVal_u32, uint32 SlopeNegVal_u32);
LOCAL_INLINE boolean Efx_Prv_RSFlipFlop_Inl(boolean R_Val, boolean S_Val, boolean* State_Val);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * Efx_Counter_u16_u16
 *
 * \brief uint16 Counter.
 *
 * detailed description:
 *        increments a uint16 value by one with saturation on every
 *        activation, stores back the incremented value and returns
 *        that value
 *
 * \param    uint16* const CounterVal   Pointer to counter value
 * \return   uint16                     Incremented counter
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Efx_Prv_Counter_u16_u16_Inl(uint16* CounterVal)
{
    if ((*CounterVal) < EFX_MAXUINT16_U)
    {
        (*CounterVal)++;
    }
    return(*CounterVal);
}


/**
 **********************************************************************************************************************
 * Efx_Counter_u32_u32
 *
 * \brief uint32 Counter.
 *
 * detailed description:
 *        increments a uint32 value by one with saturation on every
 *        activation, stores back the incremented value and returns
 *        that value
 *
 * \param   uint32* const CounterVal    Pointer to counter value
 * \return  uint32                      Incremented counter
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Prv_Counter_u32_u32_Inl(uint32* CounterVal)
{
    if ((*CounterVal) < EFX_MAXUINT32)
    {
        (*CounterVal)++;
    }
    return(*CounterVal);
}


/**
 **********************************************************************************************************************
 * Efx_Counter_u8_u8
 *
 * \brief uint8 counter.
 *
 * detailed description:
 *        increments a uint8 value by one with saturation on every
 *        activation, stores back the incremented value and returns
 *        that value
 *
 * \param   uint8* const CounterVal   Pointer to counter value
 * \return  uint8                     Incremented counter
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Efx_Prv_Counter_u8_u8_Inl(uint8* CounterVal)
{
    if ((*CounterVal) < EFX_MAXUINT8_U)
    {
        (*CounterVal)++;
    }
    return(*CounterVal);
}


/**
 **********************************************************************************************************************
 * Efx_CounterSet_u16
 *
 * \brief uint16 counterset routine to initialise the counter value.
 *
 * detailed description:
 *        Initialise the counter value with the initial value
 *
 * \param   uint16* const CounterVal   Pointer to input counter value
 * \return  uint16                     Initial Value
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_CounterSet_u16_Inl(uint16* const CounterVal, uint16 Val)
{
    *CounterVal = Val;
}


/**
 **********************************************************************************************************************
 * Efx_CounterSet_u32
 *
 * \brief uint32 counterset routine to initialise the counter value.
 *
 * detailed description:
 *        Initialise the counter value with the initial value
 *
 * \param   uint32* const CounterVal   Pointer to input counter value
 * \return  uint32                     Initial Value
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_CounterSet_u32_Inl(uint32* const CounterVal, uint32 Val)
{
    *CounterVal = Val;
}


/**
 **********************************************************************************************************************
 * Efx_CounterSet_u8
 *
 * \brief uint8 counterset routine to initialise the counter value.
 *
 * detailed description:
 *        Initialise the counter value with the initial value
 *
 * \param   uint8* const CounterVal   Pointer to input counter value
 * \return  uint8                     Initial Value
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_CounterSet_u8_Inl(uint8* const CounterVal, uint8 Val)
{
    *CounterVal = Val;
}


/**
 **********************************************************************************************************************
 * Debouncing of digital signals.
 *
 * Debounces a digital input signal and returns the state of the signal as a boolean value
 *
 * \param   boolean                 X_b          Input value
 * \param   Efx_DebounceParam_Type* State_cpst   Pointer to state structure
 * \param   Efx_DebounceState_Type* Param_cpcst  Pointer to parameter structure.
 * \param   sint32                  dT_s32       Sample time. Given in us.
 * \return  boolean                              Returns the debounced input value
 **********************************************************************************************************************
 */
/* MISRA RULE 16.7 VIOLATION: The interface is defined with present prototye within AUTOSAR specification */
LOCAL_INLINE uint8 Efx_Prv_Debounce_u8_u8_Inl(boolean X, Efx_DebounceState_Type* State, Efx_DebounceParam_Type* Param,
                                          sint32 dT)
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
            State->Timer = Mfx_Prv_Add_s32s32_s32_Inl(State->Timer, dT);
        }
    }

    /* Return internal state = input value */
    /*MR12 RULE 10.3 VIOLATION: The prototype is based on AUTOSAR specification */
    return State->XOld;
}


/**
 **********************************************************************************************************************
 * Initialization of internal state of service Efx_Debounce_u8_u8
 *
 * \param   Efx_DebounceState_Type * const State_cpst      Constant pointer of state structure
 * \param   boolean X                                      Value for old X value
 * \return  none
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_DebounceInit_Inl(Efx_DebounceState_Type* State, boolean X)
{
    State->Timer = 0L;
    State->XOld  = X;
}


/**
 **********************************************************************************************************************
 * Initialization of parameters of service Efx_Debounce_u8_u8
 *
 * \param   Efx_DebounceParam_Type * const Param_cpcst     Pointer to parameter structure
 * \param   uint16 THighLow                                Time value for high-low switch of boolean signal
 * \param   uint16 TLowHigh                                Time value for low-high switch of boolean signal
 * \return  none
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_DebounceSetParam_Inl(Efx_DebounceParam_Type* Param, sint32 THighLow, sint32 TLowHigh)
{
    Param->TimeLowHigh = (sint16)TLowHigh;
    Param->TimeHighLow = (sint16)THighLow;
}


/**
 **********************************************************************************************************************
 * Efx_EdgeBipol_u8_u8
 *
 * Detects whether a signal has changed
 *
 * Compares new and old state, if signal has changed Efx_EdgeBipol_u8_u8 will return TRUE.
 * New state will be written to old state.
 *
 * \param     boolean     Inp_Val    Actual value of the signal (boolean).
 * \param     boolean*    Old_Val    Pointer to the former value of the signal (*boolean).
 * \return    boolean                If signal has changed
 * \retval    TRUE                   Signal has changed since last call
 * \retval    FALSE                  Signal is constant
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_EdgeBipol_u8_u8_Inl(boolean Inp_Val, boolean* Old_Val)
{
    boolean temp_b;
    temp_b = *Old_Val;                                              /* save old state in temp */
    *Old_Val = Inp_Val;                                             /* save new state to old state */

    /* return TRUE if state has changed */
    return (boolean)((Inp_Val != temp_b) ? TRUE : FALSE);
}


/**
 **********************************************************************************************************************
 * Efx_EdgeFalling_u8_u8
 *
 * Detects whether a signal has a falling edge.
 *
 * Compares new and old state, if a falling edge is detectet Efx_EdgeFalling_u8_u8 will return TRUE.
 * New state will be written to old state.
 *
 * \param     boolean     Inp_Val    Actual value of the signal (boolean).
 * \param     boolean*    Old_Val    Former value of the signal (*boolean).
 * \return    boolean                If falling edge was detected.
 * \retval    TRUE                   Falling edge detected.
 * \retval    FALSE                  Signal is constant or rising edge.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_EdgeFalling_u8_u8_Inl(boolean Inp_Val, boolean* Old_Val)
{
    boolean temp_b;
    temp_b = *Old_Val;                                              /* save Old state in temp */
    *Old_Val = Inp_Val;                                             /* save new state to Old state */

    /* return TRUE if edge is falling */
    return (boolean)(((Inp_Val == FALSE) && (temp_b == TRUE)) ? TRUE : FALSE);
}


/**
 **********************************************************************************************************************
 * Efx_EdgeRising_u8_u8
 *
 * Detects whether a signal has a rising edge.
 *
 * Compares new and Old state, if a rising edge is detectet Efx_EdgeRising_u8_u8 will return TRUE.
 * New state will be written to old state.
 *
 * \param     boolean     Inp_Val    Actual value of the signal (boolean).
 * \param     boolean*    Old_Val    Pointer to the former value of the signal (*boolean).
 * \return    boolean                If rising edge was detected.
 * \retval    TRUE                   Rising edge detected.
 * \retval    FALSE                  Signal is constant or falling edge.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_EdgeRising_u8_u8_Inl(boolean Inp_Val, boolean* Old_Val)
{
    boolean temp_b;
    temp_b = *Old_Val;                                              /* save old state in temp */
    *Old_Val = Inp_Val;                                             /* save new state to old state */

    /* return TRUE if edge is rising */
    return (boolean)(((Inp_Val == TRUE) && (temp_b == FALSE)) ? TRUE : FALSE);
}


/**
 **********************************************************************************************************************
 * Efx_HystCenterHalfDelta_s16_u8
 *
 * \brief Hysteresis 16bit where switching points are delta/2 from center
 *
 * Hysteresis with center and left and right side halfDelta switching point.
 *
 * Return value is TRUE if input is greater than center plus halfDelta switching point.
 * Return value is FALSE if input is less than center minus halfDelta switching point.
 * Return value is former state value if input is in the range of center minus halfDelta and
 * center plus halfDelta switching point.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - halfDelta > 0
 * - if center >= 0: halfDelta < (EFX_MAXSINT16 - Center_s16)
 * - if center <  0: halfDelta < (Center_s16 - EFX_MINSINT16)
 *
 * \param     sint16      X               Input value
 * \param     sint16      center          Center of hysteresis range
 * \param     sint16      halfDelta       Half width of hysteresis range
 * \param     boolean*    State           Pointer to internal state
 * \return    boolean                     Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_s16_u8_Inl(sint16 X, sint16 center, sint16 halfDelta, boolean* State)
{
    return (Efx_Prv_HystCenterHalfDelta_s32_u8_Inl(X, center, halfDelta, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystCenterHalfDelta_s32_u8
 *
 * \brief Hysteresis 32bit where switching points are delta/2 from center
 *
 * Hysteresis with center and left and right side halfDelta switching point.
 *
 * Return value is TRUE if input is greater than center plus halfDelta switching point.
 * Return value is FALSE if input is less than center minus halfDelta switching point.
 * Return value is former state value if input is in the range of center minus halfDelta and
 * center plus halfDelta switching point.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - halfDelta > 0
 * - if center >= 0: halfDelta < (EFX_MAXSINT32 - Center_s32)
 * - if center <  0: halfDelta < (Center_s32 - EFX_MINSINT32)
 *
 * \param     sint32      X                Input value
 * \param     sint32      center           Center of hysteresis range
 * \param     sint32      halfDelta        Half width of hysteresis range
 * \param     boolean*    State            Pointer to internal state
 * \return    boolean                      Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_s32_u8_Inl(sint32 X, sint32 center, sint32 halfDelta, boolean* State)
{
    sint32 Lsp;
    sint32 Rsp;


    Lsp = Mfx_Prv_Sub_s32s32_s32_Inl(center, halfDelta);
    Rsp = Mfx_Prv_Add_s32s32_s32_Inl(center, halfDelta);

    return(Efx_Prv_HystLeftRight_s32_u8_Inl(X, Lsp, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystCenterHalfDelta_s8_u8
 *
 * \brief Hysteresis 8bit where switching points are delta/2 from center
 *
 * Hysteresis with center and left and right side halfDelta switching point.
 *
 * Return value is TRUE if input is greater than center plus halfDelta switching point.
 * Return value is FALSE if input is less than center minus halfDelta switching point.
 * Return value is former state value if input is in the range of center minus halfDelta and
 * center plus halfDelta switching point.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - halfDelta > 0
 * - if center >= 0: halfDelta < (EFX_MAXSINT8 - Center_s8)
 * - if center <  0: halfDelta < (Center_s8 - EFX_MINSINT8)
 *
 * \param     sint8      X                Input value
 * \param     sint8      center           Center of hysteresis range
 * \param     sint8      halfDelta        Half width of hysteresis range
 * \param     boolean*   State            Pointer to internal state
 * \return    boolean                     Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_s8_u8_Inl(sint8 X, sint8 center, sint8 halfDelta, boolean* State)
{
    return (Efx_Prv_HystCenterHalfDelta_s32_u8_Inl(X, center, halfDelta, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystCenterHalfDelta_u16_u8
 *
 * \brief Hysteresis 16bit where switching points are delta/2 from center
 *
 * Hysteresis with center and left and right side halfDelta switching point.
 *
 * Return value is TRUE if input is greater than center plus halfDelta switching point.
 * Return value is FALSE if input is less than center minus halfDelta switching point.
 * Return value is former state value if input is in the range of center minus halfDelta and
 * center plus halfDelta switching point.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - halfDelta > 0
 * - halfDelta < (EFX_MAXUINT16 - center)
 * - halfDelta < center
 *
 * \param     uint16      X                Input value
 * \param     uint16      center           Center of hysteresis range
 * \param     uint16      halfDelta        Half width of hysteresis range
 * \param     boolean*    State            Pointer to internal state
 * \return    boolean                      Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_u16_u8_Inl(uint16 X, uint16 center, uint16 halfDelta, boolean* State)
{
    return(Efx_Prv_HystCenterHalfDelta_u32_u8_Inl(X, center, halfDelta, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystCenterHalfDelta_u32_u8
 *
 * \brief Hysteresis 32bit where switching points are delta/2 from center
 *
 * Hysteresis with center and left and right side halfDelta switching point.
 *
 * Return value is TRUE if input is greater than center plus halfDelta switching point.
 * Return value is FALSE if input is less than center minus halfDelta switching point.
 * Return value is former state value if input is in the range of center minus halfDelta and
 * center plus halfDelta switching point.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - halfDelta > 0
 * - halfDelta < (EFX_MAXUINT32 - center)
 * - halfDelta < center
 *
 * \param     uint32      X                Input value
 * \param     uint32      center           Center of hysteresis range
 * \param     uint32      halfDelta        Half width of hysteresis range
 * \param     boolean*    State            Pointer to internal state
 * \return    boolean                      Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_u32_u8_Inl(uint32 X, uint32 center, uint32 halfDelta, boolean* State)
{
    uint32 Lsp;
    uint32 Rsp;


    Lsp = Mfx_Prv_Sub_u32u32_u32_Inl(center, halfDelta);
    Rsp = Mfx_Prv_Add_u32u32_u32_Inl(center, halfDelta);

    return(Efx_Prv_HystLeftRight_u32_u8_Inl(X, Lsp, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystCenterHalfDelta_u8_u8
 *
 * \brief Hysteresis 8bit where switching points are delta/2 from center
 *
 * Hysteresis with center and left and right side halfDelta switching point.
 *
 * Return value is TRUE if input is greater than center plus halfDelta switching point.
 * Return value is FALSE if input is less than center minus halfDelta switching point.
 * Return value is former state value if input is in the range of center minus halfDelta and
 * center plus halfDelta switching point.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - halfDelta > 0
 * - halfDelta < (EFX_MAXUINT8 - center)
 * - halfDelta < center
 *
 * \param     uint8      X                 Input value
 * \param     uint8      center            Center of hysteresis range
 * \param     uint8      halfDelta         Half width of hysteresis range
 * \param     boolean*    State            Pointer to internal state
 * \return    boolean                      Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystCenterHalfDelta_u8_u8_Inl(uint8 X, uint8 center, uint8 halfDelta, boolean* State)
{
    return(Efx_Prv_HystCenterHalfDelta_u32_u8_Inl(X, center, halfDelta, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystDeltaRight_s16_u8
 *
 * \brief Hysteresis 16bit with right switching point and delta to left switching point
 *
 * Hysteresis with right switching point and delta to left switching point
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than right switching point minus delta.
 * Return value is former state value if input is between right switching point and right minus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - if Rsp < 0: Delta < (Rsp - EFX_MINSINT16)
 *
 * \param     sint16      X             Input value
 * \param     sint16      Delta         Left switching point = rsp - delta
 * \param     sint16      Rsp           Right switching point
 * \param     boolean*    State         Pointer to internal state
 * \return    boolean                   Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_s16_u8_Inl(sint16 X, sint16 Delta, sint16 Rsp, boolean* State)
{
    return(Efx_Prv_HystDeltaRight_s32_u8_Inl(X, Delta, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystDeltaRight_s32_u8
 *
 * \brief Hysteresis 32bit with right switching point and delta to left switching point
 *
 * Hysteresis with right switching point and delta to left switching point
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than right switching point minus delta.
 * Return value is former state value if input is between right switching point and right minus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - if Rsp < 0: Delta < (Rsp - EFX_MINSINT32)
 *
 * \param     sint32      X             Input value
 * \param     sint32      Delta         Left switching point = rsp - delta
 * \param     sint32      Rsp           Right switching point
 * \param     boolean*    State         Pointer to internal state
 * \return    boolean                   Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_s32_u8_Inl(sint32 X, sint32 Delta, sint32 Rsp, boolean* State)
{
    sint32 Lsp;


    Lsp = Mfx_Prv_Sub_s32s32_s32_Inl(Rsp, Delta);

    return(Efx_Prv_HystLeftRight_s32_u8_Inl(X, Lsp, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystDeltaRight_s8_u8
 *
 * \brief Hysteresis 8bit with right switching point and delta to left switching point
 *
 * Hysteresis with right switching point and delta to left switching point
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than right switching point minus delta.
 * Return value is former state value if input is between right switching point and right minus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - if Rsp < 0: Delta < (Rsp - EFX_MINSINT8)
 *
 * \param     sint8       X             Input value
 * \param     sint8       Delta         Left switching point = rsp - delta
 * \param     sint8       Rsp           Right switching point
 * \param     boolean*    State         Pointer to internal state
 * \return    boolean                   Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_s8_u8_Inl(sint8 X, sint8 Delta, sint8 Rsp, boolean* State)
{
    return(Efx_Prv_HystDeltaRight_s32_u8_Inl(X, Delta, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystDeltaRight_u16_u8
 *
 * \brief Hysteresis 16bit with right switching point and delta to left switching point
 *
 * Hysteresis with right switching point and delta to left switching point.
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than right switching point minus delta.
 * Return value is former state value if input is between right switching point and right minus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - Delta < Rsp
 *
 * \param     uint16      X         Input value
 * \param     uint16      Delta     Left switching point = rsp - delta
 * \param     uint16      Rsp       Right switching point
 * \param     boolean*    State     Pointer to internal state
 * \return    boolean               Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_u16_u8_Inl(uint16 X, uint16 Delta, uint16 Rsp, boolean* State)
{
    return(Efx_Prv_HystDeltaRight_u32_u8_Inl(X, Delta, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystDeltaRight_u32_u8
 *
 * \brief Hysteresis 32bit with right switching point and delta to left switching point
 *
 * Hysteresis with right switching point and delta to left switching point.
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than right switching point minus delta.
 * Return value is former state value if input is between right switching point and right minus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - Delta < Rsp
 *
 * \param     uint32      X         Input value
 * \param     uint32      Delta     Left switching point = rsp - delta
 * \param     uint32      Rsp       Right switching point
 * \param     boolean*    State     Pointer to internal state
 * \return    boolean               Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_u32_u8_Inl(uint32 X, uint32 Delta, uint32 Rsp, boolean* State)
{
    uint32 Lsp;


    Lsp = Mfx_Prv_Sub_u32u32_u32_Inl(Rsp, Delta);

    return(Efx_Prv_HystLeftRight_u32_u8_Inl(X, Lsp, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystDeltaRight_u8_u8
 *
 * \brief Hysteresis 8bit with right switching point and delta to left switching point
 *
 * Hysteresis with right switching point and delta to left switching point.
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than right switching point minus delta.
 * Return value is former state value if input is between right switching point and right minus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - Delta < Rsp
 *
 * \param     uint8       X         Input value
 * \param     uint8       Delta     Left switching point = rsp - delta
 * \param     uint8       Rsp       Right switching point
 * \param     boolean*    State     Pointer to internal state
 * \return    boolean               Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystDeltaRight_u8_u8_Inl(uint8 X, uint8 Delta, uint8 Rsp, boolean* State)
{
    return(Efx_Prv_HystDeltaRight_u32_u8_Inl(X, Delta, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_Prv_Hysteresis_s16_s16
 *
 * \brief Hysteresis 16-bit with right switching point and left switching point
 *
 * Return Out_LowThresholdVal if input is less than thresholdLow.
 * Return Out_HighThresholdVal if input is greater than thresholdHigh.
 * Return Out_Val in all other cases.
 *
 *
 * \param     sint16      input                 Input value
 * \param     sint16      thresholdLow          First threshold used to compute the output
 * \param     sint16      thresholdHigh         Second threshold used to compute the output
 * \param     sint16      Out_Val               Output value between the threshold
 * \param     sint16      Out_LowThresholdVal   Output value for Low Threshold trigger
 * \param     sint16      Out_HighThresholdVal  Output value for High Threshold trigger
 *
 * \return    sint16      Returns Out_Val (or) Out_LowThresholdVal (or) Out_HighThresholdVal based on conditions
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_Hysteresis_s16_s16_Inl(sint16 input, sint16 thresholdLow, sint16 thresholdHigh,
                                                   sint16 Out_Val, sint16 Out_LowThresholdVal,
                                                   sint16 Out_HighThresholdVal)
{
    return((sint16)Efx_Prv_Hysteresis_s32_s32_Inl((sint32)input, (sint32)thresholdLow, (sint32)thresholdHigh,
                                                  (sint32)Out_Val, (sint32) Out_LowThresholdVal,
                                                  (sint32)Out_HighThresholdVal));
}


/**
 **********************************************************************************************************************
 * Efx_Prv_Hysteresis_s32_s32
 *
 * \brief Hysteresis 32-bit with right switching point and left switching point
 *
 * Return Out_LowThresholdVal if input is less than thresholdLow.
 * Return Out_HighThresholdVal if input is greater than thresholdHigh.
 * Return Out_Val in all other cases.
 *
 *
 * \param     sint32      input                 Input value
 * \param     sint32      thresholdLow          First threshold used to compute the output
 * \param     sint32      thresholdHigh         Second threshold used to compute the output
 * \param     sint32      Out_Val               Output value between the threshold
 * \param     sint32      Out_LowThresholdVal   Output value for Low Threshold trigger
 * \param     sint32      Out_HighThresholdVal  Output value for High Threshold trigger
 *
 * \return    sint32      Returns Out_Val (or) Out_LowThresholdVal (or) Out_HighThresholdVal based on conditions
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_Hysteresis_s32_s32_Inl(sint32 input, sint32 thresholdLow, sint32 thresholdHigh,
                                                   sint32 Out_Val, sint32 Out_LowThresholdVal,
                                                   sint32 Out_HighThresholdVal)
{
    sint32 res_s32;

    /*
    Condition:
    If Input < thresholdLow, Then return_value = Out_LowThresholdVal
    If Input > thresholdHigh, Then return_value = Out_HighThresholdVal
    If Out_LowThresholdVal <= Input <= Out_HighThresholdVal, Then return_value = Out_Val
    */

    if(input < thresholdLow)
    {
        res_s32 = Out_LowThresholdVal;
    }
    else if(input > thresholdHigh)
    {
        res_s32 = Out_HighThresholdVal;
    }
    else
    {
        res_s32 = Out_Val;
    }

    return(res_s32);
}


/**
 **********************************************************************************************************************
 * Efx_Prv_Hysteresis_s8_s8_Inl
 *
 * \brief Hysteresis 8-bit with right switching point and left switching point
 *
 * Return Out_LowThresholdVal if input is less than thresholdLow.
 * Return Out_HighThresholdVal if input is greater than thresholdHigh.
 * Return Out_Val in other all cases.
 *
 *
 * \param     sint8      input                 Input value
 * \param     sint8      thresholdLow          First threshold used to compute the output
 * \param     sint8      thresholdHigh         Second threshold used to compute the output
 * \param     sint8      Out_Val               Output value between the threshold
 * \param     sint8      Out_LowThresholdVal   Output value for Low Threshold trigger
 * \param     sint8      Out_HighThresholdVal  Output value for High Threshold trigger
 *
 * \return    sint8      Returns Out_Val (or) Out_LowThresholdVal (or) Out_HighThresholdVal based on conditions
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_Hysteresis_s8_s8_Inl(sint8 input, sint8 thresholdLow, sint8 thresholdHigh,
                               sint8 Out_Val, sint8 Out_LowThresholdVal, sint8 Out_HighThresholdVal)
{
    return((sint8)Efx_Prv_Hysteresis_s32_s32_Inl((sint32)input, (sint32)thresholdLow, (sint32)thresholdHigh,
                                                 (sint32)Out_Val, (sint32) Out_LowThresholdVal,
                                                 (sint32)Out_HighThresholdVal));
}


/**
 **********************************************************************************************************************
 * Efx_Prv_Hysteresis_u16_u16_Inl
 *
 * \brief Hysteresis 16-bit with right switching point and left switching point
 *
 * Return Out_LowThresholdVal if input is less than thresholdLow.
 * Return Out_HighThresholdVal if input is greater than thresholdHigh.
 * Return Out_Val in other all cases.
 *
 *
 * \param     uint16      input                 Input value
 * \param     uint16      thresholdLow          First threshold used to compute the output
 * \param     uint16      thresholdHigh         Second threshold used to compute the output
 * \param     uint16      Out_Val               Output value between the threshold
 * \param     uint16      Out_LowThresholdVal   Output value for Low Threshold trigger
 * \param     uint16      Out_HighThresholdVal  Output value for High Threshold trigger
 *
 * \return    uint16      Returns Out_Val (or) Out_LowThresholdVal (or) Out_HighThresholdVal based on conditions
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Efx_Prv_Hysteresis_u16_u16_Inl(uint16 input, uint16 thresholdLow, uint16 thresholdHigh,
                                                   uint16 Out_Val, uint16 Out_LowThresholdVal,
                                                   uint16 Out_HighThresholdVal)
{
    return((uint16)Efx_Prv_Hysteresis_u32_u32_Inl((uint32)input, (uint32)thresholdLow, (uint32)thresholdHigh,
                                                  (uint32)Out_Val, (uint32)Out_LowThresholdVal,
                                                  (uint32)Out_HighThresholdVal));
}


/**
 **********************************************************************************************************************
 * Efx_Prv_Hysteresis_u32_u32_Inl
 *
 * \brief Hysteresis 32-bit with right switching point and left switching point
 *
 * Return Out_LowThresholdVal if input is less than thresholdLow.
 * Return Out_HighThresholdVal if input is greater than thresholdHigh.
 * Return Out_Val in other all cases.
 *
 *
 * \param     uint32      input                 Input value
 * \param     uint32      thresholdLow          First threshold used to compute the output
 * \param     uint32      thresholdHigh         Second threshold used to compute the output
 * \param     uint32      Out_Val               Output value between the threshold
 * \param     uint32      Out_LowThresholdVal   Output value for Low Threshold trigger
 * \param     uint32      Out_HighThresholdVal  Output value for High Threshold trigger
 *
 * \return    uint32      Returns Out_Val (or) Out_LowThresholdVal (or) Out_HighThresholdVal based on conditions
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Prv_Hysteresis_u32_u32_Inl(uint32 input, uint32 thresholdLow, uint32 thresholdHigh,
                                                   uint32 Out_Val, uint32 Out_LowThresholdVal,
                                                   uint32 Out_HighThresholdVal)
{
    uint32 res_u32;

    /*
    Condition:
    If Input < thresholdLow, Then return_value = Out_LowThresholdVal
    If Input > thresholdHigh, Then return_value = Out_HighThresholdVal
    If Out_LowThresholdVal <= Input <= Out_HighThresholdVal, Then return_value = Out_Val
    */
    if(input < thresholdLow)
    {
        res_u32 = Out_LowThresholdVal;
    }
    else if(input > thresholdHigh)
    {
        res_u32 = Out_HighThresholdVal;
    }
    else
    {
        res_u32 = Out_Val;
    }

    return(res_u32);
}


/**
 **********************************************************************************************************************
 * Efx_Prv_Hysteresis_u8_u8
 *
 * \brief Hysteresis 8-bit with right switching point and left switching point
 *
 * Return Out_LowThresholdVal if input is less than thresholdLow.
 * Return Out_HighThresholdVal if input is greater than thresholdHigh.
 * Return Out_Val in other all cases.
 *
 *
 * \param     uint8      input                 Input value
 * \param     uint8      thresholdLow          First threshold used to compute the output
 * \param     uint8      thresholdHigh         Second threshold used to compute the output
 * \param     uint8      Out_Val               Output value between the threshold
 * \param     uint8      Out_LowThresholdVal   Output value for Low Threshold trigger
 * \param     uint8      Out_HighThresholdVal  Output value for High Threshold trigger
 *
 * \return    uint8      Returns Out_Val (or) Out_LowThresholdVal (or) Out_HighThresholdVal based on conditions
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Efx_Prv_Hysteresis_u8_u8_Inl(uint8 input, uint8 thresholdLow, uint8 thresholdHigh, uint8 Out_Val,
                                                uint8 Out_LowThresholdVal, uint8 Out_HighThresholdVal)
{
    return((uint8)Efx_Prv_Hysteresis_u32_u32_Inl((uint32)input, (uint32)thresholdLow, (uint32)thresholdHigh,
                                                 (uint32)Out_Val, (uint32)Out_LowThresholdVal,
                                                 (uint32)Out_HighThresholdVal));
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftDelta_s16_u8
 *
 * \brief Hysteresis 16bit with left switching point and delta to right switching point
 *
 * Hysteresis with left switching point and delta to right switching point.
 *
 * Return value is TRUE if input is greater than left switching point plus delta.
 * Return value is FALSE if input is less than left switching point.
 * Return value is the previous state value if input is between left switching point and left plus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - if Lsp > 0: Delta < (EFX_MAXSINT16 - Lsp)
 *
 * \param     sint16      X            Input value
 * \param     sint16      Lsp          Left switchig point
 * \param     sint16      Delta        Right switching point = lsp + delta
 * \param     boolean*    State        Pointer to internal state
 * \return    boolean                  Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_s16_u8_Inl(sint16 X, sint16 Lsp, sint16 Delta, boolean* State)
{
    return(Efx_Prv_HystLeftDelta_s32_u8_Inl(X, Lsp, Delta, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftDelta_s32_u8
 *
 * \brief Hysteresis 32bit with left switching point and delta to right switching point
 *
 * Hysteresis with left switching point and delta to right switching point.
 *
 * Return value is TRUE if input is greater than left switching point plus delta.
 * Return value is FALSE if input is less than left switching point.
 * Return value is the previous state value if input is between left switching point and left plus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - if Lsp > 0: Delta < (EFX_MAXSINT32 - Lsp)
 *
 * \param     sint32      X            Input value
 * \param     sint32      Lsp          Left switchig point
 * \param     sint32      Delta        Right switching point = lsp + delta
 * \param     boolean*    State        Pointer to internal state
 * \return    boolean                  Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_s32_u8_Inl(sint32 X, sint32 Lsp, sint32 Delta, boolean* State)
{
    sint32 Rsp;


    Rsp = Mfx_Prv_Add_s32s32_s32_Inl(Lsp, Delta);

    return(Efx_Prv_HystLeftRight_s32_u8_Inl(X, Lsp, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftDelta_s8_u8
 *
 * \brief Hysteresis 8bit with left switching point and delta to right switching point
 *
 * Hysteresis with left switching point and delta to right switching point.
 *
 * Return value is TRUE if input is greater than left switching point plus delta.
 * Return value is FALSE if input is less than left switching point.
 * Return value is the previous state value if input is between left switching point and left plus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - if Lsp > 0: Delta < (EFX_MAXSINT8 - Lsp)
 *
 * \param     sint8       X            Input value
 * \param     sint8       Lsp          Left switchig point
 * \param     sint8       Delta        Right switching point = lsp + delta
 * \param     boolean*    State        Pointer to internal state
 * \return    boolean                  Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_s8_u8_Inl(sint8 X, sint8 Lsp, sint8 Delta, boolean* State)
{
    return(Efx_Prv_HystLeftDelta_s32_u8_Inl(X, Lsp, Delta, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftDelta_u16_u8
 *
 * \brief Hysteresis 16bit with left switching point and delta to right switching point
 *
 * Hysteresis with left switching point and delta to right switching point.
 *
 * Return value is TRUE if input is greater than left switching point plus delta.
 * Return value is FALSE if input is less than left switching point.
 * Return value is former state value if input is between left switching point and left plus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - Delta < (EFX_MAXUINT16 - Lsp)
 *
 * \param     uint16      X            Input value
 * \param     uint16      Lsp          Left switchig point
 * \param     uint16      Delta        Right switching point = lsp + delta
 * \param     boolean*    State        Pointer to internal state
 * \return    boolean                  Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_u16_u8_Inl(uint16 X, uint16 Lsp, uint16 Delta, boolean* State)
{
    return(Efx_Prv_HystLeftDelta_u32_u8_Inl(X, Lsp, Delta, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftDelta_u32_u8
 *
 * \brief Hysteresis 32bit with left switching point and delta to right switching point
 *
 * Hysteresis with left switching point and delta to right switching point.
 *
 * Return value is TRUE if input is greater than left switching point plus delta.
 * Return value is FALSE if input is less than left switching point.
 * Return value is former state value if input is between left switching point and left plus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - Delta < (EFX_MAXUINT32 - Lsp)
 *
 * \param     uint32      X            Input value
 * \param     uint32      Lsp          Left switchig point
 * \param     uint32      Delta        Right switching point = lsp + delta
 * \param     boolean*    State        Pointer to internal state
 * \return    boolean                  Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_u32_u8_Inl(uint32 X, uint32 Lsp, uint32 Delta, boolean* State)
{
    uint32 Rsp;


    Rsp = Mfx_Prv_Add_u32u32_u32_Inl(Lsp, Delta);

    return(Efx_Prv_HystLeftRight_u32_u8_Inl(X, Lsp, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftDelta_u8_u8
 *
 * \brief Hysteresis 8bit with left switching point and delta to right switching point
 *
 * Hysteresis with left switching point and delta to right switching point.
 *
 * Return value is TRUE if input is greater than left switching point plus delta.
 * Return value is FALSE if input is less than left switching point.
 * Return value is former state value if input is between left switching point and left plus delta.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Delta > 0
 * - Delta < (EFX_MAXUINT8 - Lsp)
 *
 * \param     uint8       X            Input value
 * \param     uint8       Lsp          Left switchig point
 * \param     uint8       Delta        Right switching point = lsp + delta
 * \param     boolean*    State        Pointer to internal state
 * \return    boolean                  Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftDelta_u8_u8_Inl(uint8 X, uint8 Lsp, uint8 Delta, boolean* State)
{
    return(Efx_Prv_HystLeftDelta_u32_u8_Inl(X, Lsp, Delta, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftRight_s16_u8
 *
 * \brief Hysteresis 16bit with left and right switching point
 *
 * Hysteresis with left and right switching point.
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than left switching point.
 * Return value is former state value if input is between left and right switching points.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Lsp < Rsp
 *
 * \param     sint16     X          Input value
 * \param     sint16     Lsp        Left switching point
 * \param     sint16     Rsp        Right switching point
 * \param     boolean*   State      Pointer to internal state
 * \return    boolean               Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_s16_u8_Inl(sint16 X, sint16 Lsp, sint16 Rsp, boolean* State)
{
    return(Efx_Prv_HystLeftRight_s32_u8_Inl(X, Lsp, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftRight_s32_u8
 *
 * \brief Hysteresis 32bit with left and right switching point
 *
 * Hysteresis with left and right switching point.
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than left switching point.
 * Return value is former state value if input is between left and right switching points.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Lsp < Rsp
 *
 * \param     sint32     X          Input value
 * \param     sint32     Lsp        Left switching point
 * \param     sint32     Rsp        Right switching point
 * \param     boolean*   State      Pointer to internal state
 * \return    boolean               Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_s32_u8_Inl(sint32 X, sint32 Lsp, sint32 Rsp, boolean* State)
{
    if(X > Rsp)
    {
        *State = TRUE;
    }
    else
    {
        if (X < Lsp)
        {
            *State = FALSE;
        }
        /* No else: Previous state will be returned */
    }

    return *State;
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftRight_s8_u8
 *
 * \brief Hysteresis 8bit with left and right switching point
 *
 * Hysteresis with left and right switching point.
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than left switching point.
 * Return value is former state value if input is between left and right switching points.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Lsp < Rsp
 *
 * \param     sint8     X           Input value
 * \param     sint8     Lsp         Left switching point
 * \param     sint8     Rsp         Right switching point
 * \param     boolean*  State       Pointer to internal state
 * \return    boolean               Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_s8_u8_Inl(sint8 X, sint8 Lsp, sint8 Rsp, boolean* State)
{
    return(Efx_Prv_HystLeftRight_s32_u8_Inl(X, Lsp, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftRight_u16_u8
 *
 * \brief Hysteresis 16bit with left and right switching point
 *
 * Hysteresis with left and right switching point.
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than left switching point.
 * Return value is former state value if input is between left and right switching points.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Lsp < Rsp
 *
 * \param     uint16     X           Input value
 * \param     uint16     Lsp         Left switching point
 * \param     uint16     Rsp         Right switching point
 * \param     boolean*   State       Pointer to internal state
 * \return    boolean                Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_u16_u8_Inl(uint16 X, uint16 Lsp, uint16 Rsp, boolean* State)
{
    return(Efx_Prv_HystLeftRight_u32_u8_Inl(X, Lsp, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftRight_u32_u8
 *
 * \brief Hysteresis 32bit with left and right switching point
 *
 * Hysteresis with left and right switching point.
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than left switching point.
 * Return value is former state value if input is between left and right switching points.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Lsp < Rsp
 *
 * \param     uint32     X           Input value
 * \param     uint32     Lsp         Left switching point
 * \param     uint32     Rsp         Right switching point
 * \param     boolean*   State       Pointer to internal state
 * \return    boolean                Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_u32_u8_Inl(uint32 X, uint32 Lsp, uint32 Rsp, boolean* State)
{
    if(X > Rsp)
    {
        *State = TRUE;
    }
    else
    {
        if (X < Lsp)
        {
            *State = FALSE;
        }
        /* No else: Previous state will be returned */
    }

    return *State;
}


/**
 **********************************************************************************************************************
 * Efx_HystLeftRight_u8_u8
 *
 * \brief Hysteresis 8bit with left and right switching point
 *
 * Hysteresis with left and right switching point.
 *
 * Return value is TRUE if input is greater than right switching point.
 * Return value is FALSE if input is less than left switching point.
 * Return value is former state value if input is between left and right switching points.
 *
 * Restrictions:
 * The following constraints must be satisfied by the user (they are not handled by the implementation):
 * - Lsp < Rsp
 *
 * \param     uint8      X           Input value
 * \param     uint8      Lsp         Left switching point
 * \param     uint8      Rsp         Right switching point
 * \param     boolean*   State       Pointer to internal state
 * \return    boolean                Returns TRUE or FALSE depending on input value and state.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_HystLeftRight_u8_u8_Inl(uint8 X, uint8 Lsp, uint8 Rsp, boolean* State)
{
    return(Efx_Prv_HystLeftRight_u32_u8_Inl(X, Lsp, Rsp, State));
}


/**
 **********************************************************************************************************************
 * Basic ramp functionality
 *
 * The ramp increases or decreases a value with slope * dT depending if State > Target or State < Target.
 *
 * \param   sint32                            X_s32        Input value for the ramp to reach
 * \param   Efx_StateRamp_Type * const        State_cpst   Actual value of the ramp
 * \param   const Efx_ParamRamp_Type * const  Param_cpcst  Pointer to structure with slope values
 * \param   sint32                            dT_s32       Delay time dT
 * \return  void                                           No return value
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_RampCalc_Inl(sint32 X_s32, Efx_StateRamp_Type* const State_cpst,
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
            Dy = Efx_Prv_Div_s64s32_s32_Inl(((Efx_sint64)Param_cpcst->SlopePos * dT_s32) + 32768000LL, 65536000L);
            State_cpst->State = Mfx_Prv_Add_s32s32_s32_Inl(State_cpst->State, Mfx_Prv_Max_s32_Inl(Dy, 1L));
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
                Dy = Efx_Prv_Div_s64s32_s32_Inl(((Efx_sint64)Param_cpcst->SlopeNeg * dT_s32) + 32768000LL, 65536000L);
                State_cpst->State = Mfx_Prv_Sub_s32s32_s32_Inl(State_cpst->State, Mfx_Prv_Max_s32_Inl(Dy, 1L));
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


/**
 **********************************************************************************************************************
 * Activation service for Jump Functionality of ramp functionality
 *
 * Activates Jump Functionality. Must be called before ramp calc service is called.
 *
 * \param   sint32 X_s32                           Input value X
 * \param   Efx_StateRamp_Type * const State_cpst  Pointer to status structure of ramp functionality
 * \return  sint32                                 None
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_RampCalcJump_Inl(sint32 X_s32, Efx_StateRamp_Type* const State_cpst)
{
    if ((Mfx_Prv_Sub_s32s32_s32_Inl(X_s32, State_cpst->State) * State_cpst->Dir) < 0)
    {
        State_cpst->State = X_s32;
        State_cpst->Dir = EFX_RAMPDIR_END;
    }
}


/**
 **********************************************************************************************************************
 * Activation service for Switch Functionality of ramp functionality
 *
 * Activates Switch Functionality. Must be called before ramp calc service is called.
 *
 * \param   sint32 Xa_s32                             Value for input A
 * \param   sint32 Xb_s32                             Value for input B
 * \param   boolean State_cpst                        Switch between input A and B
 * \param   Efx_StateRamp_Type * const State_cpst     Pointer to status structure of ramp functionality
 * \return  sint32                                    Return value, is input A or B based on parameter State_cpst
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_RampCalcSwitch_Inl(sint32 Xa_s32, sint32 Xb_s32, boolean Switch_B, 
                                               Efx_StateRamp_Type* const State_cpst)
{
    sint32 X_s32;

    if (Switch_B != FALSE)
    {
        X_s32 = Xa_s32;

        if (State_cpst->Switch != EFX_RAMPSWITCH_XA)
        {
            State_cpst->Dir = EFX_RAMPDIR_END;
            State_cpst->Switch = EFX_RAMPSWITCH_XA;
        }
    }
    else
    {
        X_s32 = Xb_s32;

        if (State_cpst->Switch != EFX_RAMPSWITCH_XB)
        {
            State_cpst->Dir = EFX_RAMPDIR_END;
            State_cpst->Switch = EFX_RAMPSWITCH_XB;
        }
    }

    return (X_s32);
}

/**
 **********************************************************************************************************************
 * Check if ramp target is reached
 *
 * Efx_RampCheckActivity checks if ramp service has finished ramping to target value or ramp service is still working.
 *
 * \param   Efx_StateRamp_Type * const State_cpst   Pointer to state of ramp service
 * \return  boolean                                 TRUE: Target is reached, FALSE: Target is not reached
 **********************************************************************************************************************
 */
/* MISRA RULE 16.7 VIOLATION: The interface is specified in AUTOSAR without a const. */
LOCAL_INLINE boolean Efx_Prv_RampCheckActivity_Inl(Efx_StateRamp_Type* const State_cpst)
{
    return ((boolean)(State_cpst->Dir != EFX_RAMPDIR_END) ? TRUE : FALSE);
}


/**
 **********************************************************************************************************************
 * Get information which input value (A or B) will currently be reached from ramp switch functionality
 *
 * Current information will be given readout from flags of ramp switch service
 *
 * \param   Efx_StateRamp_Type * const State_cpst   Pointer to flags of ramp switch service
 * \return  boolean                                 TRUE: Ramp is switched to input A, 
 *                                                  FALSE: Ramp is switched to input B
 **********************************************************************************************************************
 */
/* MISRA RULE 16.7 VIOLATION: The interface is specified in AUTOSAR without a const. */
LOCAL_INLINE boolean Efx_Prv_RampGetSwitchPos_Inl(Efx_StateRamp_Type* const State_cpst)
{
    return ((boolean)(State_cpst->Switch > 0) ? TRUE : FALSE);
}


/**
 **********************************************************************************************************************
 * Setting initial value of internal states of ramp functionality
 *
 * With Efx_RampInitState initial values of states structure can be set for ramp functionality
 *
 * \param   Efx_StateRamp_Type * const State_cpst   Pointer to state structure of ramp functionality
 * \param   sint32 Val_s32                          Initial value to be set
 * \return  void                                    None
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_RampInitState_Inl(Efx_StateRamp_Type* const State_cpst, sint32 Val_s32)
{
    State_cpst->State  = Val_s32;
    State_cpst->Dir    = EFX_RAMPDIR_END;
    State_cpst->Switch = EFX_RAMPSWITCH_XA;
}


/**
 **********************************************************************************************************************
 * Out service for ramp functionality
 *
 * Returns the sint32 value of ramp functionality.
 *
 * \param   const Efx_StateRamp_Type * const State_cpst  Pointer to status structure of ramp functionality
 * \return  sint32                                       None
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_RampOut_s32_Inl(const Efx_StateRamp_Type* const State_cpcst)
{
    return (State_cpcst->State);
}


/**
 **********************************************************************************************************************
 * Setting positive and negative slope of ramp functionality
 *
 * With Efx_RampSetParam positive and negative slope values can be set to parameter structure.
 *
 *
 * \param   Efx_ParamRamp_Type * const Param_cpst   Boolean input value
 * \param   uint32 SlopePosVal_u32                  Positive slope value to be set
 * \param   uint32 SlopeNegVal_u32                  Negative slope value to be set
 * \return  void                                    None
 **********************************************************************************************************************
 */
LOCAL_INLINE void Efx_Prv_RampSetParam_Inl(Efx_ParamRamp_Type* const Param_cpst, uint32 SlopePosVal_u32,
                                       uint32 SlopeNegVal_u32)
{
    Param_cpst->SlopePos = SlopePosVal_u32;
    Param_cpst->SlopeNeg = SlopeNegVal_u32;
}


/**
 **********************************************************************************************************************
 * Efx_RSFlipFlop
 *
 * RS flip flop
 *
 * Resets the flipflop state to FALSE, if R_Val == TRUE, else sets the flipflop state to TRUE,
 * if R_Val != TRUE and S_Val == FALSE or does nothing, if R_Val and S_Val == FALSE
 *
 * \param     boolean  R_Val         Reset input. Sets the flipflop state to FALSE.
 * \param     boolean  S_Val         Set input. Sets the flipflop state to TRUE.
 * \param     boolean*  State        Pointer to state variable.
 * \return    boolean                New state of the flipflop
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_RSFlipFlop_Inl(boolean R_Val, boolean S_Val, boolean* State_Val)
{
    *(State_Val) = ((R_Val) != FALSE) ? FALSE : (((S_Val) != FALSE) ? TRUE : *(State_Val));

    return (*State_Val);
}


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 1     28.07.2015 NDI1COB
 *   updated for Misra 2012 warnings
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.7.0.0; 1     15.01.2014 MRE1COB
 *   Review Comments Incorporated
 * 
 * AR40.7.0.0; 0     07.01.2014 MRE1COB
 *   AR412 Delta Changes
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
 * AR40.3.0.1; 0     26.04.2012 VKA2FE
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
 * End of header file: $Name______:Efx_Control_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_CONTROL_INL_H */
#endif
