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

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "common.h"
#include "srvx_inf.h"


/**
 ***********************************************************************************************************************
 * Debouncing of digital signals.
 *
 * Debounces a digital input signal and returns the state of the signal as a boolean value
 *
 * \param   bool X_b                                               Input value
 * \param   SrvX_DebounceBooleanState_t * const State_cpst         Pointer to state structure
 * \param   const SrvX_DebounceBooleanParam_t * const Param_cpcst  Pointer to parameter structure.
 * \param   sint32 dT_s32                                          Sample time. Given in us.
 * \return  bool                                                   Returns the debounced input value
 ***********************************************************************************************************************
*/
bool SrvX_DebounceBoolean_B(bool X_b, SrvX_DebounceBooleanState_t * const State_cpst,
                            const SrvX_DebounceBooleanParam_t * const Param_cpcst, sint32 dT_s32)
{
    uint16 timerval_u16;

    /* Check if input state is changed */
    if(X_b == State_cpst->XOld)
    {
        /* Input is not changed, reset timer */
        State_cpst->Timer = 0L;
    }
    else
    {
        /* Input is changed, check debounce via timer value */

        timerval_u16 = ((X_b != FALSE) ?  Param_cpcst->TimeLowHigh_C : Param_cpcst->TimeHighLow_C);

        if(State_cpst->Timer >= (sint32)((sint32)timerval_u16 * 10000L))
        {
            State_cpst->XOld  = X_b;
            State_cpst->Timer = 0L;
        }
        else
        {
            State_cpst->Timer = SrvB_Add_S32S32_S32_inline(State_cpst->Timer, dT_s32);
        }
    }

    /* Return internal state = input value */
    return State_cpst->XOld;
}



#if (SRVX_DEBOUNCEBOOLEANINIT_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_DebounceBooleanInit(SrvX_DebounceBooleanState_t * const State_cpst, bool X_b)
    {
        SrvX_DebounceBooleanInit_inline(State_cpst, X_b);
    }
/* SRVX_DEBOUNCEBOOLEANINIT_LOCATION != SRVX_LOCATION_INLINE */
#endif

#if (SRVX_DEBOUNCEBOOLEANSETPARAM_LOCATION != SRVX_LOCATION_INLINE)
    void SrvX_DebounceBooleanSetParam(SrvX_DebounceBooleanParam_t * const Param_cpcst,
                                      uint16 TimeHighLow_u16, uint16 TimeLowHigh_u16)
    {
        SrvX_DebounceBooleanSetParam_inline(Param_cpcst, TimeHighLow_u16, TimeLowHigh_u16);
    }
/* SRVX_DEBOUNCEBOOLEANSETPARAM_LOCATION != SRVX_LOCATION_INLINE */
#endif
