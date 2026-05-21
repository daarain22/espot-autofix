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
 **********************************************************************************************************************
 * rba_IoExtL9959_Tstpls_ToglDis
 *
 * Each phase of test impulse starts with disabling the chip for a short duration. This is because
 * Test pulses are triggered in error cases and reenabling is needed
 * This timing is acheived by using the IoExtLib_Timer.
 * At the end of this time, _TstPulse_ToglDis() is called to reenable the device.
 * In this function, the device is reenabled. The timer set for the signal settling.
 **********************************************************************************************************************
*/
void rba_IoExtL9959_Tstpls_ToglDis(void)
{
    /* No multicore handling needed. rba_IoExtL9959_idxDevTestPulse_u8 is written at the begin of test pulse
     * this code can only be executed afterwards. Hard dependency between 1st writing than reading.
     */
    uint32 idxDev_u32 = (uint32)rba_IoExtL9959_idxDevTestPulse_u8;
    if (NULL_PTR != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        /* Reenable chip */
        if(E_OK !=
                 rba_IoMcuDio_Set(rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDev_u32].idDisSignal_cu16,
                         rba_IoSigDio_stIdle_e))
        {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                   RBA_IOEXTL9959_INSTANCE_ID,
                                   RBA_IOEXTL9959_SERVICE_ID_TESTPULSE,
                                   RBA_IOEXTL9959_E_DIO_SET);
# endif
        }
        if ( E_OK != rba_IoExtLib_Timer_Start(
                                                  rba_IoExtLibConf_rba_IoExtLibTimer_L9959,
                                                 &rba_IoExtL9959_Tstpls_Exe,
                                                  RBA_IOEXTL9959_TSTPUL_ENDISR_US))
          {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                   RBA_IOEXTL9959_INSTANCE_ID,
                                   RBA_IOEXTL9959_SERVICE_ID_TESTPULSE,
                                   RBA_IOEXTL9959_E_TIMER_START);
# endif
          }
    }
}
/*
 **********************************************************************************************************************
 * rba_IoExtL9959_Tstpls_Exe
 *
 **********************************************************************************************************************
*/
void rba_IoExtL9959_Tstpls_Exe(void)
{
    /* No multicore handling needed. rba_IoExtL9959_idxDevTestPulse_u8 is written at the begin of test pulse
     * this code can only be executed afterwards. Hard dependency between 1st writing and reading in this function.
     */
    uint32  idxDev_u32 = (uint32)rba_IoExtL9959_idxDevTestPulse_u8;
    if(rba_IoExtL9959_SetQueueEntry(idxDev_u32, rba_IoExtL9959_QueueEntry_Exe_TstPls_e) == E_OK)
    {/* We have to call the state machine here to be faster than 1ms */
        rba_IoExtL9959_StateMachine(idxDev_u32);
    }
    else
    {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_TESTPULSE,
                               RBA_IOEXTL9959_E_SET_Q_ENTRY);
# endif
    }
}
/*
 **********************************************************************************************************************
 *
 * rba_IoExtL9959_Tstpls_End
 *
 * This function aborts the test pulse if the monitoring starts or if the test pulse has
 * finished successful
 * *
 *
 * \param           uint32, idxDev_u32
 **********************************************************************************************************************
*/
void rba_IoExtL9959_Tstpls_End(uint32 idxDev_u32)
{
    if (NULL_PTR != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        const rba_IoExtL9959_DeviceConfig_tst* const Device_cacst = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst;
        sint16 ratDuty_s16;
        if(TRUE == rba_IoExtL9959_isTimerEngaged_b)
        {
            if(E_OK != rba_IoExtLib_Timer_Free(rba_IoExtLibConf_rba_IoExtLibTimer_L9959))
            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                       RBA_IOEXTL9959_INSTANCE_ID,
                                       RBA_IOEXTL9959_SERVICE_ID_TESTPULSE,
                                       RBA_IOEXTL9959_E_TIMER_RELEASE);
# endif
            }
            rba_IoExtL9959_isTimerEngaged_b = FALSE;
        }
        /*  Restore disable line */
        if(rba_IoExtL9959_Switch_On_e == rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en)
        {   /* Activate Dev */
            if(E_OK != rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stIdle_e))
            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                       RBA_IOEXTL9959_INSTANCE_ID,
                                       RBA_IOEXTL9959_SERVICE_ID_TESTPULSE,
                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
            }
        }
        else
        {   /* Deactivate Dev */
            if(E_OK != rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDisSignal_cu16 , rba_IoSigDio_stActive_e))
            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                       RBA_IOEXTL9959_INSTANCE_ID,
                                       RBA_IOEXTL9959_SERVICE_ID_TESTPULSE,
                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
            }
        }
        /* Restore DIR */
        //If 8-Bit mircocontroller is used enter code SchM_Enter_rba_IoExtL9959_ReadSint16Variable();
        ratDuty_s16 = rba_IoExtL9959_PwmData_ast[idxDev_u32].ratDuty_s16;
        //If 8-Bit mircocontroller is used enter code SchM_Exit_rba_IoExtL9959_ReadSint16Variable();
        if (ratDuty_s16 >= 0)
        {/* positive duty -> DIR set to 0 */
            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDirSignal_cu16 , rba_IoSigDio_stIdle_e) != E_OK)
            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                       RBA_IOEXTL9959_INSTANCE_ID,
                                       RBA_IOEXTL9959_SERVICE_ID_TESTPULSE,
                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
            }
        }
        else
        {/* negative duty -> DIR set to 1 */
            if(rba_IoMcuDio_Set(Device_cacst[idxDev_u32].idDirSignal_cu16 , rba_IoSigDio_stActive_e) != E_OK)
            {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                       RBA_IOEXTL9959_INSTANCE_ID,
                                       RBA_IOEXTL9959_SERVICE_ID_TESTPULSE,
                                       RBA_IOEXTL9959_E_DIO_SET);
# endif
            }
        }
        /* Restore PWM */
        rba_IoExtL9959_RestorePwm(idxDev_u32);
    }
}
# define  RBA_IOEXTL9959_STOP_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H
/*
 **********************************************************************************************************************
 * rba_IoExtL9959_Tstpls_Analysis
 *
 * After finishing the test pulse. This function analyses the diagnostic
 * register read during the first three phases of test impulse.
 * Diag register received during
 * 1. Free Wheeling - High phase is used to detect SCG errors.
 * 2. Free Wheeling - Low is used to detect SCB errors.
 * 3. Forward Control is analysed only if no errors are detected during FWH-High and Low phases, as
 *    SCOL can be diagnosed as SCB or SCG.
 *
 * This function is called by L9959_Rx_Proc_10ms().
 *
 * \param           uint8, Chipnumber
 **********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H
void rba_IoExtL9959_Tstpls_Analysis(uint32 idxDev_u32)
{
    /* No multicore handling needed because writing and reading of test pulse result regDia1_u16 is hard scheduled */
    uint32 tstPul_DiagData_u32 = 0;
    uint16 regDia1_u16         = rba_IoExtL9959_TestPulse_ast[idxDev_u32].regDia1_u16;
    uint8 dataConfig_u8;
    if (NULL_PTR != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        dataConfig_u8 = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDev_u32].dataConfig_cu8;
        if((regDia1_u16 & (uint16)RBA_IOEXTL9959_CHECK_BYTE_MASK)== (uint16)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
        {
            if((regDia1_u16 & (uint16)RBA_IOEXTL9959_DIAREG1_OT_MSK) == (uint16)RBA_IOEXTL9959_DIAREG1_OT_VAL)
            {
                tstPul_DiagData_u32 |= RBA_IOEXTL9959_ERR_OT_VAL;
            }
            else if((regDia1_u16 & 0x0Fu) == (uint16)RBA_IOEXTL9959_DIAREG1_SCG1_VAL)
            {
                tstPul_DiagData_u32 |= RBA_IOEXTL9959_ERR_SCG1_VAL;
            }
            else if((regDia1_u16 & 0x0Fu) == (uint16)RBA_IOEXTL9959_DIAREG1_SCG2_VAL)
            {
                tstPul_DiagData_u32 |= RBA_IOEXTL9959_ERR_SCG2_VAL;
            }
            else if((regDia1_u16 & 0x0Fu) == (uint16)RBA_IOEXTL9959_DIAREG1_SCG_VAL)
            {
                tstPul_DiagData_u32 |= (RBA_IOEXTL9959_ERR_SCG1_VAL | RBA_IOEXTL9959_ERR_SCG2_VAL);
            }
            else if((regDia1_u16 & 0x0Fu) == (uint16)RBA_IOEXTL9959_DIAREG1_SCB1_VAL)
            {
                tstPul_DiagData_u32 |= RBA_IOEXTL9959_ERR_SCB1_VAL;
            }
            else if((regDia1_u16 & 0x0Fu) == (uint16)RBA_IOEXTL9959_DIAREG1_SCB2_VAL)
            {
                tstPul_DiagData_u32 |= RBA_IOEXTL9959_ERR_SCB2_VAL;
            }
            else if((regDia1_u16 & 0x0Fu) == (uint16)RBA_IOEXTL9959_DIAREG1_SCB_VAL)
            {
                tstPul_DiagData_u32 |= (RBA_IOEXTL9959_ERR_SCB1_VAL | RBA_IOEXTL9959_ERR_SCB2_VAL);
            }
            else if((regDia1_u16 & 0x0Fu) == (uint16)RBA_IOEXTL9959_DIAREG1_SCL_VAL)
            {
                tstPul_DiagData_u32 |= RBA_IOEXTL9959_ERR_SCL_VAL;
            }
            else if((regDia1_u16 & 0x0Fu) == (uint16)RBA_IOEXTL9959_DIAREG1_UV_VAL)
            {
                tstPul_DiagData_u32 |= RBA_IOEXTL9959_ERR_UV_VAL;
            }
            else if((regDia1_u16 & 0x0Fu) == (uint16)RBA_IOEXTL9959_DIAREG1_OL_VAL)
            { /* hard setting of OL error */
                tstPul_DiagData_u32 |= RBA_IOEXTL9959_ERR_OL_VAL;
                tstPul_DiagData_u32 |= (uint32)RBA_IOEXTL9959_TESTEDFLAG_OL << (uint32)RBA_IOEXTL9959_TESTEDFLAG_SHIFT;
            }
            else
            {
                /* To avoid MIRA Warning */
            }
            /* put testedflags into temp variable */
            tstPul_DiagData_u32 |=
                    ((uint32)RBA_IOEXTL9959_TESTEDFLAG_WITHOUT_OL_VAL << (uint32)RBA_IOEXTL9959_TESTEDFLAG_SHIFT);

            if((dataConfig_u8 & RBA_IOEXTL9959_CONFIG_OLDA_MSK) == RBA_IOEXTL9959_CONFIG_OLDA_VAL)
            {/* OL in active activated set tested flag */
                tstPul_DiagData_u32 |= (uint32)RBA_IOEXTL9959_TESTEDFLAG_OL << (uint32)RBA_IOEXTL9959_TESTEDFLAG_SHIFT;
            }
            tstPul_DiagData_u32 |= (uint32)RBA_IOEXTL9959_ERR_NEW_VAL << RBA_IOEXTL9959_ERR_NEW_SHIFT;
        }
        else
        {
            /* Set COM error bit if one spi communication failed in communcation skip complet test pulse */
            tstPul_DiagData_u32 = (((uint32)RBA_IOEXTL9959_ERR_NEW_VAL << RBA_IOEXTL9959_ERR_NEW_SHIFT)
                                | RBA_IOEXTL9959_ERR_COM_VAL);
        }
        SchM_Enter_rba_IoExtL9959_GlobalVariables();
        rba_IoExtL9959_TestPulse_ast[idxDev_u32].dataTestPulseResult_u32 |= tstPul_DiagData_u32;
        /* Set test pulse finished bit */
        rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 &= (uint8)~(RBA_IOEXTL9959_DIAGFLAG_TSTRUN);
        rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 |= (uint8) (RBA_IOEXTL9959_DIAGFLAG_TSTFIN |
                                                                             RBA_IOEXTL9959_DIAGFLAG_NEW);
        SchM_Exit_rba_IoExtL9959_GlobalVariables();
    }
}
# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

#endif


