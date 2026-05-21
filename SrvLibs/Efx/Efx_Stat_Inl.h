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
 * $Name______:Efx_Stat_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_STAT_INL_H
#define EFX_STAT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Efx_Prv_Array_Average_s16_s16_Inl
 * Efx_Prv_Array_Average_s32_s32_Inl
 * Efx_Prv_Average_s32_s32_Inl
 * Efx_Prv_MovingAverage_s16_s16_Inl
 * Efx_Prv_MovingAverage_s32_s32_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 Efx_Prv_Array_Average_s16_s16_Inl(sint16* Array, uint16 Count);
LOCAL_INLINE sint32 Efx_Prv_Array_Average_s32_s32_Inl(sint32* Array, uint16 Count);
LOCAL_INLINE sint32 Efx_Prv_Average_s32_s32_Inl(sint32 value1, sint32 value2);
LOCAL_INLINE sint16 Efx_Prv_MovingAverage_s16_s16_Inl(Efx_MovingAvrgS16_Type* const state, sint16 value);
LOCAL_INLINE sint32 Efx_Prv_MovingAverage_s32_s32_Inl(Efx_MovingAvrgS32_Type* const state, sint32 value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */


/**
 ***********************************************************************************************************************
 * Efx_Array_Average_s16_s16
 *
 * \brief Average calculation of Num values provided by array. Protection against overflow is done by algorithm.
 *
 * \param    *sint16[]  Array    pointer to the sint16-array, within the values X[i] to average
 * \param    uint8      Num      length of the array
 * \return   sint16
 * \retval   sum(X[i]) / Num
 ***********************************************************************************************************************
 */
/* MISRA RULE 16.7 VIOLATION: The object is modified within the inline assembler code. */
LOCAL_INLINE sint16 Efx_Prv_Array_Average_s16_s16_Inl(sint16* Array, uint16 Count)
{
    sint32        res_s32;
    uint16_least  i;

    res_s32 = Array[0];

    if(Count > 1)
    {
        for(i = 1U; i < ((uint16_least)(Count)); i++)
        {
            Array++;
            res_s32 += (*Array);
        }
        res_s32 /= ((sint32)(Count));
    }

    return ((sint16)res_s32);
}


/**
 ***********************************************************************************************************************
 * Efx_Array_Average_s32_s32
 *
 * \brief Average calculation of Num values provided by array. Protection against overflow is done by algorithm.
 *
 * \param    *sint32[]     Array    pointer to the sint32, within the values X[i] to average
 * \param    uint8         Num      length of the array
 * \return   sint32
 * \retval   sum(X[i]) / Num
 ***********************************************************************************************************************
 */
/* MISRA RULE 16.7 VIOLATION: The object is modified within the inline assembler code. */
LOCAL_INLINE sint32 Efx_Prv_Array_Average_s32_s32_Inl(sint32* Array, uint16 Count)
{
    Efx_sint64     tmp_s64;
    uint16_least   i;

    tmp_s64 = Array[0];

    if(Count > 1)
    {
        for(i = 1U; i <((uint16_least)(Count)) ; i++)
        {
            Array++;
            tmp_s64 += (*(Array));
        }
        tmp_s64 = (Efx_sint64)Efx_Div_s64s32_s32(tmp_s64, (sint32)Count);
    }

    return ((sint32)tmp_s64);
}


/**
 ***********************************************************************************************************************
 * Efx_Average_s32_s32
 *
 * \brief The function calculates the average of two sint32 operands. Algorithm protects overflow.
 *
 * \param   sint32  value1     first operand
 * \param   sint32  value2     second operand
 * \return  sint32
 * \retval  (value1 + value2) / 2
 ***********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_Average_s32_s32_Inl(sint32 value1, sint32 value2)
{
    sint32 res_s32;

    res_s32 = (sint32)(((Efx_sint64)value1 + (Efx_sint64)value2) / 2L);

    return(res_s32);
}


/*
 *********************************************************************************************************************
 *  Efx_MovingAverage_s16_s16
 *
 * \brief The function calculates the new average of listed values, after a swap of one defined value.
 *
 * \param  Efx_MovingAvrgS16_Typet*  state      pointer to an Array of sint16 operands X[i]
 * \param   sint16                   value      value of a defined operand to swap
 * \return  sint16
 * \retval  sum(X[i])/n                         average of the listed sint16 operands past swap
 ***********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_MovingAverage_s16_s16_Inl(Efx_MovingAvrgS16_Type* const state, sint16 value)
{
     sint32 tmp_s32 = 0;

     /* Checking for size of array greater than zero */
     if( state->n > 0)
     {
         /* calculate the new sum */
         state->sum    = ((state->sum - ((sint32) (*(state->p_act)))) + ((sint32) (value)));

         /* swap the actual value (act) against the new one (value) */
         *state->p_act = value;

         /* compare references */
         if( state->p_act == state->p_end)
         {
             /* close the  memory loop */
             state->p_act = state->p_beg;
         }
         else
         {
             /* actualize actual reference */
             (state->p_act)++;
         }

         tmp_s32 = (state->sum / ((sint32)(state->n)));
     }

     return ((sint16)(tmp_s32));
}

/*
 ***********************************************************************************************************************
 * Efx_MovingAverage_s32_s32
 *
 * \brief The function calculates the new average of listed values, after a swap of one defined value. *     .
 *
 *
 * \param   Efx_MovingAvrgS32_Type*   state      pointer to an Array of sint32 operands
 * \param   sint32                    value      value of a defined operand to swap
 * \return
 * \retval  sum(X[i])/n,                         average of the listed sint32 operands past swap
 ***********************************************************************************************************************
*/
LOCAL_INLINE sint32 Efx_Prv_MovingAverage_s32_s32_Inl(Efx_MovingAvrgS32_Type* const state, sint32 value)
{
     /* Checking for size of array greater than zero */
     if( state->n > 0)
     {
         /* calculate the new sum */
         state->sum      = ((state->sum - ((Efx_sint64) (*(state->p_act)))) + ((Efx_sint64)(value)));

         /* swap the actual value (act) against the new one (value) */
         *state->p_act   = value;

         /* compare references */
         if( state->p_act == state->p_end)
         {
             /* close the  memory loop */
             state->p_act = state->p_beg;
         }
         else
         {
             /* actualize actual reference */
             (state->p_act)++;
         }

         return (Efx_Div_s64s32_s32(state->sum, (sint32)state->n));
     }
     return 0;
}

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.7.0.0; 0     07.01.2014 MRE1COB
 *   AR412 Delta Changes
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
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
 * End of header file: $Name______:Efx_Stat_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_STAT_INL_H */
#endif
