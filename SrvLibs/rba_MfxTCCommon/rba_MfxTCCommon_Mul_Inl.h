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
 * $Namespace_:\Comp\rba_MfxTCCommon$
 * $Class_____:H$
 * $Name______:rba_MfxTCCommon_Mul_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXTCCOMMON_MUL_INL_H
#define RBA_MFXTCCOMMON_MUL_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxTCCommon_Prv_Mul_s16s16_s16_Inl
 * rba_MfxTCCommon_Prv_Mul_s16s16_s8_Inl
 * rba_MfxTCCommon_Prv_Mul_s16s16_u16_Inl
 * rba_MfxTCCommon_Prv_Mul_s16s16_u8_Inl
 * rba_MfxTCCommon_Prv_Mul_s16u16_s16_Inl
 * rba_MfxTCCommon_Prv_Mul_s16u16_u16_Inl
 * rba_MfxTCCommon_Prv_Mul_s32s32_s16_Inl
 * rba_MfxTCCommon_Prv_Mul_s32s32_s32_Inl
 * rba_MfxTCCommon_Prv_Mul_s32s32_s8_Inl
 * rba_MfxTCCommon_Prv_Mul_s32s32_u16_Inl
 * rba_MfxTCCommon_Prv_Mul_s32s32_u32_Inl
 * rba_MfxTCCommon_Prv_Mul_s32s32_u8_Inl
 * rba_MfxTCCommon_Prv_Mul_s32u16_s32_Inl
 * rba_MfxTCCommon_Prv_Mul_s8s8_s8_Inl
 * rba_MfxTCCommon_Prv_Mul_s8s8_u8_Inl
 * rba_MfxTCCommon_Prv_Mul_s8u8_s8_Inl
 * rba_MfxTCCommon_Prv_Mul_s8u8_u8_Inl
 * rba_MfxTCCommon_Prv_Mul_u16u16_u16_Inl
 * rba_MfxTCCommon_Prv_Mul_u32s32_s16_Inl
 * rba_MfxTCCommon_Prv_Mul_u32s32_s32_Inl
 * rba_MfxTCCommon_Prv_Mul_u32s32_s8_Inl
 * rba_MfxTCCommon_Prv_Mul_u32s32_u16_Inl
 * rba_MfxTCCommon_Prv_Mul_u32s32_u32_Inl
 * rba_MfxTCCommon_Prv_Mul_u32s32_u8_Inl
 * rba_MfxTCCommon_Prv_Mul_u32u16_u32_Inl
 * rba_MfxTCCommon_Prv_Mul_u32u32_s16_Inl
 * rba_MfxTCCommon_Prv_Mul_u32u32_s32_Inl
 * rba_MfxTCCommon_Prv_Mul_u32u32_s8_Inl
 * rba_MfxTCCommon_Prv_Mul_u32u32_u16_Inl
 * rba_MfxTCCommon_Prv_Mul_u32u32_u32_Inl
 * rba_MfxTCCommon_Prv_Mul_u32u32_u8_Inl
 * rba_MfxTCCommon_Prv_Mul_u8u8_u8_Inl
 * rba_MfxTCCommon_Prv_MulDiv_s16s16s16_s16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_s16s16u16_s16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_s16u16s16_s16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_s16u16s16_u16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_s16u16u16_s16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_s16u16u16_u16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_s32s32s16_s16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s32_Inl
 * rba_MfxTCCommon_Prv_MulDiv_s32s32s32_u16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_u16u16u16_u16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_u32u32u16_u16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_u32u32u32_u16_Inl
 * rba_MfxTCCommon_Prv_MulDiv_u32u32u32_u32_Inl
 * rba_MfxTCCommon_Prv_MulShRight_s16s16u8_s16_Inl
 * rba_MfxTCCommon_Prv_MulShRight_s16s16u8_s8_Inl
 * rba_MfxTCCommon_Prv_MulShRight_s16s16u8_u16_Inl
 * rba_MfxTCCommon_Prv_MulShRight_s16s16u8_u8_Inl
 * rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s16_Inl
 * rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s32_Inl
 * rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s8_Inl
 * rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u16_Inl
 * rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u32_Inl
 * rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u8_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s16_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s32_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s8_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u16_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u32_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u8_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32u32u8_s16_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32u32u8_s32_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32u32u8_s8_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u16_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u32_Inl
 * rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Mul_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Mul_s16u16_s16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_s16u16_u16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Mul_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Mul_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Mul_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Mul_s32u16_s32_Inl(sint32 x_value, uint16 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_s8s8_u8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_s8u8_s8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_s8u8_u8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Mul_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Mul_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Mul_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Mul_u32u16_u32_Inl(uint32 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Mul_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Mul_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Mul_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_u8u8_u8_Inl(uint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s16s16s16_s16_Inl(sint16 x_value, sint16 y_value, sint16 z_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s16s16u16_s16_Inl(sint16 x_value, sint16 y_value, uint16 z_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s16u16s16_s16_Inl(sint16 x_value, uint16 y_value, sint16 z_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_s16u16s16_u16_Inl(sint16 x_value, uint16 y_value, sint16 z_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s16u16u16_s16_Inl(sint16 x_value, uint16 y_value, uint16 z_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_s16u16u16_u16_Inl(sint16 x_value, uint16 y_value, uint16 z_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s32s32s16_s16_Inl(sint32 x_value, sint32 y_value, sint16 z_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s16_Inl(sint32 x_value, sint32 y_value, sint32 z_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s32_Inl(sint32 x_value, sint32 y_value, sint32 z_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_s32s32s32_u16_Inl(sint32 x_value, sint32 y_value, sint32 z_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_u16u16u16_u16_Inl(uint16 x_value, uint16 y_value, uint16 z_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_u32u32u16_u16_Inl(uint32 x_value, uint32 y_value, uint16 z_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_u32u32u32_u16_Inl(uint32 x_value, uint32 y_value, uint32 z_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_MulDiv_u32u32u32_u32_Inl(uint32 x_value, uint32 y_value, uint32 z_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulShRight_s16s16u8_s16_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_MulShRight_s16s16u8_s8_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulShRight_s16s16u8_u16_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_MulShRight_s16s16u8_u8_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s16_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s32_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s8_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u16_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u32_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u8_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s16_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s32_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s8_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u16_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u32_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u8_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_s16_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_s32_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_s8_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u16_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u32_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u8_Inl(uint32 x_value, uint32 y_value, uint8 shift);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Mul_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Mul_s16u16_s16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_s16_Inl(x_value, (sint32)y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_s16u16_u16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_u16_Inl(x_value, (sint32)y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Mul_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" muls  %0, %1, %2  \n\
                   sat.h %0, %0      \n\
                 "  :"=d" (res_s32) : "d"(x_value), "d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Mul_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;


    asm volatile(" muls %0, %1, %2"
             : "=&d" (res_s32) : "d"(x_value), "d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile("    muls      %0, %1, %2                                  \n\
                      sat.b     %0, %0                                      \n\
                 "    :"=&d" (res_s32) : "d"(x_value), "d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: Result is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile("    muls      %0, %1, %2                                  \n\
                      max       %0, %0, 0                                   \n\
                      sat.hu    %0, %0                                      \n\
                "    :"=d" (res_s32) : "d"(x_value), "d"(y_value));
                        /*      0           1              2   */

    /* MISRA RULE 9.1 VIOLATION: Res_s32 is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Mul_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 tmp_u32;

    asm volatile(" xnor.t    %[res_u32], %[x_value], 31, %[y_value], 31  # sigen comparison, equal signs: 1            \n\
                   jz        %[res_u32],  L1F_%=                         # unequal sigen, res_s32 = 0, jump to the end \n\
                   abs       %[tmp_u32], %[x_value]                      # absolut value                               \n\
                   abs       %[res_u32], %[y_value]                      # absolut value                               \n\
                   muls.u    %[res_u32], %[res_u32], %[tmp_u32]          # saturated multiplication                    \n\
            L1F_%=:                                                      # end                                         \n\
                 "
             : [res_u32]"=&d"(res_u32), [tmp_u32]"=&d"(tmp_u32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile("    muls %0, %1, %2                                      \n\
                      max  %0, %0, 0                                       \n\
                      sat.bu   %0, %0                                      \n\
             "    :"=&d" (res_s32) : "d"(x_value), "d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_s32);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Mul_s32u16_s32_Inl(sint32 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_s32_Inl(x_value, (sint32)y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_s8s8_u8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_s8u8_s8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_s8u8_u8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Mul_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 tmp_u32;

    asm volatile(" abs      %[tmp_u32], %[y_value]              # absolut value                             \n\
                   muls.u   %[res_s32], %[x_value], %[tmp_u32]  # saturated unsigned multiplication         \n\
                   movh     %[tmp_u32],  0x8000                 # prepare MFX_MAXSINT32 +1   MFX_MINSINT32  \n\
                   jge      %[y_value], 0, L2F_%=               # jump if y >= 0                            \n\
                   jge.u    %[res_s32], %[tmp_u32],L1F_%=       # jump if |y| >= MFX_MAXSINT32 +1           \n\
                   muls     %[res_s32], %[res_s32], -1          # saturated multiplication                  \n\
                   j        L3F_%=                              # jump to the end                           \n\
            L1F_%=:                                                                                         \n\
                   mov      %[res_s32], %[tmp_u32]              # LIMIT = MFX_MINSINT32                     \n\
                   j         L3F_%=                             # jump to the end                           \n\
            L2F_%=:                                                                                         \n\
                   addi     %[tmp_u32], %[tmp_u32],  -1         # MFX_MAXSINT32                             \n\
                   min.u    %[res_s32], %[res_s32], %[tmp_u32]  # LIMIT = MFX_MAXSINT32                     \n\
            L3F_%=:                                                                                         \n\
                   sat.h    %[res_s32], %[res_s32]              # LIMIT = MFX_MAXSINT16 / MFX_MINSINT16     \n\
                 "
             : [res_s32]"=&d"(res_s32), [tmp_u32]"=&d"(tmp_u32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Mul_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 tmp_u32;


    asm volatile(" abs      %[tmp_u32], %[y_value]              # absolut value                             \n\
                   muls.u   %[res_s32], %[x_value], %[tmp_u32]  # saturated unsigned multiplication         \n\
                   movh     %[tmp_u32],  0x8000                 # prepare MFX_MAXSINT32 +1   MFX_MINSINT32  \n\
                   jge      %[y_value], 0, L2F_%=               # jump if y >= 0                            \n\
                   jge.u    %[res_s32], %[tmp_u32], L1F_%=      # jump if |y| >= MFX_MAXSINT32 +1           \n\
                   muls     %[res_s32], %[res_s32], -1          # saturated multiplication                  \n\
                   j         L3F_%=                             # jump to the end                           \n\
            L1F_%=:                                                                                         \n\
                   mov      %[res_s32], %[tmp_u32]              # LIMIT = MFX_MINSINT32                     \n\
                   j         L3F_%=                             # jump to the end                           \n\
            L2F_%=:                                                                                         \n\
                   addi     %[tmp_u32], %[tmp_u32],  -1         # MFX_MAXSINT32                             \n\
                   min.u    %[res_s32], %[res_s32], %[tmp_u32]  # LIMIT = MFX_MAXSINT32                     \n\
            L3F_%=:                                                                                         \n\
                 "
             : [res_s32]"=&d"(res_s32), [tmp_u32]"=&d"(tmp_u32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 tmp_u32;

    asm volatile(" abs      %[tmp_u32], %[y_value]              # absolut value                             \n\
                   muls.u   %[res_s32], %[x_value], %[tmp_u32]  # saturated unsigned multiplication         \n\
                   movh     %[tmp_u32],  0x8000                 # prepare MFX_MAXSINT32 +1   MFX_MINSINT32  \n\
                   jge      %[y_value], 0, L2F_%=               # jump if y >= 0                            \n\
                   jge.u    %[res_s32], %[tmp_u32],L1F_%=       # jump if |y| >= MFX_MAXSINT32 +1           \n\
                   muls     %[res_s32], %[res_s32], -1          # saturated multiplication                  \n\
                   j         L3F_%=                             # jump to the end                           \n\
                L1F_%=:                                                                                     \n\
                   mov      %[res_s32], %[tmp_u32]              # LIMIT = MFX_MINSINT32                     \n\
                   j         L3F_%=                             # jump to the end                           \n\
                L2F_%=:                                                                                     \n\
                   addi     %[tmp_u32], %[tmp_u32],  -1         # MFX_MAXSINT32                             \n\
                   min.u    %[res_s32], %[res_s32], %[tmp_u32]  # LIMIT = MFX_MAXSINT32                     \n\
                L3F_%=:                                                                                     \n\
                   sat.b    %[res_s32], %[res_s32]              # LIMIT = MFX_MAXSINT8 / MFX_MINSINT8       \n\
                 "
             : [res_s32]"=&d"(res_s32), [tmp_u32]"=&d"(tmp_u32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile(" jge       %[y_value], 0, L1F_%=               # jump if x_s32 is positive         \n\
                   mov       %[res_u32], 0                       # LIMIT: res_u32 = 0                \n\
                   j          L2F_%=                             # jump to the end                   \n\
            L1F_%=:                                                                                  \n\
                   muls.u    %[res_u32], %[x_value], %[y_value]  # saturated multiplication          \n\
                   sat.hu    %[res_u32], %[res_u32]              # LIMIt: MFX_MAXUINT16              \n\
            L2F_%=:                                              # end                               \n\
                 "
             : [res_u32]"=&d"(res_u32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Mul_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;


    asm volatile(" jge       %[y_value], 0, L1F_%=                 # jump if x_s32 is positive         \n\
                   mov       %[res_u32], 0                         # LIMIT: res_u32 = 0                \n\
                   j         L2F_%=                                # jump to the end                   \n\
            L1F_%=:                                                                                    \n\
                   muls.u    %[res_u32], %[x_value], %[y_value]    # saturated multiplication          \n\
            L2F_%=:                                                # end                               \n\
                 "
             : [res_u32]"=&d"(res_u32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

     asm volatile("jge       %[y_value], 0, L1F_%=                 # jump if x_s32 is positive         \n\
                   mov       %[res_u32], 0                         # LIMIT: res_u32 = 0                \n\
                   j          L2F_%=                               # jump to the end                   \n\
            L1F_%=:                                                                                    \n\
                   muls.u    %[res_u32], %[x_value],%[y_value]     # saturated multiplication          \n\
                   sat.bu    %[res_u32], %[res_u32]                # LIMIt: MFX_MAXUINT8               \n\
            L2F_%=:                                                # end                               \n\
                 "
             : [res_u32]"=&d"(res_u32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Mul_u32u16_u32_Inl(uint32 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_u32u32_u32_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Mul_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
   sint32 res_s32;

    asm volatile(" muls.u   %[res_s32], %[x_value], %[y_value]  # saturated unsigned multiplication \n\
                   sat.hu   %[res_s32]                          # limited to positive half word     \n\
                   sat.h    %[res_s32]                          # limited to a signed half word     \n\
                 "
             : [res_s32]"=&d"(res_s32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Mul_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 tmp_s32;


    asm volatile(" muls.u   %[res_s32], %[x_value], %[y_value]      # saturated unsigned multiplication           \n\
                   movh     %[tmp_s32],  0x8000                     # prepare MFX_MAXSINT32                       \n\
                   jlt.u    %[res_s32], %[tmp_s32], L1F_%=          # res_s32 < MFX_MAXSINT32 +1, jump to the end \n\
                   mov      %[res_s32], %[tmp_s32]                  #                                             \n\
                   addi     %[res_s32], %[tmp_s32],  -1             # MFX_MAXSINT32                               \n\
            L1F_%=:                                                 # end                                         \n\
                 "
             : [res_s32]"=&d"(res_s32), [tmp_s32]"=&d"(tmp_s32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Mul_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile(" muls.u   %[res_s32], %[x_value], %[y_value]      # saturated signed multiplication \n\
                   sat.bu   %[res_s32]                              # limit to +255 (unsigned byte)   \n\
                   sat.b    %[res_s32]                              # limited to a signed byte        \n\
                 "
             : [res_s32]"=&d"(res_s32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Mul_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" muls.u   %[res_u32], %[x_value], %[y_value]     # saturated signed multiplication \n\
                   sat.hu   %[res_u32]                             # limit to unsigned half word     \n\
                 "
             : [res_u32]"=&d"(res_u32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Mul_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;


    asm volatile(" muls.u   %[res_u32], %[x_value], %[y_value]    # saturated signed multiplication \n\
                 "
             : [res_u32]"=&d"(res_u32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" muls.u   %[res_u32], %[x_value], %[y_value]    # saturated signed multiplication \n\
                   sat.bu   %[res_u32]                            # limit to +255 (unsigned byte)   \n\
                 "
             : [res_u32]"=&d"(res_u32)
                         : [x_value]"d"(x_value), [y_value]"d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Mul_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Mul_u32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s16s16s16_s16_Inl(sint16 x_value, sint16 y_value, sint16 z_value)
{
    return (rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s16_Inl(x_value, y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s16s16u16_s16_Inl(sint16 x_value, sint16 y_value, uint16 z_value)
{
    return (rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s16_Inl(x_value, y_value, (sint32)z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s16u16s16_s16_Inl(sint16 x_value, uint16 y_value, sint16 z_value)
{
    return (rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s16_Inl(x_value, (sint32)y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_s16u16s16_u16_Inl(sint16 x_value, uint16 y_value, sint16 z_value)
{
    return (rba_MfxTCCommon_Prv_MulDiv_s32s32s32_u16_Inl(x_value, (sint32)y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s16u16u16_s16_Inl(sint16 x_value, uint16 y_value, uint16 z_value)
{
    return (rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s16_Inl(x_value, (sint32)y_value, (sint32)z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_s16u16u16_u16_Inl(sint16 x_value, uint16 y_value, uint16 z_value)
{
    return (rba_MfxTCCommon_Prv_MulDiv_s32s32s32_u16_Inl(x_value, (sint32)y_value, (sint32)z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s32s32s16_s16_Inl(sint32 x_value, sint32 y_value, sint16 z_value)
{
    return (rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s16_Inl(x_value, y_value, z_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s16_Inl(sint32 x_value, sint32 y_value, sint32 z_value)
{
    sint32 tmp_s32;


    tmp_s32 = rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s32_Inl(x_value, y_value, z_value);

    asm volatile("  sat.h   %[tmp_s32]                   \n\
                 " : [tmp_s32] "+&d" (tmp_s32));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint16)tmp_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s32_Inl(sint32 x_value, sint32 y_value, sint32 z_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_sint64u temp_s64_un;
    uint32  sign;

    /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
    temp_s64_un.s64 = (Mfx_sint64)x_value * y_value;

    asm volatile (
    "     xor       %[sign], %H[X_s64], %[Y_s32]        #define sign of the result                                \n\
          jz        %[Y_s32],L45F_%=                    #jump for saturation if Y==0                              \n\
          jz.t     %[Y_s32], 31, L5F_%=                 #neg. sign of Y_s32 => change signs, otherwise jump to 5  \n\
          not       %[Y_s32]                            # sign change of Y_s32                                    \n\
          addi      %[Y_s32], %[Y_s32], 1               #                                                         \n\
 L5F_%=:  jz.t     %H[X_s64], 31, L10F_%=               #neg. sign of X_s64 => change signs, otherwise jump to 10 \n\
          not       %H[X_s64]                           # sign change of X_s64                                    \n\
          not       %L[X_s64]                           #                                                         \n\
          addx      %L[X_s64], %L[X_s64], 1             #addition where overflow set carry bit in psw             \n\
          addc      %H[X_s64], %H[X_s64], 0             #add the carry bit from the step before                   \n\
 L10F_%=: jge.u     %H[X_s64], %[Y_s32], L45F_%=        #jump for saturation if result will be >= MAXUINT32       \n\
          jz.t      %[Y_s32],31,L40F_%=                 #jump for standard calculation when divisor < MAXSINT32   \n\
          sh        %[Y_s32], -1                        #divide divisor                                           \n\
          dextr     %L[X_s64], %H[X_s64], %L[X_s64], 31 #divide dividends low bytes                               \n\
          sh        %H[X_s64], -1                       #divide dividends high bytes                              \n\
 L40F_%=: dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]      #unsigned 32 bit division                                 \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                                \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                                \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                                \n\
          jnz.t      %L[X_s64], 31, L45F_%=             #avoid overflow in result, signed saturation              \n\
          jz.t       %[sign], 31, L50F_%=               #negative result expected, otherwise jump                 \n\
          muls      %L[X_s64], %L[X_s64], -1            #negative result                                          \n\
          j         L50F_%=                                                                                       \n\
 L45F_%=: movh      %L[X_s64], 0x8000                   # MINSINT32                                               \n\
          jnz.t     %[sign], 31, L50F_%=                #neg. sign => change signs                                \n\
          addi      %L[X_s64], %L[X_s64], -1            # MAXSINT32                                               \n\
 L50F_%=: " : [X_s64] "+d"(temp_s64_un.s64) , [sign] "=&d"(sign) , [Y_s32] "+d"(z_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return((sint32)temp_s64_un.s64s.l);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_s32s32s32_u16_Inl(sint32 x_value, sint32 y_value, sint32 z_value)
{
    sint32 tmp_s32;


    tmp_s32 = rba_MfxTCCommon_Prv_MulDiv_s32s32s32_s32_Inl(x_value, y_value, z_value);

    asm volatile("  max    %[tmp_s32], %[tmp_s32], 0   \n\
                    sat.hu %[tmp_s32]                  \n\
                 " : [tmp_s32] "+d" (tmp_s32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint16)tmp_s32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_u16u16u16_u16_Inl(uint16 x_value, uint16 y_value, uint16 z_value)
{
    return (rba_MfxTCCommon_Prv_MulDiv_u32u32u32_u16_Inl(x_value, y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_u32u32u16_u16_Inl(uint32 x_value, uint32 y_value, uint16 z_value)
{
    return (rba_MfxTCCommon_Prv_MulDiv_u32u32u32_u16_Inl(x_value, y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulDiv_u32u32u32_u16_Inl(uint32 x_value, uint32 y_value, uint32 z_value)
{
    uint32 tmp_u32;

    tmp_u32 = rba_MfxTCCommon_Prv_MulDiv_u32u32u32_u32_Inl(x_value, y_value, z_value);

    asm volatile("  sat.hu   %[tmp_u32]                  \n\
                 " : [tmp_u32] "+&d" (tmp_u32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint16)tmp_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_MulDiv_u32u32u32_u32_Inl(uint32 x_value, uint32 y_value, uint32 z_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp_u64_un;

    /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
    temp_u64_un.u64 = (Mfx_uint64)x_value * y_value;

    asm volatile (
    "     jz        %[Y_u32],L20F_%=                    #jump for saturation if Y==0                           \n\
          jlt.u     %H[X_u64], %[Y_u32], L30F_%=        #jump for calculation if result will be <= MAXUINT32   \n\
 L20F_%=: mov       %L[X_u64], -1                       #saturation                                            \n\
          j         L50F_%=                                                                                    \n\
 L30F_%=: jz.t      %[Y_u32],31,L40F_%=                 #jump for standard calculation when divisor < MAXSINT32\n\
          sh        %[Y_u32], -1                        #divide divisor                                        \n\
          dextr     %L[X_u64], %H[X_u64], %L[X_u64], 31 #divide dividends low bytes                            \n\
          sh        %H[X_u64], -1                       #divide dividends high bytes                           \n\
 L40F_%=: dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]      #unsigned 32 bit division                              \n\
          dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
          dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
          dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
 L50F_%=: " : [X_u64] "+d"(temp_u64_un.u64), [Y_u32] "+d"(z_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return(temp_u64_un.u64s.l);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulShRight_s16s16u8_s16_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    return (rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s16_Inl(x_value, y_value, shift));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_MulShRight_s16s16u8_s8_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    return (rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s8_Inl(x_value, y_value, shift));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulShRight_s16s16u8_u16_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    return (rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u16_Inl(x_value, y_value, shift));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_MulShRight_s16s16u8_u8_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    return (rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u8_Inl(x_value, y_value, shift));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s16_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 tmp_s32;


    tmp_s32 = rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s32_Inl(x_value, y_value, shift);

    asm volatile("  sat.h   %[tmp_s32]                   \n\
                 " : [tmp_s32] "+&d" (tmp_s32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint16)tmp_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s32_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 Result_s32;
    Mfx_sint64 Temp_s64;
    sint32 Temp_s32;

    asm volatile("  jz      %[N],L1F_%=                                     # check N=0 as position in dextr 32-N<32\n\
                    mul     %A[Temp_s64],%[X],%[Y]                          # calc 64 bit internal result           \n\
                    mov     %[Temp_s32], 32                                 # load 32 in temp                       \n\
                    jlt.u   %[N],%[Temp_s32],L3F_%=                         # jump if N < 32                        \n\
                    sub     %[Temp_s32],%[Temp_s32],%[N]                    # temp = 32-N                           \n\
                    sha     %[Result], %H[Temp_s64], %[Temp_s32]            # Result = high part >> temp            \n\
                    j       L2F_%=                                          # exit                                  \n\
            L3F_%=: rsub    %[Temp_s32],%[N],32                             # prepare Temp_s32 for dextr instruction\n\
                    dextr   %[Result],%H[Temp_s64],%L[Temp_s64],%[Temp_s32] # = right shift of 64 bit result        \n\
                    rsub    %[N], %[N], 1                                   # prepare to check out of boundary cases\n\
                    sha     %H[Temp_s64], %H[Temp_s64],%[N]                 # identical shift like result           \n\
                    cls     %[Temp_s32],%H[Temp_s64]                        # range check of result, step 3         \n\
                    mov     %[N], 31                                        # 31 + 1 sign bits expected             \n\
                    jge     %[Temp_s32],%[N],L2F_%=                         # out of range => saturation            \n\
            L1F_%=: muls    %[Result],%[X],%[Y]                             # out of range => saturation            \n\
            L2F_%=:                                                                                                 \n\
                 " : [Temp_s64] "=&d"(Temp_s64) , [Temp_s32] "=&d"(Temp_s32), [Result] "=&d"(Result_s32), [N] "+d"(shift)
                   : [X] "%d"(x_value), [Y] "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return Result_s32;
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s8_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
     sint32 tmp_s32;


    tmp_s32 = rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s32_Inl(x_value, y_value, shift);

    asm volatile("  sat.b   %[tmp_s32]                   \n\
                 " : [tmp_s32] "+&d" (tmp_s32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint8)tmp_s32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u16_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 tmp_s32;


    tmp_s32 = rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s32_Inl(x_value, y_value, shift);

    asm volatile("  max    %[tmp_s32], %[tmp_s32], 0     \n\
                    sat.hu %[tmp_s32]                    \n\
                 " : [tmp_s32] "+d" (tmp_s32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint16)tmp_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u32_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 Result_u32;
    Mfx_sint64 Temp_s64;
    sint32 Temp_s32;

    asm volatile("  xor.t   %[Temp_s32],%[X],31,%[Y],31                    # check sign of result                   \n\
                    jz      %[Temp_s32],L1F_%=                             # positive result                        \n\
                    movh    %[Result],0                                    # return 0                               \n\
                    j       L3F_%=                                         # => end                                 \n\
            L1F_%=: abs     %[X],%[X]                                      # prepare for unsigend multiplication    \n\
                    abs     %[Y],%[Y]                                      # prepare for unsigend multiplication    \n\
                    jz      %[N],L2F_%=                                    # check N=0 as dextr is limited pos < 32 \n\
                    mul.u   %A[Temp_s64],%[X],%[Y]                         # calc 64 bit internal result            \n\
                    mov     %[Temp_s32], 32                                # load 32 in temp                        \n\
                    jlt.u   %[N],%[Temp_s32],L4F_%=                        # jump if N < 32                         \n\
                    sub     %[Temp_s32],%[Temp_s32],%[N]                   # temp = 32-N                            \n\
                    sh      %[Result], %H[Temp_s64], %[Temp_s32]           # Result = high part >> temp             \n\
                    j       L3F_%=                                         # exit                                   \n\
            L4F_%=: rsub    %[Temp_s32],%[N],32                            # prepare Temp_S32 for dextr             \n\
                    dextr   %[Result],%H[Temp_s64],%L[Temp_s64],%[Temp_s32]# right shift on internal 64 bit result  \n\
                    rsub    %[N],%[N],0                                    # prepare N for range check              \n\
                    sh      %H[Temp_s64],%H[Temp_s64],%[N]                 # shift for range check                  \n\
                    jz      %H[Temp_s64], L3F_%=                           # result is in range                     \n\
            L2F_%=: muls.u  %[Result],%[X],%[Y]                            # calculation if N = 0, saturation       \n\
            L3F_%=:                                                                                                 \n\
                 " : [Result] "=&d"(Result_u32), [Temp_s64] "=&d"(Temp_s64) , [Temp_s32] "=&d"(Temp_s32), 
                     [N] "+d"(shift), [X] "+d"(x_value), [Y] "+d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return Result_u32;
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_MulShRight_s32s32u8_u8_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 tmp_s32;


    tmp_s32 = rba_MfxTCCommon_Prv_MulShRight_s32s32u8_s32_Inl(x_value, y_value, shift);

    asm volatile("  max    %[tmp_s32], %[tmp_s32], 0     \n\
                    sat.bu %[tmp_s32]                    \n\
                 " : [tmp_s32] "+&d" (tmp_s32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint8)tmp_s32);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s16_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 tmp_s32;


    tmp_s32 = rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s32_Inl(x_value, y_value, shift);

    asm volatile("  sat.h   %[tmp_s32]                   \n\
                 " : [tmp_s32] "+&d" (tmp_s32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint16)tmp_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s32_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 Result_s32;
    Mfx_sint64 Temp_s64;
    sint32 Temp_s32;
    sint32 Sgn_s32;

    asm volatile("  sh      %[Sgn],%[Y],-31                                 # remember sign of result               \n\
                    abs     %[Y],%[Y]                                       # absolute value of Y                   \n\
                    mul.u   %A[Temp_s64],%[X],%[Y]                          # calculate 64 bit unsigned result      \n\
                    jz      %[Sgn],L0F_%=                                   # positive result                       \n\
                    not     %L[Temp_s64]                                    # sign recovery                         \n\
                    not     %H[Temp_s64]                                    #                                       \n\
                    addx    %L[Temp_s64],%L[Temp_s64],1                     #                                       \n\
                    addc    %H[Temp_s64],%H[Temp_s64],0                     #                                       \n\
            L0F_%=: jz      %[N],L1F_%=                                     # avoid pos = 32 in dextr instruction   \n\
                    mov     %[Temp_s32], 32                                 # load 32 in temp                       \n\
                    jlt.u   %[N],%[Temp_s32],L5F_%=                         # jump if N < 32                        \n\
                    sub     %[Temp_s32],%[Temp_s32],%[N]                    # temp = 32-N                           \n\
                    sha     %[Result], %H[Temp_s64], %[Temp_s32]            # Result = high part >> temp            \n\
                    j       L4F_%=                                          # exit                                  \n\
            L5F_%=: rsub    %[Temp_s32],%[N],32                             #prepare Temp_s32 for dextr instruction \n\
                    dextr   %[Result],%H[Temp_s64],%L[Temp_s64],%[Temp_s32] # = right shift of 64 bit result        \n\
                    j       L2F_%=                                          # go to standard calculation            \n\
            L1F_%=: mov     %[Result],%L[Temp_s64]                          # N = 0, assume Low bytes as result     \n\
            L2F_%=: rsub    %[N], %[N], 0                                   # prepare for range check               \n\
                    sha     %H[Temp_s64], %H[Temp_s64],%[N]                 # identical shift like result           \n\
                    cls     %[Temp_s32],%H[Temp_s64]                        # range check of result, step 3         \n\
                    mov     %[N], 31                                        # 31 + 1 sign bits expected             \n\
                    jlt     %[Temp_s32],%[N],L3F_%=                         # out of range => saturation            \n\
                    xor.t   %L[Temp_s64], %[Result],31, %H[Temp_s64],31     # prepare for check '+1' sign bit       \n\
                    jz      %L[Temp_s64],L4F_%=                             # +1 sign bit: in range => end          \n\
            L3F_%=: movh    %[Result],0x8000                                # saturation to MINSINT32               \n\
                    caddn   %[Result],%[Sgn],%[Result],-1                   # saturation to MAXSINT32               \n\
            L4F_%=:                                                                                                 \n\
                " : [Result] "=&d"(Result_s32), [Temp_s64] "=&d"(Temp_s64) , [Temp_s32] "=&d"(Temp_s32) ,
                    [Sgn] "=&d"(Sgn_s32), [Y] "+d"(y_value), [N] "+d"(shift) : [X] "d"(x_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return Result_s32;
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s8_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 tmp_s32;


    tmp_s32 = rba_MfxTCCommon_Prv_MulShRight_u32s32u8_s32_Inl(x_value, y_value, shift);

    asm volatile("  sat.b   %[tmp_s32]                   \n\
                 " : [tmp_s32] "+&d" (tmp_s32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint8)tmp_s32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u16_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
   uint32 tmp_u32;


    tmp_u32 = rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u32_Inl(x_value, y_value, shift);

    asm volatile("  sat.hu   %[tmp_u32]                  \n\
                 " : [tmp_u32] "+&d" (tmp_u32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint16)tmp_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u32_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 Result_u32;
    Mfx_sint64 Temp_s64;
    sint32 Temp_s32;

    asm volatile("  jz.t    %[Y],31,L1F_%=                           # calcualte when result is positive            \n\
                    movh    %[Result],0                              # otherwise limit to zero                      \n\
                    j L4F_%=                                                                                        \n\
            L1F_%=: mul.u   %A[Temp_s64],%[X],%[Y]                   # calc 64 bit internal result                  \n\
                    jnz     %[N],L2F_%=                              # standard is N>0                              \n\
                    mov     %[Result], %L[Temp_s64]                  # hypothesis: input  <= MAXUINT                \n\
                    j       L3F_%=                                   # control hypothesis                           \n\
            L2F_%=: mov     %[Temp_s32], 32                          # load 32 in temp                              \n\
                    jlt.u   %[N],%[Temp_s32],L5F_%=                  # jump if N < 32                               \n\
                    sub     %[Temp_s32],%[Temp_s32],%[N]             # temp = 32-N                                  \n\
                    sh      %[Result], %H[Temp_s64], %[Temp_s32]     # Result = high part >> temp                   \n\
                    j       L4F_%=                                   # exit                                         \n\
            L5F_%=: rsub    %[Temp_s32],%[N],0                       # prepare N for sha                            \n\
                    rsub    %[N],%[N],32                             # repare N for dextr                           \n\
                    dextr   %[Result],%H[Temp_s64],%L[Temp_s64],%[N] # do the right shift on internal 64 bit result \n\
                    sh      %H[Temp_s64],%H[Temp_s64],%[Temp_s32]                                                   \n\
            L3F_%=: jz      %H[Temp_s64], L4F_%=                     # jump if result is less than MAXUINT32        \n\
                    mov     %[Result], -1                            # otherwise saturate to MAXUINT32              \n\
            L4F_%=:                                                                                                 \n\
                " : [Result] "=&d"(Result_u32), [Temp_s64] "=&d"(Temp_s64) , [Temp_s32] "=&d"(Temp_s32), [N] "+d"(shift)
                   : [X] "d"(x_value), [Y] "d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return Result_u32;
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u8_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 tmp_u32;


    tmp_u32 = rba_MfxTCCommon_Prv_MulShRight_u32s32u8_u32_Inl(x_value, y_value, shift);

    asm volatile("  sat.bu   %[tmp_u32]                  \n\
                 " : [tmp_u32] "+&d" (tmp_u32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint8)tmp_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_s16_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    uint32 tmp_u32;


    tmp_u32 = rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u32_Inl(x_value, y_value, shift);

    asm volatile("  sat.hu  %[tmp_u32],                  \n\
                    sat.h   %[tmp_u32]                   \n\
                 " : [tmp_u32] "+&d" (tmp_u32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint16)tmp_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_s32_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    uint32 tmp_u32;

    tmp_u32 = rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u32_Inl(x_value, y_value, shift);

    /* Limitation uint32 to sint32 */
    asm volatile("  jz.t   %[tmp_u32], 31, L1F_%=  # test if the upper bit cleared     \n\
                                                   # saturate otherwise                \n\
                    mov    %[tmp_u32], -1          # load 0xFFFF FFFF                  \n\
                    sh     %[tmp_u32], -1          # Input_Val contains 0x7FFF FFFF    \n\
            L1F_%=:                                                                    \n\
                 ": [tmp_u32] "+&d" (tmp_u32));

    return ((sint32)tmp_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_s8_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    uint32 tmp_u32;


    tmp_u32 = rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u32_Inl(x_value, y_value, shift);

    asm volatile("  sat.bu  %[tmp_u32]                   \n\
                    sat.b   %[tmp_u32]                   \n\
                 " : [tmp_u32] "+&d" (tmp_u32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint8)tmp_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u16_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    uint32 tmp_u32;


    tmp_u32 = rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u32_Inl(x_value, y_value, shift);

    asm volatile("  sat.hu   %[tmp_u32]                  \n\
                 " : [tmp_u32] "+&d" (tmp_u32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint16)tmp_u32);


}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u32_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    uint32 Result_u32;
    Mfx_sint64 Temp_s64;
    sint32 Temp_s32;

    asm volatile("      mul.u   %A[Temp_s64],%[X],%[Y]                  # calc 64 bit internal result                \n\
                        jnz     %[N],L1F_%=                             # standard is N>0                            \n\
                        mov     %[Result], %L[Temp_s64]                 # hypothesis: input  <= MAXUINT              \n\
                        j       L2F_%=                                  # control hypothesis                         \n\
                L1F_%=: mov     %[Temp_s32], 32                         # load 32 in temp                            \n\
                        jlt.u   %[N],%[Temp_s32],L4F_%=                 # jump if N < 32                             \n\
                        sub     %[Temp_s32],%[Temp_s32],%[N]            # temp = 32-N                                \n\
                        sh      %[Result], %H[Temp_s64], %[Temp_s32]    # Result = high part >> temp                 \n\
                        j       L3F_%=                                  # exit                                       \n\
                L4F_%=: rsub    %[Temp_s32],%[N],0                      # prepare N for sha                          \n\
                        rsub    %[N],%[N],32                            # prepare N for dextr                        \n\
                        dextr   %[Result],%H[Temp_s64],%L[Temp_s64],%[N]# do right shift on internal 64 bit result   \n\
                        sh      %H[Temp_s64],%H[Temp_s64],%[Temp_s32]                                                \n\
                L2F_%=: jz      %H[Temp_s64], L3F_%=                    # jump if result is less than MAXUINT32      \n\
                        mov     %[Result], -1                           # otherwise saturate to MAXUINT32            \n\
                L3F_%=:                                                                                              \n\
          " : [Result] "=&d"(Result_u32), [Temp_s64] "=&d"(Temp_s64) , [Temp_s32] "=&d"(Temp_s32),  [N] "+d"(shift)
                   : [X] "d"(x_value), [Y] "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return Result_u32;
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u8_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    uint32 tmp_u32;


    tmp_u32 = rba_MfxTCCommon_Prv_MulShRight_u32u32u8_u32_Inl(x_value, y_value, shift);

    asm volatile("  sat.bu   %[tmp_u32]                  \n\
                 " : [tmp_u32] "+&d" (tmp_u32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint8)tmp_u32);

}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     20.07.2015 NDI1COB
 *   SAT builtins removed
 * 
 * AR40.8.3.0; 1     30.10.2014 MRE1COB
 *   ReviewPointAdded
 * 
 * AR40.8.3.0; 0     28.10.2014 MRE1COB
 *   MulShRight Services; Support for 64 bit shift
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   Label Changes
 * 
 * AR40.6.0.0; 0     18.07.2013 MRE1COB
 *   Assembly Optimized Implementation of Mathematical Fixed Point Services for 
 *   TCCommon
 * 
 * AR40.5.0.0; 1     08.01.2013 VKA2FE
 *   Common Tricore specific implementations for Mfx (Fixed Point Math Routines 
 *   Library)
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point Math Routines Library Library common TC specific implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_MfxTCCommon_Mul_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXTCCOMMON_MUL_INL_H */
#endif
