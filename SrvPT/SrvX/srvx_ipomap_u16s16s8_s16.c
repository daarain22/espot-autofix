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
 * SrvX_IpoMap_U16S16S8_S16
 *
 * \brief Interpolation of an sint8 map (scaled internally to sint16) with uint16 and sint16 distributions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distribution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is saturated.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is saturated to the edge-values of the map.
 *
 *   Legend:
 *   X[0]:   position before Xin (x-setpoint)   Xin:    input position on x-axis
 *   X[1]:   position after Xin                 X[min]: first position      Y[max]: last position
 *
 *   Y[0]:   position before Yin (y-setpoint)   Yin:    input position on x-axis
 *   Y[1]:   position after Yin                 Y[min]: first position      Y[max]: last position
 *
 *   Val[1]: value at X[0],Y[1]                 Val[3]: value at X[1],Y[1]
 *   Val[0]: value at X[0],Y[0]                 Val[2]: value at X[1],Y[0]
 *
 *   VP1, VP2: virtual point value 1,2
 *
 *
 * Restrictions:
 *   - Null is not allowed for number of samples Nx_u16,Ny_u16. Behaviour is not specified.
 *   - The minimum allowed value of Nx_u16,Ny_u16 is 1. The maximum allowed value of Nx_u16,Ny_u16 is 32767.
 *   - Due to integer divisions the calculated output can differ by +-2 from expected result.
 *
 * Dependencies:
 *   - Calls function SrvX_SearchDistr_S16/U16
 *   - Calls function SrvX_IpoMapGroupS8_S16
 *
 *
 * \param           uint16          Xin_u16         Input to X distribution
 * \param           sint16          Yin_s16         Input to Y distribution
 * \param           uint16          Nx_u16          Number of X distribution samples
 * \param           uint16          Ny_u16          Number of Y distribution samples
 * \param           const uint16*   X_pcu16         Pointer to array with X distribution
 * \param           const sint16*   Y_pcs16         Pointer to array with Y distribution
 * \param           const sint8*   Val_pcs8         Pointer to array with values of the (Nx,Ny)-map
 * \return          sint16                          Interpolated scaled map value. Map values are scaled by 2^8
 *                                                   before calculation.
 *
 ***********************************************************************************************************************
 */
sint16 SrvX_IpoMap_U16S16S8_S16(uint16 Xin_u16, sint16 Yin_s16, uint16 Nx_u16, uint16 Ny_u16,
                              const uint16 *X_pcu16, const sint16 *Y_pcs16, const sint8 *Val_pcs8)
{
    SrvX_SearchResultU16_t TmpSResX_st, TmpSResY_st;
    SrvX_SearchDistr_U16(&TmpSResX_st, Xin_u16, Nx_u16, X_pcu16);
    SrvX_SearchDistr_S16(&TmpSResY_st, Yin_s16, (sint16)Ny_u16, Y_pcs16);

    return(SrvX_IpoMapGroupS8_S16(&TmpSResX_st, &TmpSResY_st, (uint16)Ny_u16, Val_pcs8));
}

