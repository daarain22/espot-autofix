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
 * esc_tasklink.c
 *
 * Engine Synchronized Schedule Controller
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
#include "esc_tasklink_inf.h"
#include "esc.h"
#include "swadpt_swintrpt.h"
#include "rba_BootCtrl_Cfg.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#ifndef DRCTSTRT_SY
    #error >>>> 'DRCTSTRT_SY' not defined!
#endif

#ifndef EPM_TDCDSTCLB_SC
    #error >>>> 'EPM_TDCDSTCLB_SC' not defined!
#endif

#ifndef ESC_ACTVTSYNTSKCHAIN_SC
    #error >>>> 'ESC_ACTVTSYNTSKCHAIN_SC' not defined!
#endif

#ifndef RBA_BSWSRV_MAX_PHYS_CORE
    #error >>>> 'RBA_BSWSRV_MAX_PHYS_CORE' not defined!
#endif

#ifndef ESC_SWTSYNRTMEASMT_SC
	#error >>>> 'ESC_SWTSYNRTMEASMT_SC' not defined!
#endif	

#define ESC_SX_SCHEDSTRT                   0
#define ESC_S1_SCHEDSTRT                   1
#define ESC_S0_SCHEDSTRT                   2
#define ESC_S1FORCED_SCHEDSTRT             3

#define ESC_ID_OS_BswStart_SyncIni_Task    1L
#define ESC_ID_OS_BswStart_SyncFirst_Task  2L
#define ESC_ID_OS_EpmNoSync_Task           3L
#define ESC_ID_OS_BswStart_SyncS0H_Task    4L
#define ESC_ID_OS_BswStart_SyncS0_Task     5L
#define ESC_ID_OS_BswStart_SyncS1_Task     6L
#define ESC_ID_OS_SyncIni_Task             7L
#define ESC_ID_OS_SyncFirst_Task           8L
#define ESC_ID_OS_SyncS0H_Task             9L
#define ESC_ID_OS_SyncS0_Task              10L
#define ESC_ID_OS_SyncS1_Task              11L
#define ESC_ID_OS_EngReStrt_Task		   12L

/* Local constant Number of ticks per time units */

#if (ESC_SWTSYNRTMEASMT_SC == 1)
	#ifndef ESC_TICKSPERUSU32
		#define ESC_TICKSPERUSU32  (RBA_BootCtrl_GetFreq(F_STM) / 1000UL)
	#elif ESC_TICKSPERUSU32 != (RBA_BootCtrl_GetFreq(F_STM) / 1000UL)
		#error >>>> 'ESC_TICKSPERUSU32' multiple defined
	#endif	
#endif	

/* Local Constant ESC_BUFSYNCPNDQUESIZE */
/* ESC_BUFSYNCPNDQUESIZE Typ=uint8 */
#ifndef ESC_BUFSYNCPNDQUESIZE
#define ESC_BUFSYNCPNDQUESIZE 8L
#elif (ESC_BUFSYNCPNDQUESIZE != 8L)
#error >>>> 'ESC_BUFSYNCPNDQUESIZE' multiple defined
#endif

/* Local Constant ESC_NSYNCACTV */
/* ESC_NSYNCACTV Typ=uint8 */
#ifndef ESC_NSYNCACTV
#define ESC_NSYNCACTV 1L
#elif (ESC_NSYNCACTV != 1L)
#error >>>> 'ESC_NSYNCACTV' multiple defined
#endif

/* Local Constant ESC_NSYNCDEACTV */
/* ESC_NSYNCDEACTV Typ=uint8 */
#ifndef ESC_NSYNCDEACTV
#define ESC_NSYNCDEACTV 0L
#elif (ESC_NSYNCDEACTV != 0L)
#error >>>> 'ESC_NSYNCDEACTV' multiple defined
#endif

#define ESC_NEW_SYNCPRE 1
#define ESC_SYNC_CHAIN_ACTIVE 2
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************

 */

struct ESC_FifoBufHndlg_t
{
    TaskType arrBufSyncPnd[ESC_BUFSYNCPNDQUESIZE + 1];
    uint8 arrSyncErrNum[ESC_BUFSYNCPNDQUESIZE + 1];
    uint8 first;
    uint8 last;
    uint8 count;
};
typedef struct ESC_FifoBufHndlg_t ESC_FifoBuf_Struct;

__PRAGMA_USE__esc__nsync__RAM__x8__START
static uint8 ESC_stSxFrstSupressed; /* Remember when SYC state did not allow a S_x_FIRST task act.*/
static uint8 ESC_stS0Frst;
static uint8 ESC_stS1Frst;
/* MISRA RULE 22 VIOLATION: the variable will used by a inline function */
static uint8 ESC_numErrTask[RBA_BSWSRV_MAX_PHYS_CORE];
static uint8 ESC_cntStrtSyncPre = 0;
static sint8 ESC_stActivateSyncPre;
__PRAGMA_USE__esc__nsync__RAM__x8__END

__PRAGMA_USE__esc__nsync__RAM__x32__START
static ESC_FifoBuf_Struct  ESC_BufSyncPnd_Struct;
__PRAGMA_USE__esc__nsync__RAM__x32__END

static bool ESC_stActnSyncPre;
static uint8 ESC_stmnSyncPre;
#if (ESC_SWTSYNRTMEASMT_SC == 1)
static TickType ESC_TicksCmplSynTskChain;
#endif

typedef enum
{
	EPM = 0,
	ESC	
}ESC_numActvnSrc_t;	

/*
 ***************************************************************************************************
 * Prototype definition
 ***************************************************************************************************
 */
LOCAL_INLINE void  ESC_BufSyncPnd_Init    ( void );
LOCAL_INLINE void  ESC_BufSyncPnd_Enqeue ( TaskType PndSyncTask, uint8 ErrNum );
LOCAL_INLINE void  ESC_BufSyncPnd_Dequeue ( void );
LOCAL_INLINE void ESC_Status_ActivateSyncPre ( void );
LOCAL_INLINE void ESC_ActivateSyncPreCall(ESC_numActvnSrc_t ESC_numActvnSrc);

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */

LOCAL_INLINE void ESC_ActivateTask( TaskType numTaskID, uint8  ESC_ErrNum );
LOCAL_INLINE void ESC_ActivateTask( TaskType numTaskID, uint8  ESC_ErrNum )
{
    TaskStateType  stTaskActv;

    // get the state of the OS_XXXX_Task. if it is not possible to get the state,
    // do not activate the task
    if( E_OK == GetTaskState( numTaskID, &stTaskActv ) )
    {
        // if task is not already running, activate the task
        if( stTaskActv == SUSPENDED )
        {
            if( E_OK != ActivateTask( numTaskID) )
            {
                // store task number, if the task could not be activated
                ESC_numErrTask[rba_BswSrv_GetPhysCore()] = ESC_ErrNum;
            }
            else
            {
                // DO NOTHING
            }
        }
        else
        {
            // store task number, if the task was not activated
            ESC_numErrTask[rba_BswSrv_GetPhysCore()] = ESC_ErrNum;
        }
    }
}

/****************************************************************************
* DESCRIPTION: Configures the Pending synchro Task Buffer ( ESC_FifoBufHndlg_t )
* RETURN:      none
* ALGORITHM:   none
* NOTES:
*   element_count should be a power of two,
*   or it will only use the next lower power of two
*****************************************************************************/
LOCAL_INLINE void ESC_BufSyncPnd_Init ( void )
{
    ESC_BufSyncPnd_Struct.first = 0;
    ESC_BufSyncPnd_Struct.last = ESC_BUFSYNCPNDQUESIZE - 1;
    ESC_BufSyncPnd_Struct.count = 0;
}

/****************************************************************************
* DESCRIPTION: Adds an element of data to the Pending Synchro task buffer (ESC_FifoBufHndlg_t)
* RETURN:      true on successful add, false if not added
* ALGORITHM:   none
* NOTES:       none
*****************************************************************************/
LOCAL_INLINE void ESC_BufSyncPnd_Enqeue ( TaskType PndSyncTask, uint8 ErrNum )
{

    if ( (  ESC_BUFSYNCPNDQUESIZE < ESC_BufSyncPnd_Struct.count )  )
    {
        // Request for a SW Reset because of buffer overflow
        rba_Reset_Request(RESET_SWRESET_ESC_E, RBA_RESET_ESC_TaskLinkBufSyncPnd_RESET_E, 0);
    }
    else
    {
        ESC_BufSyncPnd_Struct.last = (uint8)((ESC_BufSyncPnd_Struct.last + 1) % ESC_BUFSYNCPNDQUESIZE);
        ESC_BufSyncPnd_Struct.arrBufSyncPnd[ESC_BufSyncPnd_Struct.last] = PndSyncTask;
        ESC_BufSyncPnd_Struct.arrSyncErrNum[ESC_BufSyncPnd_Struct.last] = ErrNum;
        ESC_BufSyncPnd_Struct.count = ESC_BufSyncPnd_Struct.count + 1;
    }

}

/****************************************************************************
* DESCRIPTION: returns an element of data from the Pending Synchro task buffer ( ESC_FifoBufHndlg_t )
* RETURN:      none
* ALGORITHM:   none
* NOTES:       none
*****************************************************************************/

LOCAL_INLINE void ESC_BufSyncPnd_Dequeue ( void )
{

    if (ESC_BufSyncPnd_Struct.count > 0)
    {
        ESC_ActivateTask( (ESC_BufSyncPnd_Struct.arrBufSyncPnd[ESC_BufSyncPnd_Struct.first]), ESC_BufSyncPnd_Struct.arrSyncErrNum[ESC_BufSyncPnd_Struct.first] );
        ESC_BufSyncPnd_Struct.first = (uint8)((ESC_BufSyncPnd_Struct.first + 1) % ESC_BUFSYNCPNDQUESIZE);
        ESC_BufSyncPnd_Struct.count = (uint8)(ESC_BufSyncPnd_Struct.count-1);
    }

}

LOCAL_INLINE void ESC_Status_ActivateSyncPre ( void )
{
   TaskStateType  stTaskActv;
   
#if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
   if( E_OK == GetTaskState( OS_BswStart_SyncPre_Task, &stTaskActv ) )
#else
   if( E_OK == GetTaskState( OS_SyncPre_Task, &stTaskActv ) )
#endif
    {
       // if task is not already running, activate the task
       if( stTaskActv == SUSPENDED )
       {
           #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
               if( E_OK != ActivateTask( OS_BswStart_SyncPre_Task))
           #else
               if( E_OK != ActivateTask( OS_SyncPre_Task ))
           #endif
           {
               // ESC_STSYNCPRENOK == -1L: indicates activation of OS_BswStart_SyncPre_Task failed
               ESC_stActivateSyncPre = ESC_STSYNCPRENOK;
           }
           else
           {
			   #if (ESC_SWTSYNRTMEASMT_SC == 1)
			   ESC_TicksCmplSynTskChain = rba_OsShell_GetTimeStamp();
			   #endif
               // ESC_STSYNCPREEOK == 3: indicates successfull activation of OS_BswStart_SyncPre_Task
               ESC_stActivateSyncPre = ESC_STSYNCPREEOK;
           }
       }
       else
       {
           ESC_stActivateSyncPre = ESC_STSYNCPRENOTSUSPENDED;

       }
   }
   else
   {
       ESC_stActivateSyncPre = ESC_STSYNCPRESTATENOK;
   }

}
/**
 ***************************************************************************************************
 * ESC process, activates the corresponding Tasks
 *
 * detailed description of function: This function activates the angle-synchronous-tasks. The task
 * to be activated depends on the global variable EpmSeq_numInt and the engine state. Angle
 * synchronous interrupts are only handled if init is completed and engine has left predrive state.
 *
 * \usedresources
 ***************************************************************************************************
 */
void ESC_Proc(void)
{

#if (DRCTSTRT_SY != 0)
    //**********************************************************************************************
    // Resync Upper Level
    //**********************************************************************************************
    if (SrvB_GetBitU8_B(EpmSeq_numIntTyp,EPMSEQ_RESYNCUPPERLVL_POS))
    {
        #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
        {
            ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncIni_Task , ESC_ID_OS_BswStart_SyncIni_Task );
        }
        #else
        {
            ESC_BufSyncPnd_Enqeue ( OS_SyncIni_Task , ESC_ID_OS_SyncIni_Task );
        }
        #endif
    }
#endif

    //**********************************************************************************************
    // Interrupt is EPM internal - call measurement process for INCA
    //**********************************************************************************************
    if (EpmSeq_numInt == S_EPM)
    {
        //* activate measurement task for INCA measurement processes if not already running
        ESC_BufSyncPnd_Enqeue ( OS_EpmNoSync_Task , ESC_ID_OS_EpmNoSync_Task );
    }
    //******************************************************************************
    // Activate BswStart SyncIni-task after synchronisation was lost and found again
    //******************************************************************************
    else if (EpmSeq_numInt == S_INI)
    {
        // activate measurement task for INCA if not already running
        ESC_BufSyncPnd_Enqeue ( OS_EpmNoSync_Task , ESC_ID_OS_EpmNoSync_Task );
                             /* After  this measurement task is  activated
                                the  reason of  SyncIni interrupt  is  visible
                                on INCA. At the end of SyncIni Task there must
                                also  be a update  of INCA, because in SyncIni
                                Task each EPM variable will be initialized.    */

        #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
        {
            ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncIni_Task , ESC_ID_OS_BswStart_SyncIni_Task );
        }
        #else
        {
            ESC_BufSyncPnd_Enqeue ( OS_SyncIni_Task , ESC_ID_OS_SyncIni_Task );
        }
        #endif
    }
    //**********************************************************************************************
    // Interrupt is a kind of S0 or S1
    //**********************************************************************************************
    else
    {
        //******************************************************************************************
        // Activate S0- / S1-interrupt dependent tasks only:
        // if engine is in state drive and a little time is spent (SyC_tiDrv not zero)
        // or engine is in state postdrive
        //******************************************************************************************
        if (
             ( (SyC_stSub == SYC_DRIVE) && (SyC_tiDrv > 0UL) )  ||
             (SyC_stSub == SYC_POSTDRIVE)
           )
        {
            switch (EpmSeq_numInt)
            {                //**********************************************************************************
                // Activate S_0-task
                //**********************************************************************************
                case S_0:
                {
                    //******************************************************************************
                    // Activate S0-task only if scheduling should start with:
                    //   - any interrupt (S0 / S1) or
                    //   - any interrupt but forced S1 task for S0 interrupt
                    //   - S0 interrupt or
                    //   - S1 interrupt and the S1-task was already executed in this cycle or
                    //******************************************************************************
                    if ((ESC_stS1FrstSched_C == ESC_S1_SCHEDSTRT) && (ESC_stS1Frst == 0))
                    {
                        // S1 condition requires to ignore this S0 interrupt.
                        // Activate task to trigger INCA measurement.
                        ESC_BufSyncPnd_Enqeue ( OS_EpmNoSync_Task , ESC_ID_OS_EpmNoSync_Task );
                    }
                    else
                    {
                        if( ESC_stSxFrstSupressed > 0 )
                        {
                            #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
                            {
                                ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncFirst_Task , ESC_ID_OS_BswStart_SyncFirst_Task );
                            }
                            #else
                            {
                                ESC_BufSyncPnd_Enqeue ( OS_SyncFirst_Task , ESC_ID_OS_SyncFirst_Task );
                            }
                            #endif

                            ESC_stSxFrstSupressed   = 0;
                        }
                        else
                        {
                            #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
                            {
                                ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncS0_Task , ESC_ID_OS_BswStart_SyncS0_Task );
                            }
                            #else
                            {
                                ESC_BufSyncPnd_Enqeue ( OS_SyncS0_Task , ESC_ID_OS_SyncS0_Task );
                            }
                            #endif

                            ESC_stS0Frst    = 1;
                        }
                    }
                    break;
                }
                //**********************************************************************************
                // Activate S_1-task
                //**********************************************************************************
                case S_1:
                {
                    //******************************************************************************
                    // Activate S1-task only if scheduling should start with:
                    //   - any interrupt (S0 / S1) or
                    //   - any interrupt but forced S1 task for S0 interrupt
                    //   - S1 interrupt
                    //   - S0 interrupt and the S0-task was already executed in this cycle
                    //******************************************************************************

                    if ((ESC_stS1FrstSched_C == ESC_S0_SCHEDSTRT) && (ESC_stS0Frst == 0))
                    {
                        // Starting with S1 interrupt is not allowed, wait for next interrupt.
                        // and activate INCA measurement task.
                        ESC_BufSyncPnd_Enqeue ( OS_EpmNoSync_Task , ESC_ID_OS_EpmNoSync_Task );
                    }
                    else
                    {
                        if( ESC_stSxFrstSupressed > 0)
                        {
                            #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
                            {
                                ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncFirst_Task , ESC_ID_OS_BswStart_SyncFirst_Task );
                            }
                            #else
                            {
                                ESC_BufSyncPnd_Enqeue ( OS_SyncFirst_Task , ESC_ID_OS_SyncFirst_Task );
                            }
                            #endif

                            ESC_stSxFrstSupressed   = 0;
                        }
                        else
                        {
                            #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
                            {
                                ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncS1_Task , ESC_ID_OS_BswStart_SyncS1_Task );
                            }
                            #else
                            {
                                ESC_BufSyncPnd_Enqeue ( OS_SyncS1_Task , ESC_ID_OS_SyncS1_Task );
                            }
                            #endif

                            ESC_stS1Frst    = 1;
                        }
                    }
                    break;
                }
            #if (EPM_TDCDSTCLB_SC == 1)
                //**********************************************************************************
                // Activate S_0_H-task
                //**********************************************************************************^
                case S_0_H:
                {
                    //******************************************************************************
                    // Activate helper S0 task only if scheduling should start with:
                    //   - S_0_H interrupt
                    //******************************************************************************
                    #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
                    {
                        ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncS0H_Task , ESC_ID_OS_BswStart_SyncS0H_Task );
                    }
                    #else
                    {
                        ESC_BufSyncPnd_Enqeue ( OS_SyncS0H_Task , ESC_ID_OS_SyncS0H_Task );
                    }
                    #endif

                    break;
                }
            #endif
                //**********************************************************************************
                // Activate S_0/1-task first time this interrupt is detected
                //**********************************************************************************
                case S_0_FIRST:
                case S_0_FIRST_START:
                case S_1_FIRST:
                case S_1_FIRST_START:
                {
                    #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
                    {
                        ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncFirst_Task , ESC_ID_OS_BswStart_SyncFirst_Task );
                    }
                    #else
                    {
                        ESC_BufSyncPnd_Enqeue ( OS_SyncFirst_Task , ESC_ID_OS_SyncFirst_Task );
                    }
                    #endif

                    ESC_stSxFrstSupressed   = 0;
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
        else
        {

            //**************************************************************************************
            // The SYC state is not in SYC_DRIVE or SYC_POSTDRIVE. When a S_x_FIRST(_START)
            // interrupt occurs the task activation is suppressed but will be done with the
            // next regular S_x interrupt.
            //**************************************************************************************
            if( (EpmSeq_numInt == S_0_FIRST) || (EpmSeq_numInt == S_0_FIRST_START) ||
                (EpmSeq_numInt == S_1_FIRST) || (EpmSeq_numInt == S_1_FIRST_START) )
            {
                // Set suppression of a S_x_FIRST(_START) task activation
                ESC_stSxFrstSupressed   = 1;
            }
        }
    }



}
/**
 ***************************************************************************************************
 * ESC Init-process
 *
 * detailed description of function: This function is called in the ini-Task and sets all necessary
 * variables of the ESC to defined values.
 *
 * \usedresources
 ***************************************************************************************************
 */
void ESC_Proc_SyncIni(void)
{
#if (DRCTSTRT_SY != 0)
    if (!SrvB_GetBitU8_B(EpmSeq_numIntTyp,EPMSEQ_RESYNCUPPERLVL_POS))
#endif
    {
        // Init variable for stearing the execution of first synchro task after synchronization
        ESC_stS0Frst            = 0;
        ESC_stS1Frst            = 0;

        // Set supression of a S_x_FIRST(_START) task activation to NOT suppressed
        ESC_stSxFrstSupressed   = 0;
    }

}
/**
 ***************************************************************************************************
 * ESC First-Synchro-process, is called at the first synchro-interrupt
 *
 * detailed description of function: This function is called if the first Synchro-Interrupts occurs.
 * After handling the processes in the TnSyncFirst_Task, the S0- or S1-Task is activated
 *
 * \usedresources
 ***************************************************************************************************
 */
void ESC_Proc_SyncFirst(void)
{
    switch (EpmSeq_numInt)
    {
        //******************************************************************************************
        // Activate S_0-task first time this interrupt is detected
        //******************************************************************************************
        case S_0:
        case S_0_FIRST:
        case S_0_FIRST_START:
        {
            //**************************************************************************************
            // Activate S0-task only if scheduling should start with:
            //   - any interrupt (S0 / S1) or
            //   - any interrupt but forced S1 task for S0 interrupt
            //   - S0 interrupt
            //   - S1 interrupt and the S1-task was already executed in this cycle
            //**************************************************************************************
            if ((ESC_stS1FrstSched_C == ESC_S1_SCHEDSTRT) && (ESC_stS1Frst == 0))
            {
                // Starting with S0 interrupt is not allowed, wait for next interrupt.
                // and activate INCA measurement task.
                ESC_BufSyncPnd_Enqeue ( OS_EpmNoSync_Task , ESC_ID_OS_EpmNoSync_Task );
            }
            else
            {
                // If a S1 task activation is forced at a S_0 interrupt, activate it
                if (ESC_stS1FrstSched_C == ESC_S1FORCED_SCHEDSTRT)
                {
                    #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
                    {
                        ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncS1_Task , ESC_ID_OS_BswStart_SyncS1_Task );
                    }
                    #else
                    {
                        ESC_BufSyncPnd_Enqeue ( OS_SyncS1_Task , ESC_ID_OS_SyncS1_Task );
                    }
                    #endif

                    ESC_stS1Frst    = 1;
                }
                #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
                {
                    ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncS0_Task , ESC_ID_OS_BswStart_SyncS0_Task );
                }
                #else
                {
                    ESC_BufSyncPnd_Enqeue ( OS_SyncS0_Task , ESC_ID_OS_SyncS0_Task );
                }
                #endif

                ESC_stS0Frst    = 1;
            }
            break;
        }
        //******************************************************************************************
        // Activate S_1-task first time this interrupt is detected
        //******************************************************************************************
        case S_1:
        case S_1_FIRST:
        case S_1_FIRST_START:
        {
            //**************************************************************************************
            // Activate S1-task only if scheduling should start with:
            //   - any interrupt (S0 / S1) or
            //   - any interrupt but forced S1 task for S0 interrupt
            //   - S1 interrupt
            //   - S0 interrupt and the S0-task was already executed in this cycle
            //**************************************************************************************
            if ((ESC_stS1FrstSched_C == ESC_S0_SCHEDSTRT) && (ESC_stS0Frst == 0))
            {
                // Starting with S1 interrupt is not allowed, wait for next interrupt.
                // and activate INCA measurement task.
                ESC_BufSyncPnd_Enqeue ( OS_EpmNoSync_Task , ESC_ID_OS_EpmNoSync_Task );
            }
            else
            {
                #if(ESC_ACTVTSYNTSKCHAIN_SC == 1)
                {
                    ESC_BufSyncPnd_Enqeue ( OS_BswStart_SyncS1_Task , ESC_ID_OS_BswStart_SyncS1_Task );
                }
                #else
                {
                    ESC_BufSyncPnd_Enqeue ( OS_SyncS1_Task , ESC_ID_OS_SyncS1_Task );
                }
                #endif

                ESC_stS1Frst    = 1;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}
/**
 ***************************************************************************************************
 * ESC_ActivateSyncPre is called in the Epm-HW-Task
 *
 * detailed description of function: This function is called inside the EPM-HW-Task to activate the
 * Pre-Task. A direct activation of the Pre-Task from the Interrupt is not possible.
 * \return      Returns the status for the activation of OS_BswStart_SyncPre_Task
 * \retval      ESC_STBUFSYNCPNDINIT      0L    initialization value
 * \retval      ESC_STBUFSYNCPNDQUE       1L    indicates Pending Synchro Task Buffer is not empty
 * \retval      ESC_STBUFSYNCPNDEMPTY     2L    indicates Pending Synchro Task Buffer is empty
 * \retval      ESC_STSYNCPREEOK          3L    indicates successful activation of OS_BswStart_SyncPre_Task
 * \retval      ESC_STSYNCPRENOK          -1L   indicates activation of OS_BswStart_SyncPre_Task failed
 * \retval      ESC_STSYNCPRENOTSUSPENDED -2L   indicates OS_BswStart_SyncPre_Task is already running
 * \retval      ESC_STSYNCPRESTATENOK     -3L   indicates state of activation of OS_BswStart_SyncPre_Task is not ok.
 * \retval      ESC_STSYNCPREINVLDRNG     -128L indicates the number of syncpre interrupts is higher than the buffer size
 ***************************************************************************************************
 */
sint8 ESC_ActivateSyncPre( void )
{
    sint8 retVal = ESC_STSYNCPREEOK; // return successful activation of sync pre
	ESC_ActivateSyncPreCall(EPM);
	
	return retVal;
}

LOCAL_INLINE void ESC_ActivateSyncPreCall(ESC_numActvnSrc_t ESC_numActvnSrc)
{

    // start critical section
    RBPtCel_AcquireLock();

    
    switch(ESC_stmnSyncPre)
    {
        case ESC_NEW_SYNCPRE:
        {
			if(ESC_numActvnSrc == EPM)
			{
				/* Setting of software interrupt to activate sync pre task by CAT-2 ISR*/
				SWAdp_SetIrq(ESC_SYNCPRE_INTSRC);
				ESC_stmnSyncPre         =   ESC_SYNC_CHAIN_ACTIVE;
			}	
			break;
        }        
        case ESC_SYNC_CHAIN_ACTIVE:
    	{
            if(ESC_numActvnSrc == EPM)
            {
                /*Call occurred from High Priority - CAT1 Interrupt*/
                ESC_cntStrtSyncPre++;
            }
            else
            {
                if (ESC_cntStrtSyncPre > 0)
        		{
                    ESC_stActnSyncPre   =   TRUE;
					ESC_cntStrtSyncPre--;
                }
                else
                {
                    ESC_stmnSyncPre =   ESC_NEW_SYNCPRE;
        		}
            }
			break;
        }
		default:
        {
            break;
        }
    }

    // end critical section
    RBPtCel_ReleaseLock();
	
	if ((ESC_stActnSyncPre == TRUE) && (ESC_numActvnSrc == ESC))
    {
        ESC_Status_ActivateSyncPre();
        ESC_stActnSyncPre   =   FALSE;
    }


}

/*Cat-2 ISR to activate sync pre task*/
void ESC_SyncPreSwActv_Task_Isr (void)
{
    SWAdp_ClrIrq(ESC_SYNCPRE_INTSRC); /*clear software interrupt flag*/
    ESC_Status_ActivateSyncPre();  /* activate sync pre task*/
}

#if (ESC_SWTSYNRTMEASMT_SC == 1)

/**
 ************************************************************************************************************
 * ESC_SuperVisionSyncS0_Proc process, is called before the process ESC_Schedule_Proc
 *
 * detailed description of process: This process will calculate the total gross run time taken from the start
 * of the SyncPre task till the end of the SyncS0 Synchro task chain.
 * 
 * It also calculates and stores the maximum of all gross run times calculated in this process.
 * Maximum gross runtime calculation can be "enabled" or "reset and disabled" using calibration parameters.
 *
 * \usedresources
 ************************************************************************************************************
 */
void ESC_SuperVisionSyncS0_Proc(void)
{
    ESC_SyncS0_CurrGrossRt = (rba_OsShell_GetTimeStamp() - ESC_TicksCmplSynTskChain) / (ESC_TICKSPERUSU32);

    if(ESC_SyncS0_MaxGrossRt_Rst_C == 1)
	{
		ESC_SyncS0_MaxGrossRt = 0;
	}	
	else if (ESC_SyncS0_CurrGrossRt > ESC_SyncS0_MaxGrossRt)
    {
        ESC_SyncS0_MaxGrossRt = ESC_SyncS0_CurrGrossRt;
    }
    else
    {
        // do nothing
    }
}

/**
 ************************************************************************************************************
 * ESC_SuperVisionSyncS1_Proc process, is called before the process ESC_Schedule_Proc
 *
 * detailed description of process: This process will calculate the total gross run time taken from the start
 * of the SyncPre task till the end of the SyncS1 Synchro task chain.
 * 
 * It also calculates and stores the maximum of all gross run times calculated in this process.
 * Maximum gross runtime calculation can be "enabled" or "reset and disabled" using calibration parameters.
 *
 * \usedresources
 ************************************************************************************************************
 */

void ESC_SuperVisionSyncS1_Proc(void)
{
    ESC_SyncS1_CurrGrossRt = (rba_OsShell_GetTimeStamp() - ESC_TicksCmplSynTskChain) / (ESC_TICKSPERUSU32);

    
	if(ESC_SyncS1_MaxGrossRt_Rst_C == 1)
	{
		ESC_SyncS1_MaxGrossRt = 0;
	}
	else if (ESC_SyncS1_CurrGrossRt > ESC_SyncS1_MaxGrossRt)
    {
        ESC_SyncS1_MaxGrossRt = ESC_SyncS1_CurrGrossRt;
    }
    else
    {
        // do nothing
    }
}

/**
 ************************************************************************************************************
 * ESC_SuperVisionMI_Proc process, is called after the process responsible for deployment of Main Injection.
 *
 * detailed description of process: This process will calculate the total gross run time taken from the start
 * of the SyncPre task till the deployment of Main Injection.
 * 
 * It also calculates and stores the maximum of all gross run times calculated in this process.
 * Maximum gross runtime calculation can be "enabled" or "reset and disabled" using calibration parameters.
 *
 * \usedresources
 ************************************************************************************************************
 */
void ESC_SuperVisionMI_Proc(void)
{
    ESC_MI_CurrGrossRt = (rba_OsShell_GetTimeStamp() - ESC_TicksCmplSynTskChain) / (ESC_TICKSPERUSU32);

    if(ESC_MI_MaxGrossRt_Rst_C == 1)
	{
		ESC_MI_MaxGrossRt = 0;
	}	
    else if (ESC_MI_CurrGrossRt > ESC_MI_MaxGrossRt)
    {
        ESC_MI_MaxGrossRt = ESC_MI_CurrGrossRt;
    }
    else
    {
        // do nothing
    }
}

#endif

/**
 ***************************************************************************************************
 * ESC_Schedule_Proc process, is called at the end of the synchro chains (OS_BswEnd_SyncXXX_Task)
 *
 * detailed description of function: This function is called at the end of each synchro chain.
 * It has been designed to serialize Multi Core Angle Synchronous Processes.
 *
 * \usedresources
 ***************************************************************************************************
 */

void ESC_Schedule_Proc( void )
{

    if( ESC_BufSyncPnd_Struct.count > 0 )
    {
       ESC_BufSyncPnd_Dequeue();
    }
    else
    {
        ESC_ActivateSyncPreCall(ESC);
    }

    // end critical section

}

/**
 **************************************************************************************************
 *
 * ECU Ini of Multicore Angle Synchronous Scheduler
 *
 * Typ: INI PROCESS
 *
 * Initialize all relevant data for MAS during ECU start up.
 * This function initializes the variables declared inside ESC_Tasklink
 *
 **************************************************************************************************
 */
void ESC_Tasklink_Proc_Ini( void )
{
    ESC_stActivateSyncPre   = ESC_STBUFSYNCPNDINIT;
    ESC_cntStrtSyncPre      = 0;
	ESC_stActnSyncPre = FALSE;
	ESC_stmnSyncPre = ESC_NEW_SYNCPRE;
	#if (ESC_SWTSYNRTMEASMT_SC == 1)
		ESC_TicksCmplSynTskChain   = 0;
		ESC_SyncS0_CurrGrossRt = 0;
		ESC_SyncS0_MaxGrossRt  = 0;
		ESC_SyncS1_CurrGrossRt = 0;
		ESC_SyncS1_MaxGrossRt  = 0;
		ESC_MI_CurrGrossRt = 0;
		ESC_MI_MaxGrossRt  = 0;
	#endif	
	ESC_BufSyncPnd_Init();

    return;
}
