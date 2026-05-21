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
 * srvx_ipocurve_s16_s32
 *
 * \brief Interpolation of an sint16 curve with a sint32 distrubution at a given position.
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
 * Record-Layout: RlyCurve_S16_U16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N_s16. Behaviour is not specified.
 *   - The minimum allowed value of N_s16 is 1. The maximum allowed value of N_s16 is 32767. 
 *   - Due to integer divisions the calculated output can differ by +-1 from expected result. 
 *
 * Dependencies:
 *   - Calls function SrvX_SearchDistr_S16_S32
 *   - Calls function SrvX_IpoCurveGroup_S32
 *
 * Resources:
 *   - Minimum memory-usage of one curve: 2 bytes + 4 bytes * N_s16
 *     e.g. if N_s16=10 then a minimum of 42 bytes are used; can be more depending on memory alignment
 *
 * \param       sint16 			Xin_s16 	Input to distribution
 * \param       sint16 			N_s16      	Number of samples
 * \param       const sint16 *	X_pcs16		Pointer to array with distribution
 * \param       const sint32 *	Val_pcs32	Pointer to array with values
 * \return      sint32		            	Interpolated value 
 *
 ***********************************************************************************************************************
 */
sint32 SrvX_IpoCurve_S16_S32(sint16 Xin_s16, sint16 N_s16, const sint16 *X_pcs16, const sint32 *Val_pcs32)
{
    SrvX_SearchResultU32_t TmpSRes_st;
    
    SrvX_SearchDistr_S16_S32(&TmpSRes_st, Xin_s16, N_s16, X_pcs16);
       
	return SrvX_IpoCurveGroup_S32(&TmpSRes_st, Val_pcs32);
}

