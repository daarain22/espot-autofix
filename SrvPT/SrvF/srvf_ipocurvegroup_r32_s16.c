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

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "common.h"
#include "srvf_inf.h"


/**
 ***********************************************************************************************************************
 * SrvF_IpoCurveGroup_R32_S16
 *
 * \brief Interpolation of an sint16 curve with input from distribution search.
 *
 * Interpolation of a curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for groups of curves.
 *
 * Record-Layout: RB_CurveGroup_R32_S16
 *
 * Restrictions:
 *   - Only SrvF_SearchDistr_R32 is allowed to get a vaild searchresult
 *     which is passed to this function. Do not fill up the search result manually.
 *
 * Dependencies:
 *   - Uses structure SrvF_SearchResultR32_t
 *
 * Resources:
 *   -
 *
 * \param   const SrvF_SearchResultR32_t* const SRes_cpcst      Pointer to structure with searchresult
 * \param   const sint16*                       Val_pcs16       Pointer to array with curve data
 * \return  sint16                                              Result of interpolation
 *
 ***********************************************************************************************************************
 */
sint16 SrvF_IpoCurveGroup_R32_S16(const SrvF_SearchResultR32_t* const SRes_cpcst, const sint16 *Val_pcs16)
{
    uint32 Ratio_bit_pattern_u32;
	SrvF_SearchDistrR32_U Tmp_u;
    real32 result_r32;

	#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
	{
        SrvX_Load_JDP_64bitdata_U64_inline((const uint64*)(const void*)(SRes_cpcst),&(Tmp_u.Var_u64));
	}
	#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
	{
		SrvX_Load_IFX_64bitdata_U64_inline((const uint64*)(const void*)(SRes_cpcst),&(Tmp_u.Var_u64));
	}
	#endif

    result_r32 = (SrvF_IntegertoReal_S16_R32_inline(Val_pcs16[Tmp_u.SRes_R32_t.Index_u32]));

     Ratio_bit_pattern_u32 = SrvF_FloatBitPatternExtract_U32_inline(Tmp_u.SRes_R32_t.Ratio_r32);
    /* check if we have to calculate the interpolation */
    if(Ratio_bit_pattern_u32 != 0UL)
    {
        result_r32 += ((SrvF_IntegertoReal_S32_R32_inline((sint32)(Val_pcs16[Tmp_u.SRes_R32_t.Index_u32 + 1UL]) - (sint32)(Val_pcs16[Tmp_u.SRes_R32_t.Index_u32]))) * (Tmp_u.SRes_R32_t.Ratio_r32));
    }

    return (SrvF_RealToInteger_R32_S16(result_r32));
}

