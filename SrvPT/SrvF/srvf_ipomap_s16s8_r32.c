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
 * SrvF_IpoMap_S16S8_R32
 *
 * \brief Interpolation of an real32 map with sint16 and sint8 distrubutions at a given position.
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
 * Record-Layout: Map_S16S8_R32
 *
 * Restrictions:
 *   - The minimum allowed value of Nx_s16,Ny_s16 is 1. The maximum allowed value of Nx_s16,Ny_s16 is 32767.
 *
 * Dependencies:
 *   - Calls function SrvF_SearchDistr_S16_R32,SrvF_SearchDistr_S8_R32
 *   - Calls function SrvF_IpoMapGroup_R32
 *
 * Resources:
 *   - Minimum memory-usage of one map: 4 bytes + 2 bytes * Nx_s16 + 1 byte * Ny_s16 + 4 bytes * Nx_s16 * Ny_s16
 *     e.g. if Nx_s16=10, Ny_s16=10 then a minimum of 434 bytes are used; can be more depending on memory alignment
 *
 * \param           sint16 Xin_s16                 Inputvalue in X direction
 * \param           sint8 Yin_s8                 Inputvalue in Y direction
 * \param           sint16 Nx_s16                 Number of X distribution samples
 * \param           sint16 Ny_s16                 Number of Y distribution samples
 * \param           const sint16 *X_pcs16       X distribution
 * \param           const sint8 *Y_pcs8       Y distribution
 * \param           const real32 *Val_pcr32     Map values of the (Nx,Ny)-map
 * \return          real32                         Interpolated value
 *
 ***********************************************************************************************************************
 */
real32 SrvF_IpoMap_S16S8_R32(sint16 Xin_s16, sint8 Yin_s8, sint16 Nx_s16, sint16 Ny_s16, const sint16 *X_pcs16,
 const sint8 *Y_pcs8, const real32 *Val_pcr32)
{
    SrvF_SearchResultR32_t SResX_st = {0UL,0.0F};
    SrvF_SearchResultR32_t SResY_st = {0UL,0.0F};
    SrvF_SearchDistr_S16_R32(&SResX_st, Xin_s16, (uint32)Nx_s16, X_pcs16);
    SrvF_SearchDistr_S8_R32(&SResY_st, Yin_s8, (uint32)Ny_s16, Y_pcs8);

    return(SrvF_IpoMapGroup_R32( &SResX_st, &SResY_st, (uint32)Ny_s16, Val_pcr32));
}

