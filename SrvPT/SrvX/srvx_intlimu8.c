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
 * Integration function with limitation.
 *
 * Integration function with limitation to either upper or lower boundary.
 *
 *
 * \param           X       Integrator input
 * \param           State   Pointer to structure with status information. Status information is
 *                          stored internaly as (State * 2^16)
 * \param           Param   Pointer to structure with limiting parameters. Limitation is only
 *                          activated if Max > Min.
 * \param           T1Rec   reciprocal time factor ( 2^32 / T1; T1 in same quantisation as Dt)
 * \param           Dt      Sample time
 * \return          Returns the unsigned 8 Bit value of the integration result limited to Min or Max
 * \seealso         SrvX_IntLimU8Param_t
 ***************************************************************************************************
 */
uint8 SrvX_IntLimU8(sint32 X, sint32 *State, const SrvX_IntLimU8Param_t *Param,
                    sint32 T1Rec, sint32 Dt)
{
    uint64 temp_ll;
    uint32 Q;

    /* Calculate the new state value                                                              */
    /* state(k)= state(k-1) + Dt/Time * X                                                         */
    temp_ll = (uint64)Dt * (uint64)T1Rec;

    if((uint32)(temp_ll >> 48U) > 0UL)
    {
        Q = MAXUINT32;
    }
    else
    {
        Q = (uint32)(temp_ll >> 16U);
    }

    (*State) = SrvB_Add32_inline(*State, SrvB_Mul32_inline((sint32)Q, X));

    if(Param->Max > Param->Min)
    {
        /* If result outside min/max window , then do limitation                                  */
        /* MISRA RULE 37 VIOLATION: Variable this is not problematic in this case. */
        (*State) = SrvB_RangeLimiter_S32((*State), ((sint32)(Param->Min) << 16U), ((sint32)(Param->Max) << 16U)); 
    }
    else
    {
        (*State) = SrvB_RangeLimiter_S32((*State), 0L, (sint32)(MAXUINT32 >> 8U));
    }

    /* Return upper 16 bits of state limited to uint8 as output                                   */
    return (uint8)((*State) / 65536L);
}

