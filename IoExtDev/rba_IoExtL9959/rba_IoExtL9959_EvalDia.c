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
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtL9959.h"

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

# include "rba_IoExtL9959_Prv.h"
# include "rba_IoExtL9959_Cfg_SchM.h"

/*
 * *********************************************************************************************************************
 * Code
 * ********************************************************************************************************************
 */
/*
 ***********************************************************************************************************************
 * rba_IoExtL9959_EvalDia
 *
 * This function is used to
 * 1. read the content of the diagnostic mirror register,
 * 2. analyse them for errors,
 * 3. sets the error bits, which will be used by rba_IoExtL9959_GetErrorInfo()
 *
 * This function is called in rba_IoExtL9959_StateMachine triggered by 10ms Rx request
 *
 * Diagnose-Register:
 *
 *  [7] [6] [5] [4] [3] [2] [1] [0]
 * +---+---+---+---+---+---+---+---+
 * |E/D|OT |CuR|CuL|D21|D20|D11|D10|
 * | r | r | r | r | r | r | r | r |
 * +---+---+---+---+---+---+---+---+
 *
 *  E/D:        0 .... in case of EN = L or DIS = H
 *              1 .... otherwise
 *
 *  OT:         0 .... over temperature
 *              1 .... no over temperature
 *
 *  CuR:        0 .... temperature dependent current limitation
 *              1 .... no over temperature
 *
 *  CuL:        0 .... current limitation
 *              1 .... no current limitation
 *
 *  D21..D10:   Diagnose bit
 *
 * \param   Device number
 *
 ***********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

void rba_IoExtL9959_EvalDia(uint32 idxDev_u32)
{
    uint8_least idxDevPreComp_qu8;              // unique Pre-compile device idx for SPI buffer
    boolean hasSwOffPermError_b;
    boolean hasSwOffErrorDetected_b;
    uint16  nrMaxSwOffTask_u16;
    uint16  cntrSwOffTask_u16;
    uint16  tempError_u16 = 0;
    uint8   dataTested_u8 = 0;
    uint8   regDia1_u8;
    uint8   regDia2_u8;
    uint8   regDia1LowNipple_u8;
    boolean isDia1MirrorValid_b;

    rba_IoExtL9959_States_ten state_en;
    Spi_SeqResultType SequenceResult_en;

    if (NULL_PTR != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        const rba_IoExtL9959_DeviceConfig_tst* const Device_cacst = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst;
        const rba_IoExtL9959_Spi_tst* const xSpi_cpcst             = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst;

        idxDevPreComp_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDev_u32].idxDevPreComp_cu8;
        SequenceResult_en = Spi_GetSequenceResult(xSpi_cpcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);

        /* Spi variables might be written asynchronous in the spi call back, so protect it                            */
        SchM_Enter_rba_IoExtL9959_GlobalVariables();
        state_en = rba_IoExtL9959_Device_ast[idxDev_u32].state_en;

        hasSwOffPermError_b     = rba_IoExtL9959_DiagOL_ast[idxDev_u32].hasSwOffPermError_b;
        hasSwOffErrorDetected_b = rba_IoExtL9959_DiagOL_ast[idxDev_u32].hasSwOffErrorDetected_b;
        nrMaxSwOffTask_u16      = rba_IoExtL9959_DiagOL_ast[idxDev_u32].nrMaxSwOffTask_u16;
        cntrSwOffTask_u16       = rba_IoExtL9959_DiagOL_ast[idxDev_u32].cntrSwOffTask_u16;

        isDia1MirrorValid_b    = rba_IoExtL9959_SpiMirror_ast[idxDev_u32].isDia1MirrorValid_b;
        regDia1_u8             = rba_IoExtL9959_SpiMirror_ast[idxDev_u32].regDia1_u8;
        regDia2_u8             = rba_IoExtL9959_SpiMirror_ast[idxDev_u32].regDia2_u8;
        /* If seq not received, a spi timeout error occured => stamp mirror data as old and invalid                   */
        if(SPI_SEQ_OK != SequenceResult_en)
        {
            rba_IoExtL9959_SpiMirror_ast[idxDev_u32].isDia1MirrorValid_b    = FALSE;
            rba_IoExtL9959_SpiMirror_ast[idxDev_u32].isDia2MirrorValid_b    = FALSE;
            rba_IoExtL9959_SpiMirror_ast[idxDev_u32].isStatconMirrorValid_b = FALSE;
            isDia1MirrorValid_b    = FALSE;
            /* SPI transmission not successful, read and ignore tested flags */
            (void)rba_IoExtLib_TstdFlg_ReadFlags(rba_IoExtLib_Dev_L9959, Device_cacst[idxDev_u32].idExtLibSignal_cu16 );

        }
        if(FALSE == isDia1MirrorValid_b)
        {
            /* |= is a ReadModifyWrite and might be modified in asynchron call of GetErrorInfo, so protect it         */
            rba_IoExtL9959_Diag_ast[idxDev_u32].ErrorFlags_u16 |= (uint16)(RBA_IOEXTL9959_ERR_COM_VAL |
                                                                                  RBA_IOEXTL9959_ERR_NEW_VAL);
            /*  stop OL counter, because of uncertain state of device                                                 */
            if(TRUE == rba_IoExtL9959_DiagOL_ast[idxDev_u32].isSwOffTaskCounterEnabled_b)
            {
                rba_IoExtL9959_DiagOL_ast[idxDev_u32].isSwOffTaskCounterEnabled_b = FALSE;
            }
        }
        SchM_Exit_rba_IoExtL9959_GlobalVariables();

        /* Spi mirror unvaild due to: checkbyte error validated in spi call back or com error or timeout error        */
        if(TRUE == isDia1MirrorValid_b)
        {/* valid data available now check content                                                                    */
            regDia1LowNipple_u8 = regDia1_u8 & 0x0Fu;
            tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_NEW_VAL;
            /* undervoltage error                                                                                     */
            if(RBA_IOEXTL9959_DIAREG1_UV_VAL == regDia1LowNipple_u8)
            {
                tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_UV_VAL;
            }
            /* Current limitation info                                                                                */
            if(0u == (regDia2_u8 & (uint8)RBA_IOEXTL9959_DIAREG2_CURRL_MSK))
            {
                tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_CURRLIM_VAL;
            }
            /* Current reduction info                                                                                 */
            if(0u == (regDia2_u8 & (uint8)RBA_IOEXTL9959_DIAREG2_CURRR_MSK))
            {
                tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_CURRRED_VAL;
                /*
                ********************************************************************************************************
                * HW workaround OT instead of SCB
                * Part 1
                ********************************************************************************************************
                */
                /* cntrCurrRed_u8 only used in this function, no proctection needed                                   */
                if(    ((regDia1_u8 & RBA_IOEXTL9959_DIAREG1_OT_MSK) != RBA_IOEXTL9959_DIAREG1_OT_VAL)
                    && (rba_IoExtL9959_Diag_ast[idxDev_u32].cntrCurrRed_u8 < RBA_IOEXTL9959_OT_CHECK))
                {
                    rba_IoExtL9959_Diag_ast[idxDev_u32].cntrCurrRed_u8 =
                            (uint8)(rba_IoExtL9959_Diag_ast[idxDev_u32].cntrCurrRed_u8 + 2);
                }
            }
            /*
            ************************************************************************************************************
            * HW workaround OT instead of SCB
            * Part 2
            ************************************************************************************************************
            */
            else
            {
                if(0 < rba_IoExtL9959_Diag_ast[idxDev_u32].cntrCurrRed_u8)
                {
                    rba_IoExtL9959_Diag_ast[idxDev_u32].cntrCurrRed_u8--;
                }
            }
            /* Check state of device based on the \ABE /DIS line info                                                 */
            if(RBA_IOEXTL9959_DIAREG1_DIS_VAL == (regDia1_u8 & RBA_IOEXTL9959_DIAREG1_DIS_MSK))
            {   /* Stage disabled by DIS or ABE => SW-Off diagnosis                                                   */
                SchM_Enter_rba_IoExtL9959_GlobalVariables();
                /* Start Switch off task counting                                                                     */
                if(FALSE == rba_IoExtL9959_DiagOL_ast[idxDev_u32].isSwOffTaskCounterEnabled_b)
                {
                    rba_IoExtL9959_DiagOL_ast[idxDev_u32].isSwOffTaskCounterEnabled_b = TRUE;
                    rba_IoExtL9959_DiagOL_ast[idxDev_u32].cntrSwOffTask_u16 = 0;
                }
                SchM_Exit_rba_IoExtL9959_GlobalVariables();

                if((FALSE == hasSwOffPermError_b) && (FALSE == hasSwOffErrorDetected_b))
                {/* No error already detected during switch off phase, so further evaluation */
                    if(rba_IoExtL9959_Switch_Off_ActDeb_e == state_en)
                    {
                        /********************************************************************/
                        /*                                                                  */
                        /* This is a workaround for HW weak point                           */
                        /* "Diagnostics stops after detecting error in SW off Mode"         */
                        /* Reenable device once during actuator debouncing                  */
                        /*                                                                  */
                        /* 1st: Check if HW is disabled                                     */
                        /* 2nd: Check OL error detected                                     */
                        /* 3rd: trigger fast State machine reponse and execute ENDISR exact */
                        /*      one time                                                    */
                        /*                                                                  */
                        /********************************************************************/
                        /* Variables used in 1ms and 10ms tasks                             */

                        if(nrMaxSwOffTask_u16 == ( cntrSwOffTask_u16 + (RBA_IOEXTL9959_SWOFFOLHWTIME - 2u)))
                        {
                            if(E_OK == rba_IoExtL9959_SetQueueEntry(idxDev_u32,
                                                                        rba_IoExtL9959_QueueEntry_Switch_Off_OL_e))
                            {
                                SchM_Enter_rba_IoExtL9959_GlobalVariables();
                                /* Check for the limit */
                                if (rba_IoExtL9959_idxEndisrPrio[idxDev_u32] < 255)
                                {
                                    /* Increase the priority for the device */
                                    rba_IoExtL9959_idxEndisrPrio[idxDev_u32]++;
                                }
                                SchM_Exit_rba_IoExtL9959_GlobalVariables();
                                rba_IoExtL9959_StateMachine(idxDev_u32);
                            }
                            else
                            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                       RBA_IOEXTL9959_INSTANCE_ID,
                                                       RBA_IOEXTL9959_SERVICE_ID_EVAL_DIAG,
                                                       RBA_IOEXTL9959_E_SET_Q_ENTRY);
# endif
                            }
                            /********************************************************************/
                            /*                                                                  */
                            /* End of workaround for HW weak point                              */
                            /*                                                                  */
                            /********************************************************************/
                        }
                    }
                    if(RBA_IOEXTL9959_DIAREG1_OL_VAL == regDia1LowNipple_u8)
                    { /* OL error handling */
                        if(rba_IoExtL9959_Switch_Off_ActDeb_e == state_en)
                        {
                            if( nrMaxSwOffTask_u16 < cntrSwOffTask_u16)
                            { /* OL Debounce time over set error and tested flag in case of error */
                                tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_OL_VAL;
                                dataTested_u8 |= (uint8)RBA_IOEXTL9959_TESTEDFLAG_OL;
                                hasSwOffErrorDetected_b = TRUE;
                             }
                        }
                        else if(rba_IoExtL9959_Switch_Off_e == state_en)
                        {
                            tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_OL_VAL;
                            dataTested_u8 |= (uint8)RBA_IOEXTL9959_TESTEDFLAG_OL;
                            hasSwOffErrorDetected_b = TRUE;
                        }
                        else
                        {
                            //nothing to do
                        }
                    }
                    else if(RBA_IOEXTL9959_DIAREG1_SCG_VAL == regDia1LowNipple_u8)
                    {
                        tempError_u16 |= (uint16)(RBA_IOEXTL9959_ERR_SCG1_VAL   | RBA_IOEXTL9959_ERR_SCG2_VAL);
                        dataTested_u8 |= (uint8)(RBA_IOEXTL9959_TESTEDFLAG_SCG1 | RBA_IOEXTL9959_TESTEDFLAG_SCG2);
                        hasSwOffPermError_b = TRUE;
                    }
                    else if(RBA_IOEXTL9959_DIAREG1_SCB_VAL == regDia1LowNipple_u8)
                    {
                        tempError_u16 |= (uint16)(RBA_IOEXTL9959_ERR_SCB1_VAL   | RBA_IOEXTL9959_ERR_SCB2_VAL);
                        dataTested_u8 |= (uint8)(RBA_IOEXTL9959_TESTEDFLAG_SCB1 | RBA_IOEXTL9959_TESTEDFLAG_SCB2);
                        hasSwOffPermError_b = TRUE;
                    }
                    else
                    {  /* No Error => tested flag handling */
                        if(rba_IoExtL9959_Switch_Off_ActDeb_e == state_en)
                        {
                            if( nrMaxSwOffTask_u16 < cntrSwOffTask_u16)
                            { /* OL Debounce time over set error and tested flag in case of error */
                                dataTested_u8 |= (uint8)RBA_IOEXTL9959_TESTEDFLAG_OL;
                            }

                        }
                        else if(rba_IoExtL9959_Switch_Off_e == state_en)
                        {
                            dataTested_u8 |= (uint8)RBA_IOEXTL9959_TESTEDFLAG_OL;
                        }
                        else
                        {
                            //nothing to do
                        }
                        if(RBA_IOEXTL9959_SWOFFMINTIME < cntrSwOffTask_u16)
                        { /* Debounce of 1 x 10 ms needed because we do not know for how long devcie was disabled and
                            immediate setting of tested flag might lead to dirt effects, if testing end of HW the asic
                            has not yet been reached */
                            dataTested_u8 |= (uint8)(   RBA_IOEXTL9959_TESTEDFLAG_SCG1
                                                      | RBA_IOEXTL9959_TESTEDFLAG_SCG2
                                                      | RBA_IOEXTL9959_TESTEDFLAG_SCB1
                                                      | RBA_IOEXTL9959_TESTEDFLAG_SCB2);
                        }
                    }
                }
            }
            else
            {   /* device switched on */
                if(rba_IoExtL9959_Switch_Off_ActDeb_Rest_e != state_en)
                {
                    /* Stop SwitchOff counting reset Permanent Error flag of switch off phase*/
                    SchM_Enter_rba_IoExtL9959_MultipleTasksVariables_LowPrio();
                    rba_IoExtL9959_DiagOL_ast[idxDev_u32].isSwOffTaskCounterEnabled_b = FALSE;
                    rba_IoExtL9959_DiagOL_ast[idxDev_u32].cntrSwOffTask_u16  = 0;
                    rba_IoExtL9959_DiagOL_ast[idxDev_u32].nrMaxSwOffTask_u16 =
                            Device_cacst[idxDev_u32].tiSwOffDelay_cu16;
                    SchM_Exit_rba_IoExtL9959_MultipleTasksVariables_LowPrio();

                    hasSwOffErrorDetected_b = FALSE;
                    hasSwOffPermError_b     = FALSE;
                    // HW was able to detect error => set error and tested flags (exception OT instead of SCB)
                    if(RBA_IOEXTL9959_DIAREG1_SCG1_VAL == regDia1LowNipple_u8)
                    {
                        tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_SCG1_VAL;
                        dataTested_u8 |= (uint8) RBA_IOEXTL9959_TESTEDFLAG_SCG1;
                    }
                    else if(RBA_IOEXTL9959_DIAREG1_SCG2_VAL == regDia1LowNipple_u8)
                    {
                        tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_SCG2_VAL;
                        dataTested_u8 |= (uint8) RBA_IOEXTL9959_TESTEDFLAG_SCG2;
                    }
                    else if(RBA_IOEXTL9959_DIAREG1_SCB1_VAL == regDia1LowNipple_u8)
                    {
                        tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_SCB1_VAL;
                        dataTested_u8 |= (uint8) RBA_IOEXTL9959_TESTEDFLAG_SCB1;
                    }
                    else if(RBA_IOEXTL9959_DIAREG1_SCB2_VAL == regDia1LowNipple_u8)
                    {
                        tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_SCB2_VAL;
                        dataTested_u8 |= (uint8) RBA_IOEXTL9959_TESTEDFLAG_SCB2;
                    }
                    else if(RBA_IOEXTL9959_DIAREG1_SCL_VAL == regDia1LowNipple_u8)
                    {
                        tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_SCL_VAL;
                        dataTested_u8 |= (uint8) RBA_IOEXTL9959_TESTEDFLAG_SCL;
                    }
                    else if(RBA_IOEXTL9959_DIAREG1_OL_VAL == regDia1LowNipple_u8)
                    {/* OL in active can only be tested if OLDA is set. But as a safty measurement permanent OL check
                     without OLDA dependency */
                        tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_OL_VAL;
                        dataTested_u8 |= (uint8) RBA_IOEXTL9959_TESTEDFLAG_OL;
                    }
                    else
                    {
                        /* dummy else to avoid Misra warnings */
                    }
                    /* set OT tested flags always testable in switch on phase */
                    dataTested_u8 |= (uint8)RBA_IOEXTL9959_TESTEDFLAG_OT;
                    if((regDia1_u8 & RBA_IOEXTL9959_DIAREG1_OT_MSK) == RBA_IOEXTL9959_DIAREG1_OT_VAL)
                    {/* OT error detected  */
                        /*
                        ***********************************************************************************************
                        * HW workaround OT instead of SCB
                        * Part 3
                        * Check if OT indicated by HW instead of SCB
                        * No setting of SCB tested flags because of unclear input port settings => will be done in Ppty
                        *
                        ***********************************************************************************************
                        */
                        tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_OT_VAL;
                        if( rba_IoExtL9959_Diag_ast[idxDev_u32].cntrCurrRed_u8 <= RBA_IOEXTL9959_OT_CHECK)
                        {
                            tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_SCB1_VAL;
                            tempError_u16 |= (uint16)RBA_IOEXTL9959_ERR_SCB2_VAL;
                        }
                    }
                    if((tempError_u16 & RBA_IOEXTL9959_ENDISR_ERR_MSK) != 0u)
                    {/* Error found which needs to reenable device by ENDIS-Reset*/
                        if(E_OK == rba_IoExtL9959_SetQueueEntry(idxDev_u32, rba_IoExtL9959_QueueEntry_Req_EnDisr_e))
                        {
                            rba_IoExtL9959_StateMachine(idxDev_u32);
                        }
                        else
                        {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                            (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                                   RBA_IOEXTL9959_INSTANCE_ID,
                                                   RBA_IOEXTL9959_SERVICE_ID_EVAL_DIAG,
                                                   RBA_IOEXTL9959_E_SET_Q_ENTRY);
# endif
                        }
                    }
                } /* end of espically handling after OL ENDISR */
            }/* end of if device on */

            /* New tested flag concept */
            /* If device Switched OFF then the rba_IoExtLib_TstdFlg_ReadFlags() interface will return 0 */
            /* Consider tested flag info from rba_IoExtLib only when device is switched ON */
            dataTested_u8 |=
                 rba_IoExtLib_TstdFlg_ReadFlags( rba_IoExtLib_Dev_L9959, Device_cacst[idxDev_u32].idExtLibSignal_cu16 );

            SchM_Enter_rba_IoExtL9959_GlobalVariables();
            /* Copy error info into last and valid for GetErrorInfo */
            rba_IoExtL9959_Diag_ast[idxDev_u32].ErrorFlags_u16 |= tempError_u16;
            /*New tested flags concept */
            rba_IoExtL9959_Diag_ast[idxDev_u32].TestedFlags_u8 |= dataTested_u8;

            rba_IoExtL9959_DiagOL_ast[idxDev_u32].hasSwOffErrorDetected_b = hasSwOffErrorDetected_b;
            rba_IoExtL9959_DiagOL_ast[idxDev_u32].hasSwOffPermError_b     = hasSwOffPermError_b;
            SchM_Exit_rba_IoExtL9959_GlobalVariables();
        }
    }
}
# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

#endif



