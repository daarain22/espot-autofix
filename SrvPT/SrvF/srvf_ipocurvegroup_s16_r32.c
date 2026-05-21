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
 * SrvF_IpoCurveGroup_S16_R32
 *
 * \brief Interpolation of an real32 curve with input from distribution search.
 *
 * Interpolation of a curve with input from previous search.
 * The search result contains index and ratio in a given distribution. 
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for groups of curves.
 *
 * Record-Layout: RB_CurveGroup_S16_R32
 *
 * Restrictions:
 *   - The SrvX_SearchDistr_U8,SrvX_SearchDistr_U16,SrvX_SearchDistr_S8,SrvX_SearchDistr_S16 are allowed to get a vaild searchresult
 *     which is passed to this function. Do not fill up the search result manually.
 *   - The input ratio value should be scaled by 2^16.
 *
 * Dependencies:
 *   - Uses structure SrvX_SearchResultU16_t
 *
 * Resources:
 *   -
 *
 * \param   const SrvX_SearchResultU16_t* const SRes_cpcst      Pointer to structure with searchresult
 * \param   const real32*                       Val_pcr32       Pointer to array with curve data
 * \return  real32                                              Result of interpolation
 * 
 ***********************************************************************************************************************
 */
real32 SrvF_IpoCurveGroup_S16_R32(const SrvX_SearchResultU16_t* const SRes_cpcst, const real32 *Val_pcr32)
{
	SrvX_SearchResultU16_t SRes_st = {0,0};
	real32 ratio_r32;
    real32 result_r32;
    
	/* 32bit copy action of 32bit aligned structure is required for data consistency */
    SrvX_Copy_U32_inline((void*)&SRes_st, (const void*)SRes_cpcst);
	
	result_r32 = Val_pcr32[SRes_st.Index_u16];
    
    /* check if we have to calculate the interpolation */
    if(SRes_st.Ratio_u16 != 0u)
    {
        ratio_r32 = (SrvF_IntegertoReal_U16_R32_inline(SRes_st.Ratio_u16)/ 65536.0F);
        result_r32 += (((Val_pcr32[SRes_st.Index_u16 + 1u] - Val_pcr32[SRes_st.Index_u16]) * ratio_r32));
    }

    return (result_r32);
}



