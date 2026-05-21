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
 * $Namespace_:\Comp\rba_EfxMPCCommon$
 * $Class_____:H$
 * $Name______:rba_EfxMPCCommon_Control_Inl$
 * $Variant___:AR40.9.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXMPCCOMMON_CONTROL_INL_H
#define RBA_EFXMPCCOMMON_CONTROL_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxMPCCommon_Prv_Counter_u16_u16_Inl
 * rba_EfxMPCCommon_Prv_Counter_u32_u32_Inl
 * rba_EfxMPCCommon_Prv_Counter_u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE uint16 rba_EfxMPCCommon_Prv_Counter_u16_u16_Inl(uint16* CounterVal);
LOCAL_INLINE uint32 rba_EfxMPCCommon_Prv_Counter_u32_u32_Inl(uint32* CounterVal);
LOCAL_INLINE uint8 rba_EfxMPCCommon_Prv_Counter_u8_u8_Inl(uint8* CounterVal);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

/* MISRA RULE 16.7 VIOLATION: The object CounterVal is modified within the assembler statement */
LOCAL_INLINE uint16 rba_EfxMPCCommon_Prv_Counter_u16_u16_Inl(uint16* CounterVal)
{
    uint32 tmp_u32;
    
    tmp_u32 = (uint32)(*CounterVal);

    asm volatile("      cmplwi      cr0, %[tmp],0xFFFF          # Check for Overflow                            \n\
                        addi        %[tmp],%[tmp],1             # Increment the count by 1                      \n\
                        iseleq      %[Val], %[Val], %[tmp]      # Saturate or increment the count               \n\
                        ": [Val] "+b" (*CounterVal), [tmp]"+b"(tmp_u32) : : "cc" );
                        
    return (*CounterVal);
}

/*********************************************************************************************************************/

/* MISRA RULE 16.7 VIOLATION: The object CounterVal is modified within the assembler statement */
LOCAL_INLINE uint32 rba_EfxMPCCommon_Prv_Counter_u32_u32_Inl(uint32* CounterVal)
{
    uint32 tmp_u32;

    asm volatile("      addi        %[tmp],%[Val], 1                 # Increment the count by 1                 \n\
                        cmplwi      cr0, %[Val],0xFFFFFFFF           # Check for Overflow                       \n\
                        iseleq      %[Val], %[Val], %[tmp]           # Saturate or increment the count          \n\
                        ": [Val] "+b" (*CounterVal), [tmp]"=&b"(tmp_u32) : : "cc" );
                        
    return (*CounterVal);
}

/*********************************************************************************************************************/

/* MISRA RULE 16.7 VIOLATION: The object CounterVal is modified within the assembler statement */
LOCAL_INLINE uint8 rba_EfxMPCCommon_Prv_Counter_u8_u8_Inl(uint8* CounterVal)
{
    uint32 tmp_u32;

    tmp_u32 = (uint32)(*CounterVal);

    asm volatile("      cmplwi      cr0, %[tmp],0xFF                 # Check for Overflow                       \n\
                        addi        %[tmp],%[tmp],1                  # Increment the count by 1                 \n\
                        iseleq      %[Val], %[Val], %[tmp]           # Saturate or increment the count          \n\
                        ": [Val] "+b" (*CounterVal), [tmp]"+b"(tmp_u32) : : "cc" );
                        
    return (*CounterVal);
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   Hightec review findings correction
 * 
 * AR40.9.0.0; 0     27.01.2015 MRE1COB
 *   MPC optimization
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   LabelChanges
 * 
 * AR40.6.0.0; 0     17.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 1     09.01.2013 VKA2FE
 *   Common MPC specific implementations for Efx (Extended Fixed Point Routines 
 *   Library)
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library common MPC specific implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_EfxMPCCommon_Control_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXMPCCOMMON_CONTROL_INL_H */
#endif
