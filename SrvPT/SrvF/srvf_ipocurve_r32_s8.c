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
 * SrvF_IpoCurve_R32_S8
 *
 * \brief Interpolation of a sint8 curve with a real32 distrubution at a given position.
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
 * Record-Layout: RB_Curve_R32_S8
 *
 * Restrictions:
 *   - The minimum allowed value of N_u32 is 1. The maximum allowed value of N_u32 is 4294967295. 
 *
 * Dependencies:
 *   - Calls function SrvF_SearchDistr_R32
 *   - Calls function SrvF_IpoCurveGroup_R32_S8
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 4 bytes + 5 bytes * N_u32
 *     e.g. if N_u32=10 then a minimum of 54 bytes are used
 *
 * \param       real32             Xin_r32     Input to distribution
 * \param       uint32             N_u32          Number of samples
 * \param       const real32 *    X_pcr32        Pointer to array with distribution
 * \param       const sint8 *    Val_pcs8    Pointer to array with values
 * \return      sint8                       Interpolated value 
 *
 ***********************************************************************************************************************
 */
sint8 SrvF_IpoCurve_R32_S8(real32 Xin_r32, uint32 N_u32, const real32* X_pcr32, const sint8* Val_pcs8)
{
    SrvF_SearchResultR32_t SRes_st = {0UL,0.0F};
    SrvF_SearchDistr_R32(&SRes_st, Xin_r32, N_u32, X_pcr32);
    
    return SrvF_IpoCurveGroup_R32_S8(&SRes_st, Val_pcs8);
}

