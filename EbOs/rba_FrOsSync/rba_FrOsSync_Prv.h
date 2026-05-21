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
* $Namespace_:\Comp\rba_FrOsSync$
* $Class_____:H$
* $Name______:rba_FrOsSync_Prv$
* $Variant___:AR40.9.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef __RBA_FROSSYNC_PRV_H_
#define __RBA_FROSSYNC_PRV_H_

/***************** MANDATORY_INTERFACES ***************************************/
#include "Std_Types.h"



/******************************************************************************/
/* MACRO DEFINITIONS:                                                         */
/******************************************************************************/

#define RBA_FROSSYNC_TICKSPERCYCLE              (RBA_FROSSYNC_TIMERTICKSPERUS*RBA_FROSSYNC_FRCYCLEDURATION)

/* Get target CCV with modulo application cycle */
#define RBA_FROSSYNC_TARGETBASECYCLE_MODULO     (RBA_FROSSYNC_TARGETFRCYCLE % RBA_FROSSYNC_APP_CYCLE_REPETITION)

/* Duration macros */
#define RBA_FROSSYNC_TICKS20US                  (20u*RBA_FROSSYNC_TIMERTICKSPERUS)

/* Number of MT in a application cycle */
#define RBA_FROSSYNC_FULL_CYCLE_REPETITION_MT   (RBA_FROSSYNC_APP_CYCLE_REPETITION*RBA_FROSSYNC_MACROTICKSPERCYCLE)
#define RBA_FROSSYNC_SWITCHPOINT_MT             ((RBA_FROSSYNC_FULL_CYCLE_REPETITION_MT * RBA_FROSSYNC_SWITCHPOINT)/100u)

/* Absolute value macro */
#define RBA_FROSSYNC_ABS_VALUE(a)               ((uint32)( ((a) < (sint32)0) ? -(a) : (a) ))

/* Conversion macros */
#define RBA_FROSSYNC_CONVERSION_MT2T(x)         (((x)*rba_FrOsSync_st.MT2T_factor)/rba_FrOsSync_st.MT2T_divisor)
#define RBA_FROSSYNC_CONVERSION_T2MT(x)         ((((x)*rba_FrOsSync_st.T2MT_factor) + (rba_FrOsSync_st.T2MT_factor/2u))/rba_FrOsSync_st.T2MT_divisor)

#define RBA_FROSSYNC_MAXADAPTATION              (RBA_FROSSYNC_TIMERTICKSPERSYNCTASK/2)


/* CLOSE INCLUDE PROTECTION */
#endif
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.9.0.0; 0     17.06.2015 SEK6KOR
*   MISRA2012:update
* 
* 02.00.00; 1     30.07.2013 IE83ABT
*   Introduced explicit synchronization
* 
* 02.00.00; 0     21.11.2012 SHS4KOR
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/*<BASDKey>
**********************************************************************************************************************
* End of header file: rba_FrOsSync_Prv.h
**********************************************************************************************************************
</BASDKey>*/
