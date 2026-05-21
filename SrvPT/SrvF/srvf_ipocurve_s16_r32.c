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
 * SrvF_IpoCurve_S16_R32
 *
 * \brief Interpolation of a real32 curve with a sint16 distrubution at a given position.
 *
 * Interpolates linear between two samples of a curve with distribution X and values Val at position Xin.
 * The input Xin and the number of samples must be given as value variable.
 * The distribution X and the values Val must be given as pointer variable.
 * If the input Xin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single curve.
 *
 * Calculation:
 *   Result = Val[0] + ((Val[1]-Val[0]) * (Xin-X[0])) / (X[1]-X[0]))        if: X[min] <= Xin <= X[max]
 *   Result = Val[0]                                                        if: Xin <= X[min]
 *   Result = Val[1]                                                        if: Xin >= X[max]
 *
 *   Legend:
 *   X[0]:   position before Xin (setpoint)     Xin:    input position
 *   X[1]:   position after Xin                 X[min]: first position
 *   Val[0]: value at X[0]                      X[max]: last position
 *   Val[1]: value at X[1]
 *
 * Record-Layout: RB_Curve_S16_R32
 *
 * Restrictions:
 *   - The minimum allowed value of N_s16 is 1. The maximum allowed value of N_s16 is 32767.
 *
 * Dependencies:
 *   - Calls function SrvF_SearchDistr_S16_R32
 *   - Calls function SrvF_IpoCurveGroup_R32
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 6 bytes * N_s16
 *     e.g. if N_u32=10 then a minimum of 62 bytes are used
 *
 * \param       sint16             Xin_s16     Input to distribution
 * \param       sint16             N_s16          Number of samples
 * \param       const sint16 *    X_pcs16        Pointer to array with distribution
 * \param       const real32 *    Val_pcr32    Pointer to array with values
 * \return      real32                      Interpolated value
 *
 ***********************************************************************************************************************
 */
real32 SrvF_IpoCurve_S16_R32(sint16 Xin_s16, sint16 N_s16, const sint16* X_pcs16, const real32* Val_pcr32)
{
    SrvF_SearchResultR32_t SRes_st = {0UL,0.0F};
    SrvF_SearchDistr_S16_R32(&SRes_st, Xin_s16, (uint32)N_s16, X_pcs16);

    return SrvF_IpoCurveGroup_R32(&SRes_st, Val_pcr32);
}

