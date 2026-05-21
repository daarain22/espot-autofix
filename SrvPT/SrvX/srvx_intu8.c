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
 * Integration function.
 *
 * Integration function
 *
 * \param           X       Integrator input
 * \param           State   pointer to actual internal state. The internal state is stored as
 *                          (State * 2^16)
 * \param           T1Rec   reciprocal time factor ( 2^32 / T1; T1 in same quantisation as Dt)
 * \param           Dt      Sample time
 * \return                  Returns the unsigned 8 Bit value of the integration result
 ***************************************************************************************************
 */
uint8 SrvX_IntU8(sint32 X, sint32 *State, sint32 T1Rec, sint32 Dt)
{
    uint64 temp_ll;
    uint32 Q;
    sint32 Temp;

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

    Temp = SrvB_Add32_inline((*State), SrvB_Mul32_inline((sint32)Q, X));

    /*MAXUINT8 << 16 = 0 x FF 0000                                                                */
    (*State) = SrvB_RangeLimiter_S32(Temp, 0L, 0xFF0000L);


    /* Return upper 16 bits of state limited to uint8 as output                                   */
    return (uint8)(*State /65536L);
}

