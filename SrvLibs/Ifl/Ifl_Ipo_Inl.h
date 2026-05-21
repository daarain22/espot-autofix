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
 * $Namespace_:\Comp\Ifl$
 * $Class_____:H$
 * $Name______:Ifl_Ipo_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef IFL_IPO_INL_H
#define IFL_IPO_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Ifl_Prv_Interpolate_f32_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE float32 Ifl_Prv_Interpolate_f32_Inl(float32 Value1, float32 Value2, float32 Coef);
LOCAL_INLINE void Ifl_Load_JDP_64bitdata_U64_inline(const Ifl_uint64* Src_Ptr_pu64, Ifl_uint64* Res_u64);
LOCAL_INLINE void Ifl_Load_IFX_64bitdata_U64_inline(const Ifl_uint64* Src_Ptr_pu64, Ifl_uint64* Res_u64); 
LOCAL_INLINE void Ifl_Store_JDP_64bitdata_U64_inline(Ifl_uint64 Xin_u64, Ifl_uint64* Dest_Ptr_pu64) ;
LOCAL_INLINE void Ifl_Store_IFX_64bitdata_U64_inline(Ifl_uint64 Xin_u64, Ifl_uint64* Dest_Ptr_pu64) ; 
LOCAL_INLINE void Ifl_Prv_Copy64(Ifl_uint64* xDest_pu64, const Ifl_uint64* xSrc_pcu64);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
 
 /*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
/**
 **********************************************************************************************************************
 * Ifl_Prv_Copy64
 *
 * \brief 64-bit copy action.
 *
 * \param   xDest_pu64      destination address
 * \param   xSrc_pcu64      source address
 **********************************************************************************************************************
 */
LOCAL_INLINE void Ifl_Prv_Copy64(Ifl_uint64* xDest_pu64, const Ifl_uint64* xSrc_pcu64)
{
    *xDest_pu64 = *xSrc_pcu64;
}

/*
 ***********************************************************************************************************************
 *
 * Load_JDP_64bitdata_U64
 *
 ***********************************************************************************************************************
 */
 /* MR12 RULE 2.7 VIOLATION: parameters used in ASM BLOCK */
LOCAL_INLINE void Ifl_Load_JDP_64bitdata_U64_inline(const Ifl_uint64* Src_Ptr_pu64, Ifl_uint64* Res_u64)
{

    asm volatile("  lmw    %%r30,0(%[Source])     # Load the 64-bit value from source to temp register r30 and r31 \n\
                    stmw     %%r30, 0x0(%[res])   # Store the 64-bit value from register r30 and r31 to destination \n\
                    ": [res] "+b" (Res_u64) :  [Source] "b" (Src_Ptr_pu64):"r30","r31","memory"
                    );            
}

/*
 ***********************************************************************************************************************
 *
 * Load_TC27_64bitdata_U64
 *
 ***********************************************************************************************************************
 */
 /* MR12 RULE 2.7 VIOLATION: parameters used in ASM BLOCK */
LOCAL_INLINE void Ifl_Load_IFX_64bitdata_U64_inline(const Ifl_uint64* Src_Ptr_pu64, Ifl_uint64* Res_u64)
{
    Ifl_uint64 Temp_u64;
    
    asm volatile("  ld.d   %A0,[%[Source]]0   # Load the 64-bit value from source to temp register pair A0 \n\
                    st.d   [%[res]]0,%A0      # Store the 64-bit value from register pair A0 to destination  \n\
                    ":"=d" (Temp_u64),  [res] "+a" (Res_u64) ,  [Source] "+a" (Src_Ptr_pu64)::"memory"
                    );
}


/*
 ***********************************************************************************************************************
 *
 * Store_JDP_64bitdata_U64
 *
 ***********************************************************************************************************************
 */
 /* MR12 RULE 2.7 VIOLATION: parameters used in ASM BLOCK */
LOCAL_INLINE void Ifl_Store_JDP_64bitdata_U64_inline(Ifl_uint64 Xin_u64, Ifl_uint64* Dest_Ptr_pu64) 
{
    asm volatile("  or 30 , %H[Source] , %H[Source] # Load the higher 32 bits of source to r30 \n\
                    or 31 , %L[Source] , %L[Source] # Load the lower 32 bits of source to r31 \n\
                    stmw 30 , 0x0(%[res])           # Store the 64-bit value from register pair r30 and r31 to destination  \n\
                    "::[res] "b" (Dest_Ptr_pu64) ,[Source] "b" (Xin_u64) :"r30","r31","memory"
                    );
}

/*
 ***********************************************************************************************************************
 *
 * Store_TC27_64bitdata_U64
 *
 ***********************************************************************************************************************
 */
 /* MR12 RULE 2.7 VIOLATION: parameters used in ASM BLOCK */
LOCAL_INLINE void Ifl_Store_IFX_64bitdata_U64_inline(Ifl_uint64 Xin_u64, Ifl_uint64* Dest_Ptr_pu64) 
{
    asm volatile("  st.d [%[Dest]+]0 , %A[Source]   # Store the 64-bit value from Source to destination  \n\
                    ": [Dest] "+a" (Dest_Ptr_pu64) : [Source] "d" (Xin_u64):"memory"
                    );
}

/**
 ***********************************************************************************************************************
 * Ifl_Interpolate_f32
 *
 * \brief Single point interpolation.
 *
 * Single point interpolation with two input values and one coefficient value.
 * Returns the result of the linear interpolation (Result), determined according to the following equation:
 * Result = Value1 + (Coef * (Value2 - Value1))
 *
 * \param   float32 Value1     First value to be used in the interpolation
 * \param   float32 Value2     Second value to be used in the interpolation
 * \return  float32 Coef       Interpolation coefficient
 ***********************************************************************************************************************
 */
LOCAL_INLINE float32 Ifl_Prv_Interpolate_f32_Inl(float32 Value1, float32 Value2, float32 Coef)
{
    return (Value1 + (Coef * (Value2 - Value1)));
}


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   updated the fix for Err4773 
 *   
 * 
 * AR40.9.1.1; 0     30.06.2015 NDI1COB
 *   To provide atomicity while accessing global structures
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Floating Point Interpolation Routines Library
 * 
 * AR40.2.0.0; 0     09.08.2011 VKA2FE
 *   Floating Point Interpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Ifl_Ipo_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* IFL_IPO_INL_H */
#endif
