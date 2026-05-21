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

#include "common.h"
#include "srvx_inf.h"


/**
 ***********************************************************************************************************************
 * SrvX_IpoMapGroup_S32
 *
 * \brief Interpolation of an sint16 map with inputs from distribution search.
 *
 * Interpolation of an sint32 map with input
 * from previous search of index and ratio of two given distributions.
 * The searchresult is not modified by this function.
 *
 * Record-Layout: RB_MapGroup_S16
 *
 * Restrictions:
 *   - Only the SrvX_SearchDistr_S8/U8/S16/U16/S32/U32 functions are allowed to get a vaild searchresult
 *     which is passed to this function.
 *   - Negative values and Null are not allowed for number of samples N_u16. Behaviour is not specified.
 *
 * Dependencies:
 *   - Calls function SrvX_IpoCurveGroup_S16
 *
 * Resources:
 *   -
 *
 * \param       const SrvX_SearchResultU32_t* const SResX_cpcst     Pointer to searchresult in x distribution
 * \param       const SrvX_SearchResultU32_t* const SResY_cpcst     Pointer to Searchresult in y distribution
 * \param       uint16                              N_u16           Number of y samples
 * \param       const sint32*                       Val_pcs32       Pointer to values of map
 * \return      sint32                                              Interpolated value
 * 
 ***********************************************************************************************************************
 */
#if (SRVX_IPOMAPGROUP_S32_LOCATION != SRVX_LOCATION_INLINE)
sint32 SrvX_IpoMapGroup_S32(const SrvX_SearchResultU32_t* const SResX_cpcst, 
                          const SrvX_SearchResultU32_t* const SResY_cpcst, 
                          uint16 N_u16, const sint32* Val_pcs32)
{
	return  SrvX_IpoMapGroup_S32_inline(SResX_cpcst, SResY_cpcst, N_u16, Val_pcs32);
}
/* SRVX_IPOMAPGROUP_S32_LOCATION != SRVX_LOCATION_INLINE */
#endif

