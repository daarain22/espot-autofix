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
#include "srvx_inf.h"


/**
 ***********************************************************************************************************************
 * SrvX_IpoCurveGroup_S32
 *
 * \brief Interpolation of an sint32 curve with input from distribution search.
 *
 * Interpolation of an sint32 curve with input from previous search.
 * The search result contains index and ratio in a given distribution. 
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for a groups of curves.
 *
 * Record-Layout: RlyCurve_U16
 *
 * Restrictions:
 *   - Only the SrvX_SearchDistr_S8/U8/S16/U16/S32/U32 functions are allowed to get a vaild searchresult
 *     which is passed to this function. Do not fill up the search result manually.
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result. 
 *
 * Dependencies:
 *   - Uses structure SrvX_SearchResultU32_t
 *
 * Resources:
 *   -
 *
 * \param   const SrvX_SearchResultU32_t* const SRes_cpcst      Pointer to searchresult in x distribution
 * \param   const sint32 *    		            Val_pcs32       Pointer to values of curve
 * \return  sint32                   			                Result of interpolation
 * 
 ***********************************************************************************************************************
 */
#if (SRVX_IPOCURVEGROUP_S32_LOCATION != SRVX_LOCATION_INLINE)
sint32 SrvX_IpoCurveGroup_S32(const SrvX_SearchResultU32_t* const SRes_cpcst, const sint32 *Val_pcs32)
{
    return SrvX_IpoCurveGroup_S32_inline(SRes_cpcst, Val_pcs32);
}
/* SRVX_IPOCURVEGROUP_S32_LOCATION != SRVX_LOCATION_INLINE */
#endif

