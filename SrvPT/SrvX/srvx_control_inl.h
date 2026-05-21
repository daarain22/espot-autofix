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

#ifndef _SRVX_CONTROL_INL_H
#define _SRVX_CONTROL_INL_H


/*
 **********************************************************************************************************************
 * List of functions
 *
 * SrvX_TrnOnDlyBooleanInit_inline    SrvX_TrnOnDlyBoolean_B_inline
 * SrvX_TrnOffDlyBooleanInit_inline   SrvX_TrnOffDlyBoolean_B_inline
 * SrvX_DebounceBooleanInit_inline    SrvX_DebounceBooleanSetParam_inline
 *
 **********************************************************************************************************************
 */

 
 /*
 **********************************************************************************************************************
 *
 *
 *
 * DEBOUNCE
 *
 *
 *
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * Initialization of internal state of service SrvX_DebounceBoolean_B
 *
 * \param   SrvX_DebounceBooleanState_t * const State_cpst      Constant pointer of state structure
 * \param   bool X_b                                            Value for old X value
 * \return  none
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_DebounceBooleanInit_inline(SrvX_DebounceBooleanState_t * const State_cpst, bool X_b)
{
    State_cpst->Timer = 0L;
    State_cpst->XOld  = X_b;
}


/**
 **********************************************************************************************************************
 * Initialization of parameters of service SrvX_DebounceBoolean_B
 *
 * \param   SrvX_DebounceBooleanParam_t * const Param_cpcst     Pointer to parameter structure
 * \param   uint16 TimeHighLow_u16                              Time value for high-low switch of boolean signal
 * \param   uint16 TimeLowHigh_u16                              Time value for low-high switch of boolean signal
 * \return  none
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_DebounceBooleanSetParam_inline(SrvX_DebounceBooleanParam_t * const Param_cpcst,
                                                                 uint16 TimeHighLow_u16, uint16 TimeLowHigh_u16)
{
    Param_cpcst->TimeLowHigh_C = TimeLowHigh_u16;
    Param_cpcst->TimeHighLow_C = TimeHighLow_u16;
}



/*
 **********************************************************************************************************************
 *
 *
 *
 * TURN ON / OFF DELAY
 *
 *
 *
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * Initialization of internal time value for SrvX_TrnOnDlyS32
 *
 * \param   sint32 * const Time_cps32      Constant pointer of internal timer value
 * \return  none
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_TrnOnDlyBooleanInit_inline(sint32 * const Time_cps32)
{
    *Time_cps32 = MAXSINT32;
}


/**
 **********************************************************************************************************************
 * Turn on delay of a boolean variable
 *
 * SrvX_TrnOnDlyS32_B detects if an boolean input value is set to "TRUE" for a period of time (given as DelayTime).
 * In that case TRUE is returned. 
 *
 * Conditions:
 * DelayTime_s32 must be > 0 and should not be set to MAXSINT32.
 *
 * \param   bool           Signal_b        Boolean input value
 * \param   sint32 * const Time_cps32      Constant pointer of internal timer value
 * \param   sint32         DelayTime_s32   Delay time
 * \param   sint32         dT_s32          Sample time dT
 * \return  Delayed boolean input value
 **********************************************************************************************************************
 */
LOCAL_INLINE bool SrvX_TrnOnDlyBoolean_B_inline(bool Signal_b, sint32 * const Time_cps32,
                                                           sint32 DelayTime_s32, sint32 dT_s32)
{
    bool retval_b;


    /* Check if input value is still set */
    if (Signal_b != FALSE)
    {
        /* Check if delay time is expired */
        if (*Time_cps32 < DelayTime_s32)
        {
            /* Increment internal time value (basic service is used to avoid an overrun) */
            *Time_cps32 = SrvB_Add_S32S32_S32_inline(*Time_cps32, dT_s32);

            /* DelayTime is not expired */
            retval_b = FALSE;
        }
        else
        {
            /* Internal time value is set to maximum value because input is TRUE and output has to stay at TRUE */
            /* until input will be reset to FALSE.                                                                   */
            *Time_cps32 = MAXSINT32;		
            /* Input value was set longer or exact for DelayTime */
            retval_b = TRUE;
        }
    }
    else
    {
        /* Input value was not set, reset internal timer */
        *Time_cps32 = 0;
        /* DelayTime was not expired */
        retval_b = FALSE;
    }

    return retval_b;
}


/**
 **********************************************************************************************************************
 * Initialization of internal time value for SrvX_TrnOffDlyS32
 *
 * \param   sint32 * const Time_cps32      Constant pointer of internal timer value
 * \return  none
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_TrnOffDlyBooleanInit_inline(sint32 * const Time_cps32)
{
    *Time_cps32 = MAXSINT32;
}


/**
 **********************************************************************************************************************
 * Turn off delay of a boolean variable
 *
 * SrvX_TrnOffDlyS32_B detects if an boolean input value is set to "FALSE" for a period of time (given as DelayTime).
 * In that case FALSE is returned. 
 *
 * Conditions:
 * DelayTime_s32 must be > 0 and should not be set to MAXSINT32.
 *
 * \param   bool           Signal_b        Boolean input value
 * \param   sint32 * const Time_cps32      Constant pointer of internal timer value
 * \param   sint32         DelayTime_s32   Delay time
 * \param   sint32         dT_s32          Sample time dT
 * \return  Delayed boolean input value
 **********************************************************************************************************************
 */
LOCAL_INLINE bool SrvX_TrnOffDlyBoolean_B_inline(bool Signal_b, sint32 * const Time_cps32,
                                                            sint32 DelayTime_s32, sint32 dT_s32)
{
    bool retval_b;


    /* Check if input value is still not set */
    if (Signal_b == FALSE)
    {
        /* Check if delay time is expired */
        if (*Time_cps32 < DelayTime_s32)
        {
            /* Increment internal time value (basic service is used to avoid an overrun) */
            *Time_cps32 = SrvB_Add_S32S32_S32_inline(*Time_cps32, dT_s32);

            /* DelayTime is not expired */
            retval_b = TRUE;
        }
        else
        {
            /* Internal time value is set to maximum value because input is FALSE and output has to stay at FALSE */
            /* until input will be set to TRUE.                                                                   */
            *Time_cps32 = MAXSINT32;

            /* Input value was not set longer or exact for DelayTime */
            retval_b = FALSE;
        }
    }
    else
    {
        /* Input value was set, reset internal timer */
        *Time_cps32 = 0;
        /* DelayTime was not expired */
        retval_b = TRUE;
    }

    return retval_b;
}


/* _SRVX_CONTROL_INL_H */
#endif
