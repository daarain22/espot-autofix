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
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h"
#include "epmseq_evehndlr_inf.h"

/*
 ***************************************************************************************************
 * check all defines and (system-)constants for validity and implementation
 ***************************************************************************************************
 */
#ifndef CRS_BACKUP_SY
  #error >>>> 'CRS_BACKUP_SY' not defined !
#endif

#ifndef ESC_ACTVTSYNCHAINCFG_SC
  #error >>>> 'ESC_ACTVTSYNCHAINCFG_SC' not defined !
#endif

#ifndef ESC_ACTVTSYNTSKCHAIN_SC
  #error >>>> 'ESC_ACTVTSYNTSKCHAIN_SC' not defined !
#endif

/*
 *************************************************************************************************
 * Defines
 *************************************************************************************************
 */

#define DISABLED    0
#define ENABLED     1
#define INFO_USED   2

#define RAM_BEGIN   0xCDCDCDCD
#define RAM_END     0xDCDCDCDC

#define ERROR_RAM_OVERWRITE             1
#define ERROR_WRONG_PARAM               2
#define ERROR_TASK_ACTIVATION           3
#define ERROR_BUFFER_EMPTY              4
#define ERROR_BUFFER_FULL               5
#define ERROR_EPMSEQ_ACTIVATE_FAILED    6


#define RINGBUFFER_SIZE     (EPMSEQ_MAX_EVE_ENTRIES+1)

// define trace sub types
#define EPMSEQ_ACTIVATE_ENRTY               1
#define EPMSEQ_ACTIVATE_EXIT                2
#define EPMSEQ_ENABLEEVE_ENTRY              3
#define EPMSEQ_ENABLEEVE_EXIT               4
#define EPMSEQ_DISABLEEVE_ENTRY             5
#define EPMSEQ_DISABLEEVE_EXIT              6
#define EPMSEQ_GETEVE_ENTRY                 7
#define EPMSEQ_GETEVE_EXIT                  8
#define EPMSEQ_CONFIGSYNCACTIVATION_ENTRY   9
#define EPMSEQ_CONFIGSYNCACTIVATION_EXIT    10
#define EPMSEQ_SETNEXTACTIVATION_ENTRY      11
#define EPMSEQ_SETNEXTACTIVATION_EXIT       12
#define EPMSEQ_EVEHNDLR_PROC_ENTRY          13
#define EPMSEQ_EVEHNDLR_PROC_EXIT           14

/*
 *************************************************************************************************
 * Typedefs
 *************************************************************************************************
 */


typedef struct
{
    uint16  info;
    uint8   enabled;
    uint8   active;
}EventData_t;


// Datastructures for the ring buffer that holds the infomration for the activated tasks
typedef struct
{
    EpmSeq_EveId_t  eventId;            // Event Id of the event that lead to the task activation
    uint32          eventType;          // 32 bit word that holds the information about indicated events since the last Task activation
    uint32          eveCount;           // additional information that leads to this task activation, e.g. increment counter
}RingBufferElement_t;

typedef struct
{
    RingBufferElement_t  data[RINGBUFFER_SIZE];
    uint16  idxWrite;
    uint16  idxRead;
}RingBuffer_t;

// Datastructure for the tasks that can be activated out of the Event Handler
typedef struct
{
	uint32			    eventStatus;
	uint32			    enableMask;				// Enable mask that holds the information which event will lead to a task activation
    TaskType	     	taskId;					// OS task id of the task that has to be activated		
	RingBuffer_t*	    pEventBuffer;			// reference to the ring buffer structure that will pass additional information to the activated task

    // Necessary data to calculate a sync position
    EpmSeq_EveId_t      triggerEvent;           // Event that triggers the sync position calculation
    EpmSeq_EveId_t      replaceEvent;           // event type that replaces the trigger event tape
    uint32              eventCount;             // event counter where the sync position is located
    uint32              pastRange;              // range, where the sync still can be triggered even if the trigger has passed
    uint32              wrapAround;             // event counter overflow limit (e.g. for a standard crank wheel 120)
    uint8               syncCalcEnabled;
}taskData_t;

/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */
static volatile uint32  beginRamSection = RAM_BEGIN;


static RingBuffer_t	syncPreBuffer;
#if (ESC_ACTVTSYNTSKCHAIN_SC == 1)
static taskData_t	EpmSeq_taskArr [MAX_TASKS] = {{0x0, 0x0 , OS_BswStart_SyncPre_Task, &syncPreBuffer,        ALL_EVENTS, ALL_EVENTS, MAXUINT16, 0, 0, 0}};
#else
static taskData_t	EpmSeq_taskArr [MAX_TASKS] = {{0x0, 0x0 , OS_SyncPre_Task, &syncPreBuffer,        ALL_EVENTS, ALL_EVENTS, MAXUINT16, 0, 0, 0}};
#endif
static volatile uint32	endRamSection = RAM_END;

/*
 *************************************************************************************************
 * Prototypes of local functions
 *************************************************************************************************
 */

static EpmSeq_EveId_t EpmSeq_CalcSyncPos (taskData_t* pTaskData, EpmSeq_EveId_t eveId, uint32 eveCount);
static sint8 EpmSeq_WriteBuffer (RingBuffer_t* pBuffer, EpmSeq_EveId_t eveId, uint32 eveCount, uint32 eveType);
static sint8 EpmSeq_ReadBuffer (RingBuffer_t* pBuffer, EpmSeq_EveId_t* pEveId, uint32* pEveCount, uint32* pEveType);
static inline sint8 EpmSeq_ActivateSyncTask (void);


/*
 *************************************************************************************************
 * Implementation
 *************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Initialize the Event Handler
 *
 * This function initializes the Event Handler of the EPM.
 * All events are disabled
 *
 ***************************************************************************************************
 */
void EpmSeq_EveHndlr_Proc_Ini(void)
{
    RingBuffer_t*   pBuffer;
    uint16          idx;
    uint16          taskIdx;

    /* Initialize exported messages */
    EpmSeq_eveId     = ALL_EVENTS;
    EpmSeq_numEveTyp = 0x0;
    EpmSeq_ctInc     = 0;
    
    EpmSeq_ctActivateSyncPre = 0;
    EpmSeq_ctForceResync = 0;

    /* Initialize enable mask and ring buffer */
    for (taskIdx=0 ; taskIdx < (uint16) MAX_TASKS ; taskIdx++)
    {
        EpmSeq_taskArr[taskIdx].eventStatus = 0x0;
        EpmSeq_taskArr[taskIdx].enableMask  = 0x0;

        EpmSeq_taskArr[taskIdx].triggerEvent = ALL_EVENTS;
        EpmSeq_taskArr[taskIdx].replaceEvent = ALL_EVENTS;
        EpmSeq_taskArr[taskIdx].eventCount   = MAXUINT16;
        EpmSeq_taskArr[taskIdx].pastRange    = 0;
        EpmSeq_taskArr[taskIdx].wrapAround   = 0;
        EpmSeq_taskArr[taskIdx].syncCalcEnabled   = FALSE;

        pBuffer = EpmSeq_taskArr[taskIdx].pEventBuffer;
        if (pBuffer != NULL)
        {
            pBuffer->idxRead  = 0;
            pBuffer->idxWrite = 0;

            for (idx=0 ; idx < RINGBUFFER_SIZE ; idx++)
            {
                pBuffer->data[idx].eventId   = ALL_EVENTS;
                pBuffer->data[idx].eventType = 0;
                pBuffer->data[idx].eveCount  = 0;
            }
        }
    }

    EpmSeq_EveHndlr_stErr = 0;
}


/**
 ***************************************************************************************************
 * Main routine of the Event Handler
 *
 * Parameter: pos - engine position at which the event is triggert (e.g. crs edge, cas edge, ...)
 *
 ***************************************************************************************************
*/
sint8 EpmSeq_Activate (EpmSeq_EveId_t eveId, uint32 eveCount)
{
    taskData_t*     pTaskData = NULL;
    RingBuffer_t*   pBuffer;
    EpmSeq_EveId_t  localEveId;

    uint8   taskActivation[MAX_TASKS];
    uint16  taskIdx;

    sint8   retval = 0;

    EpmSeq_currentEveId_mp = eveId;

    if  (eveId < ALL_EVENTS)
    {
        // Check if Task has to be enabled
        for (taskIdx=0 ; taskIdx<MAX_TASKS ; taskIdx++)
        {
            pTaskData = &EpmSeq_taskArr[taskIdx];

            // Calculate if the sync position is reached
            localEveId = EpmSeq_CalcSyncPos (pTaskData, eveId, eveCount);

            // *** enter critical section ***
            /* NMN3KOR : lock is required to maintain the  data consistency */
			
			Epm_GetNoNestLock();
			
			// Add event to the event status word of this task
            SrvB_SetBit(pTaskData->eventStatus, localEveId);

            // Mask enable mask for the task
            if (((uint32) (1<<localEveId)) & pTaskData->enableMask)
            {
                // Task has to be activated -> copy necessary information locally
                taskActivation[taskIdx] = TRUE;

                // Add Event information to the buffer
                // Is there a ring buffer available
                pBuffer = EpmSeq_taskArr[taskIdx].pEventBuffer;
                if (pBuffer != NULL)
                {
				    
					
					
                    if (EpmSeq_WriteBuffer (pBuffer, localEveId, eveCount, pTaskData->eventStatus) != 0)
                    {
                        // call error Handler later because of common lock
                        EpmSeq_EveHndlr_stErr = ERROR_BUFFER_FULL;
                        retval = -2;
                    }
					
					
                }

                // reset event status word for this task
                pTaskData->eventStatus = 0x0;
            }
            else
            {
                // do not activate task
                taskActivation[taskIdx] = FALSE;
            }
            Epm_ReleaseNoNestLock();
            // *** exit critical section ***
            
        }

		// Do task activation if necessary
		for (taskIdx=0 ; taskIdx<MAX_TASKS ; taskIdx++)
		{
			if (taskActivation[taskIdx])
			{
				// Activate Tasks according to infomations of Interrupt sources
			    if (EpmSeq_ActivateSyncTask() != 0 )
			    {
			
				    // Task activation failed
				    // wrong parameter -> Call Error Handler
				    EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                                        EPMERR_RPRT_E,
                                        ERROR_TASK_ACTIVATION,
                                        NULL);

				    EpmSeq_EveHndlr_stErr = ERROR_TASK_ACTIVATION;
					retval = -3;
				}
				else
				{
					EpmSeq_idxCrSSigBufRef	 = EpmHCrS_GetRdIdx ();
								
				}
			}
		}
	}
	else
	{
		// wrong parameter -> Call Error Handler
        EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                            EPMERR_RPRT_E,
                            ERROR_WRONG_PARAM,
                            NULL);

        EpmSeq_EveHndlr_stErr = ERROR_WRONG_PARAM;
        retval = -1;
    }

    if (retval == -2)
    {
        // Buffer access failed
        EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                            EPMERR_RPRT_E,
                            ERROR_BUFFER_FULL,
                            NULL);
    }

    return (retval);
}

#if (CRS_BACKUP_SY > 0)
/**
 ***************************************************************************************************
* EpmSeq_InitEveAngle
*
* This function initializes the variable EpmSeq_EveAngle with current value of TBU1
* \param           none
* \return          none
 ***************************************************************************************************
 */
void EpmSeq_InitEveAngle(void)
{
    EpmSeq_EveAngle = EpmHCrS_GetAngleCnt & EPM_PHIMAXMSK;
}
#endif
/**
 ***************************************************************************************************
 * Enable Event
 *
 * This function enables an event for the given task of the Event Handler.
 * If an event is enabled the corresponding task gets activated when the event is indicated
 * to the Event Handler.
 *
 * parameter:   eveId   - identifier of the event for which the task activation should be activated
 *              taskId  - task identifier of the task that should be activated
 *
 * return:       0  - success
 *              -1  - wrong parameter
 *
 ***************************************************************************************************
 */
sint8 EpmSeq_EnableEve (EpmSeq_EveId_t eveId, EpmSeq_TaskId_t taskId)
{
    sint8   retval = 0;

    // Check parameters
    if (taskId < MAX_TASKS)
    {
        if (eveId < ALL_EVENTS)
        {
            // *** enter critical section ***
			Epm_GetNoNestLock();
            SrvB_SetBit(EpmSeq_taskArr[taskId].enableMask,eveId);
			Epm_ReleaseNoNestLock();
            // *** exit critical section ***
        }
        else if (eveId == ALL_EVENTS)
        {
            // disable all events
            SrvB_SetBitField (EpmSeq_taskArr[taskId].enableMask, 0, (ALL_EVENTS-1), 1);
        }
        else
        {
            // wrong parameter -> call Error Handler
            EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                                EPMERR_RPRT_E,
                                ERROR_WRONG_PARAM,
                                NULL);

            EpmSeq_EveHndlr_stErr = ERROR_WRONG_PARAM;
            retval = -1;
        }
    }
    else
    {
        // wrong parameter -> call Error Handler
        EpmSeq_EveHndlr_stErr = ERROR_WRONG_PARAM;
        EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                            EPMERR_RPRT_E,
                            ERROR_WRONG_PARAM,
                            NULL);

        retval = -2;
    }

    EpmSeq_SyncPreEnaMask_mp = EpmSeq_taskArr[SYNCPRE_ID].enableMask;

    return (retval);
}


/**
 ***************************************************************************************************
 * Disable Event
 *
 * This function disables an event for the given task of the Event Handler.
 * If an event is disabled the corresponding task will not be activated when the event is indicated
 * to the Event Handler.
 *
 * parameter:   eveId   - identifier of the event for which the task activation should not be activated
 *              taskId  - task identifier of the task that should not be activated
 *
 * return:       0  - success
 *              -1  - wrong parameter
 *
 ***************************************************************************************************
 */
sint8 EpmSeq_DisableEve (EpmSeq_EveId_t eveId, EpmSeq_TaskId_t taskId)
{
    sint8   retval = 0;

    // Check parameters
    if (taskId < MAX_TASKS)
    {
        if (eveId < ALL_EVENTS)
        {
            // *** enter critical section ***
            Epm_GetNoNestLock();
            SrvB_ClrBit(EpmSeq_taskArr[taskId].enableMask,eveId);
			Epm_ReleaseNoNestLock();
            // *** exit critical section ***
        }
        else if (eveId == ALL_EVENTS)
        {
            // disable all events
            EpmSeq_taskArr[taskId].enableMask = 0x0;
        }
        else
        {
            // wrong parameter eveId-> call Error Handler
            EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                                EPMERR_RPRT_E,
                                ERROR_WRONG_PARAM,
                                NULL);

            EpmSeq_EveHndlr_stErr = ERROR_WRONG_PARAM;
            retval = -1;
        }
    }
    else
    {
        // wrong parameter taskId -> call Error Handler
        EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                            EPMERR_RPRT_E,
                            ERROR_WRONG_PARAM,
                            NULL);

        EpmSeq_EveHndlr_stErr = ERROR_WRONG_PARAM;
        retval = -2;
    }

    EpmSeq_SyncPreEnaMask_mp = EpmSeq_taskArr[SYNCPRE_ID].enableMask;

    return (retval);
}


/**
 ***************************************************************************************************
 * Get Event type and info
 *
 * This fucntion will read out the current element form the ring buffer.
 * It can only be called once per buffer element. The next call will return the next valid
 * element from the ring buffer
 *
 * paramter:    pEveType - reference to the event type information
 *              pEveInfo - reference to the event information
 *
 * return:       0 - sucess
 *              -1 - buffer access failed
 *
 ***************************************************************************************************
*/
sint8 EpmSeq_GetEve(EpmSeq_EveId_t* pEveId, uint32* pEveCount, uint32* pEveType)
{
    sint8   retval = 0;

    if (EpmSeq_ReadBuffer (&syncPreBuffer, pEveId, pEveCount, pEveType) != 0)
    {
        // Error -> Call Error Handler
        *pEveId    = EVEHNDLR_ERROR;
        *pEveCount = 0;
        *pEveType  = (1<<EVEHNDLR_ERROR);

        EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                            EPMERR_RPRT_E,
                            ERROR_BUFFER_EMPTY,
                            NULL);

        EpmSeq_EveHndlr_stErr = ERROR_BUFFER_EMPTY;
        retval = -1;
    }

    return (retval);
}


/**
 ***************************************************************************************************
 * Set the next activation position for the given task
 *
 * This fucntion w
 *
 * paramter:    taskId      - identifier of the task to be activated
 *              triggerEve  - event id of the trigger event, for which the sync pos shall be calulated
*               replaceEve  - event identifier to replace triggering event
*               eveCount    - event count threshold to be set up
*               evePastRange- thereshold to distinguish between future and past
*               wrapAround  - value whre the event counter will wrap around
                                (e.g. for standard crank wheel = 120)
 *
 * return:       0 - sucess
 *              -1 - failed
 *
 ***************************************************************************************************
*/
sint8 EpmSeq_ConfigSyncActivation( EpmSeq_TaskId_t taskId,
                                   EpmSeq_EveId_t triggerEve,
                                   EpmSeq_EveId_t replaceEve,
                                   uint32 eveCount,
                                   uint32 evePastRange,
                                   uint32 wrapAround)
{
    sint8   retval = 0;

    // Check parameters
    if (taskId < MAX_TASKS)
    {
        if ((triggerEve < ALL_EVENTS) && (replaceEve < ALL_EVENTS))
        {
            // disable synchro calculation by setting event id to an invalid value
            EpmSeq_taskArr[taskId].syncCalcEnabled = FALSE;

            EpmSeq_taskArr[taskId].replaceEvent = replaceEve;
            EpmSeq_taskArr[taskId].eventCount    = eveCount;
            EpmSeq_taskArr[taskId].pastRange     = evePastRange;
            EpmSeq_taskArr[taskId].wrapAround    = wrapAround;
            EpmSeq_taskArr[taskId].triggerEvent = triggerEve;

            // enable synchro calculation for this event
            EpmSeq_taskArr[taskId].syncCalcEnabled = TRUE;
        }
        else
        {
            // wrong parameter eveId-> call Error Handler
            EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                                EPMERR_RPRT_E,
                                ERROR_WRONG_PARAM,
                                NULL);

            EpmSeq_EveHndlr_stErr = ERROR_WRONG_PARAM;
            retval = -1;
        }
    }
    else
    {
        // wrong parameter taskId -> call Error Handler
        EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                            EPMERR_RPRT_E,
                            ERROR_WRONG_PARAM,
                            NULL);

        EpmSeq_EveHndlr_stErr = ERROR_WRONG_PARAM;
        retval = -2;
    }

    return (retval);
}

/**
 ***************************************************************************************************
 * Set the next activation position for the given task
 *
 * This fucntion w
 *
 * paramter:    taskId   - identifier of the task to be activated
 *              eveCount - event count threshold to be set up
 *
 * return:       0 - sucess
 *              -1 - failed
 *
 ***************************************************************************************************
*/
sint8 EpmSeq_SetNextActivation( EpmSeq_TaskId_t taskId, uint32 eveCount)
{
    sint8   retval = 0;

    // Check parameters
    if (taskId < MAX_TASKS)
    {
        // Set next event count threshold
        EpmSeq_taskArr[taskId].syncCalcEnabled = FALSE;
        EpmSeq_taskArr[taskId].eventCount = eveCount;
        EpmSeq_taskArr[taskId].syncCalcEnabled = TRUE;
    }
    else
    {
        // wrong parameter -> call Error Handler
        EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                            EPMERR_RPRT_E,
                            ERROR_WRONG_PARAM,
                            NULL);

        EpmSeq_EveHndlr_stErr = ERROR_WRONG_PARAM;
        retval = -1;
    }

    EpmSeq_ctIncNextEvent_mp = (uint16) eveCount;       // only lower 2 Bytes of interest

    return (retval);
}

/**
 ***************************************************************************************************
 * Calculate synchro position out of event
 *
 ***************************************************************************************************
 */
static EpmSeq_EveId_t EpmSeq_CalcSyncPos (taskData_t* pTaskData, EpmSeq_EveId_t eveId, uint32 eveCount)
{
    EpmSeq_EveId_t  returnEvent;
    uint32  upperEveCount;

    returnEvent = eveId;

    // Check if this is the trigger event
    if (eveId == pTaskData->triggerEvent)
    {
        if (pTaskData->syncCalcEnabled)
        {
           // is sync position reached ?
            if (eveCount == pTaskData->eventCount)
            {
                // simple and fast case, event count matches exactely
                returnEvent = pTaskData->replaceEvent;

                // positive match. Disable the function for this time.
                pTaskData->syncCalcEnabled = FALSE;
            }
            else if (pTaskData->pastRange > 0)
            {
                // check if the event was in the past
                // does the event counter wrap around between the two limits ?
                upperEveCount = pTaskData->eventCount + pTaskData->pastRange;
                if (upperEveCount > pTaskData->wrapAround)
                {
                    upperEveCount -= pTaskData->wrapAround;

                    if ((eveCount > pTaskData->eventCount) || (eveCount < upperEveCount))
                    {
                        returnEvent = pTaskData->replaceEvent;

                        // positive match. Disable the function for this time.
                        pTaskData->syncCalcEnabled = FALSE;
                    }
                }
                else
                {
                    if ((eveCount > pTaskData->eventCount) && (eveCount < upperEveCount))
                    {
                        returnEvent = pTaskData->replaceEvent;

                        // positive match. Disable the function for this time.
                        pTaskData->syncCalcEnabled = FALSE;
                    }
                }
            }
            else
            {
                // this is not the event count that will trigger a task activation
            }
        }
    }

    return (returnEvent);
}


/**
 ***************************************************************************************************
 * Write data to the ring buffer
 *
 * This function checks if there are free elements in the ring buffer, then copies the
 * information given by eveType and eveInfo into an element of the ring buffer and moved the
 * write pointer to the next position. Moving the write pointer indicates that the information
 * that was written to the buffer is now valid.
 *
 * parameter:   pBuffer - reference to the ring buffer structure
 *              eveType - bit field indicating the currently active events
 *              eveInfo - additional information about the event, that was the trigger for this action
 *
 * return:   0  - success
 *          -1  - buffer overflow. The information was not written to the buffer
 *
 ***************************************************************************************************
 */
static sint8 EpmSeq_WriteBuffer (RingBuffer_t* pBuffer, EpmSeq_EveId_t eveId, uint32 eveCount, uint32 eveType)
{
    uint16  idxWrite;
    sint8   retval = -1;

    if (pBuffer != NULL)
    {
        /* Write ring buffer */
        idxWrite = pBuffer->idxWrite;

        /* set write index to the next free element (help pointer) */
        idxWrite++;
        if (idxWrite >= RINGBUFFER_SIZE)
        {
            idxWrite = 0;
        }

        /* check if there is a buffer overflow */
        if (idxWrite != pBuffer->idxRead)
        {
            /* No overfloww -> fill data into ring buffer element */
            pBuffer->data[idxWrite].eventId   = eveId;
            pBuffer->data[idxWrite].eveCount  = eveCount;
            pBuffer->data[idxWrite].eventType = eveType;

            /* storing the write index is the last action on the ring buffer */
            /* this implicitely marks the buffer elemet as valid  */
            pBuffer->idxWrite = idxWrite;

            retval = 0;
        }
        else
        {
            // Buffer overflow
            retval = -1;
        }
    }
    else
    {
        // invalid buffer pointer
        retval = -2;
    }

    return (retval);
}

/**
 ***************************************************************************************************
 * Read data from the ring buffer
 *
 * This function checks if there are free elements in the ring buffer, then copies the
 * information given by eveType and eveInfo into an element of the ring buffer and moved the
 * write pointer to the next position. Moving the write pointer indicates that the information
 * that was written to the buffer is now valid.
 *
 * parameter:   pBuffer  - reference to the ring buffer structure
 *              pEveType - reference to a bit field indicating the currently active events
 *              pEveInfo - reference to additional information
 *
 * return:   0  - success
 *          -1  - buffer was empty, no information could be returned
 *
 ***************************************************************************************************
 */
static sint8 EpmSeq_ReadBuffer (RingBuffer_t* pBuffer, EpmSeq_EveId_t* pEveId, uint32* pEveCount, uint32* pEveType)
{
    uint16  idxRead;
    sint8   retval = -1;

    if (pBuffer != NULL)
    {
        /* Check if elements are available*/
        idxRead = pBuffer->idxRead;     /* make a local copy for faster processing */

        if (pBuffer->idxWrite == idxRead)
        {
            // No Elements available -> wrong activation or buffer empty
            retval = -1;
        }
        else
        {
            // Read latest element
            /* set read index to the next element */
            idxRead++;
            if (idxRead >= RINGBUFFER_SIZE)
            {
                idxRead = 0;
            }
            /* Write back the read index to the buffer control structure */
            /* previous element is now free for writing */
            pBuffer->idxRead = idxRead;

            /* Read out data */
            *pEveId    = pBuffer->data[idxRead].eventId;
            *pEveCount = pBuffer->data[idxRead].eveCount;
            *pEveType  = pBuffer->data[idxRead].eventType;

            retval = 0;
        }
    }
    else
    {
        // invalid buffer pointer
        retval = -2;
    }

    return (retval);
}

/**
 ***************************************************************************************************
 * Activate an event synchronous task
 *
 * This function
 *
 * parameter:   TaskType  - Id of the task to be activated
 *
 * return:   0  - success
 *          -1  - task activation failed
 *
 ***************************************************************************************************
 */
static inline sint8 EpmSeq_ActivateSyncTask (void)
{
    sint8   retval = 0;	

#if (ESC_ACTVTSYNCHAINCFG_SC == 2)
    sint8   result;

    // Activate SyncPre task with task chain supervision
    EpmSeq_ctActivateSyncPre++;

    result = ESC_ActivateSyncPre ();
    if ((result > ESC_STBUFSYNCPNDINIT) || (result == ESC_STSYNCPRENOTSUSPENDED))
    {
        // SyncPre task was activated, everything OK
        retval = 0;
    }
    else
    {
        // SyncPre task could not be activated or queued for activation
        retval = -1;
    }
#else
    // Activate Task without task chain supervision from ESC
#if (ESC_ACTVTSYNTSKCHAIN_SC == 1)

    if( E_OK != ActivateTask(OS_BswStart_SyncPre_Task))	
	
#else
	
    if( E_OK != ActivateTask(OS_SyncPre_Task))
#endif
    {
        retval = -1;
    }
#endif
	
    return(retval);
}



/**
 ***************************************************************************************************
 * Public Interfaces
 *
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * EpmSeq_ForceResync - Trigger a resynchronization of the EPM
 *
 * This function will issue a resync request to the Event Handler.
 *
 * parameter:   none
 *
 * return:      none
 *
 ***************************************************************************************************
 */
void EpmSeq_ForceResync (void)
{
    EpmSeq_ctForceResync++;

    if (EpmSeq_Activate (FORCE_RESYNC,0) != 0)
    {
        // EpmSeq_Activate failed
        EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                            EPMERR_RPRT_E,
                            ERROR_BUFFER_FULL,
                            NULL);
    }
}


/**
 ***************************************************************************************************
 * EpmSeq_EveHndlr_Proc - Read the data, that corresponds to this task activation
 *                          out of the ring buffer
 *
 * This function read out the data element from the ring buffer, that belong to this task activation
 * and calculate the current increment counter if this information is not provided by the data
 * of the ring buffer.
 * In case that the ring buffer is empty an error is raised and signalled to the error handler
 *
 * output signals:  EpmSeq_eveId
 *                  EpmSeq_ctInc
 *                  EpmSeq_numEveTyp
 *                  EpmSeq_EveHndlr_stErr
 *
 * parameter:   none
 *
 * return:      none
 *
 ***************************************************************************************************
 */
void EpmSeq_EveHndlr_Proc (void)
{
    uint32 eveCount = 0;
	uint32 dummy;
    EpmSeq_EveId_t eveId = EVEHNDLR_ERROR;

    if (EpmSeq_GetEve(&eveId, &eveCount, &dummy) < 0)
    {
        // Access to interrupt data failed -> ignore activation, report error
        EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                            EPMERR_RPRT_E,
                            ERROR_BUFFER_EMPTY,
                            NULL);

        EpmSeq_EveHndlr_stErr = ERROR_BUFFER_EMPTY;
        EpmSeq_numEveTyp = 0;
    }
	EpmSeq_numEveTyp = (1 << eveId);
    EpmSeq_eveId = eveId;

    // Adaption functionality
    // if this was an CRS Event
    if ((((uint32) (1<<EpmSeq_eveId)) & EPMSEQ_CRSEVE) != 0)
    {
        EpmSeq_ctInc = (uint16) eveCount;
    }
    else if((((uint32) (1 << EpmSeq_eveId)) & EPMSEQ_PHIEVE) || (((uint32) (1 << EpmSeq_eveId)) & EPMSEQ_CASEVE))
    {
        EpmSeq_EveAngle = (sint16)eveCount;
        if (EMERGENCY_MODE != EpmHAgClk_Gen_GetAgClkMode())
        {
            EpmSeq_ctInc = (uint16) EpmSrv_CnvAg2Inc(EpmSeq_EveAngle);
        }
        #if (CRS_BACKUP_SY > 0)
        else
        {
            EpmSeq_ctInc = 0;
        }
        #endif
    }
    else
    {
    }


    // Check RAM integrity
    if ((beginRamSection != RAM_BEGIN) || (endRamSection != RAM_END))
    {
        // Ram is corrupted - Fatal Error
        // Call Error Handler
        EpmErr_TraceErrRprt(EPMSEQ_EVEHNDLR_ID,
                            EPMERR_RPRT_E,
                            ERROR_RAM_OVERWRITE,
                            NULL);

        EpmSeq_EveHndlr_stErr = ERROR_RAM_OVERWRITE;
    }
}


