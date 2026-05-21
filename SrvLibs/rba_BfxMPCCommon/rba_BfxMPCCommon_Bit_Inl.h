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
 * $Namespace_:\Comp\rba_BfxMPCCommon$
 * $Class_____:H$
 * $Name______:rba_BfxMPCCommon_Bit_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_BFXMPCCOMMON_BIT_INL_H
#define RBA_BFXMPCCOMMON_BIT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_BfxMPCCommon_Prv_TstParityEven_u32_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE boolean rba_BfxMPCCommon_Prv_TstParityEven_u32_u8_Inl(uint32 Data);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
 /* MR12 RULE 2.7 VIOLATION: Data is used in the asm statement */
LOCAL_INLINE boolean rba_BfxMPCCommon_Prv_TstParityEven_u32_u8_Inl(uint32 Data)
{
    uint32 temp_u32;
    uint32 i_u32;
    uint32 res_u32;

    asm volatile("  li      %[i], 16                  # Load 16 for i                            \n\
                    mr      %[res],%[X]               # move X to temp                           \n\
            L1B_%=: srw     %[tmp],%[res],%[i]        # Extract half of the bits to be checked   \n\
                    xor     %[res],%[tmp],%[res]      # EXOR to obtain parity                    \n\
                    srawi.  %[i],%[i],1               # check for value of i                     \n\
                    bne     L1B_%=                    # loop if not equal to zero                \n\
                    andi.   %[res],%[res],1           # LSB contains odd parity info             \n\
                    xori     %[res],%[res],1          # obtain the even parity                   \n\
                ": [res] "=&b" (res_u32), [tmp] "=b" (temp_u32), [i] "=&b" (i_u32) 
                 : [X] "b" (Data) : "cc" );
                  
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: Result is written in the asm statement */
    return (res_u32 > 0uL); 
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   Hightec review findings correction
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   LabelChanges
 * 
 * AR40.7.0.0; 1     15.01.2014 MRE1COB
 *   Review comments added
 * 
 * AR40.7.0.0; 0     24.12.2013 MRE1COB
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_BfxMPCCommon_Bit_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_BFXMPCCOMMON_BIT_INL_H */
#endif
