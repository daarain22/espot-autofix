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


#ifndef _SRVX_IPOCURVE_INL_H
#define _SRVX_IPOCURVE_INL_H

/*
 ***********************************************************************************************************************
 *
 * Load_JDP_64bitdata_U64
 *
 ***********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_Load_JDP_64bitdata_U64_inline(const uint64* Src_pu64, uint64* Res_pu64) 
{
    asm volatile("  e_lmw    %%r30,0(%1)  \n\
                    stmw     %%r30, 0x0(%[res])   \n\
                    ": [res] "+b" (Res_pu64) :  [Source] "b" (Src_pu64):"r30","r31","memory"
                    );
}

/*
 ***********************************************************************************************************************
 *
 * Load_TC27_64bitdata_U64
 *
 ***********************************************************************************************************************
 */
 
LOCAL_INLINE void SrvX_Load_IFX_64bitdata_U64_inline(const uint64* Src_pu64, uint64* Res_pu64) 
{
    uint64 Temp_u64;
    asm volatile("  ld.d   %A0 ,[%2+]0   \n\
                    st.d   [%1+]0,%A0    \n\
                    ": "=d" (Temp_u64), [ res] "+a" (Res_pu64) :[Source] "a" (Src_pu64):"memory"
                    );
}

/*
 ***********************************************************************************************************************
 *
 * Store_JDP_64bitdata_U64
 *
 ***********************************************************************************************************************
 */
 
LOCAL_INLINE void SrvX_Store_JDP_64bitdata_U64_inline(uint64 Xin_u64, uint64* Dest_pu64) 
{
    asm volatile("  or 30 , %H[Source] , %H[Source] \n\
					or 31 , %L[Source] , %L[Source] \n\
					stmw 30 , 0x0(%[res])  \n\
                    ": :[res] "b" (Dest_pu64), [Source] "b" (Xin_u64):"r30","r31","memory"
                    );
}

/*
 ***********************************************************************************************************************
 *
 * Store_TC27_64bitdata_U64
 *
 ***********************************************************************************************************************
 */
 
LOCAL_INLINE void SrvX_Store_TC27_64bitdata_U64_inline(uint64 Xin_u64, uint64* Dest_pu64) 
{
    asm volatile("  st.d [%0+]0 , %A[Source]   \n\
                    ": "+a" (Dest_pu64) : [Source] "d" (Xin_u64):"memory"
                    /*        0                            1               */
                    );
}

/**
 **********************************************************************************************************************
 * SrvX_Copy_U32
 *
 * \brief 32bit copy action.
 *
 * \param   xDest_pu32      destination address
 * \param   xSrc_pcu32      source address
 **********************************************************************************************************************
 */
LOCAL_INLINE void SrvX_Copy_U32_inline(uint32* xDest_pu32, const uint32* xSrc_pcu32)
{
    *xDest_pu32 = *xSrc_pcu32;
}


/*
 ***********************************************************************************************************************
 *
 * INTERPOLATION CURVE GROUP
 *
 ***********************************************************************************************************************
 */

 /* 
 The service is designed to accept maximum of 16-bit inputs but 32-bit variables are used to contain the
 overflow that can occur during the process of computation
 */
LOCAL_INLINE sint32 SrvX_IpoCalc16_S32_inline(sint32 V0_s32, sint32 V1_s32, sint32 Ratio_s32)
{
    /* MISRA RULE 37 VIOLATION: right shift by N on signed is always deterministic for 32-N Bit context results */
    return (V0_s32 + (((V1_s32-V0_s32) * ((V0_s32<V1_s32)?(++Ratio_s32):(Ratio_s32))) >> 16U));
}


  /* The function recevies sint32 inputs and operates with maximum of uint64 variable */
LOCAL_INLINE sint32 SrvX_IpoCalc_S32_S32_inline(sint32 V0_s32, sint32 V1_s32, sint32 Ratio_s32)
{
    /*
    The values V0 and V1 have to be typecased to sint64 as there is a possiblility of overflow/underflow 
    that can occur as a result of subtraction. 
    V0 in addition is typecased to sint64 as there is a possibility of result greater than MAXSINT32 or 
    lesser than MINSINT32 from the Mul and scale down
    */    
    /* MISRA RULE 12.13 VIOLATION: -- operator is only used in combination with an array. Needed for fast code */
        
    return (sint32)((sint64)V0_s32 + ((((sint64)V1_s32 - (sint64)V0_s32) * 
                                (sint64)((V0_s32<V1_s32)?(++Ratio_s32):(Ratio_s32))) >> 31U));
}

LOCAL_INLINE sint16 SrvX_IpoCurveGroupS8_S16_inline(const SrvX_SearchResultU16_t* const SRes_cpcst,
                                                           const sint8 *Val_pcs8)
{
    SrvX_SearchResultU16_t SRes_st = {0,0};
    uint32   index_u32;
    sint32   Ratio_s32;
    sint16   Val_s16;
    sint16   Val2_s16;
    
    SrvX_Copy_U32_inline((void*)&SRes_st, (const void*)SRes_cpcst);
    index_u32   = (uint32)SRes_st.Index_u16;
    Ratio_s32 = (sint32)SRes_st.Ratio_u16;
    Val_s16  = ((sint16)(Val_pcs8[index_u32])) << 8U;
    Val2_s16 = ((sint16)(Val_pcs8[index_u32 + 1U])) << 8U;

    /* check if calculation is needed and avoid access violation */
    if(Ratio_s32 != 0)
    {
        Val_s16 = (sint16)SrvX_IpoCalc16_S32_inline((sint32)Val_s16, (sint32)Val2_s16, Ratio_s32);
    }

    return Val_s16;
}

LOCAL_INLINE sint32 SrvX_IpoCurveGroup_S32_inline(const SrvX_SearchResultU32_t* const SRes_cpcst,
                                                             const sint32 *Val_pcs32)
{
	
	SrvX_SearchResultU32_U Tmp_u;
    sint32 index_s32;
    sint32 Ratio_s32;
    sint32 Val_s32;
    
	
	#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
	{
        SrvX_Load_JDP_64bitdata_U64_inline((const uint64*)(const void*)(SRes_cpcst),&Tmp_u.Temp_u64);
    }
	#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) 
	{
		SrvX_Load_IFX_64bitdata_U64_inline((const uint64*)(const void*)(SRes_cpcst),&Tmp_u.Temp_u64);
	}	
	#endif
	
	index_s32 = (sint32)Tmp_u.SRes_U32_t.Index_u32;
    Ratio_s32 = (sint32)Tmp_u.SRes_U32_t.Ratio_u32;
	
    Val_s32   = Val_pcs32[index_s32];

    /* check if calculation is needed and avoid access violation */
    if(Ratio_s32 != 0)
    {
        Val_s32 = SrvX_IpoCalc_S32_S32_inline(Val_s32, Val_pcs32[index_s32 + 1], Ratio_s32);
    }

    return (Val_s32);
}




/* _SRVX_IPOCURVE_INL_H */
#endif

