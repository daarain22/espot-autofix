/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Efx$
 * $Class_____:C$
 * $Name______:Efx_MedianSort_s32_s32$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#define __SRVLIBS__

#include "Efx.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */


/**
 ***********************************************************************************************************************
 * Efx_MedianSort_s32_s32
 *
 * \brief Calculates the median of an unsorted sint32 array.
 *
 * The function sorts the values of the array in ascending order
 * and returns the median value.
 * Note: The array is modified by this function.
 * If the given length of the array is zero, the first value of the unsorted array is returned.
 *
 * Formula:
 *              X_c =  Array[Num/2]                              if Num is even
 *              X_c = 1/2 Array[Num/2] + Array[(Num +1)/2]       if Num is odd
 *
 * Restrictions:
 *  - Maximum length of array is 255
 *
 * Dependencies:
 *  - Calls Efx_SortAscend_s32
 *
 * \param    sint32 *const  Array   Pointer to the array
 * \param    uint8          Num     Length of the array
 * \return   sint32                 Median value
 ***********************************************************************************************************************
 */
#if (EFX_CFG_MEDIANSORT_S32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_MEDIANSORT_S32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_MEDIANSORT_S32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

sint32 Efx_MedianSort_s32_s32(sint32* const Array, uint8 Num)
{
    uint8   Index_u8;
    /* default statement */
    sint32   Result_s32 = *Array;

    /* avoid access violation */
    if(Num > 1u)
    {
        /* sort array */
        Efx_SortAscend_s32(Array, Num);

        /* calculate index of central element in array */
        Index_u8 = ((uint8) ( Num >> 1u ));
        Result_s32 = Array[Index_u8];

        /* number of elements even? */
        if((1u & Num) == 0u)
        {
            Result_s32 = (sint32)(((Efx_sint64)Result_s32 + (Efx_sint64)Array[Index_u8 - 1]) / 2);
        }
    }

    return (Result_s32);
}

#if (EFX_CFG_MEDIANSORT_S32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_MEDIANSORT_S32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_MEDIANSORT_S32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_STOP_SEC_CODE_FAST
#else
    #define EFX_STOP_SEC_CODE
#endif
#include "Efx_MemMap.h"

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

