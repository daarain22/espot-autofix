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
 * $Namespace_:\Comp\Mfl$
 * $Class_____:C$
 * $Name______:Mfl_SortDescend_f32$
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

#include "Mfl.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */


/**
 ***********************************************************************************************************************
 * Mfl_SortDescend_f32
 *
 * \brief Sort a float32 array in descending order.
 *
 * Sort a float32 array with the number of Num elements in descending order.
 * This service modifies directly the memory where the array is stored.
 *
 * Restrictions:
 * - Maximum number of elements in array is 255.
 * - Thus this service is implemented with the "Bubble-Sort" algorithm,
 *   runtime effort increases exponentially by the number of elements.
 *
 * \param    float32*  Array          Pointer to array
 * \param    uint16    Num            Number of elements
 * \return   void
 ***********************************************************************************************************************
 */
#if (MFL_CFG_SORTDESCEND_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_START_SEC_CODE
#elif (MFL_CFG_SORTDESCEND_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_START_SEC_CODE_SLOW
#elif (MFL_CFG_SORTDESCEND_F32_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_START_SEC_CODE_FAST
#else
    #define MFL_START_SEC_CODE
#endif
#include "Mfl_MemMap.h"

void Mfl_SortDescend_f32(float32* Array, uint16 Num)
{
    float32       tmp_f32;
    uint16_least  Loop1_qu16;
    uint16_least  Loop2_qu16;

    for(Loop1_qu16 = ((uint16_least)Num); Loop1_qu16 > 1u; Loop1_qu16--)
    {
        for(Loop2_qu16 = 0uL; Loop2_qu16 < (Loop1_qu16 - 1u); Loop2_qu16++)
        {
            if(Array[Loop2_qu16] < Array[Loop2_qu16 + 1u])
            {
                tmp_f32             = Array[Loop2_qu16];
                Array[Loop2_qu16]      = Array[Loop2_qu16 + 1u];
                Array[Loop2_qu16 + 1u] = tmp_f32;
            }
        }
    }
}

#if (MFL_CFG_SORTDESCEND_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_STOP_SEC_CODE
#elif (MFL_CFG_SORTDESCEND_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_STOP_SEC_CODE_SLOW
#elif (MFL_CFG_SORTDESCEND_F32_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_STOP_SEC_CODE_FAST
#else
    #define MFL_STOP_SEC_CODE
#endif
#include "Mfl_MemMap.h"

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
 * AR40.5.0.0; 0     08.01.2013 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

