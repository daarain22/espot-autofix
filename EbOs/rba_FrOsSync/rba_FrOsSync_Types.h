/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_FrOsSync$
* $Class_____:H$
* $Name______:rba_FrOsSync_Types$
* $Variant___:AR40.9.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef __RBA_FROSSYNC_TYPES_H_
#define __RBA_FROSSYNC_TYPES_H_

/***************** MANDATORY_INTERFACES ***************************************/
#include "Std_Types.h"


/******************************************************************************/
/* TYPE DEFINITIONS:                                                          */
/******************************************************************************/
typedef enum
{
  RBA_FROSSYNC_STATEMACHINE_NOTINIT_N = 0,
  RBA_FROSSYNC_STATEMACHINE_NOTSYNC_N,
  RBA_FROSSYNC_STATEMACHINE_SYNCACTIVE_N,
  RBA_FROSSYNC_STATEMACHINE_SYNCHRONIZED_N
} rba_FrOsSync_StateMachine_t;

typedef struct {
    rba_FrOsSync_StateMachine_t StateMachine_N;
    uint32 TaskCounter;
    uint8  CCValue_UB;
    uint16 MTValue_UW;
    uint32 CurrentFrTime_MT_UL;
    uint32 TargetFrTime_MT_UL;
    uint32 NextSyncTask_Ticks_UL;
    uint32 NextSyncTask_MT_UL;
    sint32 TimeOffsetNormed_MT_SL;
    sint32 TimerCorr_ET_SL;
    sint32 MT2T_factor;
    sint32 MT2T_divisor;
    uint32 T2MT_factor;
    uint32 T2MT_divisor;
} rba_FrOsSync_internal_t;




/******************************************************************************/
/* MACRO DEFINITIONS:                                                         */
/******************************************************************************/
#define RBA_FROSSYNC_TIMERTICKSPERSYNCTASK    ((5*RBA_FROSSYNC_SYNCTASK)*(1000*RBA_FROSSYNC_TIMERTICKSPERUS))

#define RBA_FROSSYNC_APP_CYCLE_REPETITION_1   1U
#define RBA_FROSSYNC_APP_CYCLE_REPETITION_2   2U
#define RBA_FROSSYNC_APP_CYCLE_REPETITION_4   4U
#define RBA_FROSSYNC_APP_CYCLE_REPETITION_8   8U
#define RBA_FROSSYNC_APP_CYCLE_REPETITION_16  16U
#define RBA_FROSSYNC_APP_CYCLE_REPETITION_32  32U
#define RBA_FROSSYNC_APP_CYCLE_REPETITION_64  64U

#define RBA_FROSSYNC_STRATEGY_IMPLICIT 1U
#define RBA_FROSSYNC_STRATEGY_EXPLICIT 2U
#define RBA_FROSSYNC_STRATEGY_OFF      3U

#define RBA_FROSSYNC_SYNCTASK_10   0x02
#define RBA_FROSSYNC_SYNCTASK_5    0x01



/* CLOSE INCLUDE PROTECTION */
#endif

/* <BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.9.0.0; 0     17.06.2015 SEK6KOR
*   MISRA 2012: update
* 
* AR40.5.1.0; 0     30.07.2013 IE83ABT
*   Introduced explicit synchronization
* 
* $
*********************************************************************************************************
</BASDKey>*/
/*<BASDKey>
**********************************************************************************************************************
* End of header file: rba_FrOsSync.h
**********************************************************************************************************************
</BASDKey>*/
