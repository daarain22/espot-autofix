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
 * $Name______:rba_EfxMPCCommon_Stat_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXMPCCOMMON_STAT_INL_H
#define RBA_EFXMPCCOMMON_STAT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxMPCCommon_Prv_Average_s32_s32_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint32 rba_EfxMPCCommon_Prv_Average_s32_s32_Inl(sint32 value1, sint32 value2);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
 
/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint32 rba_EfxMPCCommon_Prv_Average_s32_s32_Inl(sint32 value1, sint32 value2)
{
    sint32 res_s32;
    sint32 o_s32;
    sint32 tmp_s32;
    
    asm volatile("  mcrxr       cr4                 # clear XER[32-35]                                          \n\
                    addco.      %[o], %[x], %[y]    #  sum = x + y. update ov flag                              \n\
                    andi.       %[tmp], %[o], 0x01  #  To check whether the Result of Addition is even/odd      \n\
                    srawi       %[r],%[o],1         #  Right shift the sum by 1 (Divide by 2 with special cases)\n\
                    xoris       %[o],%[r],0x8000    #  getting the correct sign bit if there is overflow        \n\
                    isel        %[r], %[o], %[r],3  #  selsect the result based on summary overflow flag        \n\
                    cmpwi       %[r],0              #  Check if the sum is negative                             \n\
                    add         %[o], %[r], %[tmp]  #  Correction for right shift of -ve odd number             \n\
                    isellt      %[r], %[o], %[r]    #  select result based on lessthan flag                     \n\
                    ": [r]"=b"(res_s32), [o] "=&b" (o_s32), [tmp] "=b" (tmp_s32) : [x] "b" (value1), [y] "b" (value2) : "cc", "xer" );
                        
     /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
     /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
     return (res_s32);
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
 * End of header file: $Name______:rba_EfxMPCCommon_Stat_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXMPCCOMMON_STAT_INL_H */
#endif

