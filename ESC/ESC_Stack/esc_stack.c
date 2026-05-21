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

/**
 ***************************************************************************************************
 * \moduledescription
 *
 * esc_stack.c
 *
 * Engine Synchronized Schedule Controller - sample-time-stack handling
 *
 * \scope INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "esc_stack_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define ESC_ERRPUSHBIT      0x01
#define ESC_ERRPOPBIT       0x02

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

#ifndef ESC_SYNCTASK_SC
    #error >>>>> 'ESC_SYNCTASK_SC not defined'
#endif

#ifndef RBA_BSWSRV_MAX_PHYS_CORE
    #error >>>>> 'RBA_BSWSRV_MAX_PHYS_CORE not defined'
#endif


/*
 ***************************************************************************************************
 * Prototype definition
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#ifdef RBA_MEMLAY_DATA_RAM_ALL
    /* use CPU instanced memory. IFX supports this in hardware. For JDP it is emulated with small addressing */
    #  if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    #    if (__GNUC__ >= 4)


    sint32 ESC_tiSampStack[ESC_DT_NESTING_DEPTH]    __attribute__ ((asection(".zbss.ram_all.a4","f=awBz")));
    sint8  ESC_ctStackPtr   __attribute__ ((asection(".zbss.ram_all.a1","f=awBz")));
    uint8  ESC_stErr        __attribute__ ((asection(".zbss.ram_all.a1","f=awBz")));

    sint32 ESC_tiSampling   __attribute__ ((asection(".zbss.ram_all.a4","f=awBz")));
    sint32 ESC_tiSampling_s __attribute__ ((asection(".zbss.ram_all.a4","f=awBz")));

    #    else

    sint32 ESC_tiSampStack[ESC_DT_NESTING_DEPTH] __attribute__ ((asection(".zbss.ram_all.a4","f=awz")));
    sint8  ESC_ctStackPtr  __attribute__ ((asection(".zbss.ram_all.a1","f=awz")));
    uint8  ESC_stErr       __attribute__ ((asection(".zbss.ram_all.a1","f=awz")));

    sint32 ESC_tiSampling __attribute__ ((asection(".zbss.ram_all.a4","f=awz")));
    sint32 ESC_tiSampling_s __attribute__ ((asection(".zbss.ram_all.a4","f=awz")));


    #endif


    #  else

    sint32 ESC_tiSampStack[ESC_DT_NESTING_DEPTH] __attribute__ ((asection(".sbss.ram_all.a4","f=awBs")));
    sint8  ESC_ctStackPtr  __attribute__ ((asection(".sbss.ram_all.a1","f=awBs")));
    uint8  ESC_stErr       __attribute__ ((asection(".sbss.ram_all.a1","f=awBs")));

    sint32 ESC_tiSampling __attribute__ ((asection(".sbss.ram_all.a4","f=awBs")));
    sint32 ESC_tiSampling_s __attribute__ ((asection(".sbss.ram_all.a4","f=awBs")));

    #  endif


/* just to be able to read/modify the data by debugger or other cores. Index uses logical core numbering */
uint8*  ESC_stErr_CoreData_capst[RBA_BSWSRV_MAX_PHYS_CORE] =
{
    (uint8*)((((uint32)&ESC_stErr) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM0_START),
    #ifdef RBA_MEMLAY_RAM1_START
        (uint8*)((((uint32)&ESC_stErr) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM1_START),
    #endif
    #ifdef RBA_MEMLAY_RAM2_START
        (uint8*)((((uint32)&ESC_stErr) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM2_START),
    #endif
};

sint8*  ESC_ctStackPtr_CoreData_capst[RBA_BSWSRV_MAX_PHYS_CORE] =
{
    (sint8*)((((uint32)&ESC_ctStackPtr) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM0_START),
    #ifdef RBA_MEMLAY_RAM1_START
    (sint8*)((((uint32)&ESC_ctStackPtr) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM1_START),
    #endif
    #ifdef RBA_MEMLAY_RAM2_START
    (sint8*)((((uint32)&ESC_ctStackPtr) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM2_START),
    #endif
};

sint32*  ESC_tiSampStack_CoreData_capst[RBA_BSWSRV_MAX_PHYS_CORE] =
{
    (sint32*)((((uint32)&ESC_tiSampStack) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM0_START),
    #ifdef RBA_MEMLAY_RAM1_START
        (sint32*)((((uint32)&ESC_tiSampStack) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM1_START),
    #endif
    #ifdef RBA_MEMLAY_RAM2_START
        (sint32*)((((uint32)&ESC_tiSampStack) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM2_START),
    #endif
};

sint32*  ESC_tiSampling_CoreData_capst[RBA_BSWSRV_MAX_PHYS_CORE] =
{
    (sint32*)((((uint32)&ESC_tiSampling) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM0_START),
    #ifdef RBA_MEMLAY_RAM1_START
        (sint32*)((((uint32)&ESC_tiSampling) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM1_START),
    #endif
    #ifdef RBA_MEMLAY_RAM2_START
        (sint32*)((((uint32)&ESC_tiSampling) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM2_START),
    #endif
};

sint32*  ESC_tiSampling_s_CoreData_capst[RBA_BSWSRV_MAX_PHYS_CORE] =
{
    (sint32*)((((uint32)&ESC_tiSampling_s) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM0_START),
    #ifdef RBA_MEMLAY_RAM1_START
        (sint32*)((((uint32)&ESC_tiSampling_s) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM1_START),
    #endif
    #ifdef RBA_MEMLAY_RAM2_START
        (sint32*)((((uint32)&ESC_tiSampling_s) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM2_START),
    #endif
};

#endif

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * ESC_Stack Init-process
 *
 * detailed description of function: This function is called in the ini-Task and sets all necessary
 * variables of the ESC_Stack to defined values.
 *
 * \usedresources
 ***************************************************************************************************
 */

void ESC_Stack_Proc_Ini(void)
{
    ESC_tiSampStack[0] = MAXSINT32;
    // reset error flags
    ESC_stErr = 0;
}

/**
 ***************************************************************************************************
 * ESC process, restores the sample time from the sample-time-stack
 *
 * detailed description of function: This function restores the sample time from the sample-time-
 * stack. This is necessary if the task in which the sample-time was used interrupted a task with
 * lower priority. If a stack underflow occurs the first entry is used to restore ESC_tiSampling, an
 * error bit is set.
 *
 * \usedresources
 ***************************************************************************************************
 */
void ESC_PopSampTime_Proc(void)
{
    ESC_ctStackPtr--;

    if (ESC_ctStackPtr < 0)
    {
        // stack underflow
        ESC_ctStackPtr = 0;
        SrvB_SetBitU8(&ESC_stErr, ESC_ERRPOPBIT);
    }

    ESC_tiSampling     = ESC_tiSampStack[ESC_ctStackPtr];
    ESC_tiSampling_s   = ESC_tiSampling;
}




/**
 ***************************************************************************************************
 * ESC function, stores the sample time to the sample-time-stack
 *
 * ATTENTION: function is reentrant and allows interruption at any point with call of itself.
 *
 * detailed description of function: The following function writes, the sample-times to
 * the sample-time-stack and to DT(ESC_tiSampling).
 * Depending on the value of the parameter the given time or the segment-time or the partial-
 * segment-time is written to the stack.
 * If a stack overflow occurs the time is written to the highest entry of the stack - an error bit
 * is set.
 *
 * \param   tiSampNew   Sample-Time of calling task
 ***************************************************************************************************
 */
void ESC_PushSampTime(sint32 tiSampNew)
{
    /* The Load, Modify, Store sequence of the stack pointer can get interrupted at any
       location without falsifying the result. This is true because the CPU registers
       are saved and restored from the CSA. */

    ESC_ctStackPtr++;

    if (ESC_ctStackPtr > (ESC_DT_NESTING_DEPTH-1) )
    {
        // stack-overflow!!!
        ESC_ctStackPtr = ESC_DT_NESTING_DEPTH-1;
        SrvB_SetBitU8(&ESC_stErr, ESC_ERRPUSHBIT);
    }

    //---  Update sequence of ESC_tiSampStack and DT  ---
    // The sequence of the following two statements is relevant for the reentrance
    // property of this function. Therefor a sequence point is placed between the
    // two statements.
    // First the stack has to get updated, so when an interruption occurs the trailing
    // ESC_PopSampTime_Proc of the interruption restores dthe correct value to DT and
    // after return of control this function sets the correct DT (=ESC_tiSampling).
    ESC_tiSampStack[ESC_ctStackPtr] = tiSampNew;
    CPU_SET_SEQUENCE_POINT();
    ESC_tiSampling     = tiSampNew;
    ESC_tiSampling_s   = ESC_tiSampling;
}


/**
 ***************************************************************************************************
 * ESC processes, this processes are called in the task
 *
 * detailed description of function: This processes call the ESC_PushSampTime_Proc-function. This is
 * done because in the processlist no process could be placed with a parameter
 ***************************************************************************************************
 */
void ESC_PushSampTime_Proc_1ms(void)
{
    ESC_PushSampTime( 1000 );
}

void ESC_PushSampTime_Proc_2ms(void)
{
    ESC_PushSampTime( 2000 );
}

void ESC_PushSampTime_Proc_5ms(void)
{
    ESC_PushSampTime( 5000 );
}

void ESC_PushSampTime_Proc_10ms(void)
{
    ESC_PushSampTime( 10000 );
}

void ESC_PushSampTime_Proc_20ms(void)
{
    ESC_PushSampTime( 20000 );
}

void ESC_PushSampTime_Proc_50ms(void)
{
    ESC_PushSampTime( 50000 );
}

void ESC_PushSampTime_Proc_100ms(void)
{
    ESC_PushSampTime( 100000 );
}

void ESC_PushSampTime_Proc_200ms(void)
{
    ESC_PushSampTime( 200000 );
}

void ESC_PushSampTime_Proc_1000ms(void)
{
    ESC_PushSampTime( 1000000 );
}

/*Some systems require only the time synchronous tasks and not the engine speed synchronous tasks.

  Ex:For Electric Vehicles, synchro events are not triggered and engine speed is not computed.
  As such EpmCrS_tiSeg and EpmCrS_tiSegCurr are not required to be given as DT.

  Using ESC_SYNCTASK_SC one can select the type of tasks required.

  ESC_SYNCTASK_SC = 0 -> Both Engine Speed Synchronous and Time Synchronous tasks are available.
  ESC_SYNCTASK_SC = 1 -> Only Time Synchronous tasks are available.
  ESC_SYNCTASK_SC = 2 -> Only Engine Speed Synchronous tasks are available.

  */

#if (ESC_SYNCTASK_SC != 1)

void ESC_PushSampTime_SEGTIME_Proc(void)
{
    ESC_PushSampTime( EpmCrS_tiSeg );
}

void ESC_PushSampTime_PARTSEGTIME_Proc(void)
{
    ESC_PushSampTime( EpmCrS_tiSegCurr );
}

#endif
