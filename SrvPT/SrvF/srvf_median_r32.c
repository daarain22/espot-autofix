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
#include "srvf_inf.h"


/**
 ***********************************************************************************************************************
 * SrvF_Median_R32
 *
 * \brief Calculates the median of a real32 array.
 *
 * The function sorts the values of the array in ascending order
 * and returns the median value.
 * Note: The array is modified in memory by this function.
 * If the given length of the array is zero, the first value of the unsorted array is returned.
 *
 * Calculation:
 *              X_c =  Array_cpr32[N_u8/2]                                     if N_u8 is even
 *              X_c = 1/2 Array_cpr32[N_u8/2] + Array_cpr32[(N_u8 +1)/2]       if N_u8 is odd
 *
 * Restrictions:
 * - Maximum length of array is 255.
 * - If N_u is zero the first value of the (unsorted) array is returned.
 *
 * Dependencies:
 *  - Calls SrvF_SortAscR32
 *
 * Ressources:
 *  -
 *
 * \param    real32 *const  Array_cpr32              Pointer to the array
 * \param    uint8          N_u8                     Length of the array
 * \return   real32                                  Median value
 ***********************************************************************************************************************
 */
real32 SrvF_Median_R32(real32* const Array_cpr32, uint8 N_u8)
{
    uint32     Index_u32;
    /* default statement */
    real32   Result_r32 = *Array_cpr32;

    /* avoid access violation */
    if(N_u8 > 1U)
    {
        /* sort array */
        SrvF_SortAscR32(Array_cpr32, N_u8);

        /* calculate index of central element in array */
        Index_u32 = ((uint32)(N_u8 >> 1U));
        Result_r32 = Array_cpr32[Index_u32];

        /* number of elements even? */
        if((1U & N_u8) == 0U)
        {
            Result_r32 += Array_cpr32[Index_u32 - 1UL];
            Result_r32 /= 2.0F;
        }
    }

    return (Result_r32);
}

