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
* $Name______:rba_FrOsSync$
* $Variant___:AR40.8.4.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef __RBA_FROSSYNC_H_
#define __RBA_FROSSYNC_H_

/***************** MANDATORY_INTERFACES ***************************************/
#include "Std_Types.h"
#include "rba_FrOsSync_Types.h"
#include "rba_FrOsSync_Cfg.h"


/*****************************************************
* rba_FrOsSync_st is a private interface. Do not use!
******************************************************/
#define RBA_FROSSYNC_START_SEC_VAR_CLEARED
#include "rba_FrOsSync_MemMap.h"
extern rba_FrOsSync_internal_t rba_FrOsSync_st;
#define RBA_FROSSYNC_STOP_SEC_VAR_CLEARED
#include "rba_FrOsSync_MemMap.h"





/******************************************************************************/
/** Function: rba_FrOsSync_MainFunction                                      **/
/** Description : Must be called every RBA_FROSSYNC_SYNCTASK*5ms (5ms or     **/
/**               10ms).                                                     **/
/**               See description of RBA_FROSSYNC_SYNCTASK in the            **/
/**               configuration file.                                        **/
/******************************************************************************/
void rba_FrOsSync_MainFunction(void);


#if (RBA_FROSSYNC_STRATEGY != RBA_FROSSYNC_STRATEGY_OFF)
#if (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_EXPLICIT)
    #include "Os.h"
#endif


/******************************************************************************/
/* FUNCTION PROTOTYPES:                                                       */
/******************************************************************************/

#define RBA_FROSSYNC_START_SEC_CODE
#include "rba_FrOsSync_MemMap.h"

/******************************************************************************/
/** Function: rba_FrOsSync_Init                                              **/
/** Description: Must be called before all other rba_FrOsSync API            **/
/******************************************************************************/
void rba_FrOsSync_Init(void);

/******************************************************************************/
/** Function: rba_FrOsSync_GetTaskCounter                                    **/
/** Description: Returns the rba_FrOsSync state                              **/
/******************************************************************************/
uint32 rba_FrOsSync_GetTaskCounter(void);

/******************************************************************************/
/** Function: rba_FrOsSync_GetState                                          **/
/** Description: Returns the rba_FrOsSync task counter                       **/
/******************************************************************************/
rba_FrOsSync_StateMachine_t rba_FrOsSync_GetState(void);

/******************************************************************************/
/** rba_FrOsSync_GetTickOffsetToNextSyncTask                                 **/
/** No input parameter                                                       **/
/** Returns the time to the next base cycle activation                       **/
/** RBA_FROSSYNC_TIMERTICKSPERSYNCTASK is the number of ticks between 2      **/
/** normal base task activation.                                             **/
/** CAUTION: THIS FUNCTION IS CALLED UNDER INTERRUPT LOCK!                   **/
/******************************************************************************/
uint32 rba_FrOsSync_GetTickOffsetToNextSyncTask(void);

/******************************************************************************/
/** rba_FrOsSync_GetFrTime                                                   **/
/** CycleCounterValue: pointer to the current cycle counter value            **/
/** MacroTicksValue: pointer to the current macro tick value                 **/
/** Return value: true if flexray is available (POC state == Normal Active)  **/
/** CAUTION: THIS FUNCTION IS CALLED UNDER INTERRUPT LOCK!                   **/
/******************************************************************************/
boolean rba_FrOsSync_GetFrTime(uint8 *CycleCounterValue, uint16 *MacroTicksValue);

/******************************************************************************/
/** rba_FrOsSync_SynchronizedCbk                                             **/
/** This callback is called at each SyncActive -> Synchronized transitions.  **/
/** It passes the current cycle counter value, macro ticks value to          **/
/** synchronzie rba_ComSigM.                                                 **/
/******************************************************************************/
void rba_FrOsSync_SynchronizedCbk(uint8 CCValue, uint16 MTValue);

/******************************************************************************/
/** rba_FrOsSync_AdaptTimeBase                                               **/
/** Number of ECU ticks to adapt                                             **/
/** ticks_to_adapt>0 --> accelerate ECU timer                                **/
/** ticks_to_adapt<0 --> decelerate ECU timer                                **/
/** No return                                                                **/
/******************************************************************************/
#if (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_IMPLICIT)
void rba_FrOsSync_AdaptTimeBase(sint32 ticks_to_adapt);
#endif

#define RBA_FROSSYNC_STOP_SEC_CODE
#include "rba_FrOsSync_MemMap.h"




/******************************************************************************/
/* DATA EXPORTS:                                                              */
/******************************************************************************/
#if (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_EXPLICIT)
    #define RBA_FROSSYNC_START_SEC_VAR_CLEARED
    #include "rba_FrOsSync_MemMap.h"
    extern uint32 rba_FrOsSync_SystemTimerMatch;
    extern uint32 rba_FrOsSync_SyncTaskActivationTime;
    #define RBA_FROSSYNC_STOP_SEC_VAR_CLEARED
    #include "rba_FrOsSync_MemMap.h"
#endif



/******************************************************************************/
/* MACRO DEFINITIONS:                                                         */
/******************************************************************************/
#if (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_EXPLICIT)

    /* The macro RBA_FROSSYNC_SETMATCH must be called at the end of the      */
    /* Os_Cbk_Set_<YourHwCounter>() Os callback. It internally saves the     */
    /* current match value.                                                  */
    #define RBA_FROSSYNC_SETMATCH(match)   rba_FrOsSync_SystemTimerMatch = (match)

    /* This macro can be used to determine the time until the next           */
    /* synchronization task activation.                                      */
    #define RBA_FROSSYNC_NEXTSYNCTASKACTIVATION() (rba_FrOsSync_SyncTaskActivationTime + RBA_FROSSYNC_TIMERTICKSPERSYNCTASK)

    /* The macro RBA_FROSSYNC_SETTIMER must be called at the en of the timer */
    /* interrupt which drives the schedule table to be synchronized. It      */
    /* calls the Os advance counter API and transmits the last match value   */
    /* to the rba_FrOsSync module. It takes as parameter the name of the Os  */
    /* advance counter API Os_AdvanceCounter_<YourOsHwCounter>;().           */
    #define RBA_FROSSYNC_SETTIMER(AdvanceCounter_Cbk)   \
    {\
        TaskStateType OldState, CurrentState;\
        uint32 lastmatch;\
        GetTaskState(RBA_FROSSYNC_SYNCTASKID, &OldState);\
        lastmatch = rba_FrOsSync_SystemTimerMatch;\
        (AdvanceCounter_Cbk)();\
        if(OldState == SUSPENDED)\
        {\
            GetTaskState(RBA_FROSSYNC_SYNCTASKID, &CurrentState);\
            if(CurrentState == READY)\
            {\
                rba_FrOsSync_SyncTaskActivationTime = lastmatch;\
            }\
        }\
    }
#endif

#else /* RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_OFF */
    /* Do nothing. */
    #define RBA_FROSSYNC_SETMATCH(match)  (match) = (match)
    #define RBA_FROSSYNC_NEXTSYNCTASKACTIVATION()
    #define RBA_FROSSYNC_SETTIMER(AdvanceCounter_Cbk)  (AdvanceCounter_Cbk)();
#endif


/* CLOSE INCLUDE PROTECTION */
#endif

/* <BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.8.4.0; 0     10.04.2015 RNN6KOR
*   CSCRM00818776 : Null warning fix
* 
* AR40.8.0.0; 1     21.11.2014 ABB2ABT
*   added missing extern
* 
* AR40.8.0.0; 0     18.11.2014 IE83ABT
*   rba_FrOsSync: added cc-as meas-blocks
* 
* AR40.7.0.0; 0     05.06.2014 HSR3KOR
*   CSCRM00589796 - Duplicate Mainfunction created for BSWMD
* 
* AR40.5.2.0; 0     27.09.2013 IE83ABT
*   Updated documentation.
*   Added comments.
* 
* 01.02.00; 3     30.07.2013 IE83ABT
*   Introduced explicit synchronization
* 
* 01.02.00; 2     26.06.2013 IE83ABT
*   correction of MemMap review findings
* 
* 01.02.00; 1     15.05.2013 IE83ABT
*   introduction of memmap
* 
* 01.02.00; 0     21.11.2012 SHS4KOR
*   CSCRM00436521
* 
* 01.01.00; 1     12.06.2012 IE83ABT
*   correct history comment
* 
* $
*********************************************************************************************************
</BASDKey>*/
/*<BASDKey>
**********************************************************************************************************************
* End of header file: rba_FrOsSync.h
**********************************************************************************************************************
</BASDKey>*/
