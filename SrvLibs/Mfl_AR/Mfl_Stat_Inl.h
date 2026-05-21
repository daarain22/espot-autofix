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
 * $Namespace_:\Comp\Mfl$
 * $Class_____:H$
 * $Name______:Mfl_Stat_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef MFL_STAT_INL_H
#define MFL_STAT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Mfl_Prv_Abs_f32_Inl
 * Mfl_Prv_ArrayAverage_f32_f32_Inl
 * Mfl_Prv_Average_f32_f32_Inl
 * Mfl_Prv_Max_f32_Inl
 * Mfl_Prv_Min_f32_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE float32 Mfl_Prv_Abs_f32_Inl(float32 ValValue);
LOCAL_INLINE float32 Mfl_Prv_ArrayAverage_f32_f32_Inl(float32* Array, uint32 Count);
LOCAL_INLINE float32 Mfl_Prv_Average_f32_f32_Inl(float32 value1, float32 value2);
LOCAL_INLINE float32 Mfl_Prv_Max_f32_Inl(float32 Value1, float32 Value2);
LOCAL_INLINE float32 Mfl_Prv_Min_f32_Inl(float32 Value1, float32 Value2);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * Mfl_Abs_f32
 *
 * \brief Returns the absulute value of an input value
 *
 * Returns the absulute value of an input value
 *
 * \param   float32  ValValue    First value for compare
 * \return  float32              Maximum value
 **********************************************************************************************************************
 */
LOCAL_INLINE float32 Mfl_Prv_Abs_f32_Inl(float32 ValValue)
{
    Mfl_f32u32u       res_f32u32u;

    res_f32u32u.f32 = ValValue;
    
    /* Gets the bits from the float */
    res_f32u32u.u32 &= 0x7FFFFFFFuL;

    return(res_f32u32u.f32);
}


/**
 ***********************************************************************************************************************
 * Mfl_ArrayAverage_f32_f32
 *
 * \brief Average calculation of Num values provided by array.
 *
 * \param    *float32[]     Array    pointer to the float32, within the values X[i] to average
 * \param    uint32         Num      length of the array
 * \return   float32
 * \retval   sum(X[i]) / Num
 ***********************************************************************************************************************
 */
/* MISRA RULE 16.7 VIOLATION: The interface is defined with present prototye within AUTOSAR specification */
LOCAL_INLINE float32 Mfl_Prv_ArrayAverage_f32_f32_Inl(float32* Array, uint32 Count)
{
    float32   tmp_f32;
    uint32    i;

    tmp_f32 = Array[0];

    if(Count > 1uL)
    {
        for(i = 1U; i < Count ; i++)
        {
            Array++;
            tmp_f32 += (*(Array));
        }

        /* MISRA RULE 10.1 VIOLATION: Calculation is done correctly. */
        /* MR12 RULE 10.4 VIOLATION: Calculation is done correctly. */
        tmp_f32 = tmp_f32 / Count;
    }

    return (tmp_f32);
}

/**
 ***********************************************************************************************************************
 * Mfl_Average_f32_f32
 *
 * \brief The function calculates the average of two float32 operands.
 *
 * \param   float32  value1     first operand
 * \param   float32  value2     second operand
 * \return  float32
 * \retval  (value1 + value2) / 2
 ***********************************************************************************************************************
 */
LOCAL_INLINE float32 Mfl_Prv_Average_f32_f32_Inl(float32 value1, float32 value2)
{
    return ((value1 + value2) / 2.0F);
}


/**
 **********************************************************************************************************************
 * Mfl_Max_f32
 *
 * \brief Returns the maximum of two float32 variables
 *
 * Returns the maximum of two float32 variables
 *
 * \param   float32  Value1       First value for compare
 * \param   float32  Value2       Second value for comparebase
 * \return  float32               Maximum value
 **********************************************************************************************************************
 */
LOCAL_INLINE float32 Mfl_Prv_Max_f32_Inl(float32 Value1, float32 Value2)
{
    return ((Value1 > Value2) ? Value1 : Value2);
}


/**
 **********************************************************************************************************************
 * Mfl_Min_f32
 *
 * \brief Returns the minimum of two float32 variables
 *
 * Returns the minimum of two float32 variables
 *
 * \param   float32  Value1       First value for compare
 * \param   float32  Value2       Second value for comparebase
 * \return  float32               Minimum value
 **********************************************************************************************************************
 */
LOCAL_INLINE float32 Mfl_Prv_Min_f32_Inl(float32 Value1, float32 Value2)
{
    return ((Value1 < Value2) ? Value1 : Value2);
}


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.7.0.0; 0     09.01.2014 MRE1COB
 *   Type Punning Compiler Warning Removal
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.2.0.0; 0     09.08.2011 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Mfl_Stat_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* MFL_STAT_INL_H */
#endif
