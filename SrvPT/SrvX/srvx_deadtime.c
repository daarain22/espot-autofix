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
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "srvx_inf.h"

/**
 ***************************************************************************************************
 * Delay time element.
 *
 * calculation of dsintStatic_w as:
 * dsint = dsint + deltadsint with deltadsint = time slot / dead time of the actual X value
 *
 * \Param       X           Input value
 * \Param       DelayTime   Time to be delayed
 * \Param       StepTime
 * \Param       Param       Parameterstructure
 * \return                  Returns the actual state of the dead time element as sint16 value
 * \seealso     SrvX_DeadTimeParam_t
 * \usedresources
 ***************************************************************************************************
 */
sint16 SrvX_DeadTime(sint16 X, sint32 DelayTime, sint32 StepTime, SrvX_DeadTimeParam_t *Param)
{
    sint32 Temp;
    sint16 *Ptr;

    /* Temp is last time + wanted delaytime                                                       */
    Temp   =   Param->dsintStatic + DelayTime;

    /* Ptr is a pointer to the actual buffer position                                             */
    Ptr    =   Param->lszStatic;

    /* Repeat as long as Temp is greater than the step time                                       */
    while(Temp > StepTime)
    {
	
        /* decrement the pointer by X value                                                       */
        (*Ptr) = X;
		/* MISRA RULE 17.4 VIOLATION: Pointer is decremented, to realize ring buffer */
		 Ptr--;
        /* If the pointer has reached the lower buffer border, it it set to the upper border      */
        if (Ptr < Param->dtbufBegStatic)
        {
            Ptr = Param->dtbufEndStatic;
        }
        /* decrement Temp by steptime                                                             */
        Temp -= StepTime;
    }

    /* save the actual pointer in the buffer                                                      */
    Param->lszStatic      = Ptr;

    /* save the actual time                                                                       */
    Param->dsintStatic    = Temp;

    /* return the actual pointer                                                                  */
    return(*Ptr);
}
