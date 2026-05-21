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
 * SrvF_IpoMap_R32S16_U16
 *
 * \brief Interpolation of an uint16 map with real32 X distrubution and sint16 Y distributions at a given position.
 *
 * Interpolates linear between four samples of a map with distribution X, distruibution Y
 * and values Val at position Xin and Yin.
 * The input Xin, Yin and the number of samples must be given as value variable.
 * The distribution X, Y and the values Val must be given as pointer variable.
 * If the input Xin, Yin is out of range, the result value is satured.
 * The usecase of this function is the linear interpolation of a single map.
 *
 * Calculation:
 *  if: X[min] <= Xin <= X[max] and Y[min] <= Yin <= Y[max]
 *   VP1    = Val[0] + ((Val[1]-Val[0]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   VP2    = Val[2] + ((Val[3]-Val[2]) * (Yin-Y[0])) / (Y[1]-Y[0]))
 *   Result = VP1    + ((VP2-VP1)       * (Xin-X[0])) / (X[1]-X[0]))
 *
 *  if: input X,Y is below/over X[min],Y[min]/X[max],Y[max] then the Result is satured to the edge-values of the map.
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
 * Record-Layout: Map_R32S16_U16
 *
 * Restrictions:
 *   - The minimum allowed value of Nx_u32,Ny_u32 is 1. The maximum allowed value of Nx_u32,Ny_u32 is 4294967295.
 *
 * Dependencies:
 *   - Calls function SrvF_SearchDistr_S16_R32 and SrvF_SearchDistr_R32
 *    - Calls function SrvF_IpoMapGroup_R32R32_U16
 *
 * Resources:
 *   - Minimum memory-usage of one map: 8 bytes + 4 bytes * Nx_u32 + 2 bytes * Ny_u32 + 2 bytes * Nx_u32 * Ny_u32
 *     e.g. if Nx_u32=10, Ny_u32=10 then a minimum of 268 bytes are used; can be more depending on memory alignment
 *
 * \param           real32 Xin_r32                 Inputvalue in X direction
 * \param           sint16 Yin_s16                 Inputvalue in Y direction
 * \param           uint32 Nx_u32                 Number of X distribution samples
 * \param           uint32 Ny_u32                 Number of Y distribution samples
 * \param           const real32 *X_pcr32       X distribution
 * \param           const sint16 *Y_pcs16       Y distribution
 * \param           const uint16 *Val_pcu16     Map values of the (Nx,Ny)-map
 * \return          uint16                         Interpolated value
 *
 ***********************************************************************************************************************
 */
uint16 SrvF_IpoMap_R32S16_U16(real32 Xin_r32, sint16 Yin_s16, uint32 Nx_u32, uint32 Ny_u32, const real32 *X_pcr32,
 const sint16 *Y_pcs16, const uint16 *Val_pcu16)
{
    SrvF_SearchResultR32_t SResX_st = {0UL,0.0F};
    SrvF_SearchResultR32_t SResY_st = {0UL,0.0F};
    SrvF_SearchDistr_R32(&SResX_st, Xin_r32, Nx_u32, X_pcr32);
    SrvF_SearchDistr_S16_R32(&SResY_st, Yin_s16, Ny_u32, Y_pcs16);

    return(SrvF_IpoMapGroup_R32R32_U16( &SResX_st, &SResY_st, Ny_u32, Val_pcu16));
}


