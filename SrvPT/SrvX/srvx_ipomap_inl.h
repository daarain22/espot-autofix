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


#ifndef _SRVX_IPOMAP_INL_H
#define _SRVX_IPOMAP_INL_H

/*
 ***********************************************************************************************************************
 *
 * INTERPOLATION MAP GROUP
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE sint16 SrvX_IpoMapGroupS8_S16_inline(const SrvX_SearchResultU16_t* const SResX_cpcst,
                                                         const SrvX_SearchResultU16_t* const SResY_cpcst,
                                                         uint16 N_u16, const sint8 *Val_pcs8)
{
    SrvX_SearchResultU16_t SResX_st = {0,0};
	SrvX_SearchResultU16_t SResY_st = {0,0};
    sint16 TmpVal_s16[2];
    SrvX_SearchResultU16_t TmpSRes_st = {0,0};

	/* 32bit copy action of 32bit aligned structure is required for data consistency */
    SrvX_Copy_U32_inline((void*)&SResX_st, (const void*)SResX_cpcst);
    SrvX_Copy_U32_inline((void*)&SResY_st, (const void*)SResY_cpcst);
    
    /* first fetch 2 virtual points on one X between two Y */
	TmpVal_s16[0] = SrvX_IpoCurveGroupS8_S16(&SResY_st, &Val_pcs8[ (SResX_st.Index_u16 * N_u16)]);
	TmpVal_s16[1] = SrvX_IpoCurveGroupS8_S16(&SResY_st, &Val_pcs8[((SResX_st.Index_u16 + 1UL) * N_u16)]);

	/* fill up auxillary search result */
	TmpSRes_st.Ratio_u16 = SResX_st.Ratio_u16;

	/* interpolate between the 2 virtual points and return result */
	return  (  SrvX_IpoCurveGroup_S16(&TmpSRes_st, &TmpVal_s16[0])  );
}

LOCAL_INLINE sint32 SrvX_IpoMapGroup_S32_inline(const SrvX_SearchResultU32_t* const SResX_cpcst,
                                                           const SrvX_SearchResultU32_t* const SResY_cpcst,
                                                           uint16 N_u16, const sint32 *Val_pcs32)
{
    SrvX_SearchResultU32_U TmpX_u;
    SrvX_SearchResultU32_U TmpY_u;
	
	sint32 TmpVal_s32[2];
    SrvX_SearchResultU32_t TmpSRes_st = { 0, 0 };
	
	#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
	{
        SrvX_Load_JDP_64bitdata_U64_inline((const uint64*)(const void*)(SResX_cpcst),&TmpX_u.Temp_u64);
        SrvX_Load_JDP_64bitdata_U64_inline((const uint64*)(const void*)(SResY_cpcst),&TmpY_u.Temp_u64);
	}
	#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) 
	{
		SrvX_Load_IFX_64bitdata_U64_inline((const uint64*)(const void*)(SResX_cpcst),&TmpX_u.Temp_u64);
		SrvX_Load_IFX_64bitdata_U64_inline((const uint64*)(const void*)(SResY_cpcst),&TmpY_u.Temp_u64);
	}	
	#endif
	
	/* first fetch 2 virtual points on one X between two Y */
	TmpVal_s32[0] = SrvX_IpoCurveGroup_S32(&TmpY_u.SRes_U32_t, &Val_pcs32[ (TmpX_u.SRes_U32_t.Index_u32 * N_u16)]);
	TmpVal_s32[1] = SrvX_IpoCurveGroup_S32(&TmpY_u.SRes_U32_t, &Val_pcs32[((TmpX_u.SRes_U32_t.Index_u32 + 1UL) * N_u16)]);

	/* fill up auxillary search result */
	TmpSRes_st.Ratio_u32 = TmpX_u.SRes_U32_t.Ratio_u32;

	/* interpolate between the 2 virtual points and return result */
	return (SrvX_IpoCurveGroup_S32(&TmpSRes_st, &TmpVal_s32[0]));
}

/* _SRVX_IPOMAP_INL_H */
#endif

