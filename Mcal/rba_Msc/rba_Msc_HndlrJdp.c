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

/*!
 * \rba_comp rba_Msc
 * @{
*/

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "rba_Msc.h"

// file content shall only be compiled if MSC is configured
#ifdef RBA_MSC_CFG_MSC_IS_CONFIGURED

// file content shall only be compiled if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)

#include "rba_Msc_Prv.h"
#include "rba_Msc_Cfg_Prv.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "rba_BswSrv.h"
#include "SchM_rba_Msc.h"

#define  RBA_MSC_START_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \brief Trigger MSC queue handler ISR using an interrupt.
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit.
 ***********************************************************************************************************************
*/
void rba_Msc_Prv_TrigHndlr(uint32 idxHwUnit_u32)
{
    // use UART timeout interrupt to trigger interrupt by SW

    // get base address of UART HW unit
    rba_Reg_LINFLEXD_tst * adrUartHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrUartHwUnit_pst;

    // set the timeout to 1 for an (almost) immediate interrupt
    // -> taken from the LINFlexD spec:
    //    "PTO defines the preset value of timeout counter. A zero-value is forbidden, otherwise the UARTSR[TO]
    //     status bit is immediately set. Refer also to register UARTCTO."
    // -> an immediate interrupt is the desired behavior but according to JDP the statement "zero-value is forbidden"
    //    may not be ignored in all cases
    // -> choose 1 as a timeout, which will trigger the interrupt with a delay of 1 upstream bit time
    // -> typical upstream bit time is 3.84 us (@16.667MHz and upstream divisor 64)
    // -> this delay is considered to be uncritical and may be neglected
    // -> as a pending timeout interrupt (UARTSR.TO = 1) is not cleared and it is very likely that a timeout interrupt
    //    is pending at this point (the timeout counter can not be stopped and therefore will overflow periodically)
    //    the interrupt will become active as soon as it is enabled below -> immediate interrupt
    adrUartHwUnit_pst->UARTPTO = 1;

    // enable timeout interrupt
    adrUartHwUnit_pst->LINIER = rba_Reg_Mask(LINFLEXD, LINIER, LINIER_DBEIE_TOIE);
}

#define  RBA_MSC_STOP_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"

#define  RBA_MSC_START_SEC_CODE_SLOW
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \brief Check if the HW unit is in a state where the handler must be called.
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit.
 ***********************************************************************************************************************
*/
void rba_Msc_Prv_ChkHwUnitSt(uint32 idxHwUnit_u32)
{
    // get shortcut to HW unit structure
    rba_Msc_Prv_xHwUnit_tst * xHwUnit_pst = &rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32];

    // get current handler state
    rba_Msc_Prv_stHndlr_ten stHndlr_en = xHwUnit_pst->stHndlr_ven;

    // get base address of DSPI HW unit
    rba_Reg_DSPI_tst * adrHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrHwUnit_pst;

    // get base address of UART HW unit
    rba_Reg_LINFLEXD_tst * adrUartHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrUartHwUnit_pst;

    // check if a command interrupt occurred
    // -> this indicates that a command without upstream is successfully placed onto the MSC downstream
    if (   ((adrHwUnit_pst->RSER & rba_Reg_Mask(DSPI, RSER, RSER_SPITCF_RE)) != 0uL)
        && ((adrHwUnit_pst->SR & rba_Reg_Mask(DSPI, SR, SR_SPITCF)) != 0uL))
    {
        // if the handler is in an expected state ...
        if (stHndlr_en == rba_Msc_HndlrCmdCmpl_e)
        {
            // ... call the handler
            rba_Msc_Prv_Hndlr(idxHwUnit_u32);
        }
        else
        {
            // stop if debugger is attached
            // -> this is never expected but implemented to ensure it during unit test
            // -> a DET makes no sense since in case of a problem we end up in an endless loop
            RBA_BSWSRV_DEBUG_HALT();
        }
    }

    // check if DMA has completed
    // -> instead of the interrupt flag, the DONE flag is checked because this gives the same information but
    //    it is easier to evaluate
    else if (   (xHwUnit_pst->stDmaVld_b)
             && ((  eDMA_PTR(xHwUnit_pst->idxDmaUnit_u8)->TCD[xHwUnit_pst->idxDmaCh_u8].CSR
                  & rba_Reg_Mask(DMA, TCD_CSR, TCDx_CSR_DONE)) != 0uL))
    {
        // if the handler is in an expected state ...
        if (stHndlr_en == rba_Msc_HndlrEvalUs_e)
        {
            // ... call the handler
            rba_Msc_Prv_Hndlr(idxHwUnit_u32);
        }
        else
        {
            // stop if debugger is attached
            // -> this is never expected but implemented to ensure it during unit test
            // -> a DET makes no sense since in case of a problem we end up in an endless loop
            RBA_BSWSRV_DEBUG_HALT();
        }
    }

    // check if a timeout occurred
    // -> a timeout can occur to start the handler (SW triggered), in case of a real timeout or to complete stop bits
    // -> since the timeout counter is always running and recurring overflowing which triggers the timeout flag
    //    it is also necessary to check if the timeout interrupt is enabled
    else if (   ((adrUartHwUnit_pst->LINIER & rba_Reg_Mask(LINFLEXD, LINIER, LINIER_DBEIE_TOIE)) != 0uL)
             && ((adrUartHwUnit_pst->UARTSR & rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_TO)) != 0uL))
    {
        // if the handler is in an expected state ...
        if (   (stHndlr_en == rba_Msc_HndlrCmdCmpl_e)
            || (stHndlr_en == rba_Msc_HndlrEvalUs_e)
            || (stHndlr_en == rba_Msc_HndlrChkQue_e))
        {
            // ... call the handler
            rba_Msc_Prv_Hndlr(idxHwUnit_u32);
        }
        else
        {
            // stop if debugger is attached
            // -> this is never expected but implemented to ensure it during unit test
            // -> a DET makes no sense since in case of a problem we end up in an endless loop
            RBA_BSWSRV_DEBUG_HALT();
        }
    }

    else
    {
        // nothing to do because HW is not ready yet
    }
}

#define  RBA_MSC_STOP_SEC_CODE_SLOW
#include "rba_Msc_Cfg_MemMap.h"

#define  RBA_MSC_START_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \brief MSC queue handler ISR.
 *
 * The MSC queue handler manages the transmission of the command frames in the queue, the reception and the storage
 * of the upstream frames in the upstream buffer and detects upstream timeouts. A state machine is used to determine
 * the next action on each activation of the ISR.
 * This interface is called by HW unit specific ISR wrappers.
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit.
 ***********************************************************************************************************************
*/
void rba_Msc_Prv_Hndlr(uint32 idxHwUnit_u32)
{
    boolean stDirectTran_b;

    // get base address of DSPI HW unit
    rba_Reg_DSPI_tst * adrHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrHwUnit_pst;

    // check if HW unit is active in this PB variant
    if (adrHwUnit_pst != NULL_PTR)
    {
        // get base address of UART HW unit
        rba_Reg_LINFLEXD_tst * adrUartHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrUartHwUnit_pst;

        // disable timeout interrupt
        // -> other interrupts are not used so it is safe to clear the whole register
        adrUartHwUnit_pst->LINIER = 0;

        // disable DSPI command frame interrupt
        // -> other interrupts are not used so it is safe to clear the whole register
        adrHwUnit_pst->RSER = 0;

        // loop for state machine
        // -> exit by setting stDirectTran_b = FALSE
        do
        {
            // set typical direct transition condition
            // -> in most cases the loop shall be processed just once
            stDirectTran_b = FALSE;

            switch (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven)
            {
                // -----------------------------------------------------------------------------------------------------
                case rba_Msc_HndlrIdle_e:
                {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
                    // report DET error as the MSC queue handler shall never be called when in state rba_Msc_HndlrIdle_e
                    (void)Det_ReportError(RBA_MSC_MODULE_ID,
                                          RBA_MSC_INSTANCE_ID,
                                          RBA_MSC_SERVICE_ID_PRV_HNDLR,
                                          RBA_MSC_E_HNDLR_IS_IDLE);
#endif
                }
                break;

                // -----------------------------------------------------------------------------------------------------
                case rba_Msc_HndlrChkQue_e:
                {
                    rba_Msc_idxCmd_tuo idxCmd_uo;

                    // get next command to be processed
                    // -> side effect: in case no command is found stHndlr_ven is set to rba_Msc_HndlrIdle_e
                    // -> this must be done under lock hence a lock is present in the GetNxtCmd API
                    idxCmd_uo = rba_Msc_Prv_GetNxtCmd(idxHwUnit_u32);

                    // check if a command has been found
                    if (idxCmd_uo < RBA_MSC_CFG_NR_CMD_MAX)
                    {
                        // a command was found to be transmitted

                        // get the command specific device configuration
                        uint32                          idxDev_u32   = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].idxDev_u8;
                        const rba_Msc_Prv_xDevCfg_tst * xDevCfg_pcst = &rba_Msc_Prv_xDevCfg_pcst[idxDev_u32];

                        // get the configuration part of push register
                        uint32 xCmdAppend_u32 = xDevCfg_pcst->regPushr_u32;

                        // set the clock and transfer attribute register to the device specific value
                        // -> command frame length might differ which requires a device specific reprogramming
                        // -> at this point *no* SPI transmission is going on
                        // -> as CTAR7 is used by SPI only, it is save to re-program it here
                        // -> in a previous version of this code the HALT bit in MCR was set before re-programming CTAR7
                        //    -> this caused unintended gaps on the CS and even short disables of the continuous clock
                        //    -> in case these gaps are longer than the MSC data frame monitoring time of the device
                        //       (60us to 135us for CJ950) the power stages of the device are disabled
                        adrHwUnit_pst->CTAR[7u] = xDevCfg_pcst->regCtar_u32;

                        if (rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8 == 0u)
                        {
                            // command without upstream

                            // set next state to complete the command
                            // -> this must be set before writing to PUSHR as transmitting a command will trigger
                            //    an interrupt and the queue handler state must be in the correct state when that
                            //    interrupt is handled
                            // -> use sync write to ensure that the state is really written to RAM
                            //    before the command is sent
                            rba_Msc_SyncWriteStHndlr(&rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven,
                                                     rba_Msc_HndlrCmdCmpl_e);

                            // clear a pending command frame interrupt
                            adrHwUnit_pst->SR = rba_Reg_Mask(DSPI, SR, SR_SPITCF);

                            // enable command frame interrupt
                            adrHwUnit_pst->RSER = rba_Reg_Mask(DSPI, RSER, RSER_SPITCF_RE);

                            // send command frame by writing command value to DSPIx.PUSHR
                            adrHwUnit_pst->PUSHR = xCmdAppend_u32 | rba_Msc_Prv_xCmd_ast[idxCmd_uo].xCmdVal_uo;
                        }
                        else
                        {
                            // command with upstream

                            boolean stUsPnd_b;

                            // get number of upstream frames
                            uint32 nrUsFrmRmn_u32 = rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8;

                            // check if an upstream frame has been received (but not processed!)
                            // -> Rx FIFO is not empty
                            stUsPnd_b = FALSE;
                            while ((adrUartHwUnit_pst->UARTSR & rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_RFNE)) != 0uL)
                            {
                                // it is necessary to clear the Rx FIFO now to be able to receive new upstream frames

                                // depending on the frame type (with or without address) read the FIFO to void
                                // -> get used FIFO width from UARTCR register (WL1: 0 = 8 bit, 1 = 16 bit)
                                // -> check of register is necessary to ensure that width of the last transfer is used
                                if ((adrUartHwUnit_pst->UARTCR & rba_Reg_Mask(LINFLEXD, UARTCR, UARTCR_WL1)) == 0uL)
                                {
                                    // force a 8 bit access to BDRM register (requires address offset of 3)
                                    // -> it must be ensured that a 8bit read to the lower byte address of BDRM is done
                                    //    otherwise we will get a trap
                                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                                       Cast is necessary to enforce 8bit read of the lower byte address of BDRM. */
                                    volatile uint8 * adrBdrm_pvu8 = (uint8*)((uint32)&adrUartHwUnit_pst->BDRM + 3uL);

                                    (void)*adrBdrm_pvu8;
                                }
                                else
                                {
                                    // force a 16 bit access to BDRM register (requires address offset of 2)
                                    // -> it must be ensured that a 16bit read to the lower halfword address of BDRM
                                    //    is done otherwise we will get a trap
                                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                                       Cast is necessary to enforce 16bit read of the lower halfword address of BDRM. */
                                    volatile uint16 * adrBdrm_pvu16 = (uint16*)((uint32)&adrUartHwUnit_pst->BDRM + 2uL);

                                    (void)*adrBdrm_pvu16;
                                }

                                // set flag to indicate that there was at least one upstream frame pending in the FIFO
                                stUsPnd_b = TRUE;
                            }

                            // check if a pending upstream frame was there
                            if (stUsPnd_b != FALSE)
                            {
                                // pending upstream frame was found, where no data should be available at this stage

                                // reset DMA Rx state machine of the LINFlex module
                                adrUartHwUnit_pst->DMARXE = 0uL;

                                // set upstream pending error flag
                                rba_Msc_Prv_xCmd_ast[idxCmd_uo].xErr_u8 |= (uint8)(1uL << RBA_MSC_ST_ERR_US_PND_BP);

                                // update monitoring variables
#if (RBA_MSC_CFG_MON_LVL > 1u)
                                // update command specific monitoring
                                rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctErrUsPnd_u16++;
#endif
#if (RBA_MSC_CFG_MON_LVL > 0u)
                                // update HW unit specific monitoring
                                rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].idxCmdLstErr_uo = idxCmd_uo;
                                rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].ctErrUsPnd_u16++;
#endif
                            }

                            // prepare upstream reception

                            // configure LINFelx module for upstream reception
                            // -> upstream divisor and upstream frame type may be device specific

                            // change LINFlex to init mode to allow programming of UARTCR register
                            adrUartHwUnit_pst->LINCR1 = rba_Reg_Mask(LINFLEXD, LINCR1, LINCR1_INIT);

                            // set upstream baud rate
#if (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3)
                            // workaround for erratum e4259
                            // "LINFlexD: Programming of LINIBRR and LINFBRR may not succeed during first attempt"
                            // -> erratum only valid for JDP device 3 cut 1
                            // -> keep writing the registers until they have the correct content
                            while (   (adrUartHwUnit_pst->LINIBRR != xDevCfg_pcst->regLinibrr_u32)
                                   || (adrUartHwUnit_pst->LINFBRR != xDevCfg_pcst->regLinfbrr_u8))
#endif
                            {
                                // set upstream baud rate
                                adrUartHwUnit_pst->LINIBRR = xDevCfg_pcst->regLinibrr_u32;
                                adrUartHwUnit_pst->LINFBRR = xDevCfg_pcst->regLinfbrr_u8;
                            }

                            // write the device specific value to the UARTCR register
                            adrUartHwUnit_pst->UARTCR = xDevCfg_pcst->regUartcr_u32;

                            // switch LINFlex module from initialization to normal mode
                            adrUartHwUnit_pst->LINCR1 = 0;

                            // clear parity error and framing error to be clean for the forthcoming reception
                            adrUartHwUnit_pst->UARTSR = ( rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_PE)
                                                        | rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_FEF));

                            // check if DMA module and channel are valid
                            if (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stDmaVld_b != FALSE)
                            {
                                // configure DMA channel for upstream reception

                                uint32 idxDmaUnit_u32 = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaUnit_u8;
                                uint32 idxDmaCh_u32   = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaCh_u8;

                                // depending on the frame type (with or without address) set source and destination
                                if ((xDevCfg_pcst->regUartcr_u32 & rba_Reg_Mask(LINFLEXD, UARTCR, UARTCR_WL1)) == 0uL)
                                {
                                    // upstream frames without address used

                                    // set destination address to upstream buffer address
                                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                                       The pointer is assigned to a register of type uint32 -> cast is required. */
                                    eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].DADDR
                                        = (uint32)rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xUsBuf_pu8;

                                    // set source address to BDRM register address
                                    // -> BDRM register address offset is 3 for 8 bit access
                                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                                       Cast is necessary to enforce 8bit read of the lower byte address of BDRM. */
                                    eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].SADDR
                                        = ((uint32)&adrUartHwUnit_pst->BDRM + 3uL);

                                    // set device specific attributes: source and destination sizes
                                    eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].ATTR
                                        = (uint16)
                                          ( (0uL << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)    // source size is 8 bit
                                          | (0uL << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS)    // destination size is 8 bit
                                          | (0uL << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)     // no circular buffer (source)
                                          | (0uL << RBA_REG_DMA_TCDx_ATTR_DMOD_POS));   // no circular buffer (dest.)

                                    // increment destination address by 1 byte
                                    eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].DOFF = 1u;

                                    // minor loop is 1 byte
                                    eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].NBYTES_MLX = 1uL;
                                }
                                else
                                {
                                    // upstream frames with address used

                                    // set destination address to address of interim upstream buffer
                                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                                       The pointer is assigned to a register of type uint32 -> cast is required. */
                                    eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].DADDR
                                        = (uint32)&rba_Msc_Prv_xDmaUsBuf_au16[idxHwUnit_u32][0u];

                                    // set source address to BDRM register address
                                    // -> BDRM register address offset is 2 for 16 bit access
                                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                                       Cast is necessary to enforce 16bit read of the lower halfword address of BDRM. */
                                    eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].SADDR
                                        = ((uint32)&adrUartHwUnit_pst->BDRM + 2uL);

                                    // set device specific attributes: source and destination sizes
                                    eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].ATTR
                                        = (uint16)
                                          ( (1uL << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)    // source size is 16 bit
                                          | (1uL << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS)    // destination size is 16 bit
                                          | (0uL << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)     // no circular buffer (source)
                                          | (0uL << RBA_REG_DMA_TCDx_ATTR_DMOD_POS));   // no circular buffer (dest.)

                                    // increment destination address by 2 bytes
                                    eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].DOFF = 2u;

                                    // minor loop is 2 bytes
                                    eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].NBYTES_MLX = 2uL;
                                }

                                // set number of upstream frames in the DMA
                                eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].CITER_ELINKX
                                    = (uint16)( (0uL << RBA_REG_DMA_TCDx_CITER_ELINKNO_ELINK_POS)
                                              | (nrUsFrmRmn_u32 << RBA_REG_DMA_TCDx_CITER_ELINKNO_CITER_POS));

                                eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].BITER_ELINKX
                                    = (uint16)( (0uL << RBA_REG_DMA_TCDx_BITER_ELINKNO_ELINK_POS)
                                              | (nrUsFrmRmn_u32 << RBA_REG_DMA_TCDx_BITER_ELINKNO_BITER_POS));

                                // set control register to clear HW request after major loop and trigger interrupt
                                eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].CSR
                                    = (uint16)
                                      ( (0uL << RBA_REG_DMA_TCDx_CSR_BWC_POS)           // do not stall
                                      | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS)   // not used
                                      | (0uL << RBA_REG_DMA_TCDx_CSR_DONE_POS)          // clear DONE flag
                                      | (0uL << RBA_REG_DMA_TCDx_CSR_ACTIVE_POS)        // HW bit, not set by SW
                                      | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS)    // no channel to channel linking
                                      | (0uL << RBA_REG_DMA_TCDx_CSR_ESG_POS)           // no scatter/gatter processing
                                      | (1uL << RBA_REG_DMA_TCDx_CSR_DREQ_POS)          // disable HW request
                                      | (0uL << RBA_REG_DMA_TCDx_CSR_INTHALF_POS)       // no half-point interrupt
                                      | (1uL << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS)      // end-of-major-loop interrupt
                                      | (0uL << RBA_REG_DMA_TCDx_CSR_START_POS));       // no initial SW service request

                                // enable DMA Rx state machine of the LINFlex module and establish connection to DMA
                                adrUartHwUnit_pst->DMARXE = 1uL;

                                // enable DMA request (SR1) on upstream received
                                eDMA_PTR(idxDmaUnit_u32)->SERQ = (uint8)idxDmaCh_u32;
                            }
                            // there is intentionally no else branch to deal with invalid DMA configuration
                            // -> in case DMA is not configured a timeout will occur which is a valid scenario
                            //    and indicates that something goes wrong
                            // -> DET error has been reported during initialization in case of invalid DMA configuration

                            // enter lock
                            // -> setting up the two interrupt sources (command with upstream and timeout) as well
                            //    as setting the queue handler state must not be interrupted
                            // -> this is especially important as this function is not just called from the ISR but
                            //    also from rba_Msc_Transmit()
                            // -> when called form rba_Msc_Transmit() this function will run at low priority and
                            //    rba_Msc_Prv_Hndlr() could interrupt itself
                            SchM_Enter_rba_Msc_Driver();

                            // set next state to evaluate upstream data
                            // -> use sync write to ensure that the state is really written to RAM
                            //    before the command is sent
                            rba_Msc_SyncWriteStHndlr(&rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven,
                                                     rba_Msc_HndlrEvalUs_e);

                            // send command frame by writing command value to PUSHR
                            // -> this will trigger a DMA interrupt when all upstream frames are received
                            adrHwUnit_pst->PUSHR = (xCmdAppend_u32 | rba_Msc_Prv_xCmd_ast[idxCmd_uo].xCmdVal_uo);

                            // set the timeout for the configured frames
                            // -> for safety an additional upstream frame is considered in the timeout
                            adrUartHwUnit_pst->UARTPTO = (nrUsFrmRmn_u32 + 1uL) * xDevCfg_pcst->nrUsFrmBits_u8;

                            // dummy read the timeout counter to ensure that the TO flag is cleared below
                            // -> this problem has been found and reported to JDP (will be fixed with cut 2)
                            (void)adrUartHwUnit_pst->UARTCTO;

                            // clear pending timeout flag
                            adrUartHwUnit_pst->UARTSR = rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_TO);

                            // enable timeout interrupt
                            adrUartHwUnit_pst->LINIER = rba_Reg_Mask(LINFLEXD, LINIER, LINIER_DBEIE_TOIE);

                            // exit lock
                            SchM_Exit_rba_Msc_Driver();
                        }

#if (RBA_MSC_CFG_MON_LVL > 1u)
                        // update command counter in command specific monitoring
                        rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctCmd_u16++;
#endif
                    }
                }
                break;

                // -----------------------------------------------------------------------------------------------------
                case rba_Msc_HndlrEvalUs_e:
                {
                    // upstream complete interrupt (triggered by DMA) or timeout interrupt

                    // get index of current command and error state
                    rba_Msc_idxCmd_tuo idxCmd_uo   = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxCmd_uo;
                    uint32             xErr_u32    = rba_Msc_Prv_xCmd_ast[idxCmd_uo].xErr_u8;
                    boolean            stTimeout_b = FALSE;

                    // check if DMA module and channel are valid
                    if (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stDmaVld_b != FALSE)
                    {
                        // configure DMA channel for upstream reception

                        uint32 idxDmaUnit_u32 = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaUnit_u8;
                        uint32 idxDmaCh_u32   = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaCh_u8;

                        // check if DONE flag is set
                        // -> this indicates that the DMA transfer of the upstream reception is finished
                        if ((  eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].CSR
                             & rba_Reg_Mask(DMA, TCD_CSR, TCDx_CSR_DONE)) == 0uL)
                        {
                            // DMA not yet done -> timeout
                            stTimeout_b = TRUE;
                        }
                        else
                        {
                            // clear DONE
                            // -> clearing of the whole CSR register is fine as it will be programmed with
                            //    the next transmission
                            eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].CSR = 0u;
                        }
                    }
                    else
                    {
                        // DMA is not configured
                        // -> this is equivalent to a timeout
                        // -> actually in this case this state can only be reached via timeout interrupt
                        stTimeout_b = TRUE;
                    }

                    if (!stTimeout_b)
                    {
                        // no timeout
                        // -> evaluate upstream buffer

                        uint32 idxDev_u32 = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].idxDev_u8;

                        // check valid flag like it is done for IFX is not possible for JDP
                        // -> for JDP if upstream frames are missing a timeout error is set

                        // in case interim DMA buffer is used copy the data to the upstream buffer
                        // -> the interim DMA buffer is used in case upstream frames with address are used
                        if (( rba_Msc_Prv_xDevCfg_pcst[idxDev_u32].regUartcr_u32
                            & rba_Reg_Mask(LINFLEXD, UARTCR, UARTCR_WL1)) != 0uL)
                        {
                            // get pointers to interim DMA upstream buffer and common upstream buffer
                            uint16 * xDmaUsBuf_pu16 = &rba_Msc_Prv_xDmaUsBuf_au16[idxHwUnit_u32][0u];
                            uint8 *  xUsBuf_pu8     = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xUsBuf_pu8;
                            uint32   idxUsBuf_u32;

                            // loop over all upstream frames received
                            for (idxUsBuf_u32 = 0uL;
                                 idxUsBuf_u32 < rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8;
                                 idxUsBuf_u32++)
                            {
                                // copy data to command specific upstream buffer
                                // -> shift right by 4 to get rid of address field which is located in the lower 4 bits
                                xUsBuf_pu8[idxUsBuf_u32] = (uint8)(xDmaUsBuf_pu16[idxUsBuf_u32] >> 4uL);
                            }
                        }

                        // check for parity error and framing error
                        if ((adrUartHwUnit_pst->UARTSR & ( rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_PE)
                                                         | rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_FEF))) != 0uL)
                        {
                            // error occurred, set parity error flag
                            // -> framing error is reported together with parity error to be consistent to IFX
                            xErr_u32 |= (1uL << RBA_MSC_ST_ERR_PAR_BP);

                            // clear parity error and framing error
                            adrUartHwUnit_pst->UARTSR = ( rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_PE)
                                                        | rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_FEF));

                            // update monitoring variables
#if (RBA_MSC_CFG_MON_LVL > 1u)
                            // update command specific monitoring
                            rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctErrPar_u16++;
#endif
#if (RBA_MSC_CFG_MON_LVL > 0u)
                            // update HW unit specific monitoring
                            rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].idxCmdLstErr_uo = idxCmd_uo;
                            rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].ctErrPar_u16++;
#endif
                        }

                        // set next state to complete the command
                        // -> transition to next state via timeout interrupt (wait for the final upstream stop bits)
                        // -> use sync write to ensure that the state is really written to RAM
                        //    before the timeout to complete stop bits is started
                        rba_Msc_SyncWriteStHndlr(&rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven,
                                                 rba_Msc_HndlrCmdCmpl_e);

                        // prepare complete stop bits using timeout interrupt
                        // -> one tick of the timer is one bit time
                        // -> choose 3 for 3 stop bits
                        // -> this was required for JDP device 4 cut 1
                        // -> it is still required for JDP device 3 cut2, JDP device 4 cut2 and ST device 3+ cut1
                        //    because in there the number of stop bits is set to 1 to overcome LINFlex erratum e8731
                        // -> be careful when removing this additional SW wait for the final stop bits!
                        adrUartHwUnit_pst->UARTPTO = 3uL;

                        // dummy read the timeout counter to ensure that the TO flag is cleared below
                        // -> this problem has been found and reported to JDP (will be fixed with cut 2)
                        (void)adrUartHwUnit_pst->UARTCTO;

                        // clear pending timeout flag
                        adrUartHwUnit_pst->UARTSR = rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_TO);

                        // enable timeout interrupt
                        adrUartHwUnit_pst->LINIER = rba_Reg_Mask(LINFLEXD, LINIER, LINIER_DBEIE_TOIE);
                    }
                    else
                    {
                        // oops, there was a timeout
                        // -> disable DMA including its interrupt and clear pending interrupts

                        // check if DMA module and channel are valid
                        if (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stDmaVld_b != FALSE)
                        {
                            uint32 idxDmaUnit_u32 = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaUnit_u8;
                            uint32 idxDmaCh_u32   = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaCh_u8;

                            // disable DMA HW request on upstream received
                            eDMA_PTR(idxDmaUnit_u32)->CERQ = (uint8)idxDmaCh_u32;

                            // disable interrupts
                            // -> a possibly pending interrupt is cleared at the end of this switch-case
                            while (eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].CSR != 0u)
                            {
                                eDMA_PTR(idxDmaUnit_u32)->TCD[idxDmaCh_u32].CSR = 0u;
                            }
                        }

                        // reset DMA Rx state machine of the LINFlex module
                        adrUartHwUnit_pst->DMARXE = 0uL;

                        // set timeout flag
                        xErr_u32 |= (1uL << RBA_MSC_ST_ERR_TOUT_BP);

                        // update monitoring variables
#if (RBA_MSC_CFG_MON_LVL > 1u)
                        // update command specific monitoring
                        rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctErrTout_u16++;
#endif
#if (RBA_MSC_CFG_MON_LVL > 0u)
                        // update HW unit specific monitoring
                        rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].idxCmdLstErr_uo = idxCmd_uo;
                        rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].ctErrTout_u16++;
#endif

                        // set next state to complete the command with direct transition
                        // -> use sync write to ensure that the state is really written to RAM
                        // -> should not be necessary for direct transition but is done to be on the safe side
                        rba_Msc_SyncWriteStHndlr(&rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven,
                                                 rba_Msc_HndlrCmdCmpl_e);
                        stDirectTran_b = TRUE;
                    }

                    // acknowledge DMA interrupt if DMA module and channel are valid
                    // -> do not move to the top of this function as this will also clear a possible
                    //    late DMA interrupt in case of timeout
                    if (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stDmaVld_b != FALSE)
                    {
                        uint32 idxDmaUnit_u32 = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaUnit_u8;

                        eDMA_PTR(idxDmaUnit_u32)->CINT = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaCh_u8;
                    }

                    // write back error flags
                    rba_Msc_Prv_xCmd_ast[idxCmd_uo].xErr_u8 = (uint8)xErr_u32;
                }
                break;

                // -----------------------------------------------------------------------------------------------------
                case rba_Msc_HndlrCmdCmpl_e:
                {
                    // get index of current command
                    rba_Msc_idxCmd_tuo idxCmd_uo = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxCmd_uo;

                    // remove command from queue
                    rba_Msc_Prv_RemoveCmd(idxHwUnit_u32, idxCmd_uo);

                    if ((rba_Msc_Prv_xCmd_ast[idxCmd_uo].xErr_u8 & RBA_MSC_ST_ERR_MASK) == 0u)
                    {
                        // no error relevant for current command -> status is OK
                        rba_Msc_Prv_xCmd_ast[idxCmd_uo].stCmd_en = rba_Msc_CmdOk_e;
                    }
                    else
                    {
                        // there are errors relevant for current command -> status is failed
                        rba_Msc_Prv_xCmd_ast[idxCmd_uo].stCmd_en = rba_Msc_CmdFailed_e;
                    }

#ifdef RBA_MSC_CFG_MON_MAX_CMD_LTCY
                    {
                        uint32 tiLtcy_u32;
                        uint32 idxPrio_u32;

                        // calculate latency for current command
                        tiLtcy_u32 = Mcu_Rb_GetSysTicks() - rba_Msc_Prv_xCmd_ast[idxCmd_uo].tiEntry_u32;

                        // get command prio
                        idxPrio_u32 = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].idxPrio_u8;

                        // find maximum latency
                        if (rba_Msc_Prv_xMonCmdLtcy_aast[idxHwUnit_u32][idxPrio_u32].tiMaxLtcy_u32 < tiLtcy_u32)
                        {
                            // store new maximum latency along with the command index causing it
                            rba_Msc_Prv_xMonCmdLtcy_aast[idxHwUnit_u32][idxPrio_u32].tiMaxLtcy_u32 = tiLtcy_u32;
                            rba_Msc_Prv_xMonCmdLtcy_aast[idxHwUnit_u32][idxPrio_u32].idxCmd_uo     = idxCmd_uo;

                            // calculate new maximum latency in microseconds
                            rba_Msc_Prv_xMonCmdLtcy_aast[idxHwUnit_u32][idxPrio_u32].tiMaxLtcyUs_u16
                                = (uint16)MCU_RB_TICKS_TO_US(tiLtcy_u32);
                        }
                    }
#endif
                    // call notification if present
                    if (rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xCmdEndNotif_pfct != NULL_PTR)
                    {
                        (*rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xCmdEndNotif_pfct)();
                    }

                    // set next state to check queue with direct transition
                    // -> use sync write to ensure that the state is really written to RAM
                    // -> should not be necessary for direct transition but is done to be on the safe side
                    rba_Msc_SyncWriteStHndlr(&rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven,
                                             rba_Msc_HndlrChkQue_e);
                    stDirectTran_b = TRUE;
                }
                break;

                // -----------------------------------------------------------------------------------------------------
                default:
                {
                    // this also includes state rba_Msc_HndlrOff_e which signals that the HW unit is not configured

#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
                    // report DET error as the MSC queue handler state is invalid
                    (void)Det_ReportError(RBA_MSC_MODULE_ID,
                                          RBA_MSC_INSTANCE_ID,
                                          RBA_MSC_SERVICE_ID_PRV_HNDLR,
                                          RBA_MSC_E_HNDLR_INVALID_STATE);
#endif
                }
                break;
            }

        } while (stDirectTran_b != FALSE);
    }
    else
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        // report DET error as the MSC queue handler is called with an invalid HW unit index
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_PRV_HNDLR,
                              RBA_MSC_E_HNDLR_INVALID_CFG);
#endif
        // stop if debugger is attached
        RBA_BSWSRV_DEBUG_HALT();
    }
}

#define  RBA_MSC_STOP_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"

// #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#endif

// #if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
#endif

// #ifdef RBA_MSC_CFG_MSC_IS_CONFIGURED
#endif

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
