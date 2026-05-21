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

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

/**
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

/**
 **********************************************************************************************************************
 * local static variables
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

static VAR(rba_IoExtCj135_ToggleSt_ten, RBA_IOEXTCJ135_VAR)   rba_IoExtCj135_reqIrqToggle_en;
static VAR(rba_IoExtCj135_Mode_ten, RBA_IOEXTCJ135_VAR)       rba_IoExtCj135_DspMode_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

static VAR(uint32 volatile, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CountIsr_vu32;
static VAR(uint32 volatile, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CountIntIsr_vu32;

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

static VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_stDevActive_u8;
static VAR(uint8, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_CtRetxErr_au8[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *   CJ135 driver 10ms process. This function must be executed / called every 10 ms.
 *
 * This function is responsible for:
 * - Serve State machine first call or if the GTM interrupt monitoring fails
 *
 * - IO handling of Interrupt (IRQ) Pin
 * \n -> Set DIO pin direction (input if active and output for sync pulse generation)
 * \n -> Generation of a Synchronization edge at IRQ pin for start of the CJ135 active mode
 * \n -> Clear pending interrupts
 * \n -> Enable interrupt
 *
 * - Monitoring of interrupts in active mode
 * \n -> count missing interrupts (increment of IRQ missed counter)
 * \n -> check occurrence of interrupt (compare IRQ missed counter to threshold)
 * \n -> error reaction in case of missing interrupts
 *       - switch to inactive mode
 *       - build error information for diagnosis function
 *
 * \param      - none
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Proc_10ms(void)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    uint32 tiTimeStamp_u32;
    Std_ReturnType valUnused_uo           = E_OK;

    /* Check if the System INIT has passed.*/
    if(  (rba_IoExtCj135_SysState_en > RBA_IOEXTCJ135_SYS_PWR_ON_E)
       &&(Pb_pcst->numDev_cu8 > 0)
      )
    {
        /* Enter global Interrupt suspension (Spinlock) */
        SchM_Enter_rba_IoExtCj135_GlobalVariables();

        /* Get time stamp of the 10ms Proc occurrence */
        tiTimeStamp_u32 = (uint32)Mcu_Rb_GetSysTicks();

        /* calculate difference for IRQ to 10 ms Process for monitoring only */
        /* MR12 RULE 10.4 VIOLATION: The left-hand operand is constant, 'essentially signed' and non-negative but will
           be implicitly converted to an unsigned type (unsigned long) in this arithmetic operation. MISRA C:2012 Rule-10.4
           Caused by Macro and needs to be fixed outside of this driver */
        rba_IoExtCj135_TiTStmp_st.tiEvalEnd2Proc10_u32 = (uint32)MCU_RB_TICKS_TO_US(  tiTimeStamp_u32
                                                                                    - rba_IoExtCj135_TiTStmp_st.tiEvalEnd_u32
                                                                                   );
        /* Release global Interrupt suspension (Spinlock) */
        SchM_Exit_rba_IoExtCj135_GlobalVariables();

        /* Check for soft reset request */
        rba_IoExtCj135_SoftReset();

        /* Check if the System is in interrupt state. */
        if(rba_IoExtCj135_SysState_en == RBA_IOEXTCJ135_SYS_ACTIVE_E)
        {
            /* call IRQ monitoring */
            rba_IoExtCj135_InterruptMon();
        }
        else
        {
            if(rba_IoExtCj135_CntIntIrqMon_u8 <= RBA_IOEXTCJ135_MAXNUM_INT_IRQ_MISSED)
            {
                /* increment GTM Irq monitoring variable */
                rba_IoExtCj135_CntIntIrqMon_u8 ++;
            }
            else
            {
                rba_IoExtCj135_IntSyncIrqOn_b = FALSE;
            }
        }

        /* Check if the System is in a non-interrupt state
           or the execution time difference of the IRQ Task to the 10 ms Proc is above IRQ time limit.
           (probably a Ram Failure exists there fore execute state machine to get the correct state) */

        if(  (rba_IoExtCj135_SysState_en == RBA_IOEXTCJ135_SYS_IDLE_E)
           ||(rba_IoExtCj135_TiTStmp_st.tiEvalEnd2Proc10_u32 > Pb_pcst->tiIrqItvlMax_cu32)
          )
        {
            /* check GTM SyncInt Interrupt mode not started */
            if(rba_IoExtCj135_IntSyncIrqOn_b == FALSE)
            {
                /* call internal process */
                rba_IoExtCj135_ProcInternal();
            }
        } /* End of Check if the System is in a non-interrupt state */
    }
    else /* init has failed or post build pointer has been set to dummy data set (dev num = 0).*/
    {
        /* disable service request node */
        valUnused_uo = rba_Gtm_SyncPwm_DsblIrq(rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl);
        /* idle irq in sync int mode is switched off */
        rba_IoExtCj135_IntSyncIrqOn_b = FALSE;
    } /* End of Check if the System INIT has passed.*/

       (void)valUnused_uo; /* Avoid unused variable warning */

}/*End of rba_IoExtCj135_Proc_10ms*/

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_ProcInternal(void)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */

    /* in case the state machine shall be executed in the 10 ms process
       it has to be ensured the SPI diagnosis sequences have been transmitted already.
       Otherwise SPI Errors may occur due to the diagnosis sequence is send at the end of the state machine already. */

    /* check post build data set for valid number of devices */
    if(Pb_pcst->numDev_cu8 > 0)
    {
        /* SPI sequence order is FIFO so check if last diagnosis sequence has been transmitted */
        if (   Spi_GetSequenceResult(rba_IoExtCj135_DiagSeq_cas[Pb_pcst->numDev_cu8 - 1][RBA_IOEXTCJ135_SEQ_DIAG_E].SeqId_cu16)
            == SPI_SEQ_OK
           )
        {
            /* Call function for activation of SPI sequence for reading measurement values and */
            /* evaluation of (formerly) received data if pressent                              */
            rba_IoExtCj135_Ctrl();

            /* check if the IRQ pin needs to be toggled */
            if(rba_IoExtCj135_reqIrqToggle_en == RBA_IOEXTCJ135_TOGGLE_REQUEST_E)
            {
                /* A request for toggling IRQ exists */
                rba_IoExtCj135_ToggleIntPin4Sync();
                /* After toggle Pin function the diagnosis sequence has to be send here */
                rba_IoExtCj135_DiagStatusReg_Tx();
            }
                /* set actual time stamp to Eval end */
                rba_IoExtCj135_TiTStmp_st.tiEvalEnd_u32 = (uint32)Mcu_Rb_GetSysTicks();
        } /* End of SPI is sequence order is FIFO so check if last diagnosis sequence has been transmitted */
    }
}

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/**
 **********************************************************************************************************************
 *
 *    This is the Interrupt service routine for the CJ135 Driver.
 * \n This function is triggered by CJ135 IRQ (falling edge at the CJ135 IRQ pin).
 *
 * \note: Due to hardware compatibility reasons this function is called by the sync PWM IRQ process.
 * \note: So not the rba_IoExtCj135_ISR() itself but the rba_Gtm_rba_IoExtCj135_HtrCtrl_ISR() has to be
 *        configured in the OS IRQ configuration!
 *
 * This function is responsible for:
 * - Calculation of the start time
 * - Serve the interrupt monitoring in active mode (reset of IRQ monitoring counter)
 * - Serve the state machine rba_IoExtCj135_Ctrl() in active mode
 * - Measurement of the IRQ Task run time.
 *
 * \param      - none
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_ISR(void)
{
    uint32      tiTimeStamp_u32;

    /* Get time stamp of the interrupt occurrence */
    tiTimeStamp_u32 = (uint32)Mcu_Rb_GetSysTicks();

    /* check if this is a GTM SyncInt Interrupt */
    if(rba_IoExtCj135_IntSyncIrqOn_b == TRUE)
    {
        /* Reset interrupt error state and the counter.*/
        rba_IoExtCj135_CntIntIrqMon_u8 = 0;
        /* call internal process */
        rba_IoExtCj135_ProcInternal();
    }
    else /* this was a Cj135 interrupt */
    {
        /* Reset interrupt error state and the counter.*/
        rba_IoExtCj135_CntIrqMon_u8 = 0;

        /* Call function for activation of SPI sequence for reading measurement values and */
        /* evaluation of (formerly) received data                                          */
        rba_IoExtCj135_Ctrl();

        /* calculate the time duration of evaluation of RAM contents */
        /* MR12 RULE 10.4 VIOLATION: The left-hand operand is constant, 'essentially signed' and non-negative but will
           be implicitly converted to an unsigned type (unsigned long) in this arithmetic operation. MISRA C:2012 Rule-10.4
           Caused by Macro and needs to be fixed outside of this driver */
        rba_IoExtCj135_TiTStmp_st.tiEvalDur_u32 = (uint32)MCU_RB_TICKS_TO_US(  rba_IoExtCj135_TiTStmp_st.tiEvalEnd_u32
                                                                             - tiTimeStamp_u32
                                                                            );

        /* evaluate the time stamp (calculate difference between two interrupts, store values)
           this function must be called AFTER rba_IoExtCj135_RdMeasVal,
           because the tiEvalBegin_u32 value will be changed now */
        rba_IoExtCj135_EvalTStmp(tiTimeStamp_u32);

/* for debugging only */
#ifdef RBA_IOEXTCJ135_CFG_DEBUG

        /* save maximum value for debug only */
        rba_IoExtCj135_Debug_st.tiEvalMaxDur_u32 = Mfx_Max_u32( rba_IoExtCj135_TiTStmp_st.tiEvalDur_u32
                                                               ,rba_IoExtCj135_Debug_st.tiEvalMaxDur_u32
                                                              );

        /* save minimum value for debug only */
        rba_IoExtCj135_Debug_st.tiEvalMinDur_u32 = Mfx_Min_u32( rba_IoExtCj135_TiTStmp_st.tiEvalDur_u32
                                                               ,rba_IoExtCj135_Debug_st.tiEvalMinDur_u32
                                                              );

#endif
    }
}

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    Function for evaluation of SPI sequences which read the measurement values from CJ135 device (every ~ 9.99 ms).
 * \n It also transmits the register bank values requested by the higher software.
 * \n The function is called either from rba_IoExtCj135_Proc_10ms function or
 *    from the interrupt service routine rba_IoExtCj135_ISR of this CJ135 device driver
 *
 * This function is responsible for:
 * - Execution of State machine
 * - Synchronisation of Set function demands
 * - Serve sub tasks depend on the state machine- and chip state
 * - Serve the heater function
 * - Handle diagnostic informations
 * \n -> send / receive SPI diagnostic sequence
 * \n -> evaluate and store CJ135 diagnosis informations received by SPI
 * \n -> check for SPI communication error
 *       - in case of SPI errors build SPI error information for diagnosis function
 *
 * \param      - none
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Ctrl(void)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst          = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    rba_IoExtCj135_SysState_ten   stSys_en         = RBA_IOEXTCJ135_SYS_IDLE_E;
    rba_IoExtCj135_SysState_ten   stDiaSysState_en = RBA_IOEXTCJ135_SYS_IDLE_E;
    rba_IoExtCj135_ChipSt_ten     stDev_aen[RBA_IOEXTCJ135_MAX_NUM_DEV];
    Std_ReturnType                valUnused_uo     = E_OK;
    uint8                         idxDev_u8        = 0;
    uint8                         idxActRamBuf_u8  = 0;
    uint8                         idxAvlRamBuf_u8  = 0;
    uint8                         idxAvlRegBuf_u8  = 0;

    /* Evaluate the diagnostic and status register read in the previous raster */
    stDiaSysState_en = rba_IoExtCj135_DiagStatusReg_Eval(rba_IoExtCj135_SysState_en);

    if(stDiaSysState_en == RBA_IOEXTCJ135_SYS_ACTIVE_E)
    {
        /* increment ISR counter for internal monitoring by debugger only */
        rba_IoExtCj135_CountIsr_vu32 ++;
    }
    else
    {
        /* system state is Idle so no device is active */
        rba_IoExtCj135_stDevActive_u8 = 0;
        /* reset toggle request */
        rba_IoExtCj135_reqIrqToggle_en = RBA_IOEXTCJ135_TOGGLE_NONE_E;
        /* increment internal ISR counter for internal monitoring by debugger only */
        rba_IoExtCj135_CountIntIsr_vu32 ++;
    }

    for(idxDev_u8 = 0; idxDev_u8 < Pb_pcst->numDev_cu8; idxDev_u8 ++)
    {
        /* Initialise the local variable */
        stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_INI_E;

        /* check if the device was successfully initialized during normal Ini function */
        if(rba_IoExtCj135_MskNoMatch_u8( rba_IoExtCj135_ChipError_aen[idxDev_u8][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                           ,RBA_IOEXTCJ135_REGFAIL_INIT_E
                                          )
          )
        {
            /* get actual reg bank */
            idxAvlRegBuf_u8 = rba_IoExtCj135_GetAvlBuf(rba_IoExtCj135_RegBnk_ast,idxDev_u8);

            /* for task synchronisation copy the request form Set function if present */
            if(rba_IoExtCj135_TstBitClr_u8(rba_IoExtCj135_SetReq_aen[idxDev_u8],RBA_IOEXTCJ135_SET_ACPT_WRREQ_E))
            {
                switch(rba_IoExtCj135_SetReq_aen[idxDev_u8])
                {
                    /* case request for transmit data in idle mode */
                    case RBA_IOEXTCJ135_SET_TXREQ_IDLE_PENDING_E :
                    {
                        /* set chip state to transmit */
                        rba_IoExtCj135_ChipState_aen[idxDev_u8] = RBA_IOEXTCJ135_TXREQ_IDLE_E;
                        /* set transmitted status for set function */
                        rba_IoExtCj135_SetReq_aen[idxDev_u8]    = RBA_IOEXTCJ135_SET_IDLE_TRANSMITTED_E;
                    }
                    break;

                    case RBA_IOEXTCJ135_SET_TXREQ_ACTV_PENDING_E :
                    {
                        /* check if actual chip state still accept requests */
                        if(rba_IoExtCj135_ChipState_aen[idxDev_u8] == RBA_IOEXTCJ135_ACPTREQ_ACTV_E)
                        {
                            /* set chip state to transmit */
                            rba_IoExtCj135_ChipState_aen[idxDev_u8] = RBA_IOEXTCJ135_TXREQ_ACTV_E;
                            /* set transmitted status for set function */
                            rba_IoExtCj135_SetReq_aen[idxDev_u8]    = RBA_IOEXTCJ135_SET_ACTV_TRANSMITTED_E;
                        }
                        else
                        {
                            /* set not ready status for set function */
                            rba_IoExtCj135_SetReq_aen[idxDev_u8]    = RBA_IOEXTCJ135_SET_REJECTED_E;
                        }
                    }
                    break;

                    default:
                    {
                        /* error condition should never come here */
                        rba_IoExtCj135_SetReq_aen[idxDev_u8] = RBA_IOEXTCJ135_SET_REJECTED_E;
                        /* DET entry is done in set function */
                    }
                    break;
                }
            }

            /* check if diagnosis system is in idle mode and chip is not in eval Rx idle */
            if(  (stDiaSysState_en == RBA_IOEXTCJ135_SYS_IDLE_E)
               &&(rba_IoExtCj135_ChipState_aen[idxDev_u8] != RBA_IOEXTCJ135_EVALRX_IDLE_E)
              )
            {
                /* call heater sub function to configure operation mode IDLE */
                rba_IoExtCj135_Htr_SetMode(RBA_IOEXTCJ135_MODE_IDLE_E, idxDev_u8);
            }

            /**************************** Execute REG BNK write request *************************/
            switch (rba_IoExtCj135_ChipState_aen[idxDev_u8])
            {
                /********************************* Chip is in IDLE mode *******************************/
                /*************************** Execute Register write requests **************************/

                case RBA_IOEXTCJ135_INI_E:
                {
                    /* do nothing at ini failure */
                }
                break;

                case RBA_IOEXTCJ135_ACPTREQ_IDLE_E:
                {
                    /* State will be switched in the interface function CJ135_Set() */

                    /* Get act buffer before this is changed to the available buffer */
                    idxActRamBuf_u8 = rba_IoExtCj135_GetActBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_u8);

                    /* Get available buffer before this is changed to the available buffer */
                    idxAvlRamBuf_u8 = rba_IoExtCj135_GetAvlBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_u8);

                    /* check if the available buffer is different from act buffer */
                    if(idxAvlRamBuf_u8 != idxActRamBuf_u8)
                    {
                        /* Show new set of measurement values are available. Clear Mode Read bit */
                        rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxActRamBuf_u8].stflags_u8
                                                 ,RBA_IOEXTCJ135_RAMBNK_STMODEREAD
                                                );

                        /* set actual ram buffer information to available ram buffer information
                           this is done here to enable read access to the last read ram section */
                        rba_IoExtCj135_SetAvlBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_u8);
                    }
                }
                break;

                case RBA_IOEXTCJ135_TXREQ_IDLE_E:
                {
                    /* Transmit SPI sequences requested and those with error */
                    rba_IoExtCj135_RegBnk_Tx(idxDev_u8);
                    /* Switch the state to EvalRx_Idle to evaluate the received information. */
                    stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_EVALRX_IDLE_E;

                    /* check if the system state is in Idle */
                    if(rba_IoExtCj135_SysState_en == RBA_IOEXTCJ135_SYS_IDLE_E)
                    {
                        /* set system state to pending TX (Sync) */
                        stSys_en = RBA_IOEXTCJ135_SYS_TX_SYNC_E;
                    }
                }
                break;

                case RBA_IOEXTCJ135_RETX_IDLE_E:
                {
                    /* chip state is in Retransmit state.
                       Which means SPI errors were seen in the previous transmission
                       It could be that the interface function was being used to feed new values to the
                       registers. This 10msec proc has come before the take data bit is being set. So
                       reset the request variable if any bits were set.*/
                    rba_IoExtCj135_RegBnkSeq_Req_au32[idxDev_u8] = 0;
                    /* Transmit SPI sequences requested and those with error */
                    rba_IoExtCj135_RegBnk_Tx(idxDev_u8);
                    /* Switch the state to EvalRx_Idle to evaluate the received information. */
                    stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_EVALRX_IDLE_E;
                    /* increase retransmit counter */
                    rba_IoExtCj135_CtRetxErr_au8[idxDev_u8] ++;
                }
                break;

                case RBA_IOEXTCJ135_EVALRX_IDLE_E:
                {
                    /* Register bank was transmitted in the previous raster. Evaluate it. */
                    rba_IoExtCj135_RegBnk_EvalRx(idxDev_u8);

                    /* again get actual reg bank */
                    idxAvlRegBuf_u8 = rba_IoExtCj135_GetAvlBuf(rba_IoExtCj135_RegBnk_ast,idxDev_u8);

                    /* Extract mode information from the DSP mirror */
                    /* MR12 RULE 10.5,10.8 VIOLATION: cast to enum value is a confirmed operation in the GetMode Macro here */
                    rba_IoExtCj135_DspMode_aen[idxDev_u8] = rba_IoExtCj135_GetMode(
                        rba_IoExtCj135_DspMirror_aun[idxDev_u8][idxAvlRegBuf_u8].reg_st.reg_au16[RBA_IOEXTCJ135_CH_MODE_E]);

                    if(rba_IoExtCj135_RegBnk_ast[idxDev_u8][idxAvlRegBuf_u8].seqSpiErr_u32 != (uint32)0)
                    {
                        /* SPI error exists. check if a Retransmit shall be executed */
                        if(rba_IoExtCj135_CtRetxErr_au8[idxDev_u8] < RBA_IOEXTCJ135_MAXNUM_RETX)
                        {
                            /* Retransmit the failed sequences */
                            stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_RETX_IDLE_E;
                        }
                        else
                        {
                            /* set system state to transmit error */
                            stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_TX_ERROR_IDLE_E;
                            /* set not ready status for set function */
                            rba_IoExtCj135_SetReq_aen[idxDev_u8] = RBA_IOEXTCJ135_SET_REJECTED_E;
                        }
                    }
                    else
                    {
                        /* NO SPI error. switch to ACPTREQ state */
                        /* Switch state depending on the mode in register bank. */

                        /* reset Tx error counter */
                        rba_IoExtCj135_CtRetxErr_au8[idxDev_u8] = 0;

                        switch(rba_IoExtCj135_DspMode_aen[idxDev_u8])
                        {
                            case RBA_IOEXTCJ135_MODE_SWTON_E:
                            {
                                /* set chip state accept request active */
                                stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_ACPTREQ_ACTV_E;

                                /* show device is active */
                                rba_IoExtCj135_SetBit_u8( rba_IoExtCj135_stDevActive_u8
                                                         ,((uint8)1 << idxDev_u8)
                                                        );

                                /* get actual ram bank */
                                idxActRamBuf_u8 = rba_IoExtCj135_GetActBuf(rba_IoExtCj135_RamMeas_Info_ast,idxDev_u8);

                                /* RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA can be set by rba_IoExtCj135_RamBnk_Tx
                                   Clear bit of RAM TX request. The last read RAM contents could be present
                                   in the receive buffer. but they should not be evaluated. */

                                rba_IoExtCj135_ClrBit_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxActRamBuf_u8].stflags_u8
                                                         ,RBA_IOEXTCJ135_RAMBNK_STREQNEWDATA
                                                        );

                                /* The chip is entering into an interrupt active state here.
                                   The bank would not switch at this stage.
                                   The bank will switch only at the IRQ. Hence disable Bank switch Error check.
                                   The error check will be enabled after the first IRQ is triggered. */

                                rba_IoExtCj135_EvalBankSwErr_aen[idxDev_u8] = RBA_IOEXTCJ135_EVAL_OFF_E;

                                if(stDiaSysState_en == RBA_IOEXTCJ135_SYS_IDLE_E)
                                {
                                    /* set active system sate */
                                    stSys_en = RBA_IOEXTCJ135_SYS_ACTIVE_E;
                                }
                            }
                            break;

                            case RBA_IOEXTCJ135_MODE_IDLE_E:
                            {
                                /* set chip state to accept request idle */
                                stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_ACPTREQ_IDLE_E;
                                /* show device is not active */
                                rba_IoExtCj135_ClrBit_u8(  rba_IoExtCj135_stDevActive_u8
                                                         , ((uint8)1 << idxDev_u8)
                                                        );
                            }
                            break;

                            default:
                            {
                                /* Ideally should not come here.*/
                                stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_ACPTREQ_IDLE_E;
                                /* show device is not active */
                                rba_IoExtCj135_ClrBit_u8(  rba_IoExtCj135_stDevActive_u8
                                                         , ((uint8)1 << idxDev_u8)
                                                        );

                                /* set DET error */
                                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_CJ135_DRIVER,RBA_IOEXTCJ135_E_DEFAULT_PATH_EVAL_IDLE,idxDev_u8)
                            }
                            break;
                        }
                    } /* End of no SPI error */

                    /* check if a toggle pin is required */
                    if(stDiaSysState_en == RBA_IOEXTCJ135_SYS_IDLE_E)
                    {
                        /* Toggle IRQ to activate the new values in register bank and
                           to reset the take data bit.*/
                        rba_IoExtCj135_reqIrqToggle_en = RBA_IOEXTCJ135_TOGGLE_REQUEST_E;
                    }
                }
                break;

                /************************* Chip is in Active interrupt State ***********************/
                /**************************** Hence evaluate RAM sequences *************************/

                case RBA_IOEXTCJ135_ACPTREQ_ACTV_E:
                {
                    /* State will be switched in the interface function CJ135_Set() */
                }
                break;

                case RBA_IOEXTCJ135_TXREQ_ACTV_E:
                {
                    if(stDiaSysState_en == RBA_IOEXTCJ135_SYS_ACTIVE_E)
                    {
                        /* Transmit SPI sequences requested and those with error */
                        rba_IoExtCj135_RegBnk_Tx(idxDev_u8);
                        /* Switch the state to EvalRx_Idle to evaluate the received information. */
                        stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_EVALRX_ACTV_E;
                    }
                }
                break;

                case RBA_IOEXTCJ135_RETX_ACTV_E:
                {
                    if(stDiaSysState_en == RBA_IOEXTCJ135_SYS_ACTIVE_E)
                    {
                        /* chip state is in Retransmit state.
                           Which means SPI errors were seen in the previous transmission
                           It could be that the interface function was being used to feed new values to the
                           registers. This 10msec proc has come before the take data bit is being set. So
                           reset the request variable if any bits were set */
                        rba_IoExtCj135_RegBnkSeq_Req_au32[idxDev_u8] = 0;
                        /* Transmit SPI sequences requested and those with error */
                        rba_IoExtCj135_RegBnk_Tx(idxDev_u8);
                        /* Switch the state to EvalRx_Idle to evaluate the received information. */
                        stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_EVALRX_ACTV_E;
                        /* increase retransmit counter */
                        rba_IoExtCj135_CtRetxErr_au8[idxDev_u8] ++;
                    }
                }
                break;

                case RBA_IOEXTCJ135_EVALRX_ACTV_E:
                {
                    /* Register bank was transmitted in the previous raster. Evaluate it. */
                    rba_IoExtCj135_RegBnk_EvalRx(idxDev_u8);

                    /* again get actual reg bank */
                    idxAvlRegBuf_u8 = rba_IoExtCj135_GetAvlBuf(rba_IoExtCj135_RegBnk_ast,idxDev_u8);

                    /* Extract mode information from the DSP mirror here for monitoring only */
                    /* MR12 RULE 10.5,10.8 VIOLATION: cast to enum value is a confirmed operation in the GetMode Macro here */
                    rba_IoExtCj135_DspMode_aen[idxDev_u8] = rba_IoExtCj135_GetMode(
                        rba_IoExtCj135_DspMirror_aun[idxDev_u8][idxAvlRegBuf_u8].reg_st.reg_au16[RBA_IOEXTCJ135_CH_MODE_E]);

                    if(stDiaSysState_en == RBA_IOEXTCJ135_SYS_ACTIVE_E)
                    {
                        if(rba_IoExtCj135_RegBnk_ast[idxDev_u8][idxAvlRegBuf_u8].seqSpiErr_u32 != (uint32)0)
                        {
                            /* SPI error exists. check if a Retransmit shall be executed */
                            if(rba_IoExtCj135_CtRetxErr_au8[idxDev_u8] < RBA_IOEXTCJ135_MAXNUM_RETX)
                            {
                                /* Retransmit the failed sequences */
                                stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_RETX_ACTV_E;
                            }
                            else
                            {
                                /* set system state to transmit error */
                                stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_TX_ERROR_ACTV_E;
                                /* set not ready status for set function */
                                rba_IoExtCj135_SetReq_aen[idxDev_u8] = RBA_IOEXTCJ135_SET_REJECTED_E;
                            }
                        }
                        else
                        {
                            /* reset Tx error counter */
                            rba_IoExtCj135_CtRetxErr_au8[idxDev_u8] = 0;

                            stDev_aen[idxDev_u8] = RBA_IOEXTCJ135_ACPTREQ_ACTV_E;
                        }
                    }
                }
                break;

                case RBA_IOEXTCJ135_RAM_FAILURE_E:
                {
                    /* do nothing here for REG bank. */
                }
                break;

                case RBA_IOEXTCJ135_TX_ERROR_ACTV_E:
                case RBA_IOEXTCJ135_TX_ERROR_IDLE_E:
                {
                    /* reset Tx error counter */
                    rba_IoExtCj135_CtRetxErr_au8[idxDev_u8] = 0;
                }
                break;

                default:
                {
                    /* Ideally program execution will not come here. */
                    /* set DET error */
                    RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_CJ135_DRIVER,RBA_IOEXTCJ135_E_DEFAULT_PATH_REG_BNK_EVAL,idxDev_u8)
                }
                break;
            } /* end of switch (rba_IoExtCj135_ChipState_aen[idxDev_u8]) */

            /************************* Evaluation of RAM Read sequences***********************/

            /* get actual reg bank */
            idxAvlRegBuf_u8 = rba_IoExtCj135_GetAvlBuf(rba_IoExtCj135_RegBnk_ast,idxDev_u8);

            switch (rba_IoExtCj135_ChipState_aen[idxDev_u8])
            {
                case RBA_IOEXTCJ135_INI_E:
                case RBA_IOEXTCJ135_ACPTREQ_IDLE_E:
                case RBA_IOEXTCJ135_TXREQ_IDLE_E:
                case RBA_IOEXTCJ135_RETX_IDLE_E:
                case RBA_IOEXTCJ135_EVALRX_IDLE_E:
                {
                    /* When the chip is in Idle mode, this case will be executed. Do nothing here for RAM bank. */
                }
                break;

                case RBA_IOEXTCJ135_ACPTREQ_ACTV_E:
                case RBA_IOEXTCJ135_TXREQ_ACTV_E:
                case RBA_IOEXTCJ135_RETX_ACTV_E:
                case RBA_IOEXTCJ135_EVALRX_ACTV_E:
                {
                    if(stDiaSysState_en == RBA_IOEXTCJ135_SYS_ACTIVE_E)
                    {
                        /*************************Chip is in Active interrupt State **********************/
                        /* Evaluate the receive buffer of Ram bank sequences */
                        rba_IoExtCj135_RamBnk_Rx(idxDev_u8);
                        /* Transmit the SPI sequences of the RAM bank. */
                        rba_IoExtCj135_RamBnk_Tx(idxDev_u8);
                    }
                    else
                    {
                        /*************************Chip was in Active interrupt State ************************/
                        /* The ASIC has now entered into Idle state. Hence the failed RAM Bank must be read */
                        /* Transmit the Ram Read sequences */
                        rba_IoExtCj135_RamBnk_Tx(idxDev_u8);
                        /* Switch to RamFail state to evaluate the received failed RAM in the next raster.*/
                        rba_IoExtCj135_ChipState_aen[idxDev_u8] = RBA_IOEXTCJ135_RAM_FAILURE_E;
                        /* Toggle IRQ to clear the Take Data bit in case it was set earlier. */
                        rba_IoExtCj135_reqIrqToggle_en = RBA_IOEXTCJ135_TOGGLE_REQUEST_E;
                    }
                }
                break;

                case RBA_IOEXTCJ135_RAM_FAILURE_E:
                {
                    rba_IoExtCj135_ChipState_RamFail(idxDev_u8);

                    /* Reset the validity bits and SPI error info bit for all the registers except for
                       Act mode register(Act mode is read from DIAG sequences and is not configurable).
                       This will avoid the retransmission of failed sequences.
                       Since this chip is in RAM Failure mode, the DE will assign the values to
                       the registers from start.*/

                    rba_IoExtCj135_RegBnk_ast[idxDev_u8][idxAvlRegBuf_u8].chValidity_u32 &= ((uint32)1 << (uint32)RBA_IOEXTCJ135_REG_ACTMODE_E);
                    rba_IoExtCj135_RegBnk_ast[idxDev_u8][idxAvlRegBuf_u8].seqSpiErr_u32   = (uint32)0;
                }
                break;

                case RBA_IOEXTCJ135_TX_ERROR_ACTV_E:
                case RBA_IOEXTCJ135_TX_ERROR_IDLE_E:
                {
                    /* reset Tx error counter */
                    rba_IoExtCj135_CtRetxErr_au8[idxDev_u8] = 0;
                }
                break;

                default:
                {
                    /* Ideally program execution will not come here. */
                    /* set DET error */
                    RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_CJ135_DRIVER,RBA_IOEXTCJ135_E_DEFAULT_PATH_RAM_READ,idxDev_u8)
                }
                break;
            }/* End of switch case for Evaluation of RAM bank sequences*/

            /* MISRA RULE 9.1 VIOLATION: The variable 'stDev_aen' is possibly unset at this point
               It is ensured that stDev_aen contains values */
            if ( (stDev_aen[idxDev_u8] != RBA_IOEXTCJ135_INI_E) &&
                 (rba_IoExtCj135_ChipState_aen[idxDev_u8] != RBA_IOEXTCJ135_RAM_FAILURE_E) )
            {
                rba_IoExtCj135_ChipState_aen[idxDev_u8] = stDev_aen[idxDev_u8];
            }

            /* call heater sub function for setting up the requested duty cycle */
            rba_IoExtCj135_Htr_SetDuty(idxDev_u8);
        }
    }/* end of For loop for evaluation all chips in the system.*/

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
    /* in case the discrete diagnosis function is active the diagnosis queue must be called here */
    rba_IoExtCj135_DiagHtrExecQueue();
#endif

    /* In case of a toggle request, the toggling is done by the 10 ms proc toggle pin function.
       Then the diagnosis sequence can be send after toggle pin function only.
       So check if no toggle request is pending. Then send diag sequences only */
    if(rba_IoExtCj135_reqIrqToggle_en != RBA_IOEXTCJ135_TOGGLE_REQUEST_E)
    {
        /* Transmit read sequences of DIAG and status register */
        /* The ACT mode register will now have new mode */
        rba_IoExtCj135_DiagStatusReg_Tx();
    }

    /* since rba_IoExtCj135_SysState_en can be modified by different tasks suspend interrupts */
    /* Enter global Interrupt suspension (Spinlock) */
    SchM_Enter_rba_IoExtCj135_GlobalVariables();

    /* update of system state in case of no reset sequence is active only */
    if(rba_IoExtCj135_SysState_en != RBA_IOEXTCJ135_SYS_RESET_E)
    {
        /* check if are in Idle mode */
        if(rba_IoExtCj135_stDevActive_u8 == 0)
        {
            /* set SysState to Idle mode */
            rba_IoExtCj135_SysState_en = RBA_IOEXTCJ135_SYS_IDLE_E;
        }
        else
        {
            /* Idle to active transition is allowed only */
            if(stSys_en == RBA_IOEXTCJ135_SYS_ACTIVE_E)
            {
                /* set SysState to active mode */
                rba_IoExtCj135_SysState_en = RBA_IOEXTCJ135_SYS_ACTIVE_E;
            }
            else
            {
                /* use result from Diag Eval function */
                rba_IoExtCj135_SysState_en = stDiaSysState_en;
            }
        }
    }

    /* store end of evaluation time stamp  */
    rba_IoExtCj135_TiTStmp_st.tiEvalEnd_u32 = (uint32)Mcu_Rb_GetSysTicks();

    /* Release global Interrupt suspension (Spinlock) */
    SchM_Exit_rba_IoExtCj135_GlobalVariables();

    /* finally check the system state */
    if(rba_IoExtCj135_SysState_en != RBA_IOEXTCJ135_SYS_ACTIVE_E)
    {
        /* check if no Sync request is pending and sync interrupt system is not already started */
        if(  (stSys_en < RBA_IOEXTCJ135_SYS_TX_SYNC_E)
           &&(rba_IoExtCj135_IntSyncIrqOn_b == FALSE)
          )
        {
            /* disable service request node */
            valUnused_uo = rba_Gtm_SyncPwm_DsblIrq(rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl);
            /* call GTM set Group Mode function to activate Async mode */
            valUnused_uo = rba_Gtm_SyncPwm_SetGroupMode( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                        ,RBA_GTM_SYNCPWM_MODE_SYNCINT_E
                                                       );
            /* clear possible pending interrupt in service request node before enabling it */
            valUnused_uo = rba_Gtm_SyncPwm_ClrIrq(rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl);
            /* enable service request node used to trigger ISR of RBA_IOEXTCJ135 device driver */
            valUnused_uo = rba_Gtm_SyncPwm_EnblIrq(rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl);
            /* idle irq in sync int mode is switched on */
            rba_IoExtCj135_IntSyncIrqOn_b = TRUE;
        }
    }

    (void)valUnused_uo; /* Avoid unused variable warning */

}/*End of rba_IoExtCj135_Ctrl()*/

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * CJ135 function for creating synchronization condition at the interrupt pin of CJ135
 *
 *    This function creates the falling edge at the interrupt pin of CJ135 for synchronization of a
 *    device which is in idle mode.
 * \n This will activate the copying of the (formerly written) register
 *    bank contents to the DSP at CJ135 when also the take Data (TD) was set before.
 * \n After copying the TD bit will be cleared by the HW and the device will be accessible for new requests
 *    (writing new values to the register bank).
 * \n After switching port pin to output with level 0, the function waits ~5us and switches the
 *    output level back to high.
 * \n At the end the port pin will be switched back to input.
 *
 * \note         The low time of ~5us is the shortest possible waiting time only.
 *               Due to interrupts this time could be extended to a much longer period.
 *               This is OK as long as the time is shorter than ~ 100 us.
 *               The minimum time for a sync pulse for the CJ135 must be 1us.
 *
 * \note         ATTENTION: When this function is called while SRN is enabled the ISR is started and evaluation of
 *               RAM will take place (mostly not intended). Therefore it should only be called while SRN is disabled.
 *               After calling this function the SRN must be enabled when following interrupts from CJ135 should be
 *               evaluated.
 *
 * \param      - none
 *
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_ToggleIntPin4Sync(void)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    Std_ReturnType           valUnused_uo = E_OK;
    uint32                   tiAct_u32    = 0;
    uint32                   tiCmp_u32    = 0;
    uint8                    idxDev_u8    = 0;
    uint8                    idxBuf_u8    = 0;

    /* There are no Ram measurements for the time stamp in toggle pin function.
       So clear the status bits to indicate there is no valid measurement available. */
    for(idxDev_u8 = 0; idxDev_u8 < Pb_pcst->numDev_cu8; idxDev_u8 ++)
    {
        /* check if the device was successfully initialized during normal Ini function */
        if(rba_IoExtCj135_MskNoMatch_u8( rba_IoExtCj135_ChipError_aen[idxDev_u8][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                        ,RBA_IOEXTCJ135_REGFAIL_INIT_E
                                       )
          )
        {
            for(idxBuf_u8 = 0; idxBuf_u8 < RBA_IOEXTCJ135_NUMBUF; idxBuf_u8 ++)
            {
                rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxBuf_u8].stTStmpRead_u8    = RBA_IOEXTCJ135_TIMESTAMP_NODATA_SET;
                rba_IoExtCj135_RamMeas_Info_ast[idxDev_u8][idxBuf_u8].stPhiTStmpRead_u8 = RBA_IOEXTCJ135_PHISTAMP_NODATA_SET;
            }
        }
    }

    /* Set the port-interrupt pin to high level */
    valUnused_uo = rba_IoMcuDio_Set( rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtCj135_Isr_Toggle_Pin
                                    ,rba_IoSigDio_stActive_e
                                   );

    /* switch port pin to output */
    valUnused_uo = rba_IoMcuDio_SetDir( rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtCj135_Isr_Toggle_Pin
                                       ,rba_IoSigDio_stDirectionOut_e
                                      );

    /* get actual time stamp */
    tiCmp_u32 = (uint32)Mcu_Rb_GetSysTicks();
    tiAct_u32 = tiCmp_u32;

    /* after PORT pin has been set high, wait about 1 us */
    /* MR12 RULE 10.4 VIOLATION: The left-hand operand is constant, 'essentially signed' and non-negative but will
       be implicitly converted to an unsigned type (unsigned long) in this arithmetic operation. MISRA C:2012 Rule-10.4
       Caused by Macro and needs to be fixed outside of this driver */
    while ((tiAct_u32 - tiCmp_u32) < ((uint32)MCU_RB_US_TO_TICKS(1uL)))
    {
        /* get actual time stamp */
        tiAct_u32 = (uint32)Mcu_Rb_GetSysTicks();
    }

    /* Set the interrupt pin to low for synchronisation */
    valUnused_uo = rba_IoMcuDio_Set( rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtCj135_Isr_Toggle_Pin
                                    ,rba_IoSigDio_stIdle_e
                                   );

    /* Copy the current time stamp to the variable for last time stamp,
       it could be used at evaluation of RAM contents when next interrupt occurs */
    rba_IoExtCj135_TiTStmp_st.tiEvalBegin_u32 = (uint32)Mcu_Rb_GetSysTicks();

    /* There is no valid Hardware IRQ time stamp available so set the last IRQ time stamp value to invalid value
       NOTE: RBA_GTM_MAX_TIM_TICKS is set to 0x00FFFFFFul. The following logic works as long as the
             RBA_GTM_MAX_TIM_TICKS is below MAXUINT32 only */

    rba_IoExtCj135_TiTStmp_st.tiIrq_u32 = RBA_GTM_MAX_TIM_TICKS + 1uL;

    /* The low pulse needs to be present for at least 1 us (according CJ135 to data sheet) */
    /* We use 2 us to be sure to get the minimum requirements fulfilled                    */
    /* NOTE: the duration of the real low pulse is dependent on execution time of the      */
    /* instructions above and the system interrupts                                        */
    /* The duration will toggle depend on higher priority interrupts of this loop          */
    /* The sync pulse needs to be finished before the interrupt of CJ135 is generated      */

    /* again get actual time stamp */
    tiCmp_u32 = (uint32)Mcu_Rb_GetSysTicks();
    tiAct_u32 = tiCmp_u32;

    /* wait 2 us */
    /* MR12 RULE 10.4 VIOLATION: The left-hand operand is constant, 'essentially signed' and non-negative but will
       be implicitly converted to an unsigned type (unsigned long) in this arithmetic operation. MISRA C:2012 Rule-10.4
       Caused by Macro and needs to be fixed outside of this driver */
    while ((tiAct_u32 - tiCmp_u32) < ((uint32)MCU_RB_US_TO_TICKS(2uL)))
    {
        /* get actual time stamp */
        tiAct_u32 = (uint32)Mcu_Rb_GetSysTicks();
    }

    /* Reset the interrupt pin to high after a time of at least 1 us */
    valUnused_uo = rba_IoMcuDio_Set( rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtCj135_Isr_Toggle_Pin
                                    ,rba_IoSigDio_stActive_e
                                   );

    /* switch port pin to input for enabling interrupt detection Only if system state is in
       interrupt active state.*/
    valUnused_uo = rba_IoMcuDio_SetDir( rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtCj135_Isr_Toggle_Pin
                                       ,rba_IoSigDio_stDirectionIn_e
                                      );

    if(rba_IoExtCj135_SysState_en == RBA_IOEXTCJ135_SYS_ACTIVE_E)
    {
        /* call GTM set Group Mode function to activate Sync mode
           (this has to be done before the interrupts are enabled) */
        valUnused_uo = rba_Gtm_SyncPwm_SetGroupMode( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                    ,RBA_GTM_SYNCPWM_MODE_SYNC_E
                                                   );
        /* clear possible pending interrupt in service request node before enabling it */
        valUnused_uo = rba_Gtm_SyncPwm_ClrIrq(rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl);

        /* enable service request node used to trigger ISR of RBA_IOEXTCJ135 device driver */
        valUnused_uo = rba_Gtm_SyncPwm_EnblIrq(rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl);

        /* set toggle request by IRQ */
        rba_IoExtCj135_reqIrqToggle_en = RBA_IOEXTCJ135_TOGGLE_BY_ISR_E;

        /* idle irq in sync int mode is switched off */
        rba_IoExtCj135_IntSyncIrqOn_b = FALSE;
    }
    else
    {
        /* reset toggle request */
        rba_IoExtCj135_reqIrqToggle_en = RBA_IOEXTCJ135_TOGGLE_DONE_E;
    }

    /* Clear the Interrupt Monitoring counter */
    rba_IoExtCj135_CntIrqMon_u8 = 0;

    (void)valUnused_uo; /* Avoid unused variable warning */

} /* end function - rba_IoExtCj135_ToggleIntPin4Sync */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * CJ135 help function for evaluation of time stamp
 *
 *    This function calculates the time interval between two consecutive interrupts and stores the value
 *    into a structure of the device driver.
 * \n The calculated value is compared with an upper and a lower limit and an error flag is set
 *    when the limits are exceeded.
 * \n At last the current time stamp is stored at the structure as last time stamp for the evaluation at
 *    the next interrupt cycle.
 * \n This function is scheduled at the interrupt service routine (rba_IoExtCj135_ISR).
 *
 * \param[in]    tiTimeStamp_cu32  32 bit value which contains the system timer value at the moment
 *                                 when the ISR was started
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_EvalTStmp(const uint32 tiTimeStamp_cu32)
{
    const  rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    uint32 rba_IoExtCj135_phiLastTStmp_u32 = 0;
    uint32 rba_IoExtCj135_IrqLastTStmp_u32 = 0;
    uint8                        irqErr_u8 = (uint8)rba_IoExtCj135_IrqErr_en;
    Std_ReturnType            valUnused_uo = E_OK;

    /* read the engine position timer time stamp */
    valUnused_uo = rba_Gtm_SyncPwm_GetGroupTimeStamp( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                     ,&rba_IoExtCj135_IrqLastTStmp_u32
                                                     ,&rba_IoExtCj135_phiLastTStmp_u32
                                                    );

    /* check if a valid hardware time stamp is available.
       only values less or equal RBA_GTM_MAX_TIM_TICKS are possible.
       A higher value is set in rba_IoExtCj135_ToggleIntPin4Sync function to mark the last time stamp as invalid */

    if(rba_IoExtCj135_TiTStmp_st.tiIrq_u32 <= RBA_GTM_MAX_TIM_TICKS)
    {
        /* calculate the time distance between last two interrupts */
        rba_IoExtCj135_TiTStmp_st.tiIrqDif_u32 = rba_Gtm_TbuTS0Ticks2Us(  ( rba_IoExtCj135_IrqLastTStmp_u32
                                                                           -rba_IoExtCj135_TiTStmp_st.tiIrq_u32
                                                                          )
                                                                         & RBA_GTM_MAX_TIM_TICKS
                                                                       );
/* for debugging only */
#ifdef RBA_IOEXTCJ135_CFG_DEBUG

        /* save maximum value for debug only */
        rba_IoExtCj135_Debug_st.tiIrqMaxDif_u32 = Mfx_Max_u32( rba_IoExtCj135_TiTStmp_st.tiIrqDif_u32
                                                              ,rba_IoExtCj135_Debug_st.tiIrqMaxDif_u32
                                                             );

        /* save minimum value for debug only */
        rba_IoExtCj135_Debug_st.tiIrqMinDif_u32 = Mfx_Min_u32( rba_IoExtCj135_TiTStmp_st.tiIrqDif_u32
                                                              ,rba_IoExtCj135_Debug_st.tiIrqMinDif_u32
                                                             );
#endif

    }
    else /* to prevent wrong IRQ slow or fast detection the default value is set for the first cycle
            (as long as no valid data is available only) */
    {
        rba_IoExtCj135_TiTStmp_st.tiIrqDif_u32 = RBA_IOEXTCJ135_IRQDIST_US;
    }

    /* copy the current hardware time stamp to the variable for last hardware time stamp, */
    rba_IoExtCj135_TiTStmp_st.tiIrq_u32 = rba_IoExtCj135_IrqLastTStmp_u32;

    /* calculate the time distance between last two interrupts */
    /* MR12 RULE 10.4 VIOLATION: The left-hand operand is constant, 'essentially signed' and non-negative but will
       be implicitly converted to an unsigned type (unsigned long) in this arithmetic operation. MISRA C:2012 Rule-10.4
       Caused by Macro and needs to be fixed outside of this driver */
    rba_IoExtCj135_TiTStmp_st.tiEvalDif_u32 = (uint32)MCU_RB_TICKS_TO_US(  tiTimeStamp_cu32
                                                                         - rba_IoExtCj135_TiTStmp_st.tiEvalBegin_u32
                                                                        );

    /* check whether the interrupts are too slow using hardware measured time */
    if(rba_IoExtCj135_TiTStmp_st.tiIrqDif_u32 > Pb_pcst->tiIrqItvlMax_cu32)
    {

#if (RBA_IOEXTCJ135_CFG_DEV_ERROR_DETECT == STD_ON)
        /* extra if statement when DET is activated only */
        if(rba_IoExtCj135_TstBitClr_u8(rba_IoExtCj135_IrqErr_en, RBA_IOEXTCJ135_IRQ_SLOW_E))
        {
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_IRQMON,RBA_IOEXTCJ135_E_SLOW,0)
        }
#endif
        /* interrupts are slower than the configured higher tolerance */
        /* set error for the entire system, regardless of which chip is running with interrupt */
        irqErr_u8 |= (uint8)RBA_IOEXTCJ135_IRQ_SLOW_E;
    }

    /* check whether the interrupts are too fast using hardware measured time */
    if(rba_IoExtCj135_TiTStmp_st.tiIrqDif_u32 < Pb_pcst->tiIrqItvlMin_cu32)
    {

#if (RBA_IOEXTCJ135_CFG_DEV_ERROR_DETECT == STD_ON)
        /* extra if statement when DET is activated only */
        if(rba_IoExtCj135_TstBitClr_u8(rba_IoExtCj135_IrqErr_en,RBA_IOEXTCJ135_IRQ_FAST_E))
        {
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_IRQMON,RBA_IOEXTCJ135_E_FAST,0)
        }
#endif
        /* interrupts are faster than the configured lower tolerance */
        /* set error for the entire system, regardless of which chip is running with interrupt */
        irqErr_u8 |= (uint8)RBA_IOEXTCJ135_IRQ_FAST_E;
    }

    /* set IRQ active information */
    irqErr_u8 |= (uint8)RBA_IOEXTCJ135_IRQ_ACT_E;

    /* to prevent to much global Interrupt suspension (Spinlock), check if the value has to be updated */
    if(irqErr_u8 != (uint8)rba_IoExtCj135_IrqErr_en)
    {
        /* Enter global Interrupt suspension (Spinlock) */
        SchM_Enter_rba_IoExtCj135_GlobalVariables();

        /* set IRQ Error information */
        /* MR12 RULE 10.1,10.3 VIOLATION: cast to enum value is a confirmed operation in the SetBit Macro here */
        rba_IoExtCj135_SetBit_u8(rba_IoExtCj135_IrqErr_en,irqErr_u8);

        /* Release global Interrupt suspension (Spinlock) */
        SchM_Exit_rba_IoExtCj135_GlobalVariables();
    }

/* for debugging only */
#ifdef RBA_IOEXTCJ135_CFG_DEBUG

    /* save maximum value for debug only */
    rba_IoExtCj135_Debug_st.tiEvalMaxDif_u32 = Mfx_Max_u32( rba_IoExtCj135_TiTStmp_st.tiEvalDif_u32
                                                           ,rba_IoExtCj135_Debug_st.tiEvalMaxDif_u32
                                                          );

    /* save minimum value for debug only */
    rba_IoExtCj135_Debug_st.tiEvalMinDif_u32 = Mfx_Min_u32( rba_IoExtCj135_TiTStmp_st.tiEvalDif_u32
                                                           ,rba_IoExtCj135_Debug_st.tiEvalMinDif_u32
                                                          );

#endif

    /* copy the current time stamp to the variable for last time stamp, */
    /* it will be used at evaluation of RAM contents when next interrupt occurs */
    rba_IoExtCj135_TiTStmp_st.tiEvalBegin_u32 = tiTimeStamp_cu32;
    /* copy the current engine position time stamp to the variable for last phi time stamp, */
    /* it can be read with Ram Meas function */
    rba_IoExtCj135_TiTStmp_st.phiLastTStmp_u32 = rba_IoExtCj135_phiLastTStmp_u32;

    (void)valUnused_uo; /* Avoid unused variable warning */

} /* end of function rba_IoExtCj135_EvalTStmp */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
