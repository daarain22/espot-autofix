/*<BASDKey>
 ***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_Runtime$
 * $Class_____:H$
 * $Name______:rba_Runtime_Types$
 * $Variant___:AR40.6.2.0$
 * $Revision__:0$
 ***********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_RUNTIME_TYPES_H_
#define RBA_RUNTIME_TYPES_H_

/*!
 * \rba_comp rba_Runtime
 * \ingroup EbOS
 *  @{
 */


/*! \file
 *
 * \brief Runtime measurement types header
 */


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "Std_Types.h"


/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
 */


/********************************************************************
* The following data types are defined in "Rte_rba_Runtime_Type.h".
* If the project has no RTE, please use the template "Rte_rba_Runtime_Type.h_tpl".
*  - rba_Runtime_InputValues_tst
*  - rba_Runtime_OutputValues_tst
*  - rba_Runtime_Output_tst
*  - rba_Runtime_TaskMonitoring_tst
*  - rba_Runtime_Input_tst
*  - rba_Runtime_OutputCore_tst
********************************************************************/



/**********************
 * MT measure element *
 **********************/

/* Simple structure for MT measurements */
typedef struct
{
    /* Runtime, only updated from outside measure in reentrant case */
    uint32 tiActRT_u32;
    uint32 tiMinRT_u32;
    uint32 tiMaxRT_u32;

    /* Call distance, only updated from outside measure in reentrant case */
    uint32 tiActCD_u32;

    /* Call counter, reentrant calls not included */
    uint32 ctCalls_u32;

    /* Internal values */
    /* Start timestamp of current call of the free running counter */
    uint32 tiCallBeginFree_u32;

    /* Start timestamp of current call of the net runtime timestamp from Os_GetExecutionTime */
    uint32 tiCallBegin_u32;

    /* Id/timestamp for interrupt correction */
    uint32 intCorr_u32;
} rba_Runtime_MTValues_t;

/* Structure per core in conjunction with reentrant/protected measurements */
typedef struct
{
    /* Measure structure */
    rba_Runtime_MTValues_t data_st;

    /* Reentrant call count */
    uint32 ctReentCalls_u32;

    /* Internal values */
    /* Context ID, must be volatile to enforce the implemented load/store order */
    volatile uint32 contextID_u32;
} rba_Runtime_MTValuesPerCore_tst;

/* Array of structure in conjunction with reentrant measurements */
typedef rba_Runtime_MTValuesPerCore_tst rba_Runtime_MTValuesReentrant_t[RBA_RUNTIME_NUM_CORES];

/* Calibrate, set only from MTInit process (no core dependency) */
typedef uint32 rba_Runtime_MTCalibrate_tu32;


#ifdef RBA_RUNTIME_RTENOTUSED

/****************************
 * Task monitoring elements *
 ****************************/

/* Result values from task monitoring */
typedef struct
{
    /* Runtime */
    uint32 tiCurRT_u32;
    uint32 tiMinRT_u32;
    uint32 tiMaxRT_u32;

    /* Response time (activation to end) */
    uint32 tiCurResponseT_u32;
    uint32 tiMinResponseT_u32;
    uint32 tiMaxResponseT_u32;

    /* Call counter */
    uint32 ctCallsTotal_u32;

# if (RBA_RUNTIME_MON_TASK_STAT == STD_ON)
    /* Runtime */
    uint32 tiAvrgRT_u32;
    /* Call counter */
    uint32 ctCalls_u32;

    /* Internal elements for average and load calculation */
    struct
    {
        uint32 tiAccuRT_u32;
        uint32 ctBeginCalls_u32;
        uint32 tiBeginFree_u32;
    } internal_st;

    /* Load (0x10000 would be 100%) */
    uint16 loadPer64k_u16;

    /* Which sample has generated average, calls and system load */
    uint8 ctSampleProcessed_u8;
# endif

} rba_Runtime_TaskMonitoring_tst;



/***************************
 * Isr monitoring elements *
 ***************************/

/* Result values from task monitoring */
typedef struct
{
    /* Runtime */
    uint32 tiCurRT_u32;
    uint32 tiMinRT_u32;
    uint32 tiMaxRT_u32;

    /* Call counter */
    uint32 ctCallsTotal_u32;

# if (RBA_RUNTIME_MON_ISR_STAT == STD_ON)
    /* Runtime */
    uint32 tiAvrgRT_u32;
    /* Call counter */
    uint32 ctCalls_u32;

    /* Internal elements for average and load calculation */
    struct
    {
        uint32 tiAccuRT_u32;
        uint32 ctBeginCalls_u32;
        uint32 tiBeginFree_u32;
    } internal_st;

    /* Load (0x10000 would be 100%) */
    uint16 loadPer64k_u16;

    /* Which sample has generated average, calls and system load */
    uint8 ctSampleProcessed_u8;
# endif

} rba_Runtime_IsrMonitoring_tst;

#endif /* #ifdef RBA_RUNTIME_RTENOTUSED */

#if (RBA_RUNTIME_CTRL == STD_ON)

#ifdef RBA_RUNTIME_RTENOTUSED

/**************************
 * Configuration elements *
 **************************/

/* Type definition of the input for one active measurement */
typedef struct
{
    /* ID or pointer to select the measure item */
    uint32 idElement_u32;

    /* Index of task is 0..OS_NUM_TASKS-1  if bit 15 is not set
     * Index of  ISR is 0..OS_NUM_ISRS-1   if bit 15 is set
     * Disable dependency if greater (so set to 0xffff to disable it) */
    uint16 idTask_u16;
} rba_Runtime_InputValues_tst;

/* Type definition of the whole input */
typedef struct
{
    /* An input structure for each possible concurrent measurement */
    rba_Runtime_InputValues_tst configs_ast[RBA_RUNTIME_CTRL_CONC_MSRS];

    /* Duration for the samples, unit is defined through call frequency of main function.
     * When this value switches from 0 to x a sample will start
     * Value from 1..255  inits the trigger mode -> frontend will signal when it is ready to
     *                    receive new data, but the specified sample time will be preserved
     *  */
    uint8 tiSampleTime_u8;

    /* Trigger counter, must be set to ctSample from output to trigger next sample */
    uint8 ctTrigger_u8;
} rba_Runtime_Input_tst;


/********************
 * Visible elements *
 ********************/

/* Type definition of the output of one active measurement */
typedef struct
{
    /* Runtime */
    uint32 tiAvrgRT_u32;
    uint32 tiMinRT_u32;
    uint32 tiMaxRT_u32;

    /* Call distance */
    uint32 tiAvrgCD_u32;
    uint32 tiMinCD_u32;
    uint32 tiMaxCD_u32;

    /* Call counter */
    uint32 ctCalls_u32;
    /* Call counter of reentrant calls (also included in ctCalls_u32) */
    uint32 ctReentCalls_u32;
} rba_Runtime_OutputValues_tst;

/* Type definition of the output of one core */
typedef struct
{
    /* An output structure for each possible concurrent measurement */
    rba_Runtime_OutputValues_tst results_ast[RBA_RUNTIME_CTRL_CONC_MSRS];

    /* Duration of the last sample */
    uint32 tiSampleDuration_u32;
} rba_Runtime_OutputCore_tst;

/* Type definition of the whole output (this can be in really slow memory) */
typedef struct
{
    /* An output structure for each possible concurrent measurement */
    rba_Runtime_OutputCore_tst cores_ast[RBA_RUNTIME_NUM_CORES];

    /* Synchronisation counter, incremented after all output values are valid */
    uint8 ctSample_u8;
} rba_Runtime_Output_tst;


# endif /* #ifdef RBA_RUNTIME_RTENOTUSED */


/********************************************
 * Internal elements for controlled measure *
 ********************************************/

/* Type definition of constant in flash to deliver informations to the frontend */
typedef struct
{
    uint32 endiannessDetection_u32;
    uint32 ticksPerSecond_u32;
    uint8 samplesPerSecond_u8;
    uint8 protocolVersion_u8;
    uint8 concurrentMeasures_u8;
    uint8 numberOfCores_u8;
} rba_Runtime_CtrlInfo_tst;

/* Type definition of the input backup for one active measurement */
typedef struct
{
    /* ID or pointer to select the measure item */
    uint32 idElement_u32;

    /* ID (pointer to OS internal structure member) of dependent task or ISR */
    uint32 idTask_u32;

    /* Backup of ID for detection of end of idle measure */
    uint32 idElementLastSample_u32;
} rba_Runtime_InternalInputValues_tst;

/* Type definition of internal values needed for one active measurement */
typedef struct
{
    /* Mirror of output values, will be updated while measure is running and copied to output when sample is ready */
    /* Runtime */
    uint32 tiAccuRT_u32;
    uint32 tiMinRT_u32;
    uint32 tiMaxRT_u32;
    /* Call counter for runtime (without reentrant calls) */
    uint32 ctCallsRT_u32;

    /* Call distance */
    uint32 tiAccuCD_u32;
    uint32 tiMinCD_u32;
    uint32 tiMaxCD_u32;
    /* Reentrant call counter
     * - MSB is used to signal the trigger function that a measured element is active
     * - Will be set to RBA_RUNTIME_MAX_U32 if call distance holds response time */
    uint32 ctReentCalls_u32;

    /* Start timestamp of current call of the free running counter */
    uint32 tiCallBeginFree_u32;

    /* Start timestamp of current call of the net runtime timestamp from Os_GetExecutionTime
     * - Is 0 if the measured element is not active */
    uint32 tiCallBegin_u32;

    /* Id/timestamp for interrupt correction */
    uint32 intCorr_u32;
} rba_Runtime_InternalValues_tst;

/* Type definition for one core of the internal values */
typedef struct
{
    /* Mirror of output values, will be updated while measure is running and copied to output
     * when sample is ready */
    rba_Runtime_InternalValues_tst data_ast[RBA_RUNTIME_CTRL_CONC_MSRS];

#if (RBA_RUNTIME_NUM_CORES != 1)
    /* ID or pointer to select the measure item of this core to check if the buffer is valid for SW measure
     * between MainFunction and processing of cross core command */
    uint32 idElement_au32[RBA_RUNTIME_CTRL_CONC_MSRS];
#endif

    /* Start timestamp of current sample */
    uint32 tiSampleBegin_u32;

    /* Calibration value for net runtime measure */
    uint32 tiCalib_u32;
} rba_Runtime_InternalCore_tst;

/* Type definition of the whole internal values */
typedef struct
{
    /* Backup of input values */
    rba_Runtime_InternalInputValues_tst input_ast[RBA_RUNTIME_CTRL_CONC_MSRS];

    /* All data that must be stored per core */
    rba_Runtime_InternalCore_tst cores_ast[RBA_RUNTIME_NUM_CORES];
} rba_Runtime_Internal_tst;

#endif /* #if (RBA_RUNTIME_CTRL == STD_ON) */

/*<BASDKey>
 ***********************************************************************************************************************
 * End of header file: $Name___:$
 ***********************************************************************************************************************
</BASDKey>*/

/*! @} */

#endif /* RBA_RUNTIME_TYPES_H_ */
