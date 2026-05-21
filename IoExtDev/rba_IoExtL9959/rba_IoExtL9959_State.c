/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

/*
***********************************************************************************************************************
* Includes
***********************************************************************************************************************
*/
#include "rba_IoExtL9959.h"

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

# include "rba_IoExtL9959_Prv.h"
# include "rba_IoExtL9959_Cfg_SchM.h"

/*
***********************************************************************************************************************
* Code
***********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H

/*
***********************************************************************************************************************
* Prototpyes file intern subfunctions
***********************************************************************************************************************
*/
static void rba_IoExtL9959_StopOLSwOff(uint32 idxDev_u32);
static void rba_IoExtL9959_StopTP(uint32 idxDev_u32);
static void rba_IoExtL9959_TP_Failure(uint32 idxDev_u32);

/*
***********************************************************************************************************************
* File intern subfunctions
***********************************************************************************************************************
*/
static void rba_IoExtL9959_StopOLSwOff(uint32 idxDev_u32)
{
    /*take care for tested flags*/
    if((    rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 & RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ)
         == RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ)
    {
        rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 &= (uint8)~(RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ);
        rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 |= (uint8)(   RBA_IOEXTL9959_DIAGFLAG_NEW
                                                                          | RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_ABB);
    }
    rba_IoExtL9959_DiagOL_ast[idxDev_u32].cntrSwOffTask_u16           = 0;
    rba_IoExtL9959_DiagOL_ast[idxDev_u32].isSwOffTaskCounterEnabled_b = FALSE;
    rba_IoExtL9959_DiagOL_ast[idxDev_u32].hasSwOffErrorDetected_b     = FALSE;
    rba_IoExtL9959_DiagOL_ast[idxDev_u32].hasSwOffPermError_b         = FALSE;
    rba_IoExtL9959_DiagOL_ast[idxDev_u32].nrMaxSwOffTask_u16          =
                                                   rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst->tiSwOffDelay_cu16;
}

static void rba_IoExtL9959_StopTP(uint32 idxDev_u32)
{
    rba_IoExtL9959_Tstpls_End(idxDev_u32);
    if(rba_IoExtL9959_Switch_On_e == rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en)
    {
        rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_On_e;
    }
    else
    {
        rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_Off_e;
    }
}

static void rba_IoExtL9959_TP_Failure(uint32 idxDev_u32)
{
    rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 &= (uint8)~(   RBA_IOEXTL9959_DIAGFLAG_TSTREQ
                                                                       | RBA_IOEXTL9959_DIAGFLAG_TSTRUN);
    rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 |= (uint8) (   RBA_IOEXTL9959_DIAGFLAG_TSTABORTED
                                                                       | RBA_IOEXTL9959_DIAGFLAG_NEW);
    rba_IoExtL9959_Tstpls_End(idxDev_u32);
    if(rba_IoExtL9959_Switch_On_e == rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en)
    {
       rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_On_e;
    }
    else
    {
       rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_Off_ActDeb_e;
    }
}

/*
 **********************************************************************************************************************
 * rba_IoExtL9959_SetQueueEntry - enters L9959 state change request into FIFO queue.
 *
 * \param           uint32              idxDev_u32   number of device
 * \param           L9959_Event_ten     Event_en   requested event
 * \return          StdReturnType       E_OK     - sucessful entry
 *                                      E_NOT_OK - failed    entry queue full
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtL9959_SetQueueEntry(uint32 idxDev_u32, rba_IoExtL9959_Event_ten Event_en)
{
    Std_ReturnType retval_uo;
    uint32 idx_u32;
    SchM_Enter_rba_IoExtL9959_GlobalVariables();
    if(    ( /* WrIdx + 1 exceeds RdIdx */
            (rba_IoExtL9959_Device_ast[idxDev_u32].idxWriteQueue_u8 + 1) ==
             rba_IoExtL9959_Device_ast[idxDev_u32].idxReadQueue_u8)
         ||
           ( /* WrIdx exceeds queue lenght AND RdIdx = 0 */
            ((rba_IoExtL9959_Device_ast[idxDev_u32].idxWriteQueue_u8 + 1) >= RBA_IOEXTL9959_STATEQ_LENGTH) &&
            (rba_IoExtL9959_Device_ast[idxDev_u32].idxReadQueue_u8 == 0)))
    {/* queue full */
        retval_uo = E_NOT_OK;
    }
    else
    {/* queue not full - put new entry into queue */
        idx_u32 = (uint32)rba_IoExtL9959_Device_ast[idxDev_u32].idxWriteQueue_u8;
        rba_IoExtL9959_Device_ast[idxDev_u32].stEventQueue_aen[idx_u32] = Event_en;
        rba_IoExtL9959_Device_ast[idxDev_u32].idxWriteQueue_u8++;
        if(rba_IoExtL9959_Device_ast[idxDev_u32].idxWriteQueue_u8 >= RBA_IOEXTL9959_STATEQ_LENGTH)
        {
            rba_IoExtL9959_Device_ast[idxDev_u32].idxWriteQueue_u8 = 0;
        }
        /* Switch on or Test pulse request stops Switch off diagnosis => set report flags of diagnosis */
        if(    (rba_IoExtL9959_QueueEntry_Switch_On_e  == Event_en)
            || (rba_IoExtL9959_QueueEntry_Req_TstPls_e == Event_en))
        {
            if(RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ ==
               (rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 & RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ))
            {
                rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 &=(uint8)~(RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ);
                rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 |=   RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_ABB;
            }
            if (rba_IoExtL9959_QueueEntry_Req_TstPls_e == Event_en)
            {
                rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 |= (uint8)(RBA_IOEXTL9959_DIAGFLAG_TSTREQ |
                                                                                    RBA_IOEXTL9959_DIAGFLAG_NEW);
            }
        }
        retval_uo = E_OK;
    }
    SchM_Exit_rba_IoExtL9959_GlobalVariables();
    return retval_uo;
}

/*
 * ********************************************************************************************************************
 * rba_IoExtL9959_GetQueueEntry - extact oldest L9959 queue entry out of FIFO queue.
 *
 * \param           uint32              idxDev_u32   number of device
 * \param           L9959_QEntries_t*   QueueEntry      result pointer
 * \return          bool                E_OK     - queue full  => put entry into result pointer
 *                                      E_NOT_OK - queue empty => nothing to do
 **********************************************************************************************************************
 */
 Std_ReturnType rba_IoExtL9959_GetQueueEntry(uint32 idxDev_u32, rba_IoExtL9959_Event_ten *Event_pen)
{
    Std_ReturnType retval_uo = E_NOT_OK;
    uint32 idx_u32;
    SchM_Enter_rba_IoExtL9959_GlobalVariables();
    if(rba_IoExtL9959_Device_ast[idxDev_u32].idxWriteQueue_u8 !=
       rba_IoExtL9959_Device_ast[idxDev_u32].idxReadQueue_u8 )
    {/* Queue not empty */
        idx_u32 = (uint32)rba_IoExtL9959_Device_ast[idxDev_u32].idxReadQueue_u8;
        *Event_pen = rba_IoExtL9959_Device_ast[idxDev_u32].stEventQueue_aen[idx_u32];
        rba_IoExtL9959_Device_ast[idxDev_u32].idxReadQueue_u8++;
        if(rba_IoExtL9959_Device_ast[idxDev_u32].idxReadQueue_u8 >= RBA_IOEXTL9959_STATEQ_LENGTH)
        {
            rba_IoExtL9959_Device_ast[idxDev_u32].idxReadQueue_u8 = 0;
        }
        retval_uo = E_OK;
    }
    SchM_Exit_rba_IoExtL9959_GlobalVariables();
    return retval_uo;
}

/*
 **********************************************************************************************************************
 * rba_IoExtL9959_StateMachine - central state machine.
 *
 * This is the only place where the state of the L9959 is handled.
 * L9959 internal functions and processes have to place their request via rba_IoExtL9959_SetQueueEntry().
 * The queue is read via rba_IoExtL9959_GetQueueEntry.
 *
 * \param           uint32 idxDev_u32 number of device
 * \return          void
 **********************************************************************************************************************
 */
void rba_IoExtL9959_StateMachine(uint32 idxDev_u32)
{
    rba_IoExtL9959_Event_ten    Event_en;
    uint32                      temp_u32;
    uint8                       temp_u8;
    uint8                       idxDevice_u8;
    uint8                       idxOLTemp_u8;
    uint8                       idxTestPlsTemp_u8;
    boolean                     exeStateMachine_b = FALSE;

    // Precompile index needed for SPI values
    uint8_least                 idxDevPreComp_qu8;

    if (NULL_PTR != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        const rba_IoExtL9959_DeviceConfig_tst* const Device_cacst = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst;
        const rba_IoExtL9959_Spi_tst*          const   xSpi_cpcst = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst;

        idxDevPreComp_qu8 = Device_cacst[idxDev_u32].idxDevPreComp_cu8;

        SchM_Enter_rba_IoExtL9959_GlobalVariables();
        if(FALSE == rba_IoExtL9959_Device_ast[idxDev_u32].isBusy_b)
        {/* state machine is free => let's use it */
            rba_IoExtL9959_Device_ast[idxDev_u32].isBusy_b = TRUE;
            exeStateMachine_b = TRUE;
        }
        SchM_Exit_rba_IoExtL9959_GlobalVariables();

        if(FALSE != exeStateMachine_b)
        {/* state machine is free => let's use it */
            rba_IoExtL9959_Device_ast[idxDev_u32].isBusy_b = TRUE;
            /* while queue is not empty */
            while(rba_IoExtL9959_GetQueueEntry(idxDev_u32, &Event_en) == E_OK)
            {
                switch(rba_IoExtL9959_Device_ast[idxDev_u32].state_en)
                {
                    /*
                     **************************************************************************************************
                     * Mon_Switch_On
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Mon_Switch_On_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Mon_Switch_Off_e == Event_en)
                        {
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) ==
                                    E_OK)
                            {
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_Off_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                        }
                        else if(rba_IoExtL9959_QueueEntry_Mon_Stop_e == Event_en)
                        {
                            /* Call Ppty at end of monitoring to prepare normal mode e.g. xMaxTaskValue_u16 */
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_On_e;
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Mon_Switch_Off
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Mon_Switch_Off_e:
                    {
                         if(rba_IoExtL9959_QueueEntry_Mon_Switch_On_e == Event_en)
                         {
                          /* Stop OL debouncing and reset tested flag */
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stIdle_e) ==
                                    E_OK)
                            {
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_On_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                         }
                         else if(rba_IoExtL9959_QueueEntry_Mon_Stop_e ==Event_en)
                         {
                             rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_Off_ActDeb_e;
                         }
                         else
                         {
                             /*Nothing to do but pamper misra */
                         }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Switch_On
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Switch_On_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Switch_Off_e == Event_en)
                        {
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) ==
                                    E_OK)
                            {
                                rba_IoExtL9959_DiagOL_ast[idxDev_u32].isSwOffTaskCounterEnabled_b = TRUE;
                                rba_IoExtL9959_DiagOL_ast[idxDev_u32].cntrSwOffTask_u16           = 0;
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_Off_ActDeb_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                        }
                        else if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            rba_IoExtL9959_MonReset(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_On_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Req_EnDisr_e == Event_en)
                        {
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Endisr_Req_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Req_TstPls_e == Event_en)
                        {
                            rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en = rba_IoExtL9959_Switch_On_e;
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Req_e;
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Switch_Off_ActDeb
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Switch_Off_ActDeb_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Switch_On_e == Event_en)
                        {
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stIdle_e) !=
                                    E_OK)
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                            /* Clear ENDISR request */
                            rba_IoExtL9959_idxEndisrPrio[idxDev_u32]=0;
                            rba_IoExtL9959_StopOLSwOff(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_On_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            rba_IoExtL9959_MonReset(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_Off_e;
                            /* Clear ENDISR request */
                            rba_IoExtL9959_idxEndisrPrio[idxDev_u32]=0;
                        }
                        /*
                         **********************************************************************************************
                         * This is a workaround for HW weak point
                         * "Diagnostics stops after detecting error in SW off Mode"
                         *
                         * 4th: fetch timer
                         * 5th: switch state
                         * 6th: prepare ports PWM = low = GPIO = no current over the load ; enable DIS = LOW
                         * 7th: start pmd timer
                         **********************************************************************************************
                        */
                        else if(rba_IoExtL9959_QueueEntry_Switch_Off_OL_e == Event_en)
                        {
                            /* Store first device index test pulse request for checking purpose */
                            temp_u8=rba_IoExtL9959_idxEndisrPrio[0];
                            idxOLTemp_u8 = 0;
                            /* Loop all devices for getting HIGH priority signal */
                            for (idxDevice_u8=0; idxDevice_u8< RBA_IOEXTL9959_MAXNUM_HBRSIGS; idxDevice_u8++)
                            {
                                if (temp_u8 < rba_IoExtL9959_idxEndisrPrio[idxDevice_u8])
                                {
                                    temp_u8=rba_IoExtL9959_idxEndisrPrio[idxDevice_u8];
                                    idxOLTemp_u8 = idxDevice_u8;
                                }
                            }
                       /* MISRA RULE 12.4 VIOLATION: If any one condition fails then OL request will not be processed */
                            if((rba_IoExtL9959_isTimerEngaged_OL_b == FALSE) &&
                               (idxOLTemp_u8 == (uint8)idxDev_u32) &&
                              (rba_IoExtLib_Timer_Fetch(rba_IoExtLibConf_rba_IoExtLibTimer_L9959_OL, 1, 10000) == E_OK))
                            {
                            /* Moved timer fetch to the last condition for evaluation due to if there is a demand for */
                            /* timer resource immediatly again then it should not call the timer fetch function */
                            /* The timer engaged global variable will not be released so no call to timer fetch */
                                rba_IoExtL9959_isTimerEngaged_OL_b = TRUE;
                                SchM_Enter_rba_IoExtL9959_GlobalVariables();
                                rba_IoExtL9959_idxDevOLSwOff_u8 = (uint8)idxDev_u32;
                                /* Clear ENDISR request */
                                rba_IoExtL9959_idxEndisrPrio[idxDev_u32]=0;
                                SchM_Exit_rba_IoExtL9959_GlobalVariables();
                                /* To ensure that no current flows via the output port => set pwm = 0% */
                                if(E_OK != rba_IoMcuPwm_SetDutyCycleImmediate(Device_cacst[idxDev_u32].idPwmSignal_cu16,
                                                                                  STD_LOW))
                                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                           RBA_IOEXTL9959_INSTANCE_ID,
                                                           RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                           RBA_IOEXTL9959_E_PWM_SET);
# endif
                                }
                                /* Enable chip */
                                if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 ,
                                        rba_IoSigDio_stIdle_e) != E_OK)
                                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                           RBA_IOEXTL9959_INSTANCE_ID,
                                                           RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                           RBA_IOEXTL9959_E_DIO_SET);
# endif
                                }
                                if(rba_IoExtLib_Timer_Start(
                                                             rba_IoExtLibConf_rba_IoExtLibTimer_L9959_OL,
                                                            &rba_IoExtL9959_OL_ToglDis,
                                                             RBA_IOEXTL9959_TSTPUL_DDIS_US) == E_OK)
                                {
                                    rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_Off_OL_e;
                                }
                                else
                                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                           RBA_IOEXTL9959_INSTANCE_ID,
                                                           RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                           RBA_IOEXTL9959_E_TIMER_START);
# endif
                                 }
                            }
                            else
                            {
                                /* If timer engaged or timer not available due to some reasons */
                                /* Decrement the OL counter so that in next Tx we will come again as the state is */
                                /* not changed */
                                SchM_Enter_rba_IoExtL9959_GlobalVariables();
                                rba_IoExtL9959_DiagOL_ast[idxDev_u32].cntrSwOffTask_u16=
                                        rba_IoExtL9959_DiagOL_ast[idxDev_u32].cntrSwOffTask_u16-1;
                                /* Check for the limit */
                                if (rba_IoExtL9959_idxEndisrPrio[idxDev_u32] < 255)
                                {
                                    rba_IoExtL9959_idxEndisrPrio[idxDev_u32]++;
                                }
                                SchM_Exit_rba_IoExtL9959_GlobalVariables();

# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_TIMER_FETCH);
# endif
                            }
                        }
                        /*
                         **********************************************************************************************
                         * End of HW workaround
                         **********************************************************************************************
                         */
                        else if(rba_IoExtL9959_QueueEntry_Req_TstPls_e == Event_en)
                        {
                            rba_IoExtL9959_StopOLSwOff(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en = rba_IoExtL9959_Switch_Off_ActDeb_e;
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Req_e;
                            /* Clear ENDISR request */
                            rba_IoExtL9959_idxEndisrPrio[idxDev_u32]=0;
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                            /* rba_IoExtL9959_QueueEntry_Switch_Off_e - Device is already in switchoff substate */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Switch_Off_ActDeb_Rest
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Switch_Off_ActDeb_Rest_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Switch_On_e == Event_en)
                        {
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stIdle_e) !=
                                    E_OK)
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                            rba_IoExtL9959_StopOLSwOff(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_On_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            rba_IoExtL9959_MonReset(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_Off_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Req_TstPls_e == Event_en)
                        {
                            rba_IoExtL9959_StopOLSwOff(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Req_e;
                            rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en = rba_IoExtL9959_Switch_Off_ActDeb_e;
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                            /* rba_IoExtL9959_QueueEntry_Switch_Off_e - Device is already in switchoff substate */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Switch_Off
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Switch_Off_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Switch_On_e == Event_en)
                        {
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stIdle_e) ==
                                    E_OK)
                            {
                                rba_IoExtL9959_StopOLSwOff(idxDev_u32);
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_On_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                        }
                        else if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            rba_IoExtL9959_MonReset(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_Off_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Req_TstPls_e == Event_en)
                        {
                            rba_IoExtL9959_StopOLSwOff(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en = rba_IoExtL9959_Switch_Off_e;
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Req_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_GetError_e == Event_en)
                        {   /* Restart SwOff OL diagnosis only after ASW trigger via GetErrorInfo interface */
                            rba_IoExtL9959_DiagOL_ast[idxDev_u32].cntrSwOffTask_u16 = 0;
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_Off_ActDeb_e;
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                            /* rba_IoExtL9959_QueueEntry_Switch_Off_e - Device is already in switchoff substate */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Switch_Off_OL
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Switch_Off_OL_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Switch_On_e == Event_en)
                        {
                            if(TRUE == rba_IoExtL9959_isTimerEngaged_OL_b)
                            {
                                if(E_OK != rba_IoExtLib_Timer_Free(rba_IoExtLibConf_rba_IoExtLibTimer_L9959_OL))
                                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                           RBA_IOEXTL9959_INSTANCE_ID,
                                                           RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                           RBA_IOEXTL9959_E_TIMER_RELEASE);
# endif
                                }
                                rba_IoExtL9959_isTimerEngaged_OL_b = FALSE;
                            }
                            /* Enable device via DIS */
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stIdle_e) !=
                                    E_OK)
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                            /* Restore PWM */
                            rba_IoExtL9959_RestorePwm(idxDev_u32);
                            rba_IoExtL9959_StopOLSwOff(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_On_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            if(TRUE == rba_IoExtL9959_isTimerEngaged_OL_b)
                            {
                                if(E_OK != rba_IoExtLib_Timer_Free(rba_IoExtLibConf_rba_IoExtLibTimer_L9959_OL))
                                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                           RBA_IOEXTL9959_INSTANCE_ID,
                                                           RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                           RBA_IOEXTL9959_E_TIMER_RELEASE);
# endif
                                }
                                rba_IoExtL9959_isTimerEngaged_OL_b = FALSE;
                            }
                            /* Disable device */
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) !=
                                    E_OK)
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                            /* Restore PWM */
                            rba_IoExtL9959_RestorePwm(idxDev_u32);
                            rba_IoExtL9959_MonReset(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_Off_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Switch_Off_OL_End_e == Event_en)
                        {
                            if(TRUE == rba_IoExtL9959_isTimerEngaged_OL_b)
                            {
                                if(E_OK != rba_IoExtLib_Timer_Free(rba_IoExtLibConf_rba_IoExtLibTimer_L9959_OL))
                                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                           RBA_IOEXTL9959_INSTANCE_ID,
                                                           RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                           RBA_IOEXTL9959_E_TIMER_RELEASE);
# endif
                                }
                                rba_IoExtL9959_isTimerEngaged_OL_b = FALSE;
                            }
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_Off_ActDeb_Rest_e;
                            /* Disable device */
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) !=
                                    E_OK)
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                            /* Restore PWM */
                            rba_IoExtL9959_RestorePwm(idxDev_u32);
                        }
                        else if(rba_IoExtL9959_QueueEntry_Req_TstPls_e == Event_en)
                        {
                           if(TRUE == rba_IoExtL9959_isTimerEngaged_OL_b)
                           {
                               if(E_OK != rba_IoExtLib_Timer_Free(rba_IoExtLibConf_rba_IoExtLibTimer_L9959_OL))
                               {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                   (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                          RBA_IOEXTL9959_INSTANCE_ID,
                                                          RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                          RBA_IOEXTL9959_E_TIMER_RELEASE);
# endif
                               }
                               rba_IoExtL9959_isTimerEngaged_OL_b = FALSE;
                           }
                           rba_IoExtL9959_StopOLSwOff(idxDev_u32);
                           rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en = rba_IoExtL9959_Switch_Off_ActDeb_e;
                           rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Req_e;
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                            /* rba_IoExtL9959_QueueEntry_Switch_Off_e - Device is already in switchoff substate */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Endisr_Req
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Endisr_Req_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Switch_On_e == Event_en)
                        {
                            /* nothing to do we will switch back into SWITCH_ON at the end of ENDISR */
                        }
                        else if(rba_IoExtL9959_QueueEntry_Switch_Off_e == Event_en)
                        {
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) ==
                                    E_OK)
                            {
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_Off_ActDeb_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                        }
                        else if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {   /* Switch into Monitoring mode has got highest prio,
                               don't care about DIS line setting result */
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) !=
                                    E_OK)
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                            rba_IoExtL9959_MonReset(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_Off_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Run_EnDisr_e == Event_en)
                        {
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) ==
                                    E_OK)
                            {
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Endisr_Run_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                        }
                        else if(rba_IoExtL9959_QueueEntry_Req_TstPls_e == Event_en)
                        {
                            rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en = rba_IoExtL9959_Switch_On_e;
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Req_e;
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Endisr_Run
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Endisr_Run_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Switch_On_e == Event_en)
                        {
                            /* nothing to do we will switch back into SWITCH_ON at the end of ENDISR */
                        }
                        else if(rba_IoExtL9959_QueueEntry_Switch_Off_e == Event_en)
                        {
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) ==
                                    E_OK)
                            {
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_Off_ActDeb_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                        }
                        else if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) !=
                                    E_OK)
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                            rba_IoExtL9959_MonReset(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_Off_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Run_EnDisr_e == Event_en)
                        { /* ReEnable of ENDISR */
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stIdle_e) ==
                                    E_OK)
                            {
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Endisr_End_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                        }
                        else if(rba_IoExtL9959_QueueEntry_Req_TstPls_e == Event_en)
                        {
                            rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en = rba_IoExtL9959_Switch_On_e;
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Req_e;
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Endisr_End
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Endisr_End_e:
                    {
                        uint8 dataConfig_u8 = Device_cacst[idxDev_u32].dataConfig_cu8;
                        /* HW weak point toggle OLDA bit to reactivate OL diagnosis in active mode */
                        if((dataConfig_u8 & RBA_IOEXTL9959_CONFIG_OLDA_MSK) == RBA_IOEXTL9959_CONFIG_OLDA_VAL)
                        {
                            xSpi_cpcst->TogConfSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] =
                                    (Spi_DataType)(   xSpi_cpcst->TogConfSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0]
                                                   | (Spi_DataType)((uint8)0xFE & dataConfig_u8));
                            xSpi_cpcst->TogConfSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[1] =
                                    (Spi_DataType)(   xSpi_cpcst->TogConfSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[1]
                                                    | dataConfig_u8);
                            if(E_OK != Spi_RbTransmit(xSpi_cpcst->TogConfSeq_cacst[idxDevPreComp_qu8].idSequence_cuo))
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_SPI_TX);
# endif
                            }
                         }
                        if(rba_IoExtL9959_QueueEntry_Switch_On_e == Event_en)
                        {
                            /* nothing to do we will switch to SWITCH_ON next 10ms */
                        }
                        else if(rba_IoExtL9959_QueueEntry_Switch_Off_e == Event_en)
                        {
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) ==
                                    E_OK)
                            {
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Switch_Off_ActDeb_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
                            }
                        }
                        else if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            rba_IoExtL9959_MonReset(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Mon_Switch_On_e;
                        }
                        else if(rba_IoExtL9959_QueueEntry_Req_TstPls_e == Event_en)
                        {
                            rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en = rba_IoExtL9959_Switch_On_e;
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Req_e;
                        }
                        else
                        {
                            /* Nothing to do but pamper misra */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Tstpls_Req
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Tstpls_Req_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            rba_IoExtL9959_MonReset(idxDev_u32);
                            /* Clear the test pulse request */
                            rba_IoExtL9959_idxTestPulsePrio[idxDev_u32]=0;
                            rba_IoExtL9959_StopTP(idxDev_u32);
                        }
                        else if(rba_IoExtL9959_QueueEntry_10ms_e == Event_en)
                        {
                            /* Store first device index test pulse request for checking purpose */
                            temp_u8=rba_IoExtL9959_idxTestPulsePrio[0];
                            idxTestPlsTemp_u8 = 0;
                            /* Loop all devices for getting HIGH priority signal */
                            for (idxDevice_u8=0; idxDevice_u8< RBA_IOEXTL9959_MAXNUM_HBRSIGS; idxDevice_u8++)
                            {
                                if (temp_u8 < rba_IoExtL9959_idxTestPulsePrio[idxDevice_u8])
                                {
                                    temp_u8=rba_IoExtL9959_idxTestPulsePrio[idxDevice_u8];
                                    idxTestPlsTemp_u8 = idxDevice_u8;
                                }
                            }
                        /* MISRA RULE 12.4 VIOLATION: If any one condition fails then test pulse request not processed*/
                            if ((rba_IoExtL9959_isTimerEngaged_b == FALSE) &&
                                    (idxDev_u32 == (uint32)idxTestPlsTemp_u8) &&
                                 (rba_IoExtLib_Timer_Fetch(rba_IoExtLibConf_rba_IoExtLibTimer_L9959, 1, 10000) == E_OK))
                            {
                            /* Moved timer fetch to the last condition for evaluation due to if there is a demand for */
                            /* timer resource immediatly again then it should not call the timer fetch function */
                            /* The timer engaged global variable will not be released so no call to timer fetch */
                                SchM_Enter_rba_IoExtL9959_GlobalVariables();
                                rba_IoExtL9959_isTimerEngaged_b = TRUE;
                                /* Clear the test pulse request as timer is available */
                                rba_IoExtL9959_idxTestPulsePrio[idxDev_u32]=0;
                                rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 &=
                                                                               (uint8)~(RBA_IOEXTL9959_DIAGFLAG_TSTREQ);
                                rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 |=
                                                                                 (uint8)(RBA_IOEXTL9959_DIAGFLAG_TSTRUN
                                                                                     |   RBA_IOEXTL9959_DIAGFLAG_NEW);
                                /* Tst Pul can be applied to only one device therefore store                        */
                                rba_IoExtL9959_idxDevTestPulse_u8 = (uint8)idxDev_u32;
                                /*Clear all tested flags and error phases                                           */
                                /* New tested flag concept */
                                rba_IoExtL9959_Diag_ast[idxDev_u32].TestedFlags_u8  = 0;
                                rba_IoExtL9959_Diag_ast[idxDev_u32].ErrorFlags_u16 = 0;
                                SchM_Exit_rba_IoExtL9959_GlobalVariables();

                                /* Start of DISEN reset at start of each test pulse */
                                if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 ,
                                        rba_IoSigDio_stActive_e) != E_OK)
                                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                           RBA_IOEXTL9959_INSTANCE_ID,
                                                           RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                           RBA_IOEXTL9959_E_DIO_SET);
# endif
                                }

                                /* Set port into forward direction */
                                if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDirSignal_cu16 ,
                                        rba_IoSigDio_stIdle_e) != E_OK)
                                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                           RBA_IOEXTL9959_INSTANCE_ID,
                                                           RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                           RBA_IOEXTL9959_E_DIO_SET);
# endif
                                }
                                /* Due to Autosar conventions 100% => 0x8000 */
                                if(E_OK!=rba_IoMcuPwm_SetDutyCycleImmediate(Device_cacst[idxDev_u32].idPwmSignal_cu16,
                                                                                0x8000))
                                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                           RBA_IOEXTL9959_INSTANCE_ID,
                                                           RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                           RBA_IOEXTL9959_E_PWM_SET);
# endif
                                }
                                if(rba_IoExtLib_Timer_Start( rba_IoExtLibConf_rba_IoExtLibTimer_L9959,
                                                            &rba_IoExtL9959_Tstpls_ToglDis,
                                                             RBA_IOEXTL9959_TSTPUL_DDIS_US) == E_OK)
                                {
                                    rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Fwd_Ctrl_1_e;
                                }
                                else
                                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                           RBA_IOEXTL9959_INSTANCE_ID,
                                                           RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                           RBA_IOEXTL9959_E_TIMER_START);
# endif
                                }
                            }
                            else
                            {
                                /* state remains in tstpulse req and try to fetch timer next 10ms */
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_TIMER_FETCH);
# endif
                            }
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Tstpls_Fwd_Ctrl_1
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Tstpls_Fwd_Ctrl_1_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            /* Clear the test pulse request */
                            rba_IoExtL9959_idxTestPulsePrio[idxDev_u32]=0;
                            rba_IoExtL9959_StopTP(idxDev_u32);
                        }
                        else if(rba_IoExtL9959_QueueEntry_Exe_TstPls_e == Event_en)
                        {
                            if(E_OK != rba_IoMcuPwm_SetDutyCycleImmediate(Device_cacst[idxDev_u32].idPwmSignal_cu16,
                                                                              STD_LOW))
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_PWM_SET);
# endif
                            }
                            if(E_OK == rba_IoExtLib_Timer_Start( rba_IoExtLibConf_rba_IoExtLibTimer_L9959,
                                                                &rba_IoExtL9959_Tstpls_Exe,
                                                                 RBA_IOEXTL9959_WIDTH_TO_DETECT_ERR_US))
                            {
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_FW_Low_1_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_TIMER_START);
# endif
                                rba_IoExtL9959_TP_Failure(idxDev_u32);
                            }
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Tstpls_FW_Low_1
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Tstpls_FW_Low_1_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            /* Clear the test pulse request */
                            rba_IoExtL9959_idxTestPulsePrio[idxDev_u32]=0;
                            rba_IoExtL9959_StopTP(idxDev_u32);
                        }
                        else if(rba_IoExtL9959_QueueEntry_Exe_TstPls_e == Event_en)
                        {
                            /* Set port into Rev direction                                                            */
                            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDirSignal_cu16 , rba_IoSigDio_stActive_e) !=
                                    E_OK)
                            {
    # if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_DIO_SET);
    # endif
                            }
                            /* Due to Autosar conventions 100% => 0x8000 */
                            if(E_OK != rba_IoMcuPwm_SetDutyCycleImmediate(Device_cacst[idxDev_u32].idPwmSignal_cu16,
                                                                               0x8000))
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_PWM_SET);
# endif
                            }
                            if(rba_IoExtLib_Timer_Start( rba_IoExtLibConf_rba_IoExtLibTimer_L9959,
                                                        &rba_IoExtL9959_Tstpls_Exe,
                                                         RBA_IOEXTL9959_WIDTH_TO_DETECT_ERR_US) == E_OK)
                            {
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Rev_Ctrl_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_TIMER_START);
# endif
                                rba_IoExtL9959_TP_Failure(idxDev_u32);
                            }
                        }
                        else
                        {
                            /* Nothing to do but pamper misra */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Tstpls_Rev_Ctrl
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Tstpls_Rev_Ctrl_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            /* Clear the test pulse request */
                            rba_IoExtL9959_idxTestPulsePrio[idxDev_u32]=0;
                            rba_IoExtL9959_StopTP(idxDev_u32);
                        }
                        else if(rba_IoExtL9959_QueueEntry_Exe_TstPls_e == Event_en)
                        {
                            /* free wheeling */
                            if(E_OK != rba_IoMcuPwm_SetDutyCycleImmediate(Device_cacst[idxDev_u32].idPwmSignal_cu16,
                                                                              STD_LOW))
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_PWM_SET);
# endif
                            }
                            temp_u32 = RBA_IOEXTL9959_FW_Low_2_US;
                            if( rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en != rba_IoExtL9959_Switch_On_e)
                            {/* if device will be switched off after test pulse extent enable time for the last
                                and therefore, for all predeccing phase, otherwise retest can not be executed */
                                temp_u32 += RBA_IOEXTL9959_TSTPUL_SWOFF_EXTENT;
                            }
                            if(E_OK == rba_IoExtLib_Timer_Start( rba_IoExtLibConf_rba_IoExtLibTimer_L9959,
                                                                &rba_IoExtL9959_Tstpls_Exe,
                                                                 temp_u32 ))
                            {
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_FW_Low_2_e;
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                       RBA_IOEXTL9959_E_TIMER_START);
# endif
                                rba_IoExtL9959_TP_Failure(idxDev_u32);
                            }
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Tstpls_FW_Low_2
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Tstpls_FW_Low_2_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            /* Clear the test pulse request */
                            rba_IoExtL9959_idxTestPulsePrio[idxDev_u32]=0;
                            rba_IoExtL9959_StopTP(idxDev_u32);
                        }
                        else if(rba_IoExtL9959_QueueEntry_Exe_TstPls_e == Event_en)
                        {/* End of test pulse reached call of subfunction to release pmd_timer and restore signal */
                            rba_IoExtL9959_Tstpls_End(idxDev_u32);
                        }
                        else if(rba_IoExtL9959_QueueEntry_10ms_e == Event_en)
                        {
                            /* Possible delay of state setting by high priored interrupts =>
                             * Possible miss of state in SPI callback =>
                             * Possible miss of test pulse info =>
                             * Set state before triggering of SPI tx */
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en = rba_IoExtL9959_Tstpls_Analysis_e;
                            if(Spi_RbTransmit(xSpi_cpcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].idSequence_cuo) != E_OK)
                            {/* SPI sequence was not accepted */
                                SchM_Enter_rba_IoExtL9959_GlobalVariables();
                                rba_IoExtL9959_TestPulse_ast[idxDev_u32].dataTestPulseResult_u32|=
                                                                        ((uint32)RBA_IOEXTL9959_ERR_COM_VAL |
                                                                        ((uint32)RBA_IOEXTL9959_ERR_NEW_VAL
                                                                        << (uint16)RBA_IOEXTL9959_ERR_NEW_SHIFT));
                                /* Clear test pulse running flag and set test pulse finish flag */
                                rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 &=
                                        (uint8)~(RBA_IOEXTL9959_DIAGFLAG_TSTRUN);
                                rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 |=
                                        (uint8) (RBA_IOEXTL9959_DIAGFLAG_TSTFIN);
                                /* Restore pre-test-pulse-state */
                                rba_IoExtL9959_Device_ast[idxDev_u32].state_en =
                                rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en;
                                /* There might be signal ppty updates during test pulse
                                 * Thou test pulse failed we have to take care on ppty */
                                SchM_Exit_rba_IoExtL9959_GlobalVariables();
                            }
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                        }
                    }
                    break;
                    /*
                     **************************************************************************************************
                     * Tstpls_Analysis
                     **************************************************************************************************
                     */
                    case rba_IoExtL9959_Tstpls_Analysis_e:
                    {
                        if(rba_IoExtL9959_QueueEntry_Mon_Start_e == Event_en)
                        {
                            /* Clear the test pulse request */
                            rba_IoExtL9959_idxTestPulsePrio[idxDev_u32]=0;
                            rba_IoExtL9959_StopTP(idxDev_u32);
                        }
                        else if(rba_IoExtL9959_QueueEntry_10ms_e == Event_en)
                        {   /* At the end of test pulse:
                                call analysis
                                reset actuator delay time
                                restore old state
                            */
                            rba_IoExtL9959_Tstpls_Analysis(idxDev_u32);
                            rba_IoExtL9959_Device_ast[idxDev_u32].state_en =
                            rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en;
                        }
                        else
                        {
                            /*Nothing to do but pamper misra */
                        }
                    }
                    break;
                    default:
                    {/* Security switch off*/
                        if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e) !=
                                E_OK)
                        {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                            (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                   RBA_IOEXTL9959_INSTANCE_ID,
                                                   RBA_IOEXTL9959_SERVICE_ID_STATEMACHINE,
                                                   RBA_IOEXTL9959_E_DIO_SET);
# endif
                        }
                    }
                    break;
                }
            }
            /* State machine queue empty => release state machine */
            rba_IoExtL9959_Device_ast[idxDev_u32].isBusy_b = FALSE;
        }
    }
}

/*
 **********************************************************************************************************************
 * rba_IoExtL9959_OL_ToglDis
 *
 **********************************************************************************************************************
*/
void rba_IoExtL9959_OL_ToglDis(void)
{   /* time triggered function started in state machine */
    uint32 idxDev_u32;

    SchM_Enter_rba_IoExtL9959_GlobalVariables();
    idxDev_u32 = (uint32)rba_IoExtL9959_idxDevOLSwOff_u8;
    SchM_Exit_rba_IoExtL9959_GlobalVariables();

    if(E_OK != rba_IoExtL9959_SetQueueEntry((uint32)idxDev_u32, rba_IoExtL9959_QueueEntry_Switch_Off_OL_End_e))
    {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_OL_TOGDIS,
                               RBA_IOEXTL9959_E_SET_Q_ENTRY);
# endif
    }
    rba_IoExtL9959_StateMachine(idxDev_u32);
}
/*
 **********************************************************************************************************************
 * rba_IoExtL9959_RestorePwm
 *
 **********************************************************************************************************************
*/
void rba_IoExtL9959_RestorePwm(uint32 idxDev_u32)
{
    sint16 ratDuty_s16;
    uint16 AbsDuty_u16;
    if (NULL_PTR != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        //If 8-Bit mircocontroller is used enter code SchM_Enter_rba_IoExtL9959_ReadSint16Variable();
        ratDuty_s16 = rba_IoExtL9959_PwmData_ast[idxDev_u32].ratDuty_s16;
        //If 8-Bit mircocontroller is used enter code SchM_Exit_rba_IoExtL9959_ReadSint16Variable()
        AbsDuty_u16 = Mfx_Abs_s16_u16(ratDuty_s16);
        if(0 <= ratDuty_s16)
        {/* positive duty -> DIR set to 0 */
            if(rba_IoMcuDio_Set(rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDev_u32].idDirSignal_cu16,
                                            rba_IoSigDio_stIdle_e) != E_OK)
            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                       RBA_IOEXTL9959_INSTANCE_ID,
                                       RBA_IOEXTL9959_SERVICE_ID_RESTOREPWM,
                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
            }
        }
        else
        {/* negative duty -> DIR set to 1 */
            if(rba_IoMcuDio_Set(rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDev_u32].idDirSignal_cu16,
                                            rba_IoSigDio_stActive_e) != E_OK)
            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                       RBA_IOEXTL9959_INSTANCE_ID,
                                       RBA_IOEXTL9959_SERVICE_ID_RESTOREPWM,
                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
            }
        }
        if(rba_IoMcuPwm_SetDutyCycleImmediate(rba_IoExtL9959_Prv_PbConfig_pcst->
                Device_cpcst[idxDev_u32].idPwmSignal_cu16, AbsDuty_u16) != E_OK)
        {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                   RBA_IOEXTL9959_INSTANCE_ID,
                                   RBA_IOEXTL9959_SERVICE_ID_RESTOREPWM,
                                   RBA_IOEXTL9959_E_PWM_SET);
# endif

        }
    }
}

# define  RBA_IOEXTL9959_STOP_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H

#endif


