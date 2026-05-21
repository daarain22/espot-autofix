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

#ifndef SRVB_JDP_ASM_INL_H_
#define SRVB_JDP_ASM_INL_H_


/**
 **********************************************************************************************************************
 * SrvB_SetBitAtmcU32
 *
 * \brief Sets the bit at a described position Pos_u32 in the 32bit variable Base_pu32 without an interupt (atomic).
 *
 * \param   uint32*   Base_u32       pointer to the 32-bit variable, to be modified
 * \param   uint32    Pos_u32        Position which bit shall be set. Bit position is of the form 0..31
 * \return  void
 * Decorated load(load and store bit(1)) is used to set the bit.
 * For this load the decoration word should be in the format (0110 BBBB BXXX XXXX XXXX XXXX XXXX XXXX)b
 * BBBBB represents the bit position to be set.
 **********************************************************************************************************************
 */
#define SrvB_SetBitAtmcU32(Base_u32,Pos_u32)                                                              \
({                                                                                                        \
    uint32 dec_u32;                                                                                       \
    uint32 val_u32;                                                                                       \
    __asm__ volatile("slwi     %1,%3,22     ;"                                                            \
                     "oris     %1,%1,0x6000 ;"                                                            \
                     "lwdcbx   %0,%1,%2     ;"                                                            \
                      :  "=&b" (val_u32), "=&b" (dec_u32) : "b" (Base_u32), "b" (Pos_u32)                 \
                      : "memory");                                                                  \
}) 


/**
 **********************************************************************************************************************
 * SrvB_SetBitAtmcNearU32
 *
 * \brief Sets the bit at a described position Pos_u8 in the 32bit variable Base_pu32 without interupt (atomic).
 *
 * \param   uint32*  Base_pu32 pointer to the 32-bit variable, to be modified, located in 1st 16kB of segment
 * \param   uint8    Pos_u8    Position which bit shall be set  Bit position is of the form 0..31
 * \return           void
 **********************************************************************************************************************
 */
 
#define SrvB_SetBitAtmcNearU32(BASE,POS) SrvB_SetBitAtmcU32((BASE),(POS))

/**
 **********************************************************************************************************************
 * SrvB_ClrBitAtmcU32
 *
 * \brief Clears a bit at the variable Base_cpu32 to "0". The position of the cleared bit is described by the variable
 * Pos_u32. Clearing is done without interrupt (atomic).
 * A priori, range [0,31] is valid for Pos_u32. Note, the given position is not monitored.
 *
 * \param    uint32*     Base_u32        pointer to the 32-bit variable, to be modified
 * \param    uint32      Pos_u32         position of the bit to be cleared.  Bit position is of the form 0..31
 * \return   void
 * Decorated store(Logical AND) is used to clear a bit
 * For this store, the decoration word should be 0xA0000000
 **********************************************************************************************************************
 */
#define SrvB_ClrBitAtmcU32(Base_u32,Pos_u32)                                                 \
({                                                                                           \
    uint32 dec_u32;                                                                          \
    uint32 val_u32;                                                                          \
    __asm__ volatile("lis     %1,0xA000  ;"                                                  \
                     "lis     %0,0x8000  ;"                                                  \
                     "srw     %0,%0,%3   ;"                                                  \
                     "not     %0,%0      ; "                                                 \
                     "stwdcbx %0,%1,%2   ;"                                                  \
                      :  "=&b" (val_u32), "=&b" (dec_u32) : "b" (Base_u32), "b" (Pos_u32)    \
                      : "memory");                                                           \
})


/**
 **********************************************************************************************************************
 * SrvB_ClrBitAtmcNearU32
 *
 * \brief Clears a bit at given position Pos_u8 at Base_pu32. Base_pu32 has to be located in the first 16kB of a
 * segment and is a 32bit variable.
 *
 * \param   uint32*  Base_pu32          Constant pointer to base address where to clear one bit.
 * \param   uint8    Pos_u8             Position which bit shall be cleared.  Bit position is of the form 0..31
 * \return  void
 **********************************************************************************************************************
 */
#define SrvB_ClrBitAtmcNearU32(BASE,POS) SrvB_ClrBitAtmcU32((BASE),(POS))
/**
 **********************************************************************************************************************
 * SrvB_PutBitAtmcU32
 *
 * \brief Sets or clears a bit at a given position Pos_u32 in the 8-bit variable Base_cpu32 without interrupt (atomic).
 * A priori, range [0,1] is valid for Val_u32, case 0: the bit is cleared, case 1 the bit is set.
 * A priori, range [0,31] is valid for Pos_u32.
 * Note, neither the given position P_u32 nor the given value Val_u32 not monitored.
 *
 * \param   uint32*        Base_u32     pointer to the 32-bit variable, where a bit should be modified
 * \param   uint32         Pos_u32      position of the bit, to be set. Bit position is of the form 0..31
 * \param   uint32         Val_u32      Value that the bit at address shall be set to
 * \return  void
 * Decorated store(Bit Field Insert) is used to put a bit
 * For this store, the decoration word should be (0000 0SSS SS0W WWWW XXXX XXXX XXXX XXXX)b
 * SSSSS represents the start bit and WWWWW represents the bit width
 **********************************************************************************************************************
 */
#define SrvB_PutBitAtmcU32(Base_u32,Pos_u32,Val_u32)                                                          \
({                                                                                                            \
    uint32 dec_u32;                                                                                           \
    uint32 value_u32;                                                                                         \
    __asm__ volatile("slwi    %1,%3,22       ;"                                                               \
                     "oris    %1,%1,0x0001   ;"                                                               \
                     "subi    %0,%3,31       ;"                                                               \
                     "neg     %0,%0          ;"                                                               \
                     "slw     %0,%4,%0       ;"                                                               \
                     "stwdcbx %0,%1,%2       ;"                                                               \
                      :  "=&b" (value_u32), "=&b" (dec_u32) : "b" (Base_u32), "b" (Pos_u32), "b" (Val_u32)    \
                      : "memory");                                                                            \
})

/**
 **********************************************************************************************************************
 * SrvB_PutBitAtmcNearU32
 *
 * \brief Sets or clears a bit at given position  Pos_u8 at Base_pu32. Base_pu32 has to be located in the first 16kB of
 * a segment and is a 32bit variable.  The values 0 or 1 are valid for the variable Val_u32.
 * If Val_u32 is 1, the bit is set, if Val_u32 the bit is cleared.
 *
 * \param    uint32*  Base_pu32  Base address of memory 32Bit variable (located in 1st 16kB of segment)
 * \param    uint8    Pos_u8     Position which bit shall be set. Bit position is of the form 0..31
 * \param    uint32   Val_u32    Value that the bit at address shall be set to
 * \return   void
 **********************************************************************************************************************
 */
 
#define SrvB_PutBitAtmcNearU32(BASE,POS,VAL) SrvB_PutBitAtmcU32((BASE),(POS),(VAL))

/******************************** Bit_Manipulation **************************************/
LOCAL_INLINE sint32 SrvB_JDPAsm_LeadingOnes_U32_S32_inline(uint32 Base_ip_u32)
{
    sint32 res_s32;

        asm volatile("     not %[res],%[Base]      # Compliment the contents of the input register \n\
                           cntlzw %[res],%[res]    # Count the leading zeroes \n\
                        ":[res] "=b" (res_s32) : [Base] "b" (Base_ip_u32): "cc"
                    );
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (res_s32);
}

LOCAL_INLINE sint32 SrvB_JDPAsm_LeadingZeros_U32_S32_inline(uint32 Base_ip_u32)
{
    sint32 res_s32;
        
        asm volatile("cntlzw %[r],%[b]  # count leading zeroes\n\
                     ":[r]"=b"(res_s32) :[b]"b" (Base_ip_u32) :"cc" 
                    );
		/* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return     (res_s32);
}

LOCAL_INLINE sint32 SrvB_JDPAsm_LeadingSigns_S32_S32_inline(sint32 Base_ip_s32)
{
    sint32 res_s32;
        uint32 temp_u32;

        asm volatile("  not %[tmp],%[base]                           # Complement the contents of the input value \n\
                        cmpwi cr0,%[base],0                             # Check if the input is positive or negative \n\
                        isellt %[tmp],%[tmp],%[base]                # Check if the input is positive or negative \n\
                        cntlzw %[r],%[tmp]                          # Count the leading zeroes \n\
                        subi  %[r], %[r],1                           # Subtract 1 to get the leading signe value \n\
                        ":[r]"=b"(res_s32),[tmp]"=&b"(temp_u32) : [base]"b"(Base_ip_s32) : "cc"
                    );
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return (res_s32);
}

LOCAL_INLINE bool SrvB_JDPAsm_ParityEven_U32_B_inline(uint32 Xi_u32)
{
    uint32 temp_u32;
	uint32 i_u32;
    uint32 res_u32;
    
        asm volatile (" li      %[i], 16                 # Load 16 for i                            \n\
                        mr      %[res],%[X]              # move X to temp                           \n\
                    1:  srw     %[tmp],%[res],%[i]       # Extract half of the bits to be checked   \n\
                        xor     %[res],%[tmp],%[res]     # EXOR to obtain parity                    \n\
                        srawi.  %[i],%[i],1              # check for value of i                     \n\
                        bne     1b                       # loop if not equal to zero                \n\
                        andi.   %[res],%[res],1          # LSB contains odd parity info             \n\
                        xori    %[res],%[res],1          # obtain the even parity                   \n\
                      " : [res] "=&b" (res_u32), [tmp] "=b" (temp_u32), [i] "=&b" (i_u32) 
                        : [X] "b" (Xi_u32) : "cc");
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return ((bool)res_u32); 
}

LOCAL_INLINE bool SrvB_JDPAsm_ParityOdd_U32_B_inline(uint32 Xi_u32)
{
    uint32 temp_u32;
    uint32 i_u32;
    uint32 res_u32;
    
        asm volatile (" li      %[i], 16                 # Load 16 for i                            \n\
                        mr      %[tmp],%[X]              # move X to temp                           \n\
                    1:  srw     %[res],%[tmp],%[i]       # Extract half of the bits to be checked   \n\
                        xor     %[tmp],%[res],%[tmp]     # EXOR to obtain parity                    \n\
                        srawi.  %[i],%[i],1              # check for value of i                     \n\
                        bne     1b                       # loop if not equal to zero                \n\
                        andi.   %[res],%[tmp],1          # LSB contains odd parity info             \n\
                    " : [res] "=b" (res_u32), [tmp] "=&b" (temp_u32), [i] "=&b" (i_u32) 
                        : [X] "b" (Xi_u32) : "cc");
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return ((bool)res_u32); 
}
/******************************** Negate ************************************************/
LOCAL_INLINE sint32 SrvB_JDPAsm_Neg_U32_S32_inline(uint32 Xi_u32)
{
    sint32 res_s32;
    uint32 tmp_u32;
    
           asm volatile(" lis     %[r], 0x8000              # MINSINT32                        \n\
                          cmpl    cr0, %[r], %[x]           # check if X_u32 is MAXSINT32 + 1  \n\
                          neg     %[tmp], %[x]              # negate the input                 \n\
                          isellt  %[r], %[r], %[tmp]        # check for overflow               \n\
                       "
                       : [r]"=&b"(res_s32), [tmp] "=&b" (tmp_u32) : [x] "b" (Xi_u32) : "cc");
   /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */                   
    return (res_s32);
}

LOCAL_INLINE uint32 SrvB_JDPAsm_Neg_S32_U32_inline(sint32 Xi_s32)
{
    uint32 res_u32;
    sint32 tmp_s32;
    
           asm volatile(" li      %[r], 0                   # load zero                   \n\
                          cmpwi   cr0, %[x], 0              # MINSINT32                   \n\
                          neg     %[tmp], %[x]              # negate the input            \n\
                          isellt  %[r], %[tmp], %[r]        # check for overflow          \n\
                       "
                       : [r]"=&b"(res_u32),[tmp] "=&b" (tmp_s32) : [x] "b" (Xi_s32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */                    
    return (res_u32);
}

LOCAL_INLINE sint32 SrvB_JDPAsm_Neg_S32_S32_inline(sint32 Xi_s32)
{
    sint32 res_s32;
    sint32 tmp_s32;
    
           asm volatile(" lis     %[r], 0x8000              # MINSINT32                   \n\
                          cmpw    cr0, %[r], %[x]           # check if X_s32 = MINSINT32  \n\
                          not     %[r], %[r]                # MAXSINT32                   \n\
                          neg     %[tmp], %[x]              # negate the input            \n\
                          iseleq  %[r], %[r], %[tmp]        # check for overflow          \n\
                       "
                       : [r]"=&b"(res_s32), [tmp] "=&b" (tmp_s32) : [x] "b" (Xi_s32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */                   
    return (res_s32);
}

/********************************* MulAdd *********************************************/
LOCAL_INLINE sint32 SrvB_JDPAsm_MulAdd_S32S32S32_S32_inline(sint32 Xi_s32, sint32 Yi_s32, sint32 Zi_s32)
{
    sint32 res_s32;
    sint32 tmp_s32;
    sint32 tmp1_s32;
    sint32 tmp2_s32;
    
        asm volatile(" mulhw   %[tmp], %[x], %[y]      # Multiply the high word of x, y            \n\
                       mullw   %[r], %[x], %[y]        # Multiply the low word of x, y             \n\
                       srwi    %[tmp1], %[z], 31       # sign extension                            \n\
                       neg     %[tmp1], %[tmp1]        #                                           \n\
                       add     %[r], %[r], %[z]        # add the low word of result, z             \n\
                       add     %[tmp], %[tmp], %[tmp1] # add the low word of result, z             \n\
                       cmpl    cr0, %[r], %[z]         # check for overflow                        \n\
                       addi    %[tmp1], %[tmp], 0x1    # move overflown bit to y                   \n\
                       isellt  %[tmp], %[tmp1], %[tmp] # if overflow move 1 to high word of result \n\
                       lis     %[tmp1], 0x8000         # MAXSINT32                                 \n\
                       not     %[tmp2], %[tmp1]        #                                           \n\
                       cmpwi   cr0, %[tmp], 0          # check if highbytes are set                \n\
                       iselgt  %[r], %[tmp2], %[r]     # result > MAXSINT32                        \n\
                       bgt     1f                      # highbyte < 0                              \n\
                       beq     2f                      # highbyte < 0                              \n\
                       cmpwi   cr0, %[tmp], -1         # saturation for negative result            \n\
                       isellt  %[r], %[tmp1], %[r]     # highbyte < -1                             \n\
                       blt     1f                      #                                           \n\
                       cmpwi   cr0, %[r], -1           # compare result with -1                    \n\
                       iselgt  %[r], %[tmp1], %[r]     # saturation to MINSINT32                   \n\
                       b 1f                            #                                           \n\
                    2: cmpl    cr0, %[r], %[tmp2]      # check if low byte > MAXSINT32             \n\
                       iselgt  %[r], %[tmp2], %[r]     # Saturate the result                       \n\
                    1:                                                                             \n\
                 "
               : [r]"=&b"(res_s32), [tmp] "=&b" (tmp_s32), [tmp1] "=&b" (tmp1_s32), [tmp2] "=b" (tmp2_s32) 
			   : [x] "b" (Xi_s32), [y] "b" (Yi_s32), [z] "b" (Zi_s32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (res_s32);
}

LOCAL_INLINE uint32 SrvB_JDPAsm_MulAdd_U32U32U32_U32_inline(uint32 Xi_u32, uint32 Yi_u32, uint32 Zi_u32)
{
    uint32 res_u32;
    uint32 tmp_u32;

    asm volatile("  li      %[r], -1                # MAXUINT32                                 \n\
                    mulhwu. %[tmp], %[x], %[y]      # Multiply the high word of x, y            \n\
                    bne     1f                      # exit                                      \n\
                    mullw   %[tmp], %[x], %[y]      # Multiply the low word of x, y             \n\
                    add     %[tmp], %[tmp], %[z]    # add the low word of result, z             \n\
                    cmpl    cr0, %[tmp], %[z]       # check for overflow                        \n\
                    isellt  %[r], %[r], %[tmp]      # if overflow move 1 to high word of result \n\
                 1:                                 #                                           \n\
                 "
               : [r]"=&b"(res_u32), [tmp] "=&b" (tmp_u32): [x] "b" (Xi_u32), [y] "b" (Yi_u32), 
                 [z] "b" (Zi_u32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (res_u32);
}

LOCAL_INLINE sint16 SrvB_JDPAsm_MulAdd_S32S32S32_S16_inline(sint32 Xi_s32, sint32 Yi_s32, sint32 Zi_s32)
{
    sint32 res_s32;
    sint32 tmp_s32;
    sint32 tmp1_s32;
    
        asm volatile(" mulhw   %[tmp], %[x], %[y]      # Multiply the high word of x, y            \n\
                       mullw   %[r], %[x], %[y]        # Multiply the low word of x, y             \n\
                       srwi    %[tmp1], %[z], 31       # sign extension                            \n\
                       neg     %[tmp1], %[tmp1]        #                                           \n\
                       add     %[r], %[r], %[z]        # add the low word of result, z             \n\
                       add     %[tmp], %[tmp], %[tmp1] # add the low word of result, z             \n\
                       cmpl    cr0, %[r], %[z]         # check for overflow                        \n\
                       addi    %[tmp1], %[tmp], 0x1    # move overflown bit to y                   \n\
                       isellt  %[tmp], %[tmp1], %[tmp] # if overflow move 1 to high word of result \n\
                       li      %[tmp1], 0x7fff         # MAXSINT16                                 \n\
                       cmpwi   cr0, %[tmp], 0          # check if highbytes are set                \n\
                       iselgt  %[r], %[tmp1], %[r]     # result > MAXSINT32                        \n\
                       bgt     2f                      # exit                                      \n\
                       blt     1f                      # highbyte < 0                              \n\
                       cmpl    cr0, %[tmp1], %[r]      # check if res > MAXSINT16                  \n\
                       isellt  %[r], %[tmp1], %[r]     # saturation                                \n\
                       b       2f                      #                                           \n\
                    1: cmpwi   cr0, %[tmp], -1         # saturation for negative result            \n\
                       li      %[tmp1], 0xffff8000     # MINSINT16                                 \n\
                       isellt  %[r], %[tmp1], %[r]     # highbyte < -1                             \n\
                       blt     2f                      # exit                                      \n\
                       cmp     cr0, %[tmp1], %[r]      # check if res < MINSINT16                  \n\
                       bgt     3f                      # exit                                      \n\
                       cmpwi   cr0, %[r], -1           # compare result with -1                    \n\
                    3: iselgt  %[r], %[tmp1], %[r]     # check if res < MINSINT16                  \n\
                    2:                                 #                                           \n\
                 "
               : [r]"=&b"(res_s32), [tmp] "=&b" (tmp_s32), [tmp1] "=&b" (tmp1_s32) 
			   : [x] "b" (Xi_s32), [y] "b" (Yi_s32), [z] "b" (Zi_s32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return ((sint16)res_s32);
}

LOCAL_INLINE uint16 SrvB_JDPAsm_MulAdd_U32U32U32_U16_inline(uint32 Xi_u32, uint32 Yi_u32, uint32 Zi_u32)
{
    uint32 res_u32;
    uint32 tmp_u32;

        asm volatile(" li      %[r], 0x0000ffff        # MAXUINT16                                 \n\
                       mulhwu. %[tmp], %[x], %[y]      # Multiply the high word of x, y            \n\
                       bne     1f                      # saturate                                  \n\
                       mullw   %[tmp], %[x], %[y]      # Multiply the low word of x, y             \n\
                       add     %[tmp], %[tmp], %[z]    # add the low word of result, z             \n\
                       cmpl    cr0, %[tmp], %[z]       # check for overflow                        \n\
                       isellt  %[tmp], %[r], %[tmp]    # if overflow move 1 to high word of result \n\
                       cmplw   cr0, %[tmp], %[r]       # unsigned logical compare                  \n\
                       iselgt  %[r],%[r],%[tmp]        # r > 0xffff ? 0xffff : r                   \n\
                    1:                                                                             \n\
                 "
               : [r]"=&b"(res_u32), [tmp] "=&b" (tmp_u32) : [x] "b" (Xi_u32), [y] "b" (Yi_u32),
                 [z] "b" (Zi_u32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return ((uint16)res_u32);
}

/***************************** MemCopy **********************************************************/
LOCAL_INLINE void SrvB_JDPAsm_MemCopyU8_inline(uint8* Desti_pu8, const uint8* Srci_pcu8, uint32 Ni_u32)
{
    uint32 tmp_u32;

    asm volatile(" cmplwi cr0, %[N], 0x1          # check if the number of bytes > 0    \n\
                   blt    4f                      # if N < 1, no need to copy           \n\
                   cmpl   cr0, %[Des], %[Src]     # compare the address of src and Des  \n\
                   bgt    2f                      # if Des > src copying is from last   \n\
                   subi   %[Src], %[Src], 0x1     # Decrement Src for subsequent load   \n\
                   subi   %[Des], %[Des], 0x1     # Decrement Des for subsequent store  \n\
                1: lbzu   %[tmp], 0x1(%[Src])     # Load word from Src with an update   \n\
                   stbu   %[tmp], 0x1(%[Des])     # Store word to Des with an update    \n\
                   subi   %[N], %[N], 0x1         # Decrement N                         \n\
                   cmplwi cr0, %[N], 0x0          # Compare N to 0 for looping          \n\
                   bgt    1b                      # if N > 0, loop                      \n\
                   b      4f                      # eoc                                 \n\
                2: add    %[Src], %[Src], %[N]    # Move the Src ptr to end             \n\
                   add    %[Des], %[Des], %[N]    # Move Des ptr to end                 \n\
                3: lbzu   %[tmp], -0x1(%[Src])    # Load word from Src with an update   \n\
                   stbu   %[tmp], -0x1(%[Des])    # Store word to Des with an update    \n\
                   subi   %[N], %[N], 0x1         # Decrement N                         \n\
                   cmplwi cr0, %[N], 0x0          # Compare N to 0 for looping          \n\
                   bgt    3b                      # if N > 0, loop                      \n\
                4:                                #                                     \n\
              ":[tmp] "=&b" (tmp_u32), [Src] "+b" (Srci_pcu8), 
              [Des] "+b" (Desti_pu8), [N] "+b" (Ni_u32) : : "cc","memory" );
}

LOCAL_INLINE void SrvB_JDPAsm_MemCopyU16_inline(uint16* Desti_pu16, const uint16* Srci_pcu16, uint32 Ni_u32)
{
    uint32 tmp1_u32;

    asm volatile(" cmplwi cr0, %[N], 0x2          # check if the number of bytes > 1    \n\
                   blt    4f                      # if N < 2, no need to copy           \n\
                   srwi   %[N], %[N], 1           # half word = 2 bytes                 \n\
                   cmpl   cr0, %[Des], %[Src]     # compare the address of src and Des  \n\
                   bgt    2f                      # if Des > src copying is from last   \n\
                   subi   %[Src], %[Src], 0x2     # Decrement Src for subsequent load   \n\
                   subi   %[Des], %[Des], 0x2     # Decrement Des for subsequent store  \n\
                1: lhzu   %[tmp1], 0x2(%[Src])    # Load word from Src with an update   \n\
                   sthu   %[tmp1], 0x2(%[Des])    # Store word to Des with an update    \n\
                   subi   %[N], %[N], 0x1         # Decrement tmp                       \n\
                   cmplwi cr0, %[N], 0x0          # Compare tmp to 0 for looping        \n\
                   bgt    1b                      # if tmp > 0, loop                    \n\
                   b      4f                      # eoc                                 \n\
                2: slwi   %[tmp1], %[N], 0x1      # shitf tmp1 by 1 to get no. of bytes \n\
                   add    %[Src], %[Src], %[tmp1] # Move the Src ptr to end             \n\
                   add    %[Des], %[Des], %[tmp1] # Move Des ptr to end                 \n\
                3: lhzu   %[tmp1], -0x2(%[Src])   # Load word from Src with an update   \n\
                   sthu   %[tmp1], -0x2(%[Des])   # Store word to Des with an update    \n\
                   subi   %[N], %[N], 0x1         # Decrement tmp                       \n\
                   cmplwi cr0, %[N], 0x0          # Compare tmp to 0 for looping        \n\
                   bgt    3b                      # if tmp > 0, loop                    \n\
                4:                                #                                     \n\
              ":[tmp1] "=&b" (tmp1_u32), [Src] "+b" (Srci_pcu16), 
              [Des] "+b" (Desti_pu16) ,[N] "+b" (Ni_u32) : : "cc","memory" );
}

LOCAL_INLINE void SrvB_JDPAsm_MemCopyU32_inline(uint32* Desti_pu32, const uint32* Srci_pcu32, uint32 Ni_u32)
{
    uint32 tmp1_u32;

    asm volatile(" cmplwi cr0, %[N], 0x4          # check if the number of bytes > 3    \n\
                   blt    4f                      # if N < 3, no need to copy           \n\
                   srwi   %[N], %[N], 2           # word = 4 bytes                      \n\
                   cmpl   cr0, %[Des], %[Src]     # compare the address of src and Des  \n\
                   bgt    2f                      # if Des > src copying is from last   \n\
                   subi   %[Src], %[Src], 0x4     # Decrement Src for subsequent load   \n\
                   subi   %[Des], %[Des], 0x4     # Decrement Des for subsequent store  \n\
                1: lwzu   %[tmp1], 0x4(%[Src])    # Load word from Src with an update   \n\
                   stwu   %[tmp1], 0x4(%[Des])    # Store word to Des with an update    \n\
                   subi   %[N], %[N], 0x1         # Decrement tmp                       \n\
                   cmplwi cr0, %[N], 0x0          # Compare tmp to 0 for looping        \n\
                   bgt    1b                      # if tmp > 0, loop                    \n\
                   b      4f                      # eoc                                 \n\
                2: slwi   %[tmp1], %[N], 0x2      # shitf tmp1 by 2 to get no. of bytes \n\
                   add    %[Src], %[Src], %[tmp1] # Move the Src ptr to end             \n\
                   add    %[Des], %[Des], %[tmp1] # Move Des ptr to end                 \n\
                3: lwzu   %[tmp1], -0x4(%[Src])   # Load word from Src with an update   \n\
                   stwu   %[tmp1], -0x4(%[Des])   # Store word to Des with an update    \n\
                   subi   %[N], %[N], 0x1         # Decrement tmp                       \n\
                   cmplwi cr0, %[N], 0x0          # Compare tmp to 0 for looping        \n\
                   bgt    3b                      # if tmp > 0, loop                    \n\
                4:                                #                                     \n\
              ":[tmp1] "=&b" (tmp1_u32), [Src] "+b" (Srci_pcu32), 
              [Des] "+b" (Desti_pu32), [N] "+b" (Ni_u32) : : "cc","memory" );
}
/***************************** MemFill ********************************************************/
LOCAL_INLINE void SrvB_JDPAsm_MemFillU8_inline(uint8* Desti_pu8, uint8 Pattern_i_u8, uint32 Ni_u32)
{
            asm volatile("   subi %[D], %[D], 0x1         # Dcr by a 1 for subsequent store    \n\
                         1:  cmpli cr0, %[N], 0x0         # check if N > 0                     \n\
                             beq 2f                       # if N==0, jump to end               \n\
                             subi  %[N], %[N], 0x1        # Decrement N for implicit 1st loop  \n\
                             stbu  %[P], 0x1(%[D])        # store the pattern in destination   \n\
                             bne 1b                       # loop for storing N bytes           \n\
                         2:                                                                    \n\
                       "
                       :[D]"+b"(Desti_pu8), [N]"+b" (Ni_u32): [P]"b"(Pattern_i_u8) : "cc","memory");
}

LOCAL_INLINE void SrvB_JDPAsm_MemFillU16_inline(uint16* Desti_pu16, uint16 Pattern_i_u16, uint32 Ni_u32)
{
            asm volatile("   subi %[D], %[D], 0x2        # Dcr by a 2 for subsequent store   \n\
                         1:  cmpli cr0, %[N], 0x2        # check if N > 0                    \n\
                             blt 2f                      # if N < 2, jump to end             \n\
                             subi %[N], %[N], 0x2        # Decrement N for implicit 1st loop \n\
                             sthu  %[P], 0x2(%[D])       # store the pattern in destination  \n\
                             b 1b                        # loop for storing N bytes          \n\
                         2:                                                                  \n\
                       "
                       :[D]"+b"(Desti_pu16), [N]"+b" (Ni_u32): [P]"b"(Pattern_i_u16) : "cc","memory");
}

LOCAL_INLINE void SrvB_JDPAsm_MemFillU32_inline(uint32* Desti_pu32, uint32 Pattern_i_u32, uint32 Ni_u32)
{
            asm volatile("  subi %[D], %[D], 0x4         # Dcr by a 4 for subsequent store   \n\
                         1: cmpli cr0, %[N], 0x4         # check if N > 0                    \n\
                            blt 2f                       # if N < 4, jump to end             \n\
                            subi %[N], %[N], 0x4         # Decrement N for implicit 1st loop \n\
                            stwu  %[P], 0x4(%[D])        # store the pattern in destination  \n\
                            b 1b                         # loop for storing N bytes          \n\
                         2:                                                                  \n\
                       "
                       :[D]"+b"(Desti_pu32), [N]"+b" (Ni_u32): [P]"b"(Pattern_i_u32) : "cc","memory");
}


/********************************* PutBit **************************************************/
LOCAL_INLINE uint32 SrvB_JDPAsm_PutBit_ascet_inline(uint32 base_ip_u32,uint32 pos_ip_u32,uint32 val_ip_u32)
{
    uint32 tmp_u32;                                                                  
                           
    asm volatile("li    %[tmp],1                    # load 1 to tmp                    \n\
                 slw   %[tmp], %[tmp], %[Pos]       # shift tmp left by Pos            \n\
                 andc   %[base], %[base], %[tmp]    # base = base & (~tmp)             \n\
                 cmplwi cr0, %[Val], 0x0            # compare Val with 0               \n\
                 iselgt %[tmp], %[tmp], %[Val]      # if Val == 0, move Val to tmp     \n\
                 or     %[base], %[base], %[tmp]    # base = base | tmp                \n\
                 ":[base]"+b"(base_ip_u32),[tmp]"=&b"(tmp_u32)
                 :[Val]"b"(val_ip_u32),[Pos]"b"(pos_ip_u32) : "cc"  );
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return(base_ip_u32);
}
/********************************** DivMod **************************************************/
LOCAL_INLINE sint64u SrvB_JDPAsm_DivMod_S32S32_S64_inline(sint32 Xi_s32, sint32 Yi_s32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
	sint64u res_s64u; /* quotient and remainder */
    uint32 cache_u32;

    asm volatile("  li          %L[r], 0            # fetch value 0                   \n\
                    mfspr       %[cache], 1         # cache content of XER            \n\
                    mtspr       1, %L[r]            # clear content of XER            \n\
                    divwo.      %L[r], %[x], %[y]   # x/y; set overflow flag          \n\
                    bns         cr0, 1f             # branch if not summary overflow  \n\
                    lis         %L[r],0x7fff        # load high part of maxsint32     \n\
                    ori         %L[r],%[r],0xffff   # load low part of maxsint32      \n\
                    xor         %H[r], %[x], %[y]   # xor signs to obtain result sign \n\
                    srwi        %H[r], %H[r], 31    # fetch sign bit of result        \n\
                    add         %L[r], %L[r], %H[r] # y positive -> return minsint32  \n\
                 1: cmpwi       cr0, %[y], -1       # check if y is -1                \n\
                    beq         2f                  #                                 \n\
                    cmpwi       cr0, %[y], 0        # check if y is 0                 \n\
                    beq         2f                  #                                 \n\
                    mullw       %H[r], %L[r], %[y]  # Quotient * divident             \n\
                    subf        %H[r], %H[r], %[x]  # Remainder = x - (quotient * y)  \n\
                    b           3f                  #                                 \n\
                 2: li          %H[r], 0            # If y = 0 or -1, remainder = 0   \n\
                 3: mtspr       1, %[cache]         # restore content of XER          \n\
                  ": [r]"=&b"(res_s64u.s64), [cache] "=&b" (cache_u32) :[x] "r" (Xi_s32), [y] "b" (Yi_s32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return(res_s64u);
}

LOCAL_INLINE uint64u SrvB_JDPAsm_DivMod_U32U32_U64_inline(uint32 Xi_u32, uint32 Yi_u32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
	uint64u res_u64u; /* quotient and remainder */

    asm volatile("  li        %L[r], -1             # load maxuint32                    \n\
                    cmpwi      cr0, %[y], 0x0       # check if y is zero                \n\
                    li        %H[r], 0              # if y=0, x modulo y = 0            \n\
                    beq            1f               # exit in case of division by zero  \n\
                    divwu      %L[r], %[x], %[y]    # x/y                               \n\
                    mullw     %H[r], %L[r], %[y]    # Quotient * divident               \n\
                    subf      %H[r], %H[r], %[x]    # Remainder = x - (quotient * y)    \n\
                   1:                               #                                   \n\
                   ": [r]"=&b"(res_u64u.u64) : [x] "b" (Xi_u32), [y] "b" (Yi_u32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return(res_u64u);
}
/********************************* Div ************************************************************/
LOCAL_INLINE uint32 SrvB_JDPAsm_Div_U64U32_U32_inline(uint64 Xi_u64, uint32 Yi_u32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
	uint64u temp_u64_un;
    uint32  res_u32;
    uint32  i_u32;
    uint32  t1_u32;
    uint32  t2_u32;


    temp_u64_un.u64 = Xi_u64;

    asm volatile("  li          %[res], -1                         # load maxuint32                                    \n\
                    cmpwi       cr0, %[Y_s32], 0                   # if divisor is zero, return maxuint32              \n\
                    beq         cr0, 1f                            # exit                                              \n\
                    cmpl        cr0, %H[tmp_u64], %[Y_s32]         # if high word is greater than y, return maxuint32  \n\
                    bge         cr0, 1f                            # exit                                              \n\
                    cmplwi      cr0, %H[tmp_u64], 0                # check if high word is filled                      \n\
                    bne         cr0, 2f                            # perform 64 bit division                           \n\
                    divwu       %[res], %L[tmp_u64], %[Y_s32]      # perform 32 bit division                           \n\
                    b           1f                                 # exit                                              \n\
                2:  li          %[res], 0                          # result = 0                                        \n\
                    li          %[i],32                            # load 32 for maximal number of loop iterations     \n\
                5:  cntlzw      %[t1], %H[tmp_u64]                 # leading zeroes of high word of dividend           \n\
                    cmplw       cr0, %[t1], %[i]                   # compare with #bits of dividend to be processed    \n\
                    iselgt      %[t1], %[i], %[t1]                 # to guarantee only dividend bits to be processed   \n\
                    subf        %[i], %[t1], %[i]                  # adjust remaining dividend bits                    \n\
                    slw         %H[tmp_u64],%H[tmp_u64],%[t1]      # shift high part left                              \n\
                    subfic      %[t2], %[t1], 32                   # t2 = 32- clz                                      \n\
                    srw         %[t2], %L[tmp_u64], %[t2]          # shift low part right                              \n\
                    slw         %L[tmp_u64], %L[tmp_u64], %[t1]    # keep remaining bits of low part of dividend       \n\
                    or          %H[tmp_u64], %H[tmp_u64], %[t2]    # put new dividend together                         \n\
                    slw         %[res],%[res],%[t1]                # shift result accordingly                          \n\
                    cmplw       %H[tmp_u64],%[Y_s32]               # compare hp of x & divisor                         \n\
                    bge         3f                                 # branch if hp of x >= divisor                      \n\
                    cmpwi       %[i], 0                            # check if dividend is already processed            \n\
                    beq         1f                                 # exit if yes                                       \n\
                    slwi        %[res],%[res],1                    # shift result by 1                                 \n\
                    addi        %[res],%[res],1                    # add 1 to result                                   \n\
                    slwi        %H[tmp_u64],%H[tmp_u64],1          # shift the 64-bit dividend left by 1               \n\
                    srwi        %[t2],%L[tmp_u64],31               #                                                   \n\
                    or          %H[tmp_u64], %H[tmp_u64], %[t2]    #                                                   \n\
                    subf        %H[tmp_u64], %[Y_s32], %H[tmp_u64] # compute hp of dividend for next iteration         \n\
                    slwi        %L[tmp_u64], %L[tmp_u64], 1        #                                                   \n\
                    subi        %[i],%[i],1                        # i = i -1                                          \n\
                    b           4f                                 # check if dividend is already processed            \n\
                3:  divwu       %[t2], %H[tmp_u64], %[Y_s32]       # perform the division                              \n\
                    or          %[res],%[res],%[t2]                # append new result                                 \n\
                    mullw       %[t2],%[t2], %[Y_s32]              # compute the rest by modulo                        \n\
                    subfc       %H[tmp_u64],%[t2],%H[tmp_u64]      # compute the dividend for next iteration           \n\
                4:  cmpwi       %[i], 0                            # check if dividend is already processed            \n\
                    bne         5b                                 # if not loop                                       \n\
                1:                                                                                                     \n\
                    ":  [res] "=b"(res_u32), [tmp_u64] "+b"(temp_u64_un.u64), [Y_s32] "+b"(Yi_u32),
                     [t1] "=&b"(t1_u32), [t2] "=&b"(t2_u32), [i] "=&b" (i_u32), [X_s32] "+b"(Xi_u64) : : "cc" );
   /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return  (res_u32);
}


LOCAL_INLINE sint32 SrvB_JDPAsm_Div_U64S32_S32_inline(uint64 Xi_u64, sint32 Yi_s32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
	uint64u temp_u64_un;
    sint32 res_s32;
    uint32 i_u32;
    uint32 sign_u32;
    uint32 t1_u32;
    uint32 t2_u32;


    temp_u64_un.u64 = Xi_u64;

    asm volatile("  srwi    %[sign], %[Y_s32], 31           # fetch sign bit                                  \n\
                    cmpwi   cr0, %[Y_s32],0                 # check if y is zero                              \n\
                    beq     5f                              # return max/minsint32                            \n\
                    bgt     1f                              # proceed                                         \n\
                    neg    %[Y_s32], %[Y_s32]               # negate y                                        \n\
                1:  cmpwi   cr0, %H[tmp_u64], 0             # check if x is negative                          \n\
                    beq     3f                              # x is zero                                       \n\
                    cmpl    cr0, %H[tmp_u64], %[Y_s32]      # high word > y -> maxuint32                      \n\
                    bge     cr0, 5f                         # exit                                            \n\
                    li      %[i],32                         # load 32 for max # iterations                    \n\
                    li      %[res],0                        # result = 0                                      \n\
                    b       4f                              # perform 64 bit division                         \n\
                3:  divwu   %[res], %L[tmp_u64],%[Y_s32]    # perform 32 bit division                         \n\
                    b       7f                              # exit                                            \n\
                4:  cntlzw  %[t1], %H[tmp_u64]              # leading zeroes of high word of dividend         \n\
                    cmplw   cr0, %[t1], %[i]                # compare with #bits of dividend to be processed  \n\
                    iselgt  %[t1], %[i], %[t1]              # to guarantee only dividend bits to be processed \n\
                    subf    %[i], %[t1], %[i]               # adjust remaining dividend bits                  \n\
                    slw     %H[tmp_u64],%H[tmp_u64],%[t1]   # shift high part left                            \n\
                    subfic  %[t2], %[t1], 32                # t2 = 32 - clz                                   \n\
                    srw     %[t2], %L[tmp_u64], %[t2]       # shift low part right                            \n\
                    slw     %L[tmp_u64], %L[tmp_u64], %[t1] # keep remaining bits of low part of dividend     \n\
                    or      %H[tmp_u64], %H[tmp_u64], %[t2] # put new dividend together                       \n\
                    slw     %[res],%[res],%[t1]             # shift result accordingly                        \n\
                    divwu   %[t2], %H[tmp_u64], %[Y_s32]    # perform the division                            \n\
                    or      %[res],%[res],%[t2]             # append new result                               \n\
                    mullw   %[t2],%[t2], %[Y_s32]           # compute the rest by modulo                      \n\
                    subfc   %H[tmp_u64],%[t2],%H[tmp_u64]   # compute the dividend for next iteration         \n\
                    cmpwi   %[i], 0                         # check if dividend is already processed          \n\
                    bne     4b                              # if not loop                                     \n\
                7:  cmpwi   %[res], 0                       # check if result > maxsint32                     \n\
                    blt     5f                              # branch to saturate the result based on sign     \n\
                    neg     %[t1],%[res]                    # t1 = -result                                    \n\
                    cmpwi   %[sign], 1                      # check sign of result                            \n\
                    iseleq  %[res],%[t1],%[res]             # sign == 1 ? -result : result                    \n\
                    b       6f                              # exit                                            \n\
                5:  lis     %[t1], 0x8000                   # load minsint32 in t1                            \n\
                    not     %[t2],%[t1]                     # load maxsint32 in t2                            \n\
                    cmpwi   %[sign], 0                      # check the sign of result                        \n\
                    iseleq  %[res],%[t2],%[t1]              # result >= 0 ? t2 : t1                           \n\
                6:                                                                                            \n\
            ":  [res] "=b"(res_s32), [tmp_u64] "+b"(temp_u64_un.u64), [Y_s32] "+b"(Yi_s32),
            [sign] "=&b"(sign_u32), [t1] "=&b"(t1_u32), [t2] "=&b"(t2_u32), [i] "=&b" (i_u32), [X_s32] "+b"(Xi_u64)
             :  : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (res_s32);
}

LOCAL_INLINE uint32 SrvB_JDPAsm_Div_U64S32_U32_inline(uint64 Xi_u64, sint32 Yi_s32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
	uint64u temp_u64_un;
    uint32  res_u32;
    uint32  i_u32;
    uint32  t1_u32;
    uint32  t2_u32;


    temp_u64_un.u64 = Xi_u64;

    asm volatile("  li          %[res], 0                          # result = 0                                        \n\
                    cmpwi       cr0, %[Y_s32],0                    # check if y is zero                                \n\
                    blt         1f                                 # exit if result < 0                                \n\
                    li          %[res], -1                         # load maxuint32                                    \n\
                    cmpwi       cr0, %[Y_s32], 0                   # if divisor is zero, return maxuint32              \n\
                    beq         cr0, 1f                            # exit                                              \n\
                    cmpl        cr0, %H[tmp_u64], %[Y_s32]         # if high word is greater than y, return maxuint32  \n\
                    bge         cr0, 1f                            # exit                                              \n\
                    cmplwi      cr0, %H[tmp_u64], 0                # check if high word is filled                      \n\
                    bne         cr0, 2f                            # perform 64 bit division                           \n\
                    divwu       %[res], %L[tmp_u64], %[Y_s32]      # perform 32 bit division                           \n\
                    b           1f                                 # exit                                              \n\
                2:  li          %[res], 0                          # result = 0                                        \n\
                    li          %[i],32                            # load 32 for maximal number of loop iterations     \n\
                3:  cntlzw      %[t1], %H[tmp_u64]                 # leading zeroes of high word of dividend           \n\
                    cmplw       cr0, %[t1], %[i]                   # compare with bits of dividend to be processed     \n\
                    iselgt      %[t1], %[i], %[t1]                 # to guarantee only dividend bits to be processed   \n\
                    subf        %[i], %[t1], %[i]                  # adjust remaining dividend bits                    \n\
                    slw         %H[tmp_u64],%H[tmp_u64],%[t1]      # shift high part left                              \n\
                    subfic      %[t2], %[t1], 32                   # t2 = 32 - clz                                     \n\
                    srw         %[t2], %L[tmp_u64], %[t2]          # shift low part right                              \n\
                    slw         %L[tmp_u64], %L[tmp_u64], %[t1]    # keep remaining bits of low part of dividend       \n\
                    or          %H[tmp_u64], %H[tmp_u64], %[t2]    # put new dividend together                         \n\
                    slw         %[res],%[res],%[t1]                # shift result accordingly                          \n\
                    divwu       %[t2], %H[tmp_u64], %[Y_s32]       # perform the division                              \n\
                    or          %[res],%[res],%[t2]                # append new result                                 \n\
                    mullw       %[t2],%[t2], %[Y_s32]              # compute the rest by modulo                        \n\
                    subfc       %H[tmp_u64],%[t2],%H[tmp_u64]      # compute the dividend for next iteration           \n\
                    cmpwi       %[i], 0                            # check if dividend is already processed            \n\
                    bne         3b                                 # if not loop                                       \n\
                1:                                                                                                     \n\
                    ":  [res] "=b"(res_u32), [tmp_u64] "+b"(temp_u64_un.u64), [Y_s32] "+b"(Yi_s32),
                     [t1] "=&b"(t1_u32), [t2] "=&b"(t2_u32), [i] "=&b" (i_u32), [X_s32] "+b"(Xi_u64) : : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return  (res_u32);
}

LOCAL_INLINE sint32 SrvB_JDPAsm_Div_U64U32_S32_inline(uint64 Xi_u64, uint32 Yi_u32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
	uint64u temp_u64_un;
    sint32  res_s32;
    uint32  i_u32;
    uint32  t1_u32;
    uint32  t2_u32;


    temp_u64_un.u64 = Xi_u64;

    asm volatile("  li          %[res], -1                         # load maxuint32                                    \n\
                    cmpwi       cr0, %[Y_s32], 0                   # if divisor is zero, return maxuint32              \n\
                    beq         cr0, 1f                            # exit                                              \n\
                    cmpl        cr0, %H[tmp_u64], %[Y_s32]         # if high word is greater than y, return maxuint32  \n\
                    bge         cr0, 1f                            # exit                                              \n\
                    cmplwi      cr0, %H[tmp_u64], 0                # check if high word is filled                      \n\
                    bne         cr0, 2f                            # perform 64 bit division                           \n\
                    divwu       %[res], %L[tmp_u64], %[Y_s32]      # perform 32 bit division                           \n\
                    b           1f                                 # exit                                              \n\
                2:  li          %[res], 0                          # result = 0                                        \n\
                    li          %[i],32                            # load 32 for maximal number of loop iterations     \n\
                5:  cntlzw      %[t1], %H[tmp_u64]                 # leading zeroes of high word of dividend           \n\
                    cmplw       cr0, %[t1], %[i]                   # compare with bits of dividend to be processed     \n\
                    iselgt      %[t1], %[i], %[t1]                 # to guarantee only dividend bits to be processed   \n\
                    subf        %[i], %[t1], %[i]                  # adjust remaining dividend bits                    \n\
                    slw         %H[tmp_u64],%H[tmp_u64],%[t1]      # shift high part left                              \n\
                    subfic      %[t2], %[t1], 32                   # t2 = 32- clz                                      \n\
                    srw         %[t2], %L[tmp_u64], %[t2]          # shift low part right                              \n\
                    slw         %L[tmp_u64], %L[tmp_u64], %[t1]    # keep remaining bits of low part of dividend       \n\
                    or          %H[tmp_u64], %H[tmp_u64], %[t2]    # put new dividend together                         \n\
                    slw         %[res],%[res],%[t1]                # shift result accordingly                          \n\
                    cmplw       %H[tmp_u64],%[Y_s32]               # compare hp of x & divisor                         \n\
                    bge         3f                                 # branch if hp of x >= divisor                      \n\
                    cmpwi       %[i], 0                            # check if dividend is already processed            \n\
                    beq         1f                                 # exit if yes                                       \n\
                    slwi        %[res],%[res],1                    # shift result by 1                                 \n\
                    addi        %[res],%[res],1                    # add 1 to result                                   \n\
                    slwi        %H[tmp_u64],%H[tmp_u64],1          # shift the 64-bit dividend left by 1               \n\
                    srwi        %[t2],%L[tmp_u64],31               #                                                   \n\
                    or          %H[tmp_u64], %H[tmp_u64], %[t2]    #                                                   \n\
                    subf        %H[tmp_u64], %[Y_s32], %H[tmp_u64] # compute hp of dividend for next iteration         \n\
                    slwi        %L[tmp_u64], %L[tmp_u64], 1        #                                                   \n\
                    subi        %[i],%[i],1                        # i = i -1                                          \n\
                    b           4f                                 # check if dividend is already processed            \n\
                3:  divwu       %[t2], %H[tmp_u64], %[Y_s32]       # perform the division                              \n\
                    or          %[res],%[res],%[t2]                # append new result                                 \n\
                    mullw       %[t2],%[t2], %[Y_s32]              # compute the rest by modulo                        \n\
                    subfc       %H[tmp_u64],%[t2],%H[tmp_u64]      # compute the dividend for next iteration           \n\
                4:  cmpwi       %[i], 0                            # check if dividend is already processed            \n\
                    bne         5b                                 # if not loop                                       \n\
                1:  lis         %[t1], 0x8000                      # load minsint32 in t1                              \n\
                    not         %[t1],%[t1]                        # load maxsint32 in t1                              \n\
                    cmpl        cr0,%[res],%[t1]                   # compare result witn maxsint32                     \n\
                    isellt      %[res],%[res],%[t1]                # result < max ? res : t1                           \n\
                6:                                                                                                     \n\
                    ":  [res] "=b"(res_s32), [tmp_u64] "+b"(temp_u64_un.u64), [Y_s32] "+b"(Yi_u32),
                     [t1] "=&b"(t1_u32), [t2] "=&b"(t2_u32), [i] "=&b" (i_u32), [X_s32] "+b"(Xi_u64) : : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return  (res_s32);
}

LOCAL_INLINE sint32 SrvB_JDPAsm_Div_S64S32_S32_inline(sint64 Xi_s64, sint32 Yi_s32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
		sint64u temp_s64_un;
        sint32 res_s32;
        uint32 i_u32;
        uint32 sign_u32;
        uint32 t1_u32;
        uint32 t2_u32;


        temp_s64_un.s64 = Xi_s64;

        asm volatile("  xor     %[sign], %H[X_s64], %[Y_s32]# XOR Opern to get the resultant sign   \n\
                        srwi    %[sign], %[sign], 31        # fetch sign bit                        \n\
                        cmpwi   cr0, %[Y_s32],0             # check if y is zero                    \n\
                        beq     5f                          # return max/minsint32                  \n\
                        bgt     1f                          # proceed                               \n\
                        neg    %[Y_s32], %[Y_s32]           # negate y                              \n\
                    1:  cmpwi   cr0, %H[X_s64], 0           # check if x is negative                \n\
                        beq     3f                          # x is zero                             \n\
                        bgt     2f                          # x is positive                         \n\
                        not       %H[X_s64], %H[X_s64]         # since x < 0, take 2's complement to make x +ve    \n\
                        addi    %[t1],%H[X_s64],1           # add 1 to 1's complement of high part(hp) of x     \n\
                        neg.    %L[X_s64], %L[X_s64]        # negate low part(lp) of x. set EQ if lp = 0        \n\
                        iseleq  %H[X_s64],%[t1],%H[X_s64]   # hp = (lp == 0) ? t1 : 1's complement of hp        \n\
                    2:  cmpl    cr0, %H[X_s64], %[Y_s32]    # high word > y -> maxuint32            \n\
                        bge     cr0, 5f                     # exit                                  \n\
                        li      %[i],32                     # load 32 for max # iterations          \n\
                        li      %[res],0                    # result = 0                            \n\
                        b       4f                          # perform 64 bit division               \n\
                    3:  divwu   %[res], %L[X_s64],%[Y_s32]  # perform 32 bit division               \n\
                        b       7f                          # exit                                  \n\
                    4:  cntlzw  %[t1], %H[X_s64]            # leading zeroes of high word of dividend           \n\
                        cmplw   cr0, %[t1], %[i]            # compare with #bits of dividend to be processed    \n\
                        iselgt  %[t1], %[i], %[t1]          # to guarantee only dividend bits to be processed   \n\
                        subf    %[i], %[t1], %[i]           # adjust remaining dividend bits                    \n\
                        slw     %H[X_s64],%H[X_s64],%[t1]   # shift high part left                              \n\
                        subfic  %[t2], %[t1], 32            # t2 = 32 - clz                                     \n\
                        srw     %[t2], %L[X_s64], %[t2]     # shift low part right                              \n\
                        slw     %L[X_s64], %L[X_s64], %[t1] # keep remaining bits of low part of dividend       \n\
                        or      %H[X_s64], %H[X_s64], %[t2] # put new dividend together                         \n\
                        slw     %[res],%[res],%[t1]         # shift result accordingly                          \n\
                        divwu   %[t2], %H[X_s64], %[Y_s32]  # perform the division                              \n\
                        or      %[res],%[res],%[t2]         # append new result                                 \n\
                        mullw   %[t2],%[t2], %[Y_s32]       # compute the rest by modulo                        \n\
                        subfc   %H[X_s64],%[t2],%H[X_s64]   # compute the dividend for next iteration           \n\
                        cmpwi   %[i], 0                     # check if dividend is already processed            \n\
                        bne     4b                          # if not loop                                       \n\
                    7:  cmpwi   %[res], 0                   # check if result > maxsint32                        \n\
                        blt     5f                          # branch to saturate the result based on sign       \n\
                        neg     %[t1],%[res]                # t1 = -result                           \n\
                        cmpwi   %[sign], 1                    # check sign of result                   \n\
                        iseleq  %[res],%[t1],%[res]         # sign == 1 ? -result : result           \n\
                        b       6f                          # exit                                   \n\
                    5:  lis     %[t1], 0x8000                  # load minsint32 in t1                   \n\
                        not     %[t2],%[t1]                 # load maxsint32 in t2                   \n\
                        cmpwi   %[sign], 0                    # check the sign of result               \n\
                        iseleq  %[res],%[t2],%[t1]          # result >= 0 ? t2 : t1                   \n\
                    6:                                      \n\
                ":  [res] "=b"(res_s32), [X_s64] "+b"(temp_s64_un.s64), [Y_s32] "+b"(Yi_s32),
                [sign] "=&b"(sign_u32), [t1] "=&b"(t1_u32), [t2] "=&b"(t2_u32), [i] "=&b" (i_u32), [X_s32] "+b"(Xi_s64)
                :  : "cc" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return (res_s32);
}

/********************************* MulAdd JDP Peripheral core implementation *********************************************/

/* The implementation uses the LSP MAC instruction which is specific to JDP peripheral core and it does not work with main core*/
LOCAL_INLINE sint32 SrvB_z425_MulAdd_S32S32S32_S32_inline(sint32 X_s32, sint32 Y_s32, sint32 Z_s32)
{
    sint32 res_s32;
    
        asm volatile(" mr   %[r], %[z]              # Move the contents of z to r                                   \n\
                          zmwlsiaas %[r],%[x],%[y]     # Multiply an accumulate an saturate the result to sint32 range  \n\
                     "
                     : [r]"=&b"(res_s32): [x] "b" (X_s32), [y] "b" (Y_s32), [z] "b" (Z_s32) : "cc");
                     
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (res_s32);
}

/********************************* Abslimit implementation *********************************************/
LOCAL_INLINE sint32 SrvB_JDPAsm_AbsLimit_inline(sint32 x_s32, sint32 limit_s32)
{
    sint32 res_s32 = 0;

    asm volatile("                                                                      \n\
                    cmpwi   cr0, %[limit],0      # saturate if limit <= 0               \n\
                    ble     L1F_%=               # exit                                 \n\
                    neg.    %[res], %[limit]     # negate limit                         \n\
                    cmpw    cr0, %[x], %[res]    # if x <= -limit                       \n\
                    ble     L2F_%=               # exit with res = limit                \n\
                    cmpw    cr0, %[x], %[limit]  # if x >= limit                        \n\
                    bge     L2F_%=               #                                      \n\
                    cmpwi   cr0, %[x],0          #  if x <= 0                           \n\
                    neg.    %[res], %[x]         # negate x                             \n\
                    isellt  %[res], %[x],%[res]  # take x or -x                         \n\
					b       L1F_%=               #                                      \n\
            L2F_%=: mr      %[res] , %[limit]                                           \n\
            L1F_%=:                                                                     \n\
                  ": [res] "+&b" (res_s32) : [x] "b" (x_s32) ,[limit] "b" (limit_s32): "cc" );

    return (res_s32);
}

#endif /* SRVB_JDP_ASM_INL_H_ */





