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
 * SrvF_IpoMapGroup_R32R32_U8
 *
 * \brief Interpolation of an uint8 map with inputs from distribution search.
 *
 * Interpolation of a map with input
 * from previous search of index and ratio of two given distributions.
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_R32R32_U8
 *
 * Restrictions:
 *   - SrvX_SearchDistr_R32 and SrvX_SearchDistr_S16_R32 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples . Behaviour is not specified.
 *
 * Dependencies:
 *   - Calls function SrvF_IpoCurveGroup_R32_U8
 *
 * Resources:
 *   -
 *
 * \param   const SrvF_SearchResultR32_t* const SResX_cpcst     Pointer to structure with searchresult of x-axis
 * \param   const SrvF_SearchResultR32_t* const SResY_cpcst     Pointer to structure with searchresult of y-axis
 * \param   uint32                              N_u32           Number of y-axis samples
 * \param   const uint8*                       Val_pcu8       Pointer to values of map
 * \return  uint8                                              Result of interpolation
 * 
 ***********************************************************************************************************************
 */
uint8 SrvF_IpoMapGroup_R32R32_U8(const SrvF_SearchResultR32_t* const SResX_cpcst,
                            const SrvF_SearchResultR32_t* const SResY_cpcst,
                            uint32 N_u32, const uint8 *Val_pcu8)
{
    SrvF_SearchDistrR32_U TmpX_u;
    SrvF_SearchDistrR32_U TmpY_u;
	
	uint8 TmpVal_u8[2];
    SrvF_SearchResultR32_t TmpSres_st = { 0, 0 };

	#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
	{
        SrvX_Load_JDP_64bitdata_U64_inline((const uint64*)(const void*)(SResX_cpcst),&TmpX_u.Var_u64);
        SrvX_Load_JDP_64bitdata_U64_inline((const uint64*)(const void*)(SResY_cpcst),&TmpY_u.Var_u64);
	}
	#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) 
	{
		SrvX_Load_IFX_64bitdata_U64_inline((const uint64*)(const void*)(SResX_cpcst),&TmpX_u.Var_u64);
		SrvX_Load_IFX_64bitdata_U64_inline((const uint64*)(const void*)(SResY_cpcst),&TmpY_u.Var_u64);
	}	
	#endif
	
    /* first fetch 2 virtual points on one X between two Y */
    TmpVal_u8[0] = SrvF_IpoCurveGroup_R32_U8(&TmpY_u.SRes_R32_t, &Val_pcu8[ (TmpX_u.SRes_R32_t.Index_u32    * N_u32)]);
    TmpVal_u8[1] = SrvF_IpoCurveGroup_R32_U8(&TmpY_u.SRes_R32_t, &Val_pcu8[((TmpX_u.SRes_R32_t.Index_u32 + 1UL) * N_u32)]);

    /* correct X-index because we only interpolate between 2 points in last step */
    TmpSres_st.Ratio_r32 = TmpX_u.SRes_R32_t.Ratio_r32;

    /* interpolate between the 2 virtual points and return result */
    return  (SrvF_IpoCurveGroup_R32_U8(&TmpSres_st, &TmpVal_u8[0]));

}



