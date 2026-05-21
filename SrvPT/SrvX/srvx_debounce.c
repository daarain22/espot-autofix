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
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "srvx_inf.h"


/**
 ***************************************************************************************************
 * Debouncing of digital signals.
 *
 * Debounces a digital input signal and returns the state of the signal as a boolean value
 *
 * \param           X       Input value
 * \param           State   Pointer to state structure
 * \param           Param   Pointer to parameter structure. Content:
 *                          - TimeHighLow is the time needed to recognize a Low signal given in
 *                            same quantization as Dt
 *                          - TimeLowHigh is the time needed to recognize a High signal given in
 *                            same quantization as Dt
 *                          TimeHighLow and TimeLowHigh are given in 10ms
 *
 * \param           Dt      Sample time. Given in us.
 * \return                  Returns the debounced input value
 * \seealso         SrvX_DebounceState_t SrvX_DebounceParam_t
 * \usedresources
 ***************************************************************************************************
 */
bool SrvX_Debounce(bool X, SrvX_DebounceState_t *State, const SrvX_DebounceParam_t *Param,sint32 Dt)
{
    if(X == State->XOld)                            /* Input has not changed */
    {
        State->Timer = 0L;                          /* Stop timer  */
    }
    else
    {                                               /* Check if the running timer has run out */
        if(State->Timer >= ((X != FALSE) ? (Param->TimeLowHigh*10000) : (Param->TimeHighLow*10000)))
        {
            State->XOld  = X;
            State->Timer = 0L;
        }
        else
        {
            State->Timer += Dt;                       /* actualize timer for low->high transition */
        }
    }
    return State->XOld;                             /* Return internal state */
}
