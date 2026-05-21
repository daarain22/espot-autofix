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
 * SrvX_IpoCurveGroupS8_S16
 *
 * \brief Interpolation of an sint8 curve with input from distribution search. sint8 curve values are scaled by 2^8 internally
 * before interpolation calculation. 16 bit result is returned.
 *
 * Interpolation of an sint8 curve with input from previous search.
 * The search result contains index and ratio in a given distribution.
 * The searchresult is not modified by this function.
 * The searchresult can be used multiple for a groups of curves.
 *
  *
 *   -
 *
 * \param   const SrvX_SearchResultU32_t* const SRes_cpcst      Pointer to searchresult in x distribution
 * \param   const sint8 *                       Val_pcs8        Pointer to values of curve
 * \return  sint16                                              Result of interpolation, scaled by 2^8
 *
 ***********************************************************************************************************************
 */
#if (SRVX_IPOCURVEGROUPS8_S16_LOCATION != SRVX_LOCATION_INLINE)
sint16 SrvX_IpoCurveGroupS8_S16(const SrvX_SearchResultU16_t* const SRes_cpcst,const sint8 *Val_pcs8)
{
    return SrvX_IpoCurveGroupS8_S16_inline(SRes_cpcst, Val_pcs8);
}
/* SRVX_IPOCURVEGROUPS8_S16_LOCATION != SRVX_LOCATION_INLINE */
#endif

