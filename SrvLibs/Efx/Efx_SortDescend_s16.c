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
 * $Name______:Efx_SortDescend_s16$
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
 * Efx_SortDescend_s16
 *
 * \brief Sort values of a sint16 array in an descending order.
 *
 * Sorts the given array in descending order.
 * The array is modified by this service.
 * Algorithm: Bubble-Sort
 *
 * Restrictions:
 * - The maximum number of elements is 255
 *
 * \param    sint16* const Array              Pointer to array
 * \param    uint8         Num                Number of elements in array
 * \return   void
 ***********************************************************************************************************************
 */
#if (EFX_CFG_SORTDESCEND_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_SORTDESCEND_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_SORTDESCEND_S16_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

void Efx_SortDescend_s16(sint16* Array, uint16 Num)
{
    uint16_least   Loop1;
    uint16_least   Loop2;
    sint16 tmp_s16;

    /* sort array via Bubble-Sort */
    for(Loop1 = ((uint16_least) Num); Loop1 > 1u; Loop1--)
    {
        for(Loop2 = 0u; Loop2 < (Loop1 - 1u); Loop2++)
        {
            if(Array[Loop2] < Array[Loop2 + 1u])
            {
                tmp_s16             = Array[Loop2];
                Array[Loop2]        = Array[Loop2 + 1u];
                Array[Loop2 + 1uL]  = tmp_s16;
            }
        }
    }
}

#if (EFX_CFG_SORTDESCEND_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_SORTDESCEND_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_SORTDESCEND_S16_LOCATION == EFX_CFG_LOCATION_FAST)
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

