/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Rte$
 * $Class_____:H$
 * $Name______:rte_timerstimulation$
 * $Variant___:AR40.1.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RTE_TIMER_STIMULATION_H
#define RTE_TIMER_STIMULATION_H
/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "Std_Types.h"
#include "SchM_Rte_TimerStimulation.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Set periodic time the routine "Rte_TimerStimulation()" is called */
#ifndef RTE_TIMER_STIMULATION_INTERVAL_US
#define  RTE_TIMER_STIMULATION_INTERVAL_US   1000   /* Time in usec, default: 1000 =1000usec */
#endif


#if (RTE_TIMER_STIMULATION_INTERVAL_US  < 10)
    #error "In header Rte_TimerStimulation.h the value for the #define RTE_TIMER_STIMULATION_INTERVAL_US is too small"  /* Capturing too small resp. invalid values */
#endif

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

#endif /* RTE_TIMER_STIMULATION_H */


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.1.0.0; 1     17.07.2015 TC77SI
 *   new revision
 * 
 * AR40.1.0.0; 0     24.06.2015 TC77SI
 *   update
 * 
 * AR4X.5.7.0; 2     30.06.2014 AMV4KOR
 *   Modified to contain StdTypes.h
 * 
 * AR4X.5.7.0; 1     23.06.2014 AMV4KOR
 *   Adding modifications w.r.t timerstimulation files based on review from 
 *   Volker
 * 
 * AR4X.5.7.0; 0     20.05.2014 AMV4KOR
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rte_timerstimulation$
 **********************************************************************************************************************
</BASDKey>*/