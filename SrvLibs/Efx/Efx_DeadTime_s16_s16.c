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
 * $Name______:Efx_DeadTime_s16_s16$
 * $Variant___:AR40.9.1.0$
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
 ***************************************************************************************************
 * Efx_DeadTime_s16_s16
 *
 * \brief This routine returns input value with specified delay time
 *
 * calculation of dsintStatic_w as:
 * dsint = dsint + deltadsint with deltadsint = time slot / dead time of the actual X value
 *
 * \Param       X           Input value,        signed  16-bit variable
 * \Param       DelayTime   Time to be delayed, signed  32-bit variable
 * \Param       StepTime    Sample time,        signed  32-bit variable
 * \Param       Param       Parameterstructure
 * \return                  Returns the actual state of the dead time element as sint16 value
 * \seealso     Efx_DeadTimeParam_Type
 * \usedresources
 ***************************************************************************************************
 */
#if (EFX_CFG_DEADTIME_S16_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_DEADTIME_S16_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_DEADTIME_S16_S16_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

sint16 Efx_DeadTime_s16_s16(sint16 X, sint32 DelayTime, sint32 StepTime, Efx_DeadTimeParam_Type* Param)
{
    sint32 totalTime_s32;

    /* totalTime_s32 is the sum of last time and the delaytime */
    totalTime_s32 = Param->dsintStatic + DelayTime;

    /* As long as totalTime_s32 is greater than the step time, ring buffer is active */
    while(totalTime_s32 > StepTime)
    {
        /* Store the x_value in actual buffer position to activate ring buffer */
        *(Param->lszStatic) = X;
        /* MISRA RULE 17.4 VIOLATION: Pointer is decremented, to realize ring buffer */
        Param->lszStatic--;
        
        /* If the pointer has reached the lower buffer border, it is set to the upper border
           If not, the pointer is decremented */
        if (Param->lszStatic < Param->dtbufBegStatic)
        {
            Param->lszStatic = Param->dtbufEndStatic;
        }
        
        /* Decrement totalTime_s32 by steptime */
        totalTime_s32 = totalTime_s32 - StepTime;
    }

    /* Save the actual time */
    Param->dsintStatic = totalTime_s32;

    /* Return the actual pointer */
    return (*(Param->lszStatic));
}

#if (EFX_CFG_DEADTIME_S16_S16_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_DEADTIME_S16_S16_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_DEADTIME_S16_S16_LOCATION == EFX_CFG_LOCATION_FAST)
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
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

