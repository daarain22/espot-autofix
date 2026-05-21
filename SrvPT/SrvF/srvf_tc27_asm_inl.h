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

#ifndef SRVF_IFX_ASM_INL_H_
#define SRVF_IFX_ASM_INL_H_

LOCAL_INLINE real32 SrvF_TC27Asm_Uint64ToReal32_inline(uint64 Var_ip_u64)
{
    real32 Temp_r32;
    uint32 NumLeadingZeros_u32;

        asm volatile(
        "                                                                                           \n\
            clz     %1,%H2          # Count leading zero bits in upper part of input. Res: 0 - 32   \n\
            dextr   %0,%H2,%L2,%1   # Extract normalized 32 Bit data. Undefined, if offset is 32    \n\
            rsub    %1,%1,32        # Calculate exponent offset                                     \n\
            sel     %0,%1,%0,%L2    # Overwrite normalized data, if shift offset is 32              \n\
            utof    %0,%0           # Convert normalized 32 Bit data to float                       \n\
            sh      %1,%1,23        # Shift exponent offset to real32 exponent                      \n\
            add     %0, %1          # Rescale normalized data by adding exponent                    \n\
                                    # This is possible as exponent is limited by input format       \n\
        " : "=&d"(Temp_r32), "=&d"(NumLeadingZeros_u32) : "d"(Var_ip_u64));

    /* MISRA RULE 30 VIOLATION: MISRA doesn't understand assembler code before. */
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return Temp_r32;
}

LOCAL_INLINE real32 SrvF_TC27Asm_Sint64ToReal32_inline(sint64 Var_ip_s64)
{
    real32 temp_r32;
    uint32 numSignBit_u32;
    uint32 numSignBitLeft_u32;

        asm volatile(
        "                                                                                           \n\
            cls %1,%H3              # Count leading sign bits in upper part of input                \n\
            dextr %0,%H3,%L3,%1     # Extract 32 Bit data. Max shift offset is 31                   \n\
            cls %2,%0               # Count leading sign bits in extracted data                     \n\
            seln %1,%2,%1,32        # Set shift offset to 32, if data is no yet normalized (%2 > 0) \n\
            seln %0,%2,%0,%L3       # Overwrite data, if data is no yet normalized (%2 > 0)         \n\
            rsub %1,%1,32           # Calculate exponent offset                                     \n\
            itof %0,%0              # Convert normalized 32 Bit data to float                       \n\
            sh %1,%1,23             # Shift exponent offset to real32 exponent                      \n\
            add %0, %1              # Rescale normalized data by adding exponent                    \n\
                                    # This is possible as exponent is limited by input format       \n\
        " : "=&d"(temp_r32), "=&d"(numSignBit_u32), "=&d"(numSignBitLeft_u32) : "d"(Var_ip_s64));

    /* MISRA RULE 30 VIOLATION: MISRA doesn't understand assembler code before. */
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (temp_r32);
}

#endif

