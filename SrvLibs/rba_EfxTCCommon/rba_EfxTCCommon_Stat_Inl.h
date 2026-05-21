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
 * $Namespace_:\Comp\rba_EfxTCCommon$
 * $Class_____:H$
 * $Name______:rba_EfxTCCommon_Stat_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXTCCOMMON_STAT_INL_H
#define RBA_EFXTCCOMMON_STAT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxTCCommon_Prv_Average_s32_s32_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_Average_s32_s32_Inl(sint32 value1, sint32 value2);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_Average_s32_s32_Inl(sint32 value1, sint32 value2)
{
    sint32 res_s32;
    Efx_sint64 Temp_s64;

    asm volatile("  mul     %A[temp], %[val1], 1            # extended value1 to 64-bits                        \n\
                    madd    %A[temp], %A[temp],%[val2], 1   # extended summation of value1 and value2           \n\
                    sh      %[res],%H[temp],-31             # check sign of result                              \n\
                    madd.u  %A[temp], %A[temp],%[res], 1    # if res is negative, add one to round towards zero \n\
                    dextr   %[res],%H[temp],%L[temp],31     # extract the average value                         \n\
                 ": [res] "=&d" (res_s32), [temp] "=&d"(Temp_s64) : [val1] "d"(value1), [val2] "d"(value2) );

    /* MISRA RULE 9.1 VIOLATION: The variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: The variable is written in the asm statement */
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
 * AR40.6.0.0; 0     17.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library common TC specific implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_EfxTCCommon_Stat_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXTCCOMMON_STAT_INL_H */
#endif
