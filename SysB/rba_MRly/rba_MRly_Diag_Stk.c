/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/**
 * \rba_comp rba_MRly_Diag
 * \ingroup rba_MRly
 * \brief Diagnosis of sticky main relay
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_MRly.h"
#include "rba_MRly_Prv.h"
#include "rba_MRly_Cfg_SchM.h"
#include "Dem.h"
#include "NvM.h"
#include "WdgIf.h"

#ifndef RBA_MRLY_CFG_MECHANICALDIAGNOSIS_INHIBITION
    #error RBA_MRLY_CFG_MECHANICALDIAGNOSIS_INHIBITION is not defined
#elif (RBA_MRLY_CFG_MECHANICALDIAGNOSIS_INHIBITION ==1)
#include "FiM.h"
#endif

#ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
#include "Det.h"

// error ids
    #define RBA_MRLY_DET_ERROR_ID_NVM_READ_ERROR                  (0)    //!NVM not readable
    #define RBA_MRLY_DET_ERROR_STATE_INVALID                      (1)    //!< state not defined
    #define RBA_MRLY_DET_ERROR_ID_NVM_WRITE_BLOCK_ERROR           (2)    //!< NVM not writable, return value not ok
    #define RBA_MRLY_DET_ERROR_ID_NVM_WRITE_GET_STATUS_ERROR      (3)    //!< NVM error status, return value not ok
    #define RBA_MRLY_DET_ERROR_ID_NVM_WRITE_REQUEST_ERROR         (4)    //!< NVM not writable during clear status
    #define RBA_MRLY_DET_ERROR_ID_NVM_WRITE_BLOCK_OK_ERROR        (5)    //!< NVM not writable after successfull diagnosis, return value not ok
    #define RBA_MRLY_DET_ERROR_ID_NVM_WRITE_BLOCK_FAULT_ERROR     (6)    //!< NVM not writable after failed diagnosis, return value not ok
    #define RBA_MRLY_DET_ERROR_ID_NVM_WRITE_GET_STATUS_AFTER_DIAG_ERROR      (7)    //!< NVM error status after diagnosis, return value not ok
    #define RBA_MRLY_DET_ERROR_ID_NVM_WRITE_REQUEST_AFTER_DIAG_ERROR         (8)    //!< NVM not writable after diagnosis during update status
    #define RBA_MRLY_DET_ERROR_ID_NVM_WRITE_ERROR_SHDWN           (9)    //!< NVM not writable during shutdown
    #define RBA_MRLY_DET_ERROR_ID_FIM_PERMISSION_ERROR            (10)   //!< FIM is not ready to execute inhibition

#endif

/*defines */
#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H

#ifndef    RBA_MRLY_DIAG_STK_EVENT_DISABLED
static FUNC(boolean, AUTOMATIC) rba_MRly_Prv_Diag_OffDetected(void);
static FUNC(boolean, AUTOMATIC) rba_MRly_Prv_Diag_OkDetected(void);
#endif
#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define RBA_MRLY_START_SEC_CONST_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H

/* NvM-Rom default values of Sticky Diagnosis, not tested, no diagnosis */
/*MISRA RULE 8.8 VIOLATION: Variable included in NvM with external declaration */
const rba_MRly_Diag_NvMBlk_tst rba_MRly_Diag_StkNvMRomBlk_cst = {{ rba_MRly_Diag_NotTested_e}, {rba_MRly_Diag_NoError_e }};
#define RBA_MRLY_STOP_SEC_CONST_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H

#define RBA_MRLY_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H
/* State machine for main relay diagnosis */
/*MISRA RULE 8.8 VIOLATION: Variable used in TestCd with external declaration */
VAR(rba_MRly_Diag_Stk_State_ten, AUTOMATIC) rba_MRly_Diag_StkState_en;
/*MISRA RULE VIOLATION: Variable used for debugging */
static VAR(rba_MRly_Diag_NvMBlk_tst, AUTOMATIC) rba_MRly_Diag_StkNvMRamBlkDbg_st;
/* NvM-Ram Mirrow of Sticky Diagnosis */
/*MISRA RULE 8.8 VIOLATION: Variable included in NvM with external declaration  (storage of tested and error info)*/
VAR(rba_MRly_Diag_NvMBlk_tst, AUTOMATIC) rba_MRly_Diag_StkNvMRamBlk_st;
/* Variable for debounce timer */
static VAR(rba_MRly_Deb_tst, AUTOMATIC) rba_MRly_Diag_Stk_Deb_st;

#define RBA_MRLY_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H



/*
 ***************************************************************************************************
 * Processes
 ***************************************************************************************************
 */

#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H

/* @brief: Initialization function for Main Relay diagnosis
 * This function is called once per power cycle
 */

FUNC(void, AUTOMATIC) rba_MRly_Diag_Ini(void)
{
    /*rba_MRly_DebSetTimes is called to set the debounce time in the structure.only one debounce direction is available
     * therefore third parameter is 0
     */
    rba_MRly_DebSetTimes(&rba_MRly_Diag_Stk_Deb_st, SchM_CData_rba_MRly_rba_MRly_Diag_Stk_tiOkError_C(), 0);

    if (rba_MRly_Pbcfg_Get_Diag_StkBehaviour() == rba_MRly_Diag_Cfg_Stk_Disabled_e)  /*if Diagnosis is disabled in configuration*/
    {
        rba_MRly_Diag_StkState_en = rba_MRly_Diag_Stk_State_NoDiagnosis_e;  /* Diagnosis Sticky State is set to No diagnosis*/
        rba_MRly_Diag_StkNvMRamBlkDbg_st.Error_u.Error_en = rba_MRly_Diag_NoError_e;
        rba_MRly_Diag_StkNvMRamBlkDbg_st.Tested_u.Tested_en= rba_MRly_Diag_NotTested_e;
    }
    else    /*if Diagnosis is enabled in configuration*/
    {
        rba_MRly_Diag_StkState_en = rba_MRly_Diag_Stk_State_Init_e;
        rba_MRly_Diag_StkNvMRamBlkDbg_st.Error_u.Error_en = rba_MRly_Diag_ErrorUninitialized_e;
        rba_MRly_Diag_StkNvMRamBlkDbg_st.Tested_u.Tested_en= rba_MRly_Diag_TestUninitialized_e;
    }
}


/* @brief: Cyclical runnable task to execute Main Relay Diagnosis */

FUNC(void, AUTOMATIC) rba_MRly_Diag_Proc_10ms(void)
{
#ifndef    RBA_MRLY_DIAG_STK_EVENT_DISABLED

    rba_MRly_Diag_Stk_State_ten currentState;
    rba_MRly_Diag_Stk_State_ten nextState;

    rba_MRly_Diag_Cfg_StkBehaviour_ten StkBehaviour_en;
    boolean DiagInhibit_b;

    SchM_Enter_rba_MRly_Diag_Stk();
    currentState = rba_MRly_Diag_StkState_en;
    nextState = rba_MRly_Diag_StkState_en;
    SchM_Exit_rba_MRly_Diag_Stk();

    /* Get the StkBehaviour information*/
    StkBehaviour_en = rba_MRly_Pbcfg_Get_Diag_StkBehaviour();

    /* Check whether diagonosis is enabled*/
    DiagInhibit_b = rba_MRly_Prv_Diag_OffDetected();


    switch (currentState)
    {
        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_Init_e):
        {

            /* If diagnosis is configured switch to next state */
            if ((StkBehaviour_en == rba_MRly_Diag_Cfg_Stk_UpPhase_e) ||
                    (StkBehaviour_en == rba_MRly_Diag_Cfg_Stk_ShutDown_e))
            {
                nextState = rba_MRly_Diag_Stk_State_MemoryQueueRequest_e;
            }
            else
            {
                nextState = rba_MRly_Diag_Stk_State_NoDiagnosis_e;
            }

        }
        break; /*rba_MRly_Diag_Stk_State_Init_e*/

        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_MemoryQueueRequest_e):
        {

            Std_ReturnType RetValNvM;
            /* Trigger reading of NvM */
            RetValNvM = NvM_ReadBlock(NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk, &rba_MRly_Diag_StkNvMRamBlk_st);

            if (RetValNvM == E_OK)
            {
                nextState = rba_MRly_Diag_Stk_State_MemoryWaitRequest_e;
            }
            else
            {
                nextState = rba_MRly_Diag_Stk_State_MemoryQueueRequest_e;
            }


        }
        break; /*MemoryQueuRequest_e*/

        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_MemoryWaitRequest_e):
        {
            Std_ReturnType RetValNvM;
            NvM_RequestResultType NvMState;

            /* Get status of NvM_ReadAll */
            RetValNvM = NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk, &NvMState);
            /* Read pending*/

            if (RetValNvM == E_OK)
            {
                if ((NvMState == NVM_REQ_PENDING))
                {
                    /* Remain in state wait */
                    nextState = rba_MRly_Diag_Stk_State_MemoryWaitRequest_e;
                }
                /* Read finished */
                else if ((NvMState == NVM_REQ_OK))
                {
                    /* Store last NvM values*/
                    rba_MRly_Diag_StkNvMRamBlkDbg_st.Error_u.Error_en = rba_MRly_Diag_StkNvMRamBlk_st.Error_u.Error_en;
                    rba_MRly_Diag_StkNvMRamBlkDbg_st.Tested_u.Tested_en = rba_MRly_Diag_StkNvMRamBlk_st.Tested_u.Tested_en;
                    /* Continue to Ini*/
                    nextState = rba_MRly_Diag_Stk_State_ReportClearStore_e;
                }
                /* Fault path*/
                else
                {
                    nextState = rba_MRly_Diag_Stk_State_MemoryDefect_e;
                }
            }
        }
        break; /*rba_MRly_Diag_Stk_State_MemoryWaitRequest_e*/

        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_MemoryDefect_e):
        {
            #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_PROC_SERVICE_ID,
                    RBA_MRLY_DET_ERROR_ID_NVM_READ_ERROR);
            #endif
            /* Use default values */
            rba_MRly_Diag_StkNvMRamBlk_st.Tested_u.Tested_en= rba_MRly_Diag_NotTested_e;
            rba_MRly_Diag_StkNvMRamBlk_st.Error_u.Error_en = rba_MRly_Diag_NoError_e;

            nextState = rba_MRly_Diag_Stk_State_ReportClearStore_e;
        }
        break; /*rba_MRly_Diag_Stk_State_MemoryDefect_e*/

        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_ReportClearStore_e):
        {
            Std_ReturnType RetValNvM;

            /* Test executed in last driving cycle */
            if (rba_MRly_Diag_StkNvMRamBlk_st.Tested_u.Tested_en == rba_MRly_Diag_Tested_e)
            {
                /* Error detected */
                if (rba_MRly_Diag_StkNvMRamBlk_st.Error_u.Error_en == rba_MRly_Diag_Error_e)
                {
                    Dem_ReportErrorStatus(DemConf_DemEventParameter_rba_MRly_Diag_Stk_Event, DEM_EVENT_STATUS_FAILED);
                }
                else
                {
                    Dem_ReportErrorStatus(DemConf_DemEventParameter_rba_MRly_Diag_Stk_Event, DEM_EVENT_STATUS_PASSED);
                }
            }

            /* Set Nv-Block to not tested */
            rba_MRly_Diag_StkNvMRamBlk_st.Tested_u.Tested_en= rba_MRly_Diag_NotTested_e;
            rba_MRly_Diag_StkNvMRamBlk_st.Error_u.Error_en = rba_MRly_Diag_NoError_e;


            RetValNvM = NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk, &rba_MRly_Diag_StkNvMRamBlk_st);

            /*If the operation is failed, raise an error to DET*/
            if (RetValNvM != E_OK)
            {
                #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_PROC_SERVICE_ID,
                        RBA_MRLY_DET_ERROR_ID_NVM_WRITE_BLOCK_ERROR);
                #endif
            }
            nextState = rba_MRly_Diag_Stk_State_StorageClearWait_e;
        }
        break; /* ReportError_e*/
        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_StorageClearWait_e):
        {
            Std_ReturnType RetValNvM;
            NvM_RequestResultType NvMState;

            /* Get status of NvM_ReadAll */
            RetValNvM = NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk, &NvMState);
            /* Write pending*/

            if (RetValNvM == E_OK)
            {
                if ((NvMState == NVM_REQ_PENDING))
                {
                    /* Remain in state rba_MRly_Diag_Stk_State_StorageClearWait_e */
                    nextState = rba_MRly_Diag_Stk_State_StorageClearWait_e;
                }
                /* Write finished */
                else
                {
                    if ((NvMState != NVM_REQ_OK))
                    {
                        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                        (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_PROC_SERVICE_ID,
                                RBA_MRLY_DET_ERROR_ID_NVM_WRITE_REQUEST_ERROR);
                        #endif
                    }
                    if (StkBehaviour_en == rba_MRly_Diag_Cfg_Stk_UpPhase_e)
                    {
                        nextState = rba_MRly_Diag_Stk_State_Idle_e;
                    }
                    else
                    {
                        nextState = rba_MRly_Diag_Stk_State_DiagShDwn_e;
                    }
                }
            }
            else
            {
                #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_PROC_SERVICE_ID,
                        RBA_MRLY_DET_ERROR_ID_NVM_WRITE_GET_STATUS_ERROR);
                #endif
            }
        }
        break; /*rba_MRly_Diag_Stk_State_StorageClearWait_e*/

        /******************************************************************************************/

        case (rba_MRly_Diag_Stk_State_Idle_e):
        {
            /* If main relay control state is set to open, the sticky diagnosis can be executed */
            if (rba_MRly_Ctrl_Get() == rba_MRly_Ctrl_Open_e)
            {
                nextState = rba_MRly_Diag_Stk_State_DiagCycle_PreFault_e;
                /* start debounce time */
                rba_MRly_DebStart(&rba_MRly_Diag_Stk_Deb_st, rba_MRly_Deb_Direction_OkError_e);
            }
            else
            {
                /* do nothing */
                nextState = rba_MRly_Diag_Stk_State_Idle_e;
            }

        }
        break; /* rba_MRly_Diag_Stk_State_Idle_e */

        /******************************************************************************************/

        case (rba_MRly_Diag_Stk_State_DiagCycle_Ok_e):
        {
            Std_ReturnType RetValNvM;
            /* Ok handling */

            /* Set Nv-Block to not tested */
            rba_MRly_Diag_StkNvMRamBlk_st.Tested_u.Tested_en= rba_MRly_Diag_Tested_e;
            rba_MRly_Diag_StkNvMRamBlk_st.Error_u.Error_en = rba_MRly_Diag_NoError_e;

            RetValNvM = NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk, &rba_MRly_Diag_StkNvMRamBlk_st);

            /*If the operation is failed, raise an error to DET*/
            if (RetValNvM != E_OK)
            {
                #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_PROC_SERVICE_ID,
                        RBA_MRLY_DET_ERROR_ID_NVM_WRITE_BLOCK_OK_ERROR);
                #endif
            }
            nextState = rba_MRly_Diag_Stk_State_StorageWait_e;
        }
        break; /* rba_MRly_Diag_Stk_State_DiagCycle_Ok_e */


        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_DiagCycle_Fault_e):
        {
            Std_ReturnType RetValNvM;

            /* Set Nv-Block to not tested */
            rba_MRly_Diag_StkNvMRamBlk_st.Tested_u.Tested_en= rba_MRly_Diag_Tested_e;
            rba_MRly_Diag_StkNvMRamBlk_st.Error_u.Error_en = rba_MRly_Diag_Error_e;

            RetValNvM = NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk, &rba_MRly_Diag_StkNvMRamBlk_st);

            /*If the operation is failed, raise an error to DET*/
            if (RetValNvM != E_OK)
            {
                #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_PROC_SERVICE_ID,
                        RBA_MRLY_DET_ERROR_ID_NVM_WRITE_BLOCK_FAULT_ERROR);
                #endif
            }
            nextState = rba_MRly_Diag_Stk_State_StorageWait_e;
        }
        break; /* rba_MRly_Diag_Stk_State_DiagCycle_Fault_e */

        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_DiagCycle_PreFault_e):
        {
            if (rba_MRly_Ctrl_Get() == rba_MRly_Ctrl_Close_e)
            {
                nextState = rba_MRly_Diag_Stk_State_Idle_e;
            }

            /* Diagnosis inhibited */
            else if (DiagInhibit_b == TRUE)
            {
                nextState = rba_MRly_Diag_Stk_State_DiagInhibition_e;
            }
            /* Transition to Ok if main relay is detected as open */
            else if (rba_MRly_Prv_Diag_OkDetected() == TRUE)
            {
                nextState = rba_MRly_Diag_Stk_State_DiagCycle_Ok_e;
            }
            /* Transtion to Fault*/
            else if (rba_MRly_DebElapsed(&rba_MRly_Diag_Stk_Deb_st) == TRUE)
            {
                nextState = rba_MRly_Diag_Stk_State_DiagCycle_Fault_e;
            }
            /* stay */
            else
            {
                nextState = rba_MRly_Diag_Stk_State_DiagCycle_PreFault_e;
            }

        }
        break; /* rba_MRly_Diag_Stk_State_DiagCycle_PreFault_e */
        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_StorageWait_e):
        {
            Std_ReturnType RetValNvM;
            NvM_RequestResultType NvMState;

            /* Get status of NvM_ReadAll */
            RetValNvM = NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk, &NvMState);

            if (RetValNvM == E_OK)
            {
                /* Write pending*/
                if ((NvMState == NVM_REQ_PENDING))
                {
                    /* Remain in state rba_MRly_Diag_Stk_State_StorageWait_e */
                    nextState = rba_MRly_Diag_Stk_State_StorageWait_e;
                }
                /* Write finished */
                else
                {
                    /*If the operation is failed, raise an error to DET*/
                    if (NvMState != NVM_REQ_OK)
                    {
                        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                        (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_PROC_SERVICE_ID,
                                RBA_MRLY_DET_ERROR_ID_NVM_WRITE_REQUEST_AFTER_DIAG_ERROR);
                        #endif
                    }
                    /* Go to Finished state */
                    nextState = rba_MRly_Diag_Stk_State_Finished_e;
                }
            }
            /*If the operation is failed, raise an error to DET*/
            else
            {
                #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
                (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_PROC_SERVICE_ID,
                        RBA_MRLY_DET_ERROR_ID_NVM_WRITE_GET_STATUS_AFTER_DIAG_ERROR);
                #endif
            }
        }
        break; /*rba_MRly_Diag_Stk_State_StorageWait_e*/

        /******************************************************************************************/
       case (rba_MRly_Diag_Stk_State_Finished_e):
       {
           /* diagnosis finished, restart diagnosis if Main Relay is closed again else do nothing */
           if (rba_MRly_Ctrl_Get() == rba_MRly_Ctrl_Close_e)
           {
               nextState = rba_MRly_Diag_Stk_State_Init_e;
           }

       }
       break; /* rba_MRly_Diag_Stk_State_NoDiagnosis_e */

        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_DiagShDwn_e):
        {
            /* If Fid has been released */
            if (DiagInhibit_b == TRUE)
            {
                nextState = rba_MRly_Diag_Stk_State_DiagInhibition_e;
            }
        }
        break; /* rba_MRly_Diag_Stk_State_DiagShDwn_e */
        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_ShDwn_e):
        {
            /* do nothing, action will be done in rba_MRly_Diag_Stk_ShutDown()*/
        }
        break; /* rba_MRly_Diag_Stk_State_ShDwn_e */
        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_DiagInhibition_e):
        {
            /* If main relay diagnosis during ShutDown is configured and Fid has been released */
            if ((StkBehaviour_en == rba_MRly_Diag_Cfg_Stk_ShutDown_e) && (DiagInhibit_b == FALSE))
            {
                nextState = rba_MRly_Diag_Stk_State_DiagShDwn_e;
            }/* If main relay diagnosis during UpPhase is configured and target state is set to close */
            else if ((StkBehaviour_en == rba_MRly_Diag_Cfg_Stk_UpPhase_e) && (rba_MRly_Ctrl_Get() == rba_MRly_Ctrl_Close_e))
            {
                nextState = rba_MRly_Diag_Stk_State_Init_e;
            }/* stay in this state */
            else
            {
                nextState = rba_MRly_Diag_Stk_State_DiagInhibition_e;
            }
        }
        break; /* rba_MRly_Diag_Stk_State_DiagInhibition_e */

        /******************************************************************************************/
        case (rba_MRly_Diag_Stk_State_NoDiagnosis_e):
        {
            /* diagnosis not configured, do nothing */

        }
        break; /* rba_MRly_Diag_Stk_State_NoDiagnosis_e */
        /******************************************************************************************/
        default:
        {
            #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
            (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_PROC_SERVICE_ID,
                        RBA_MRLY_DET_ERROR_STATE_INVALID);
            #endif

            nextState = rba_MRly_Diag_Stk_State_NoDiagnosis_e;
        }
        break;
    }

    SchM_Enter_rba_MRly_Diag_Stk();
    rba_MRly_Diag_StkState_en = nextState;
    SchM_Exit_rba_MRly_Diag_Stk();
#endif
}

#ifndef    RBA_MRLY_DIAG_STK_EVENT_DISABLED

/* Ok is detected if main relay measured state is open */
static FUNC(boolean, AUTOMATIC) rba_MRly_Prv_Diag_OkDetected(void)
{
    boolean retval = FALSE;
    if (rba_MRly_Sens_Measd_Get() == rba_MRly_Sens_IsOpen_e)
    {
        retval = TRUE;
    }
return retval;
}

/* Ok is detected if main relay target state is open */
static FUNC(boolean, AUTOMATIC) rba_MRly_Prv_Diag_OffDetected(void)
{
    boolean retval = FALSE;

#ifndef RBA_MRLY_CFG_MECHANICALDIAGNOSIS_INHIBITION
    #error RBA_MRLY_CFG_MECHANICALDIAGNOSIS_INHIBITION is not defined
#elif (RBA_MRLY_CFG_MECHANICALDIAGNOSIS_INHIBITION ==1)
    Std_ReturnType request_validity;
    boolean permission = FALSE;
    /*  Query for Permission to FiM */
    request_validity  =  FiM_GetFunctionPermission( FiMConf_FiMFID_FiMFID_rba_MRly_Diag_Stk, &permission );

    if(request_validity == E_OK)
    {
        if( permission == TRUE )
        {
            retval = FALSE;     // return FALSE if the Permission is Granted
        }
        else
        {
            retval = TRUE;      // return TRUE if the Permission is Denied
        }
    }
    else
    {
        retval = FALSE;        // return FALSE to Continue the Mechanical Diagnosis execution, since FiM is not ready to the ststus of execution permission.
        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
            (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_PROC_SERVICE_ID,
                    RBA_MRLY_DET_ERROR_ID_FIM_PERMISSION_ERROR);
        #endif
    }
#endif
    return retval;
}


#endif
/*
 ***************************************************************************************************
 * APIs
 ***************************************************************************************************
 */

/**
 * @brief Diagnosis of sticky main relay finished
 * @return Diagnosis of sticky main relay finished
 *
 * Returns if the diagnosis of sticky main relay has been finished.
 * Note: The sticky main relay diagnosis can be "retriggered", thus the state can change from
 * "finished" to "not finished" multiple times.
 *
 * \rba_example
 * \code
 * #include "rba_MRly.h"

 *
 * void main(void)
 * {
 *      switch (rba_MRly_Diag_GetDiagStatus())
 *      {
 *          case rba_MRly_Diag_NotFinished_e:
 *          // Sticky main relay diagnosis has not been finished
 *          break;
 *
 *          case rba_MRly_Diag_Finished_e:
 *          // Sticky main relay diagnosis has not been finished
 *          break;
 *
 *      }
 * }
 * \endcode
 *
 */
FUNC(rba_MRly_Diag_StickyDiagStatus_ten, AUTOMATIC) rba_MRly_Diag_GetDiagStatus(void)
{
    rba_MRly_Diag_StickyDiagStatus_ten retval = rba_MRly_Diag_NotFinished_e;

    /* check diagnosis is in an end state */
    if (    (rba_MRly_Diag_StkState_en == rba_MRly_Diag_Stk_State_Finished_e)
         || (rba_MRly_Diag_StkState_en == rba_MRly_Diag_Stk_State_DiagInhibition_e)
         || (rba_MRly_Diag_StkState_en == rba_MRly_Diag_Stk_State_NoDiagnosis_e)
       )
    {
        retval = rba_MRly_Diag_Finished_e;
    }

    return retval;
}

/* @brief: Preparation for main relay sticky diagnosis in ShutDown
 * Must be called before main relay is opend. Must only be called in EcuM_AL_SwitchOff.
 */
FUNC(void, AUTOMATIC) rba_MRly_Diag_Stk_ShutDownPreparation(void)
{
    #ifndef    RBA_MRLY_DIAG_STK_EVENT_DISABLED

    NvM_RequestResultType RetValNvM;

    /* Check if diagnosis during ShutDow is configured and check if last state was DiagOn*/
    if ((rba_MRly_Pbcfg_Get_Diag_StkBehaviour() == rba_MRly_Diag_Cfg_Stk_ShutDown_e)
            && (rba_MRly_Diag_StkState_en == rba_MRly_Diag_Stk_State_DiagShDwn_e))
    {

        /* Set Nv-Block to not tested */
        rba_MRly_Diag_StkNvMRamBlk_st.Tested_u.Tested_en= rba_MRly_Diag_Tested_e;
        rba_MRly_Diag_StkNvMRamBlk_st.Error_u.Error_en = rba_MRly_Diag_NoError_e;

        /* NvM result will not be evaluated in ShutDown */
        RetValNvM = NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk, &rba_MRly_Diag_StkNvMRamBlk_st);

        /*If the operation is failed, raise an error to DET*/
        if (RetValNvM != E_OK)
        {
            #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
            (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_STK_SHUTDOWNPREPARTION_SERVICE_ID,
                    RBA_MRLY_DET_ERROR_ID_NVM_WRITE_ERROR_SHDWN);
            #endif
        }
        /* preparation done, go to rba_MRly_Diag_Stk_State_ShDwn_e state for diagnosis execution */
        rba_MRly_Diag_StkState_en = rba_MRly_Diag_Stk_State_ShDwn_e;
    }
    #endif
}

/* @brief: Main relay sticky diagnosis in ShutDown
 * Must be called after main relay is opend. Must only be called in EcuM_AL_SwitchOff.
 */
FUNC(void, AUTOMATIC) rba_MRly_Diag_Stk_ShutDown(void)
{
    #ifndef    RBA_MRLY_DIAG_STK_EVENT_DISABLED

    NvM_RequestResultType RetValNvM;

    /* Check if diagnosis during ShutDow is configured and check if last state was ShDwn_e*/
    if ((rba_MRly_Pbcfg_Get_Diag_StkBehaviour() == rba_MRly_Diag_Cfg_Stk_ShutDown_e)
            && (rba_MRly_Diag_StkState_en == rba_MRly_Diag_Stk_State_ShDwn_e))
    {
        /* Start timer */
        rba_MRly_DebStart(&rba_MRly_Diag_Stk_Deb_st, rba_MRly_Deb_Direction_OkError_e);
        while (rba_MRly_DebElapsed(&rba_MRly_Diag_Stk_Deb_st) == FALSE)
        {
            /* Wait until main relay is open */
            WdgIf_Rb_WatchDogHandle();
        }

        /* Set Nv-Block to not tested */
        rba_MRly_Diag_StkNvMRamBlk_st.Tested_u.Tested_en= rba_MRly_Diag_Tested_e;
        rba_MRly_Diag_StkNvMRamBlk_st.Error_u.Error_en = rba_MRly_Diag_Error_e;

        /* NvM result will not be evaluated in ShutDown */
        RetValNvM = NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk, &rba_MRly_Diag_StkNvMRamBlk_st);

        /*If the operation is failed, raise an error to DET*/
        if (RetValNvM != E_OK)
        {
            #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
            (void)Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DIAG_STK_SHUTDOWN_SERVICE_ID,
                    RBA_MRLY_DET_ERROR_ID_NVM_WRITE_ERROR_SHDWN);
            #endif
        }
    }
    #endif

}

#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

//! @}

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

