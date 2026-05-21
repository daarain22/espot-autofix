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

/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */

/* Internal definitions for the PT1 element */
#define CONST_1_0       0x10000UL  /**< Representation of (1 * 2^16) for internal caluclation     */
#define CONST_0_333     0x5555UL   /**< Representation of (1/3 * 2^16) for internal caluclation   */

/*
 ***************************************************************************************************
 * private Type definitions
 ***************************************************************************************************
 */




/**
 ***************************************************************************************************
 * Proportional element with 1st order time delay.
 *
 * Proportional element with 1st order time delay. This element is implemented as a pure filter
 * with Kp = 1.
 *
 * \param           X       Input value for the PT1 element
 * \param           State   Internal state of the PT1 element which is stored multiplied with 2^16
 * \param           T1Rec   Time factor as reciprocal value. T1Rec is given as 0x10000000 / T1.
 * \param           Dt      Sample time. Multiplied with 2^16
 * \return                  Returns the PT1 filtered response to the input signal as uint
 ***************************************************************************************************
 */
uint8 SrvX_PT1U8(sint32 X, sint32 *State, sint32 T1Rec, sint32 Dt)
{
    uint64 temp_ll;
    uint32 Q;


    if(T1Rec == MAXSINT32)
    {
        /* T1Rec_S32 = MAXSINT32 corresponds to T1 = 0: PT1 filter will be inactive, output is input */
        /* MISRA RULE 37 VIOLATION: Left shift of input variable with maximum 16Bit
            content can be shifted for 16Bits easily without loosing any information
        */
        *State = X << 16U;
    }
    else
    {
        Q = (uint32)(((uint64)Dt * (uint64)T1Rec) >> 16U);

        if( Q > (CONST_0_333) )
        {
            /* If dT/T1 is less than 1/3, then exp can be calculated linear, as the difference    */
            /* between "real" exp and the linearisation is neglectable.                           */
            /* If not then exp is calculated  via SrvX_Exp                                        */
            Q = (CONST_1_0) - (uint32)SrvX_Exp_inline((sint32)Q);
        }

        /* Calculation of Y(k) = Y(k-1) + (X(k)-Y(k-1))*Q                                         */
        if(X > (*State / 65536L))
        {
            temp_ll = ((uint64)(X - (*State / 65536L)) * Q);

            if((uint32)(temp_ll >> 32U) > 0UL)
            {
                /* MISRA RULE 37 VIOLATION: Left shift of input variable with maximum 16Bit
                    content can be shifted for 16Bits easily without loosing any information
                */
                *State = X << 16U;
            }
            else
            {
                *State += (sint32)temp_ll;
            }
        }
        else
        {
            temp_ll = ((uint64)((*State / 65536L) - X) * Q);

            if((uint32)(temp_ll >> 32U) > 0UL)
            {
                /* MISRA RULE 37 VIOLATION: Left shift of input variable with maximum 16Bit
                    content can be shifted for 16Bits easily without loosing any information
                */
                *State = X << 16U;
            }
            else
            {
                *State -= (sint32)temp_ll;
            }
        }
    }
    return (uint8)(*State / 65536L);
}

