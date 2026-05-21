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
 * $Name______:Mfl_DeadTime_f32_f32$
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

#include "Mfl.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Mfl_DeadTime_f32_f32
 *
 * \brief This routine returns input value with specified delay time
 *
 * calculation of dsintStatic_w as:
 * dsint = dsint + deltadsint with deltadsint = time slot / dead time of the actual X value
 *
 * \Param       X           Input value,        float32
 * \Param       DelayTime   Time to be delayed, float32
 * \Param       StepTime    Sample time,        float32
 * \Param       Param       Parameterstructure
 * \return                  Returns the actual state of the dead time element as sint16 value
 * \seealso     Mfl_DeadTimeParam_Type
 * \usedresources
 ***************************************************************************************************
 */
#if (MFL_CFG_DEADTIME_F32_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_START_SEC_CODE
#elif (MFL_CFG_DEADTIME_F32_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_START_SEC_CODE_SLOW
#elif (MFL_CFG_DEADTIME_F32_F32_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_START_SEC_CODE_FAST
#else
    #define MFL_START_SEC_CODE
#endif
#include "Mfl_MemMap.h"

float32 Mfl_DeadTime_f32_f32(float32 X, float32 DelayTime, float32 StepTime, Mfl_DeadTimeParam_Type* Param)
{
    float32 totalTime_f32;
    
    /* The totalTime_f32 is the sum of last time and the delaytime */
    totalTime_f32 = Param->dsintStatic + DelayTime;

    /* As long as totalTime_f32 is greater than the step time, ring buffer is active */
    while(totalTime_f32 > StepTime)
    {
        /* Store the x_value in the location pointed Ptr */
        *(Param->lszStatic) = X;
        /* MISRA RULE 17.4 VIOLATION: Pointer is decremented, to realize ring buffer */
        Param->lszStatic--;
        
        /* If the pointer has reached the lower buffer border, it is set to the upper border
           If not, the pointer is decremented */
        if (Param->lszStatic < Param->dtbufBegStatic)
        {
            Param->lszStatic = Param->dtbufEndStatic;
        }
        
        /* Decrement totalTime_f32 by steptime */
        totalTime_f32 = totalTime_f32 - StepTime;
    }

    /* Save the actual time */
    Param->dsintStatic = totalTime_f32;

    /* Return the actual pointer */
    return(*(Param->lszStatic));
}

#if (MFL_CFG_DEADTIME_F32_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_STOP_SEC_CODE
#elif (MFL_CFG_DEADTIME_F32_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_STOP_SEC_CODE_SLOW
#elif (MFL_CFG_DEADTIME_F32_F32_LOCATION == MFL_CFG_LOCATION_FAST)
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
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

