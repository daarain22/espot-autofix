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
 * SrvF_IpoMapGroup_S16S16_R32
 *
 * \brief Interpolation of an real32 map with inputs from distribution search.
 *
 * Interpolation of a map with input
 * from previous search of index and ratio of two given distributions.
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_S16S16_R32
 *
 * Restrictions:
 *   - SrvX_SearchDistr_S8,SrvX_SearchDistr_S16,SrvX_SearchDistr_U8,SrvX_SearchDistr_U16 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Null is not allowed for number of samples . Behaviour is not specified.
 *
 * Dependencies:
 *   - Calls function SrvF_IpoCurveGroup_S16_R32
 *
 * Resources:
 *   -
 *
 * \param   const SrvX_SearchResultU16_t* const SResX_cpcst     Pointer to structure with searchresult of x-axis
 * \param   const SrvX_SearchResultU16_t* const SResY_cpcst     Pointer to structure with searchresult of y-axis
 * \param   sint16                              N_s16           Number of y-axis samples
 * \param   const real32*                       Val_pcr32       Pointer to values of map
 * \return  real32                                              Result of interpolation
 * 
 ***********************************************************************************************************************
 */
real32 SrvF_IpoMapGroup_S16S16_R32(const SrvX_SearchResultU16_t* const SResX_cpcst,
                            const SrvX_SearchResultU16_t* const SResY_cpcst,
                            sint16 N_s16, const real32 *Val_pcr32)
{
	SrvX_SearchResultU16_t SResX_st = {0,0};
	SrvX_SearchResultU16_t SResY_st = {0,0};
    real32 TmpVal_r32[2];
    SrvX_SearchResultU16_t TmpSres_st = {0,0};
	
	/* 32bit copy action of 32bit aligned structure is required for data consistency */
    SrvX_Copy_U32_inline((void*)&SResX_st, (const void*)SResX_cpcst);
    SrvX_Copy_U32_inline((void*)&SResY_st, (const void*)SResY_cpcst);

    /* first fetch 2 virtual points on one X between two Y */
    TmpVal_r32[0] = SrvF_IpoCurveGroup_S16_R32(&SResY_st, &Val_pcr32[ ((sint32)SResX_st.Index_u16    * N_s16)]);
    TmpVal_r32[1] = SrvF_IpoCurveGroup_S16_R32(&SResY_st, &Val_pcr32[(((sint32)SResX_st.Index_u16 + 1u) * N_s16)]);

    /* correct X-index because we only interpolate between 2 points in last step */
    TmpSres_st.Ratio_u16 = SResX_st.Ratio_u16;

    /* interpolate between the 2 virtual points and return result */
    return  (  SrvF_IpoCurveGroup_S16_R32(&TmpSres_st, &TmpVal_r32[0])  );

}



