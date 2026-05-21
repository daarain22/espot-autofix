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

#ifndef SRVB_TC27_ASM_INL_H_
#define SRVB_TC27_ASM_INL_H_


/**
 **********************************************************************************************************************
 * SrvB_SetBitAtmcU32
 *
 * \brief Sets the bit at a described position Pos_u32 in the 32bit variable Base_pu32 without an interupt (atomic).
 *
 * \param   uint32   Base_u32       32-bit variable, to be modified
 * \param   uint32   Pos_u32        Position which bit shall be set
 * \return  void
 **********************************************************************************************************************
 */
#define SrvB_SetBitAtmcU32(Base_u32,Pos_u32)        \
({                                                  \
    uint64 temp_u64;                                \
    asm volatile("imask %A1, 1, %2, 1;"             \
                 "ldmst %0,%A1"                     \
                 :"+m"(Base_u32), "=&d"(temp_u64)   \
                 : "d"(Pos_u32) );                  \
})


/**
 **********************************************************************************************************************
 * SrvB_SetBitAtmcNearU32
 *
 * \brief Sets the bit at a described position Pos_u8 in the 32bit variable Base_pu32 without interupt (atomic).
 *
 * \param   uint32*  Base_pu32 pointer to the 32-bit variable, to be modified, located in 1st 16kB of segment
 * \param   uint8    Pos_u8    Position which bit shall be set (must be a numeric constant)
 * \return           void
 **********************************************************************************************************************
 */
#define SrvB_SetBitAtmcNearU32(Base_u32, Pos_u8) asm volatile("st.t %0, %1, 1" \
									::"i"(&(((uint8*)&(Base_u32))[((Pos_u8)>>3)])), \
									"n"((Pos_u8)%8))



/**
 **********************************************************************************************************************
 * SrvB_ClrBitAtmcU32
 *
 * \brief Clears a bit at the variable Base_cpu32 to "0". The position of the cleared bit is described by the variable
 * Pos_u32. Clearing is done without interrupt (atomic).
 * A priori, range [0,31] is valid for Pos_u32. Note, the given position is not monitored.
 *
 * \param    uint32     Base_u32        32-bit variable, to be modified
 * \param    uint32     Pos_u32         position of the bit to be cleared
 * \return   void
 **********************************************************************************************************************
 */
#define SrvB_ClrBitAtmcU32(Base_u32,Pos_u32)            \
({                                                      \
    uint64 temp_u64;                                    \
    asm volatile("imask %A1, 0, %2, 1;"                 \
                 "ldmst %0,%A1        "                 \
                 :"+m"(Base_u32), "=&d"(temp_u64)       \
                 : "d"(Pos_u32));                       \
})


/**
 **********************************************************************************************************************
 * SrvB_ClrBitAtmcNearU32
 *
 * \brief Clears a bit at given position Pos_u8 at Base_pu32. Base_pu32 has to be located in the first 16kB of a
 * segment and is a 32bit variable.
 *
 * \param   uint32*  Base_pu32          Constant pointer to base address where to clear one bit.
 * \param   uint8    Pos_u8             Position which bit shall be cleared.
 * \return  void
 **********************************************************************************************************************
 */
#define SrvB_ClrBitAtmcNearU32(Base_u32,Pos_u8) asm volatile("st.t %0, %1, 0"                              \
															::"i"(&(((uint8*)&(Base_u32))[((Pos_u8)>>3)])), \
															  "n"((Pos_u8)%8))


/**
 **********************************************************************************************************************
 * SrvB_PutBitAtmcU32
 *
 * \brief Sets or clears a bit at a given position Pos_u32 in the 8-bit variable Base_cpu32 without interrupt (atomic).
 * A priori, range [0,1] is valid for Val_u32, case 0: the bit is cleared, case 1 the bit is set.
 * A priori, range [0,31] is valid for Pos_u32.
 * Note, neither the given position P_u32 nor the given value Val_u32 not monitored.
 *
 * \param   uint32         Base_u32     32-bit variable, where a bit schould be modified
 * \param   uint32         Pos_u32      position of the bit, to be set
 * \param   uint32         Val_u32      Value that the bit at address shall be set to
 * \return  void
 **********************************************************************************************************************
 */
#define SrvB_PutBitAtmcU32(Base_u32,Pos_u32,Val_u32)        \
({                                                          \
    uint64 temp_u64;                                        \
    asm volatile("  jnz  %3, 1f         ;"                  \
                 "  imask %A1, 0, %2, 1 ;"                  \
                 "  ldmst %0,%A1        ;"                  \
                 "  j    2f             ;"                  \
                 "1:                    ;"                  \
                 "  imask %A1, 1, %2, 1 ;"                  \
                 "  ldmst %0,%A1        ;"                  \
                 "2:                    ;"                  \
                   :"+m"(Base_u32),"=&d"(temp_u64)          \
                   :"d"(Pos_u32),"d"(Val_u32));             \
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
 * \param    uint8    Pos_u8    Position which bit shall be set (must be a numeric constant)
 * \param    uint32   Val_u32    Value that the bit at address shall be set to
 * \return   void
 **********************************************************************************************************************
 */
#define SrvB_PutBitAtmcNearU32(Base_u32,Pos_u8,Val_u32) asm volatile("   jnz  %2, 1f                                \n\
                                                                         st.t %0, %1, 0                             \n\
                                                                         j    2f                                    \n\
                                                                       1:                                           \n\
                                                                         st.t %0, %1, 1                             \n\
                                                                       2:  "                                         \
                                                                        ::"i"(&(((uint8*)&(Base_u32))[((Pos_u8)>>3)])), \
																		  "n"((Pos_u8)%8),  "d"(Val_u32))

LOCAL_INLINE sint32 SrvB_TC27Asm_LeadingOnes_U32_S32_inline(uint32 Base_ip_u32)
{
    sint32 res_s32;

    asm volatile ("clo %0,%1" : "=d" (res_s32) : "d" (Base_ip_u32));

    /* MISRA RULE 30 VIOLATION: Return value is set in inline assembler */
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
   return (res_s32);
}

LOCAL_INLINE sint32 SrvB_TC27Asm_LeadingZeros_U32_S32_inline(uint32 Base_ip_u32)
{
    sint32 res_s32;

        asm volatile ("clz %0,%1" : "=d" (res_s32) : "d" (Base_ip_u32));

        /* MISRA RULE 30 VIOLATION: Return value is set in inline assembler */
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return (res_s32);
}

LOCAL_INLINE sint32 SrvB_TC27Asm_LeadingSigns_S32_S32_inline(sint32 Base_ip_s32)
{
    sint32 res_s32;

        asm volatile ("cls %0,%1" : "=d" (res_s32) : "d" (Base_ip_s32));

        /* MISRA RULE 30 VIOLATION: Return value is set in inline assembler */
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return (res_s32);
}

LOCAL_INLINE bool SrvB_TC27Asm_ParityEven_U32_B_inline(uint32 Xi_u32)
{
    uint32 Result_u32;
        asm volatile (  "                                                                       \n\
                        parity   %[result], %[X]                             # calculate 4 per byte parity bits         \n\
                        sh.xor.t %[result], %[result], 24, %[result], 16     # gatering parity bits                     \n\
                        sh.xor.t %[result], %[result],  9, %[result],  1     # gatering parity bits                     \n\
                        xnor.t   %[result], %[result],  1, %[result],  0     # gatering parity bits                     \n\
                        " : [result]  "=d" (Result_u32) : [X] "d" (Xi_u32) );

        /* MISRA RULE 30 VIOLATION: Result is written in the asm statement */
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return ((bool)Result_u32);
}

LOCAL_INLINE bool SrvB_TC27Asm_ParityOdd_U32_B_inline(uint32 Xi_u32)
{
    uint32 Result_u32;
        asm volatile (  "                                                                                             \n\
                        parity   %[result], %[X]                            # calculate 4 per byte parity bits        \n\
                        sh.xor.t %[result], %[result], 24, %[result], 16    # gatering parity bits                    \n\
                        sh.xor.t %[result], %[result],  9, %[result],  1    # gatering parity bits                    \n\
                        xor.t    %[result], %[result],  1, %[result],  0    # gatering parity bits                    \n\
                        " : [result]  "=d" (Result_u32) : [X] "d" (Xi_u32) );
            /* MISRA RULE 30 VIOLATION: Result is written in the asm statement */
            /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return ((bool)Result_u32);
}

LOCAL_INLINE sint32 SrvB_TC27Asm_Neg_U32_S32_inline(uint32 Xi_u32)
{
    asm volatile(" jz.t   %[X_u32], 31, 1f      # test if the upper bit cleared    \n\
                                                # saturate otherwise               \n\
                   movh   %[X_u32], 0x8000      # load MINSINT32                   \n\
                   1:                                                              \n\
                   rsub   %[X_u32]              # negation                         \n\
                 " :  [X_u32]"+d"(Xi_u32) );

     return ((sint32) Xi_u32);
}

LOCAL_INLINE uint32 SrvB_TC27Asm_Neg_S32_U32_inline(sint32 Xi_s32)
{
    uint32 res_u32;

        asm volatile("  min     %[res_u32], %[X_s32], 0 # keep the negative part        \n\
                        rsub    %[res_u32]              # negation                      \n\
                     " : [res_u32] "=&d" (res_u32) : [X_s32]"d"(Xi_s32) );

        /* MISRA RULE 30 VIOLATION: The variable is written in the asm statement */
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return (res_u32);
}


LOCAL_INLINE sint32 SrvB_TC27Asm_Neg_S32_S32_inline(sint32 Xi_s32)
{
        sint32 res_s32;
        asm volatile("  rsubs   %[res_s32], %[X_s32], 0        # reverse substract with saturatation \n\
                     " : [res_s32] "=d" (res_s32) : [X_s32]"d"(Xi_s32) );

        /* MISRA RULE 30 VIOLATION: The variable is written in the asm statement */
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return (res_s32);

}


/*****************************Multiply Functions ***********************************************************/


LOCAL_INLINE sint32 SrvB_TC27Asm_MulAdd_S32S32S32_S32_inline(sint32 Xi_s32, sint32 Yi_s32, sint32 Zi_s32)
{
        sint32 res_s32;

        asm volatile("madds   %0,%3,%1,%2 "
                 : "=d"(res_s32) : "d"(Xi_s32), "d"(Yi_s32), "d"(Zi_s32));

        /* MISRA RULE 30 VIOLATION: the variable is written in the asm statement */
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return (res_s32);

}

LOCAL_INLINE uint32 SrvB_TC27Asm_MulAdd_U32U32U32_U32_inline(uint32 Xi_u32, uint32 Yi_u32, uint32 Zi_u32)
{
    uint32 res_u32;

    asm volatile("madds.u  %0, %3, %2, %1   # unsigned Multiply-Add, Saturated \n\
                ": "=d"(res_u32) : "d"(Xi_u32), "d"(Yi_u32), "d"(Zi_u32) );

        /* MISRA RULE 30 VIOLATION: the variable is writen in the asm statement */
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (res_u32);
}

LOCAL_INLINE sint16 SrvB_TC27Asm_MulAdd_S32S32S32_S16_inline(sint32 Xi_s32, sint32 Yi_s32, sint32 Zi_s32)
{
    sint32 res_s32;

    /* the __SATH instruction is a intrinsic define of the compiler
    It is available from hitec version 3.4.2.
    It is the equivalent for a sat.h instruction but within control of the compiler.
    */    
    asm volatile("madds  %0, %3, %2, %1    \n\
                  sat.h  %0, %0            \n\
                 ": "=d"(res_s32) : "d"(Xi_s32), "d"(Yi_s32), "d"(Zi_s32) );

         /* MISRA RULE 30 VIOLATION: the variable is writen in the asm statement */
         /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return ((sint16) res_s32);

}


LOCAL_INLINE uint16 SrvB_TC27Asm_MulAdd_U32U32U32_U16_inline(uint32 Xi_u32, uint32 Yi_u32, uint32 Zi_u32)
{
    uint32 res_u32;

    asm volatile(" madds.u  %0, %3, %2, %1   # unsigned Multiply-Add, Saturated \n\
                   sat.hu   %0, %0           # LIMIt: MAXUINT 16                \n\
                 "
                 : "=d"(res_u32) : "d"(Xi_u32), "d"(Yi_u32), "d"(Zi_u32) );

     /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return ((uint16) res_u32);

}

LOCAL_INLINE void SrvB_TC27Asm_MemCopyU8_inline(uint8* Desti_pu8, const uint8* Srci_pcu8, uint32 Ni_u32)
{
    uint32 tmp_u32;
    uint32 tmp_n;		
    uint8* ct_pu8;
    
    if (Ni_u32 > 0UL)
    {
		tmp_n  =  (Ni_u32 - 1UL);
        ct_pu8 = ((uint8*)(Ni_u32 - 1UL));

        /* fast forward copy loop */
        asm volatile(
            "                                \n\
			ge.a   %[tmp],%[src],%[Dst]      \n\
			jz     %[tmp],2f                 \n\
        1:  ld.bu  %[tmp],[%[src]+]1         \n\
            st.b   [%[Dst]+]1,%[tmp]         \n\
            loop   %[cnt],1b                 \n\
			j      4f                        \n\
		2:	addsc.a %[Dst],%[Dst],%[n],0     \n\
			addsc.a %[src],%[src],%[n],0     \n\
        3:  ld.bu  %[tmp],[%[src]+]-1        \n\
            st.b   [%[Dst]+]-1,%[tmp]        \n\
            loop   %[cnt],3b                 \n\
        4:  "
    : [tmp]"=&d"(tmp_u32),[Dst]"+a"(Desti_pu8), [src]"+a"(Srci_pcu8), [cnt]"+a"(ct_pu8): [n]"d"(tmp_n)  : "memory");
        /*   0                 1                2               3            4 */
    }
}


LOCAL_INLINE void SrvB_TC27Asm_MemCopyU16_inline(uint16* Desti_pu16, const uint16* Srci_pcu16, uint32 Ni_u32)
{
    uint32 tmp_u32;
    uint32 tmp_n;		
    uint8* ct_pu8;
	
    if (Ni_u32 > 1UL)
    {
		tmp_n  =  ((Ni_u32 / 2UL) - 1UL);
        ct_pu8 = (uint8*)((Ni_u32 / 2UL) - 1UL);

        /* fast forward copy loop */
        asm volatile(
            "                                \n\
			ge.a   %[tmp],%[src],%[Dst]      \n\
			jz     %[tmp],2f                 \n\
        1:  ld.hu  %[tmp],[%[src]+]2         \n\
            st.h   [%[Dst]+]2,%[tmp]         \n\
            loop   %[cnt],1b                 \n\
			 j     4f                        \n\
		2:	addsc.a %[Dst],%[Dst],%[n],1     \n\
			addsc.a %[src],%[src],%[n],1     \n\
        3:  ld.hu  %[tmp],[%[src]+]-2        \n\
            st.h   [%[Dst]+]-2,%[tmp]        \n\
            loop   %[cnt],3b                 \n\
        4:  "
    : [tmp]"=&d"(tmp_u32),[Dst]"+a"(Desti_pu16), [src]"+a"(Srci_pcu16), [cnt]"+a"(ct_pu8): [n]"d"(tmp_n)  : "memory");
        /*   0                 1                2               3            4 */
    }
}

LOCAL_INLINE void SrvB_TC27Asm_MemCopyU32_inline(uint32* Desti_pu32, const uint32* Srci_pcu32, uint32 Ni_u32)
{
    uint32 tmp_u32;
    uint32 tmp_n;		
    uint8* ct_pu8;
    
    if (Ni_u32 > 3UL)
    {
		tmp_n  =  ((Ni_u32 / 4UL) - 1UL);
        ct_pu8 = (uint8*)((Ni_u32 / 4UL) - 1UL);

        /* fast forward copy loop */
        asm volatile(
            "                                \n\
			ge.a   %[tmp],%[src],%[Dst]      \n\
			jz     %[tmp],2f                 \n\
        1:  ld.w  %[tmp],[%[src]+]4          \n\
            st.w   [%[Dst]+]4,%[tmp]         \n\
            loop   %[cnt],1b                 \n\
			 j     4f                        \n\
		2:	addsc.a %[Dst],%[Dst],%[n],2     \n\
			addsc.a %[src],%[src],%[n],2     \n\
        3:  ld.w   %[tmp],[%[src]+]-4        \n\
            st.w   [%[Dst]+]-4,%[tmp]        \n\
            loop   %[cnt],3b                 \n\
        4:  "
    : [tmp]"=&d"(tmp_u32),[Dst]"+a"(Desti_pu32), [src]"+a"(Srci_pcu32), [cnt]"+a"(ct_pu8): [n]"d"(tmp_n)  : "memory");
        /*   0                 1                2               3            4 */
    }
}

LOCAL_INLINE void SrvB_TC27Asm_MemFillU8_inline(uint8* Desti_pu8, uint8 Pattern_i_u8, uint32 Ni_u32)
{
    uint8* ct_pu8;

    if (Ni_u32 > 0UL)
    {
        ct_pu8 = ((uint8*)(Ni_u32 - 1UL));

        /* fast forward copy loop */
    asm volatile(
                "                   \n\
                1:                  \n\
                st.b   [%0+]1,%2    \n\
                loop   %1,1b        \n\
                "
        : "+a"(Desti_pu8), "+a"(ct_pu8) :  "d"(Pattern_i_u8): "memory");
            /*   0               1              2    */
    }

}

LOCAL_INLINE void SrvB_TC27Asm_MemFillU16_inline(uint16* Desti_pu16, uint16 Pattern_i_u16, uint32 Ni_u32)
{
    uint8* ct_pu16;

    if (Ni_u32 > 1UL)
    {
        ct_pu16  = (uint8*)(((Ni_u32) / 2UL) - 1UL);

            /* fast forward copy loop */
            asm volatile(
                "                   \n\
                1:                  \n\
                st.h   [%0+]2,%2    \n\
                loop   %1,1b        \n\
                "
        : "+a"(Desti_pu16), "+a"(ct_pu16) : "d"(Pattern_i_u16): "memory");
            /*   0                1             2     */
    }

}

LOCAL_INLINE void SrvB_TC27Asm_MemFillU32_inline(uint32* Desti_pu32, uint32 Pattern_i_u32, uint32 Ni_u32)
{
    uint32* ct_pu32;

    if (Ni_u32 > 3UL)
    {
        ct_pu32  = (uint32*)((Ni_u32 / 4UL) - 1UL);

        /* fast forward copy loop */
        asm volatile(
            "                   \n\
            1:                  \n\
            st.w   [%0+]4,%2    \n\
            loop   %1,1b        \n\
            "
    : "+a"(Desti_pu32), "+a"(ct_pu32) : "d"(Pattern_i_u32): "memory");
        /*   0                1             2     */
	}
}

/*****************************************PutBIt************************************/
LOCAL_INLINE uint32 SrvB_TC27Asm_PutBit_ascet_inline(uint32 base_ip_u32,uint32 pos_ip_u32,uint32 val_ip_u32)
{
    uint32 ret_u32;
	
	asm ("	ne     %[val], %[val], 0                  \n\
			insert %[ret], %[base], %[val], %[pos], 1 \n\
		": [ret] "=d" (ret_u32) , [val] "+d" (val_ip_u32): [base] "d" (base_ip_u32), [pos] "d" (pos_ip_u32)
	  );
   /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return ret_u32;        
}

/*************************************DivMod*********************************************/
LOCAL_INLINE sint64u SrvB_TC27Asm_DivMod_S32S32_S64_inline(sint32 Xi_s32, sint32 Yi_s32)
{
        /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
           adds an extra "mov" command for the return value from the assembler code. */
        sint64u temp; /* quotient and remainder */
        sint32 temp_s32;
        sint32 sgn_s32;

        asm volatile("  jz       %[Y_s32],2f                 # check if divisor is zero                 \n\
                        jeq      %[Y_s32],-1,3f              # check special case: divisor = -1         \n\
                        cls      %[temp_s32],%[X_s32]        # check if ...                             \n\
                        mov      %[sgn_s32],23               # ...                                      \n\
                        jlt.u    %[temp_s32],%[sgn_s32],1f   # ... 8 bit division fits                  \n\
                                                                                                        \n\
                        dvinit.b %A0,%[X_s32],%[Y_s32]       # init 8 bit division                      \n\
                        j 6f                                 #                                          \n\
                  1:                                                                                    \n\
                        jlt.u    %[temp_s32],15,4f           # ... 16 bit division fits                 \n\
                        dvinit.h %A0,%[X_s32],%[Y_s32]       # init 16 bit division                     \n\
                        j 5f                                 #                                          \n\
                  2:                                         # division by zero handling:               \n\
                        jnz      %[X_s32],25f                # check dividend is also zero              \n\
                        mov      %L0,1                       #  0/0=1                                   \n\
                        mov      %H0,0                       #  remainder = 0                           \n\
                        j        8f                          #  exit                                    \n\
                  25:   extr     %L0,%[X_s32],31,1           # look for the sign                        \n\
                        movh     %H0, 0x8000                 #  prepare limitation                      \n\
                        caddn    %L0, %L0, %H0, -1           #  MAXSINT32/MINSINT32                     \n\
                        j        35f                         #  exit                                    \n\
                  3:                                         # special case handling:                   \n\
                        muls     %L0,%[X_s32], -1            #  saturated multiplication                \n\
                  35:   mov      %H0, 0                      #  calculate remainder                     \n\
                        j        8f                          #  exit                                    \n\
                  4:                                                                                    \n\
                        dvinit   %A0,%[X_s32],%[Y_s32]       # init 32 bit division                     \n\
                        dvstep   %A0,%A0,%[Y_s32]            # 32 bit division                          \n\
                        dvstep   %A0,%A0,%[Y_s32]                                                       \n\
                  5:    dvstep   %A0,%A0,%[Y_s32]            # 16 bit division                          \n\
                  6:    dvstep   %A0,%A0,%[Y_s32]            # 8 bit division                           \n\
                  7:    dvadj    %A0,%A0,%[Y_s32]                                                       \n\
                  8:                                                                                    \n\
                      ": "=&d"(temp.s64), [temp_s32] "=&d"(temp_s32), [sgn_s32] "=&d"(sgn_s32)
                       : [X_s32] "d"(Xi_s32), [Y_s32] "d"(Yi_s32) );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return(temp);    
        

}

LOCAL_INLINE uint64u SrvB_TC27Asm_DivMod_U32U32_U64_inline(uint32 Xi_u32, uint32 Yi_u32)
{
        /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
           adds an extra "mov" command for the return value from the assembler code. */
        uint64u temp; /* quotient and remainder */
        uint32 temp_u32;
        uint32 sgn_u32;

        asm volatile("  jz       %[Y_u32],2f                 # check if divisor is zero                 \n\
                        clz      %[temp_u32],%[X_u32]        # check if ...                             \n\
                        mov      %[sgn_u32],24               # ...                                      \n\
                        jlt.u    %[temp_u32],%[sgn_u32],1f   # ... 8 bit division fits                  \n\
                                                                                                        \n\
                        dvinit.bu %A0,%[X_u32],%[Y_u32]      # init 8 bit division                      \n\
                        j 7f                                 #                                          \n\
                    1:                                                                                  \n\
                        mov      %[sgn_u32],16               # ...                                      \n\
                        jlt.u    %[temp_u32],%[sgn_u32],4f   # ... 16 bit division fits                 \n\
                        dvinit.hu %A0,%[X_u32],%[Y_u32]      # init 16 bit division                     \n\
                        j 6f                                 #                                          \n\
                    2:                                       # division by zero handling:               \n\
                        jnz      %[X_u32],25f                # check dividend is also zero              \n\
                        mov      %L0,1                       #  0/0=1                                   \n\
                        j        35f                          #  exit                                   \n\
                   25:                                                                                  \n\
                        movh     %L0, 0x0000                 #  prepare limitation                      \n\
                        not      %L0                         #  MAXSINT32/MINSINT32                     \n\
                   35:  mov      %H0, 0                      #  remainder = 0                           \n\
                        j        8f                          #  exit                                    \n\
                    4:  dvinit.u %A0, %[X_u32], %[Y_u32]     # init 32 bit division                     \n\
                        dvstep.u %A0, %A0, %[Y_u32]                                                     \n\
                        dvstep.u %A0, %A0, %[Y_u32]                                                     \n\
                    6:  dvstep.u %A0, %A0, %[Y_u32]          # 16 bit division                          \n\
                    7:  dvstep.u %A0, %A0, %[Y_u32]          # 8 bit division                           \n\
                    8:                                                                                  \n\
                        "
                      : "=&d"(temp.u64), [temp_u32] "=&d"(temp_u32), [sgn_u32] "=&d"(sgn_u32)
                      : [X_u32]"d"(Xi_u32), [Y_u32]"d"(Yi_u32) );

       /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return(temp);    
        
}

/*************************************Div******************************************************/
LOCAL_INLINE uint32 SrvB_TC27Asm_Div_U64U32_U32_inline(uint64 Xi_u64, uint32 Yi_u32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    uint64u temp_u64_un;

    /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
    temp_u64_un.u64 = Xi_u64;

    asm volatile (
        "     jz        %[Y_u32],20f                        #jump for saturation if Y==0                           \n\
              jlt.u     %H[X_u64], %[Y_u32], 30f            #jump for calculation if result will be <= MAXUINT32   \n\
          20: mov       %L[X_u64], -1                       #saturation                                            \n\
              j         50f                                                                                        \n\
          30: jz.t      %[Y_u32],31,40f                     #jump for standard calculation when divisor < MAXSINT32\n\
              sh        %[Y_u32], -1                        #divide divisor                                        \n\
              dextr     %L[X_u64], %H[X_u64], %L[X_u64], 31 #divide dividends low bytes                            \n\
              sh        %H[X_u64], -1                       #divide dividends high bytes                           \n\
          40: dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]      #unsigned 32 bit division                              \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
          50: " : [X_u64] "+d"(temp_u64_un.u64), [Y_u32] "+d"(Yi_u32));

        /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return(temp_u64_un.u64s.l);  

}


LOCAL_INLINE sint32 SrvB_TC27Asm_Div_U64S32_S32_inline(uint64 Xi_u64, sint32 Yi_s32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
     adds an extra "mov" command for the return value from the assembler code. */
    uint64u temp_u64_un;
    uint32  sign_u32;
    uint32  Y_u32;

     /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
    temp_u64_un.u64 = Xi_u64;

        asm volatile ("\n\
              sh       %[sign], %[Y_s32],-31                  #check sign of result                         \n\
              abs      %[Y_u32], %[Y_s32]                     #calculate abs(Y_s32)                         \n\
                                                              #look for saturation                          \n\
              jz        %[Y_u32], 20f                         #jump for saturation if Y==0                  \n\
              jlt.u     %[Y_u32], %H[X_u64], 20f              #jump for saturation if result > MAXUINT32    \n\
                                                              #respect TRICORE errata: overflow in dvstep.u \n\
              jz.t      %[Y_u32],31,30f                       #if MSB(divisor) == 0 => standard calculation \n\
              sh        %[Y_u32], -1                          #divide divisor                               \n\
              dextr     %L[X_u64], %H[X_u64], %L[X_u64], 31   #divide dividends low bytes                   \n\
              sh        %H[X_u64], -1                         #divide dividends high bytes                  \n\
          30: dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]        #unsigned 32 bit division                     \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                      \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                      \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                      \n\
              jnz.t     %L[X_u64],31, 20f                     #saturation to sint32 bit range               \n\
              jz        %[sign], 50f                          #positive result is ok => end                 \n\
              muls      %L[X_u64],%L[X_u64],-1                #negative result is expected                  \n\
              j         50f                                   # => end                                      \n\
          20: movh      %L[X_u64], 0x8000                     #saturation to MINSINT32                      \n\
              caddn     %L[X_u64],%[sign],%L[X_u64], -1       #conditioned saturation to MAXSINT32          \n\
          50: " : [Y_u32] "=&d"(Y_u32), [sign] "=&d"(sign_u32) , [X_u64] "+d"(temp_u64_un.u64)
                : [Y_s32] "d"(Yi_s32) );

        /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
        return((sint32)(temp_u64_un.u64s.l)); 

}

LOCAL_INLINE uint32 SrvB_TC27Asm_Div_U64S32_U32_inline(uint64 Xi_u64, sint32 Yi_s32)
{
        /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
           adds an extra "mov" command for the return value from the assembler code. */
        uint64u temp_u64_un;

        /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
        temp_u64_un.u64 = Xi_u64;


        asm volatile ("\n\
              jz.t      %[Y_s32], 31, 10f                     # Y_s32 is positive, regular calculation       \n\
              movh      %L[X_u64], 0                          # else  saturation to zero                     \n\
              j         50f                                   # jump to the end                              \n\
          10: jz        %[Y_s32], 20f                         # jump for saturation when Y==0                \n\
              jge.u     %H[X_u64], %[Y_s32], 20f              # jump for saturation if result > MAXUINT32    \n\
                                                              # avoid overflow in dvstep instruction         \n\
              jz.t      %[Y_s32],31,30f                       # if MSB(divisor) == 0 => standard calculation \n\
              sh        %[Y_s32], -1                          # divide divisor                               \n\
              dextr     %L[X_u64], %H[X_u64], %L[X_u64], 31   # divide dividends low bytes                   \n\
              sh        %H[X_u64], -1                         # divide dividends high bytes                  \n\
          30: dvstep.u  %A[X_u64], %A[X_u64], %[Y_s32]        # unsigned 32 bit division                     \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_s32]                                                       \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_s32]                                                       \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_s32]                                                       \n\
              j         50f                                   # => end                                       \n\
          20: mov       %L[X_u64], -1                         # saturation to MAXUINT32                      \n\
          50: ":[X_u64] "+d"(temp_u64_un.u64), [Y_s32] "+d"(Yi_s32) );

        /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
        return(temp_u64_un.u64s.l);
}

LOCAL_INLINE sint32 SrvB_TC27Asm_Div_U64U32_S32_inline(uint64 Xi_u64, uint32 Yi_u32)
{
        /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
           adds an extra "mov" command for the return value from the assembler code. */
        uint64u temp_u64_un;

        /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
        temp_u64_un.u64 = Xi_u64;

        asm volatile (
        "     jz        %[Y_u32], 30f                       #jump for saturation if Y==0                           \n\
              jge.u     %H[X_u64], %[Y_u32], 30f            #jump for saturation if result will be > MAXUINT32     \n\
              jz.t      %[Y_u32],31,40f                     #jump for standard calculation when divisor < MAXSINT32\n\
              sh        %[Y_u32], -1                        #divide divisor                                        \n\
              dextr     %L[X_u64], %H[X_u64], %L[X_u64], 31 #divide dividends low bytes                            \n\
              sh        %H[X_u64], -1                       #divide dividends high bytes                           \n\
          40: dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]      #unsigned 32 bit division                              \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
              dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
              jz.t      %L[X_u64], 31, 50f                  #avoid overflow in result                              \n\
          30: movh      %L[X_u64], 0x8000                   # saturation                                           \n\
              addi      %L[X_u64], %L[X_u64], -1            # MAXSINT32                                            \n\
          50: ":[X_u64] "+d"(temp_u64_un.u64), [Y_u32] "+d"(Yi_u32) );

        /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
        return((sint32) temp_u64_un.u64s.l);  
}

LOCAL_INLINE sint32 SrvB_TC27Asm_Div_S64S32_S32_inline(sint64 Xi_s64, sint32 Yi_s32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
           adds an extra "mov" command for the return value from the assembler code. */
        sint64u temp_s64_un;
        uint32  sign;

        /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
        temp_s64_un.s64 = Xi_s64;

        asm volatile (
        "     xor       %[sign], %H[X_s64], %[Y_s32]        #define sign of the result                                \n\
              jz        %[Y_s32],45f                        #jump for saturation if Y==0                              \n\
              jz.t     %[Y_s32], 31, 5f                     #neg. sign of Y_s32 => change signs, otherwise jump to 5  \n\
              not       %[Y_s32]                            # sign change of Y_s32                                    \n\
              addi      %[Y_s32], %[Y_s32], 1               #                                                         \n\
          5:  jz.t     %H[X_s64], 31, 10f                   #neg. sign of X_s64 => change signs, otherwise jump to 10 \n\
              not       %H[X_s64]                           # sign change of X_s64                                    \n\
              not       %L[X_s64]                           #                                                         \n\
              addx      %L[X_s64], %L[X_s64], 1             #addition where overflow set carry bit in psw             \n\
              addc      %H[X_s64], %H[X_s64], 0             #add the carry bit from the step before                   \n\
          10: jge.u     %H[X_s64], %[Y_s32], 45f            #jump for saturation if result will be >= MAXUINT32       \n\
          30: jz.t      %[Y_s32],31,40f                     #jump for standard calculation when divisor < MAXSINT32   \n\
              sh        %[Y_s32], -1                        #divide divisor                                           \n\
              dextr     %L[X_s64], %H[X_s64], %L[X_s64], 31 #divide dividends low bytes                               \n\
              sh        %H[X_s64], -1                       #divide dividends high bytes                              \n\
          40: dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]      #unsigned 32 bit division                                 \n\
              dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                                \n\
              dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                                \n\
              dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                                \n\
              jnz.t      %L[X_s64], 31, 45f                 #avoid overflow in result, signed saturation              \n\
              jz.t       %[sign], 31, 50f                   #negative result expected, otherwise jump                 \n\
              muls      %L[X_s64], %L[X_s64], -1            #negative result                                          \n\
              j         50f                                                                                           \n\
          45: movh      %L[X_s64], 0x8000                   # MINSINT32                                               \n\
              jnz.t     %[sign], 31, 50f                    #neg. sign => change signs                                \n\
              addi      %L[X_s64], %L[X_s64], -1            # MAXSINT32                                               \n\
          50: " : [sign] "=&d"(sign), [X_s64] "+d"(temp_s64_un.s64), [Y_s32] "+d"(Yi_s32) );

        /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
        return((sint32)temp_s64_un.s64s.l); 
}

/********************************* Abslimit implementation *********************************************/
LOCAL_INLINE sint32 SrvB_TC27Asm_AbsLimit_inline(sint32 x_s32, sint32 limit_s32)
{
    sint32 Result_s32 ;

    sint32 TempMax_s32;

    asm volatile(" abss  %[Result_s32], %[x_s32]                            \n\
                   max   %[TempMax_s32],%[limit_s32], 0                       \n\
                   min   %[Result_s32], %[Result_s32], %[TempMax_s32]   \n\
                 ": [Result_s32] "=&d" (Result_s32), [TempMax_s32] "=&d" (TempMax_s32)
                  : [x_s32] "d"(x_s32), [limit_s32] "d"(limit_s32) );
    /* MISRA RULE 30 VIOLATION: the variable is writen in the asm statement */
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
	return(Result_s32);

}

#endif /* SRVB_TC27_ASM_INL_H_ */
