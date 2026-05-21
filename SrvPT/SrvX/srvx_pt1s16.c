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

#define CONST_1_0      0x10000UL    /**< Representation of (1 * 2^16) for internal caluclation    */

/**
 ***************************************************************************************************
 * Proportional element with 1st order time delay.
 *
 * Proportional element with 1st order time delay. This element is implemented as a pure filter
 * with Kp = 1.
 *
 * \param     X_s32       Input value for the PT1 element
 * \param     State_ps32  Internal state of the PT1 element which is stored multiplied with 2^16
 * \param     T1Rec_s32   Time factor as reciprocal value. T1Rec is given as 0x10000000 / T1.
 * \param     Dt_s32      Sample time. Multiplied with 2^16
 * \return    Returns the PT1 filtered response to the input signal as sint16
 ***************************************************************************************************
 */
sint16 SrvX_PT1S16(sint32 X_s32, sint32 *State_ps32, sint32 T1Rec_s32, sint32 Dt_s32)
{
    uint32 Q_u32;
	sint64 tmp_s64;
    sint32 lState_s32;


    if(T1Rec_s32 == MAXSINT32)
    {
        /* T1Rec_S32 = MAXSINT32 corresponds to T1 = 0: PT1 filter will be inactive, output is input */
        /* MISRA RULE 37 VIOLATION: Left shift of input variable with maximum 16Bit
            content can be shifted for 16Bits easily without loosing any information */
        lState_s32 = X_s32 << 16U;
    }
    else
    {
        /* Calculate dT / T1 by multiplying dt and T1Rec                                      */
        Q_u32 = (uint32)(((uint64)Dt_s32 * (uint64)T1Rec_s32) >> 16U);

        /* The result of SrvX_Exp is casted to uint32 for MISRA reasons. As the result of     */
        /* SrvX_Exp is positive under all circumstances, this is no problem at all.           */
        Q_u32 = CONST_1_0 - (uint32)SrvX_Exp_inline((sint32)Q_u32);


        lState_s32 = *State_ps32;
        /*asm volatile ("madd %0,%1,%2,%3":"=d"(tmp_s32):"d"(lState_s32),"%d"(X_s32 - (lState_s32>>16)),"d"(Q_u32));*/
		tmp_s64 = (sint64)lState_s32 + (((sint64)X_s32 - (sint64)(lState_s32 >> 16U)) * (sint64)Q_u32);
        /* MISRA RULE 5,30 VIOLATION: the variable is set in the asm statement;
                                      special character is needed */
        /*(Q_u32 = _mfcr($psw);*/
		if((tmp_s64 > (sint64)MAXSINT32) || (tmp_s64 < (sint64)MINSINT64))
		{
            /* Result cannot be represented on sint32 value   */
            /* MISRA RULE 37 VIOLATION: Left shift of input variable with maximum 16Bit
                content can be shifted for 16Bits easily without loosing any information */
            lState_s32 = (X_s32 << 16U);
        }
        else
        {
            /* MISRA RULE 30 VIOLATION: the variable is set in the asm statement */
            lState_s32 = (sint32)tmp_s64;
        }
    }

    /* MISRA RULE 37 VIOLATION:Right shift on signed data may be an arithmetic
       or a logical shift. Division would be problematic for limit value of variable(remainder) */
    *State_ps32 = lState_s32;
    return(sint16)(lState_s32 >> 16U );
}

