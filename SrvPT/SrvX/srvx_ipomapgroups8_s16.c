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
 * SrvX_IpoMapGroupS8_S16
 *
 * \brief Interpolation of an sint8 map with inputs from distribution search. sint8 map values are scaled by 2^8 internally
 * before interpolation calculation. 16 bit result is returned.
 *
 * Interpolation of an sint8 map with input
 * from previous search of index and ratio of two given distributions.
 * The searchresult is not modified by this function.
 *
 *
 * \param       const SrvX_SearchResultU16_t* const SResX_cpcst     Pointer to searchresult in x distribution
 * \param       const SrvX_SearchResultU16_t* const SResY_cpcst     Pointer to Searchresult in y distribution
 * \param       uint16                              N_u16           Number of y samples
 * \param       const sint8*                        Val_pcs8       Pointer to values of map
 * \return      sint16                                              Interpolated value
 *
 ***********************************************************************************************************************
 */
#if (SRVX_IPOMAPGROUPS8_S16_LOCATION != SRVX_LOCATION_INLINE)
sint16 SrvX_IpoMapGroupS8_S16(const SrvX_SearchResultU16_t* const SResX_cpcst,
                                                         const SrvX_SearchResultU16_t* const SResY_cpcst,
                                                         uint16 N_u16, const sint8 *Val_pcs8)
{
    return  SrvX_IpoMapGroupS8_S16_inline(SResX_cpcst, SResY_cpcst, N_u16, Val_pcs8);
}
/* SRVX_IPOMAPGROUPS8_S16_LOCATION != SRVX_LOCATION_INLINE */
#endif

