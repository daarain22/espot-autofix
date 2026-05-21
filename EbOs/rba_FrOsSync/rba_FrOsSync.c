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
* $Class_____:C$
* $Name______:rba_FrOsSync$
* $Variant___:AR40.9.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/***************** MANDATORY_INTERFACES ***************************************/
#include "Std_Types.h"

/***************** USED_INTERFACES ********************************************/
#include "rba_FrOsSync.h"
#include "rba_FrOsSync_Prv.h"
#include "rba_FrOsSync_SchM.h"

#if (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_OFF)
/******************************************************************************/
/** Function : rba_FrOsSync_MainFunction                                     **/
/** Description : Function which called from RTE 10ms task,                  **/
/**               when rba_FrOsSync disabled                                 **/
/******************************************************************************/
void rba_FrOsSync_MainFunction(void)
{
    /* Dummy function */
}

#endif

#if (RBA_FROSSYNC_STRATEGY != RBA_FROSSYNC_STRATEGY_OFF)

/******************** GLOBAL VARIABLE DEFINITON *******************************/
#define RBA_FROSSYNC_START_SEC_VAR_CLEARED
#include "rba_FrOsSync_MemMap.h"
rba_FrOsSync_internal_t rba_FrOsSync_st;
#if (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_EXPLICIT)
uint32 rba_FrOsSync_SystemTimerMatch;
uint32 rba_FrOsSync_SyncTaskActivationTime;
#endif
#define RBA_FROSSYNC_STOP_SEC_VAR_CLEARED
#include "rba_FrOsSync_MemMap.h"



#define RBA_FROSSYNC_START_SEC_CODE
#include "rba_FrOsSync_MemMap.h"
/******************************************************************************/
/** Function: rba_FrOsSync_GetTaskCounter                                    **/
/** Description: Returns the rba_FrOsSync task counter                       **/
/******************************************************************************/
uint32 rba_FrOsSync_GetTaskCounter(void)
{
    return rba_FrOsSync_st.TaskCounter;
}


/******************************************************************************/
/** Function: rba_FrOsSync_GetState                                          **/
/** Description: Returns the rba_FrOsSync state                              **/
/******************************************************************************/
rba_FrOsSync_StateMachine_t rba_FrOsSync_GetState(void)
{
    return rba_FrOsSync_st.StateMachine_N;
}


/******************************************************************************/
/** Function:                                                                **/
/** Description:                                                             **/
/******************************************************************************/
LOCAL_INLINE uint32 rba_FrOsSync_CountLeadingZero(uint32 Input_u32)
{
    uint32 numLeadingZero_u32;

    /* count leading zeros */
    numLeadingZero_u32 = 0u;

    while(Input_u32 != 0u)
    {
        Input_u32 >>= 1u;
        numLeadingZero_u32++;
    }

    return numLeadingZero_u32;
}


/******************************************************************************/
/** Function: rba_FrOsSync_GetState                                          **/
/** Description: Returns the rba_FrOsSync state                              **/
/******************************************************************************/
void rba_FrOsSync_Init(void)
{
    /* MT2T conversion initialization */
    {
        uint32 shift;
        uint32 factor_LeadingZero = rba_FrOsSync_CountLeadingZero(((uint32)RBA_FROSSYNC_TIMERTICKSPERUS*RBA_FROSSYNC_FRCYCLEDURATION)/(RBA_FROSSYNC_MACROTICKSPERCYCLE));
        uint32 max_LeadingZero = rba_FrOsSync_CountLeadingZero(RBA_FROSSYNC_FULL_CYCLE_REPETITION_MT);

        if(factor_LeadingZero > 0u)
        {
            shift = (31u - factor_LeadingZero) - max_LeadingZero;
        }
        else // == 0
        {
            uint32 inverseFactor_LeadingZero = rba_FrOsSync_CountLeadingZero((RBA_FROSSYNC_MACROTICKSPERCYCLE)/((uint32)RBA_FROSSYNC_TIMERTICKSPERUS*RBA_FROSSYNC_FRCYCLEDURATION));
            shift = (31u + (inverseFactor_LeadingZero - 1u)) - max_LeadingZero;
        }

        rba_FrOsSync_st.MT2T_divisor = 1u<<shift;
        rba_FrOsSync_st.MT2T_factor = ((sint32)(((uint32)RBA_FROSSYNC_TIMERTICKSPERUS*RBA_FROSSYNC_FRCYCLEDURATION)<<shift))/((sint32)RBA_FROSSYNC_MACROTICKSPERCYCLE);
    }

    /* T2MT conversion initialization */
    {
        uint32 shift;
        uint32 factor_LeadingZero = rba_FrOsSync_CountLeadingZero((RBA_FROSSYNC_MACROTICKSPERCYCLE)/(RBA_FROSSYNC_TICKSPERCYCLE));
        uint32 max_LeadingZero = rba_FrOsSync_CountLeadingZero((uint32)RBA_FROSSYNC_TIMERTICKSPERSYNCTASK);

        if(factor_LeadingZero > 0u)
        {
            shift = (32u - factor_LeadingZero) - max_LeadingZero;
        }
        else // == 0
        {
            uint32 inverseFactor_LeadingZero = rba_FrOsSync_CountLeadingZero((RBA_FROSSYNC_TICKSPERCYCLE)/(RBA_FROSSYNC_MACROTICKSPERCYCLE));
            shift = (32u + (inverseFactor_LeadingZero - 1u)) - max_LeadingZero;
        }

        rba_FrOsSync_st.T2MT_divisor = 1u<<shift;
        rba_FrOsSync_st.T2MT_factor = (uint32)((uint32)(RBA_FROSSYNC_MACROTICKSPERCYCLE)<<shift)/RBA_FROSSYNC_TICKSPERCYCLE;
    }

    rba_FrOsSync_st.CCValue_UB = 0;
    rba_FrOsSync_st.MTValue_UW = 0;
    rba_FrOsSync_st.CurrentFrTime_MT_UL = 0;
    rba_FrOsSync_st.TargetFrTime_MT_UL = 0;
    rba_FrOsSync_st.NextSyncTask_Ticks_UL = 0;
    rba_FrOsSync_st.NextSyncTask_MT_UL = 0;
    rba_FrOsSync_st.TimeOffsetNormed_MT_SL = 0;
    rba_FrOsSync_st.TimerCorr_ET_SL = 0;
    rba_FrOsSync_st.TaskCounter = 0xFFFFFFFFU;  /* the internal counter must begin with 0 */
    rba_FrOsSync_st.StateMachine_N = RBA_FROSSYNC_STATEMACHINE_NOTSYNC_N;
}


/********************************************************************/
/** rba_FrOsSync_TimerCorrection_SL                                **/
/** Input parameter: - Target time (in MT)                         **/
/**                  - Current time (in MT)                        **/
/** Returns the correction offset (in MT)                          **/
/**       - return value > 0 --> accelerate ECU timer              **/
/**       - return value < 0 --> decelerate ECU timer              **/
/********************************************************************/
LOCAL_INLINE sint32 rba_FrOsSync_TimerCorrection_SL(uint32 TargetFrTime, uint32 CurrentFrTime)
{
    sint32 RetVal;
    sint32 TimeDiff;
    sint32 TimeDiffOpposite;

    //Difference between target and current time
    TimeDiff = (sint32)(TargetFrTime - CurrentFrTime);

    //Opposite of the time difference
    TimeDiffOpposite = -TimeDiff;

    if (TimeDiff > 0)
    {
        //Time rest to the next target time
        sint32 TimeRest = (sint32)RBA_FROSSYNC_FULL_CYCLE_REPETITION_MT - TimeDiff;

        if (TimeRest > (sint32)RBA_FROSSYNC_SWITCHPOINT_MT)
        {
            RetVal = TimeDiffOpposite;
        }
        else
        {
            RetVal = TimeRest;
        }
    }
    else
    {
        //Time rest to the next target time
        sint32 TimeRest = TimeDiffOpposite - (sint32)RBA_FROSSYNC_FULL_CYCLE_REPETITION_MT;

        if (TimeDiffOpposite < (sint32)RBA_FROSSYNC_SWITCHPOINT_MT)
        {
            RetVal = TimeDiffOpposite;
        }
        else
        {
            RetVal = TimeRest;
        }
    }

    return RetVal;
}


/******************************************************************************/
/** rba_FrOsSync_GetOffsetCorrection_SL                                      **/
/** TaskCnt (input): Task counter                                            **/
/** *CorrectionPtr (output): Correction to be applied on the system          **/
/** Returns TRUE if the OS and the Fr bus are synchronized                   **/
/******************************************************************************/
LOCAL_INLINE boolean rba_FrOsSync_GetOffsetCorrection_SL(uint32 TaskCnt, sint32 *CorrectionPtr)
{
    uint32 TimerCorr_ET_AbsVal;
    sint32 TimerCorr_ET;
    boolean RetVal = FALSE;

    /* Convert time to next synchronization task from ET to MT */
    rba_FrOsSync_st.NextSyncTask_MT_UL = RBA_FROSSYNC_CONVERSION_T2MT(rba_FrOsSync_st.NextSyncTask_Ticks_UL);

    /* Convert current FR time in MT and norm it*/
    rba_FrOsSync_st.CurrentFrTime_MT_UL = (   (rba_FrOsSync_st.CCValue_UB * RBA_FROSSYNC_MACROTICKSPERCYCLE)  /* conversion of the current cycle in MT */
                                         + rba_FrOsSync_st.MTValue_UW                                     /* current MT value                      */
                                         + rba_FrOsSync_st.NextSyncTask_MT_UL                            /* time to next activation               */
                                    ) % ((uint32)RBA_FROSSYNC_MACROTICKSPERCYCLE * RBA_FROSSYNC_APP_CYCLE_REPETITION);

    /* Convert target FR time in MT */
    rba_FrOsSync_st.TargetFrTime_MT_UL  = (uint32)((((RBA_FROSSYNC_TARGETBASECYCLE_MODULO + TaskCnt + (1*RBA_FROSSYNC_SYNCTASK)) % RBA_FROSSYNC_APP_CYCLE_REPETITION) * RBA_FROSSYNC_MACROTICKSPERCYCLE)
                                                 + RBA_FROSSYNC_TARGETMT
                                            ) % ((uint32)RBA_FROSSYNC_MACROTICKSPERCYCLE * RBA_FROSSYNC_APP_CYCLE_REPETITION);

    /* Set direction of the correction */
    rba_FrOsSync_st.TimeOffsetNormed_MT_SL = rba_FrOsSync_TimerCorrection_SL(rba_FrOsSync_st.TargetFrTime_MT_UL, rba_FrOsSync_st.CurrentFrTime_MT_UL);

    /* Conversion MT -> Ecu Ticks */
    TimerCorr_ET = RBA_FROSSYNC_CONVERSION_MT2T(rba_FrOsSync_st.TimeOffsetNormed_MT_SL);

    /* -20us < correction < 20us */
    TimerCorr_ET_AbsVal = RBA_FROSSYNC_ABS_VALUE(TimerCorr_ET);

    /* Check if the Flexray clock and the local clock are synchronized */
    if(TimerCorr_ET_AbsVal < RBA_FROSSYNC_TICKS20US)
    {
        RetVal = TRUE;
    }

    /* final correction */
    *CorrectionPtr = TimerCorr_ET;

    return RetVal;
}


/******************************************************************************/
/** rba_FrOsSync_SyncScheduleTableRel                                        **/
/**                                                                          **/
/******************************************************************************/
#if (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_EXPLICIT)

LOCAL_INLINE void rba_FrOsSync_SyncScheduleTableRel(sint32 Delta)
{
    if(Delta > (sint32)RBA_FROSSYNC_MAXADAPTATION)
    {
        Delta = (sint32)RBA_FROSSYNC_MAXADAPTATION;
    }
    else if(Delta < (sint32)(-RBA_FROSSYNC_MAXADAPTATION))
    {
        Delta = (sint32)(-RBA_FROSSYNC_MAXADAPTATION);
    }
    else
    {
     /* To remove QAC warning */
    }

    (void)Os_SyncScheduleTableRel(RBA_FROSSYNC_SCHEDULETABLE, Delta);
}
#endif


/******************************************************************************/
/** Function : rba_FrOsSync_MainFunction                                     **/
/** Description : Must be called every RBA_FROSSYNC_SYNCTASK*5ms             **/
/******************************************************************************/
void rba_FrOsSync_MainFunction(void)
{
    boolean l_FrOsSync_FrTimeAvailable_B;
    boolean l_FrOsSync_Synchronized_B = FALSE;
    uint32  l_FrOsSync_TaskCnt_Modulo_UL;

    rba_FrOsSync_st.TaskCounter++;

    /* Get rba_FrOsSync internal counter (modulo app cycle) */
    l_FrOsSync_TaskCnt_Modulo_UL = ((RBA_FROSSYNC_SYNCTASK*rba_FrOsSync_st.TaskCounter) % RBA_FROSSYNC_APP_CYCLE_REPETITION);

    /* Getting FlexRay an local time data must occure under interrupt lock */
    {
        rba_FrOsSync_SuspendInt();

        /* Get FlexRay availability and time (CCV and MT) */
        l_FrOsSync_FrTimeAvailable_B = rba_FrOsSync_GetFrTime(&rba_FrOsSync_st.CCValue_UB, &rba_FrOsSync_st.MTValue_UW);

        /* Get time in ECU Ticks (ET) till the beginning of the next synchronization task */
        rba_FrOsSync_st.NextSyncTask_Ticks_UL = rba_FrOsSync_GetTickOffsetToNextSyncTask();

        rba_FrOsSync_ResumeInt();
    }

    /****************************************************************************/
    /**************************  State Machine  *********************************/
    /****************************************************************************/
    switch(rba_FrOsSync_st.StateMachine_N)
    {
        /*------------------------------------------------------------------------*/
        /*                           Not Initialized                              */
        /*------------------------------------------------------------------------*/
        case RBA_FROSSYNC_STATEMACHINE_NOTINIT_N:
        {
            // do nothing
        }
        break;


        /*------------------------------------------------------------------------*/
        /*                           Not Synchronized                             */
        /*------------------------------------------------------------------------*/
        case RBA_FROSSYNC_STATEMACHINE_NOTSYNC_N:
        {
            /* is Fr available? */
            if(l_FrOsSync_FrTimeAvailable_B != FALSE)
            {
                /* Get the offset correction and synchronization state */
                (void)rba_FrOsSync_GetOffsetCorrection_SL(l_FrOsSync_TaskCnt_Modulo_UL, &rba_FrOsSync_st.TimerCorr_ET_SL);

                /* Set Correction with Offset in ECU Ticks as parameter */
                #if (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_EXPLICIT)
                rba_FrOsSync_SyncScheduleTableRel(rba_FrOsSync_st.TimerCorr_ET_SL);
                #elif (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_IMPLICIT)
                rba_FrOsSync_AdaptTimeBase(rba_FrOsSync_st.TimerCorr_ET_SL);
                #endif

				/* as Fr available, set the state machine to "Synchro Active" */
                rba_FrOsSync_st.StateMachine_N = RBA_FROSSYNC_STATEMACHINE_SYNCACTIVE_N;
            }
        }
        break;


        /*------------------------------------------------------------------------*/
        /*                         Synchronization Active                         */
        /*------------------------------------------------------------------------*/
        case RBA_FROSSYNC_STATEMACHINE_SYNCACTIVE_N:
        {
			/* is FR available? */
        	if(l_FrOsSync_FrTimeAvailable_B != FALSE)
        	{
        	    /* Get the offset correction and synchronization state */
        	    l_FrOsSync_Synchronized_B = rba_FrOsSync_GetOffsetCorrection_SL(l_FrOsSync_TaskCnt_Modulo_UL, &rba_FrOsSync_st.TimerCorr_ET_SL);

        	    /* Set Correction with Offset in ECU Ticks as parameter */
        	    if (l_FrOsSync_Synchronized_B != FALSE)
        	    {
        	        /* in this case: |target time - current time| < 20us */
        	        rba_FrOsSync_st.StateMachine_N = RBA_FROSSYNC_STATEMACHINE_SYNCHRONIZED_N;

        	        /* Synchronized state notification */
        	        rba_FrOsSync_SynchronizedCbk(rba_FrOsSync_st.CCValue_UB, rba_FrOsSync_st.MTValue_UW);
        	    }

				#if (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_EXPLICIT)
				rba_FrOsSync_SyncScheduleTableRel(rba_FrOsSync_st.TimerCorr_ET_SL);
				#elif (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_IMPLICIT)
				rba_FrOsSync_AdaptTimeBase(rba_FrOsSync_st.TimerCorr_ET_SL);
				#endif
        	}
            else
            {
                /* if not, set the state machine to "Not Synchro" */
                rba_FrOsSync_st.StateMachine_N = RBA_FROSSYNC_STATEMACHINE_NOTSYNC_N;
            }
        }
        break;


        /*------------------------------------------------------------------------*/
        /*                            Synchronized                                */
        /*------------------------------------------------------------------------*/
        case RBA_FROSSYNC_STATEMACHINE_SYNCHRONIZED_N:
        {
            /* is FR available? */
            if(l_FrOsSync_FrTimeAvailable_B != FALSE)
            {
                /* Get the offset correction and synchronization state */
                l_FrOsSync_Synchronized_B = rba_FrOsSync_GetOffsetCorrection_SL(l_FrOsSync_TaskCnt_Modulo_UL, &rba_FrOsSync_st.TimerCorr_ET_SL);

                /* Set Correction with Offset in ECU Ticks as parameter */
                if (l_FrOsSync_Synchronized_B == FALSE)
                {
                	/* in this case: |target time - current time| > 20us */
                	rba_FrOsSync_st.StateMachine_N = RBA_FROSSYNC_STATEMACHINE_SYNCACTIVE_N;
                }

				#if (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_EXPLICIT)
				rba_FrOsSync_SyncScheduleTableRel(rba_FrOsSync_st.TimerCorr_ET_SL);
				#elif (RBA_FROSSYNC_STRATEGY == RBA_FROSSYNC_STRATEGY_IMPLICIT)
				rba_FrOsSync_AdaptTimeBase(rba_FrOsSync_st.TimerCorr_ET_SL);
				#endif
            }
            else
            {
                /* if not, set the state machine to "Not Synchro" */
                rba_FrOsSync_st.StateMachine_N = RBA_FROSSYNC_STATEMACHINE_NOTSYNC_N;
            }
        }
        break;


        default:
        { /* MISRA */ }
        break;
    }
    /* State Machine: End */
}

#define RBA_FROSSYNC_STOP_SEC_CODE
#include "rba_FrOsSync_MemMap.h"


/***************************************************
* MEASUREMENT BLOCKS (for CC-AS only)
****************************************************/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.StateMachine_N*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.TaskCounter*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.CCValue_UB*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.MTValue_UW*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.CurrentFrTime_MT_UL*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.TargetFrTime_MT_UL*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.NextSyncTask_Ticks_UL*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.NextSyncTask_MT_UL*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.TimeOffsetNormed_MT_SL*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.TimerCorr_ET_SL*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.MT2T_factor*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.MT2T_divisor*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.T2MT_factor*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=rba_FrOsSync_st.T2MT_divisor*/
/*COMMENT=TaskBaseCtrlx1*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

#endif

/* <BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.9.0.0; 0     17.06.2015 SEK6KOR
*   MISRA2012:update
* 
* AR40.8.0.0; 1     02.12.2014 ABB2ABT
*   fixed MT comment
* 
* AR40.8.0.0; 0     18.11.2014 IE83ABT
*   rba_FrOsSync: added cc-as meas-blocks
* 
* AR40.7.0.0; 0     05.06.2014 HSR3KOR
*   CSCRM00589796 - Duplicate Mainfunction created for BSWMD
* 
* 02.04.00; 8     22.11.2013 HSR3KOR
*   cscrm00589194 - Review changes updated
* 
* 02.04.00; 7     18.11.2013 HSR3KOR
*   CSCRM00589194 - remove the declaration of function SyncScheduleTableRel()
* 
* 02.04.00; 6     10.10.2013 HSR3KOR
*   code optimization done(CSCRM00578266)
* 
* 02.04.00; 5     05.08.2013 IE83ABT
*   introduction of code generation
* 
* 02.04.00; 4     30.07.2013 IE83ABT
*   Introduced explicit synchronization
* 
* 02.04.00; 3     26.06.2013 IE83ABT
*   correction of MemMap review findings
* 
* $
*********************************************************************************************************
</BASDKey>*/

