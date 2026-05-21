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
 * $Namespace_:\Comp\rba_BfxTCCommon$
 * $Class_____:H$
 * $Name______:rba_BfxTCCommon_Bit_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_BFXTCCOMMON_BIT_INL_H
#define RBA_BFXTCCOMMON_BIT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_BfxTCCommon_Prv_TstParityEven_u32_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE boolean rba_BfxTCCommon_Prv_TstParityEven_u32_u8_Inl(uint32 Data);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
 /* MR12 RULE 2.7 VIOLATION: Data is used in the asm statement */
LOCAL_INLINE boolean rba_BfxTCCommon_Prv_TstParityEven_u32_u8_Inl(uint32 Data)
{
    uint32 Result_u32;

    asm volatile (  "                                                                                         \n\
                    parity   %[result], %[X]                             # calculate 4 per byte parity bits   \n\
                    sh.xor.t %[result], %[result], 24, %[result], 16     # gatering parity bits               \n\
                    sh.xor.t %[result], %[result],  9, %[result],  1     # gatering parity bits               \n\
                    xnor.t   %[result], %[result],  1, %[result],  0     # gatering parity bits               \n\
                    " : [result]  "=d" (Result_u32) : [X] "d" (Data) );

    /* MISRA RULE 30 VIOLATION: Result is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: Result is written in the asm statement */
    return (Result_u32 > 0uL);
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Bit Handling Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_BfxTCCommon_Bit_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_BFXTCCOMMON_BIT_INL_H */
#endif
