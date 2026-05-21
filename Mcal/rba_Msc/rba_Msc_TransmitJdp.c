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

#include "rba_Msc_Prv.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#define  RBA_MSC_START_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent part of MSC command transmission in polling mode.
 *
 * This interface is called from rba_Msc_Transmit().
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit to be initialized.
 * \param[in]   idxHwUnit_u32   Index of the hardware unit to be initialized.
 ***********************************************************************************************************************
*/
void rba_Msc_Prv_HwDpdtTransmit(uint32 idxHwUnit_u32, rba_Msc_idxCmd_tuo idxCmd_uo)
{
    uint32                          idxDev_u32    = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].idxDev_u8;
    uint32                          xErr_u32      = 0uL;
    const rba_Msc_Prv_xDevCfg_tst * xDevCfg_pcst  = &rba_Msc_Prv_xDevCfg_pcst[idxDev_u32];

    // get the configuration part of push register
    uint32 xCmdCfg_u32 = xDevCfg_pcst->regPushr_u32;

    // get base address of HW unit
    rba_Reg_DSPI_tst * adrDspiHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrHwUnit_pst;

    // set the clock and transfer attribute register to the device specific value
    // -> command frame length might differ which requires a device specific reprogramming
    // -> at this point *no* SPI transmission is going on
    // -> as CTAR7 is used by SPI only, it is save to re-program it here
    // -> in a previous version of this code the HALT bit in MCR was set before re-programming CTAR7
    //    -> this caused unintended gaps on the CS and even short disables of the continuous clock
    //    -> in case these gaps are longer than the MSC data frame monitoring time of the device
    //       (60us to 135us for CJ950) the power stages of the device are disabled
    adrDspiHwUnit_pst->CTAR[7u] = xDevCfg_pcst->regCtar_u32;

    // check for upstream frames
    if (rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8 == 0u)
    {
        // no upstream frames expected, just transmit the command

        // clear SPITCF flag to be able to wait for completion of the command below
        // -> it is cleared before the transmission and not after completion of the transmission because it might
        //    be set by transmissions in BootCtrl, or transmissions of commands with upstream frames which do not
        //    deal with this flag
        adrDspiHwUnit_pst->SR = rba_Reg_Mask(DSPI, SR, SR_SPITCF);

        // initiate transmission by writing command from command table along with configuration to PUSHR (FIFO entry)
        adrDspiHwUnit_pst->PUSHR = xCmdCfg_u32 | rba_Msc_Prv_xCmd_ast[idxCmd_uo].xCmdVal_uo;

#if (RBA_MSC_CFG_MON_LVL > 1u)
        // update command counter in command specific monitoring
        rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctCmd_u16++;
#endif

        // wait for the command to be send on the bus
        // -> done to ensure that no command transmission is going on, when this API is immediately called again
        // -> for commands with upstream this is not necessary because the wait for upstream frames will ensure that
        //    the command is completed on the bus
        while ((adrDspiHwUnit_pst->SR & rba_Reg_Mask(DSPI, SR, SR_SPITCF)) == 0uL)
        {
            // waist some time to prevent continuous polling of the status register
            // -> continuous polling of the status register would cause heavy internal bus load
            //    and therefore also affect the other CPUs in a multi core system as well as the DMA
            Mcu_Rb_WaitNop(16u);
        }
    }
    else
    {
        // upstream frames expected

        uint32                 nrUsFrmRmn_u32;      // number of remaining upstream frames
        boolean                stUsPnd_b;           // state indicating if a pending US byte was found
        uint8 *                xUsBuf_pu8;          // pointer to upstream buffer
        rba_Reg_LINFLEXD_tst * adrUartHwUnit_pst;   // UART module base address

        // get the module base address
        adrUartHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrUartHwUnit_pst;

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
                // upstream frames without address used in previous transmission
                // -> force a 8 bit access to BDRM register
                /* MR12 RULE 11.4, 11.6 VIOLATION:
                   Cast is necessary to enforce 8bit read to the lower byte address of BDRM. */
                volatile uint8 * adrBdrm_pu8 = (uint8*)((uint32)&adrUartHwUnit_pst->BDRM + 3uL);

                (void)*adrBdrm_pu8;
            }
            else
            {
                // upstream frames with address used in previous transmission
                // -> force a 16 bit access to BDRM register
                /* MR12 RULE 11.4, 11.6 VIOLATION:
                   Cast is necessary to enforce 16bit read to the lower halfword address of BDRM. */
                volatile uint16 * adrBdrm_pu16 = (uint16*)((uint32)&adrUartHwUnit_pst->BDRM + 2uL);

                (void)*adrBdrm_pu16;
            }

            stUsPnd_b = TRUE;
        }

        // check if a pending upstream frame was there
        if (stUsPnd_b != FALSE)
        {
            // pending upstream frame was found, where no data should be available at this stage
            // -> set upstream pending error flag
            xErr_u32 |= (1uL << RBA_MSC_ST_ERR_US_PND_BP);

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

        // configure LINFelx module for upstream reception
        // -> upstream divisor and upstream frame type may be device specific

        // change LINFlex to init mode for setting the bit fields of UARTCR register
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
        adrUartHwUnit_pst->LINCR1 = 0uL;

        // clear parity error and framing error to be clean for the forthcoming reception
        adrUartHwUnit_pst->UARTSR = ( rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_PE)
                                    | rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_FEF));

        // initiate transmission by writing command from command table along with configuration to PUSHR (FIFO entry)
        adrDspiHwUnit_pst->PUSHR = xCmdCfg_u32 | rba_Msc_Prv_xCmd_ast[idxCmd_uo].xCmdVal_uo;

#if (RBA_MSC_CFG_MON_LVL > 1u)
        // update command counter in command specific monitoring
        rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctCmd_u16++;
#endif

        // receive upstream frames

        // get number of upstream frames
        nrUsFrmRmn_u32 = rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8;

        // get pointer to upstream buffer
        xUsBuf_pu8 = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xUsBuf_pu8;

        // set the timeout for 1 frame
        // -> for safety add 7 bit times to the timeout (chosen, approx. half an upstream frame)
        adrUartHwUnit_pst->UARTPTO = (uint32)(xDevCfg_pcst->nrUsFrmBits_u8 + 7uL);

        // dummy read the timeout counter to ensure that the TO flag is cleared below
        // -> this problem has been found and reported to JDP (will be fixed with cut 2)
        (void)adrUartHwUnit_pst->UARTCTO;

        // clear pending timeout flag
        adrUartHwUnit_pst->UARTSR = rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_TO);

        // loop until all upstream frames are received and no upstream timeout occurred
        while (   (nrUsFrmRmn_u32 > 0uL)
               && ((adrUartHwUnit_pst->UARTSR & rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_TO)) == 0uL))
        {
            // waist some time to prevent continuous polling of the status register
            // -> continuous polling of the status register would cause heavy internal bus load
            //    and therefore also affect the other CPUs in a multi core system as well as the DMA
            Mcu_Rb_WaitNop(16uL);

            // check if upstream frame has been received
            if ((adrUartHwUnit_pst->UARTSR & rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_RFNE)) != 0uL)
            {
                // restart the timeout for 1 frame
                // -> for safety add 7 bit times to the timeout (chosen, approx. half an upstream frame)
                // -> since timeout did not yet occur it is not necessary to clear a pending timeout flag
                adrUartHwUnit_pst->UARTPTO = (uint32)(xDevCfg_pcst->nrUsFrmBits_u8 + 7uL);

                // depending on the frame type (with or without address) read the FIFO and
                // copy the received data to the upstream buffer
                if ((xDevCfg_pcst->regUartcr_u32 & rba_Reg_Mask(LINFLEXD, UARTCR, UARTCR_WL1)) == 0uL)
                {
                    // upstream frames without address used
                    // -> force a 8 bit access to BDRM register
                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                       Cast is necessary to enforce 8bit read to the lower byte address of BDRM. */
                    *xUsBuf_pu8 = *((uint8 *)((uint32)&adrUartHwUnit_pst->BDRM + 3uL));
                }
                else
                {
                    // upstream frames with address used
                    // -> force a 16 bit access to BDRM register
                    // -> the address is not required and therefore shifted out of the received word
                    //    to get the plain data of the upstream frame
                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                       Cast is necessary to enforce 16bit read to the lower halfword address of BDRM. */
                    *xUsBuf_pu8 = (uint8)(*((uint16 *)((uint32)&adrUartHwUnit_pst->BDRM + 2uL)) >> 4uL);
                }
                xUsBuf_pu8++;

                // decrement remaining upstream frame counter
                nrUsFrmRmn_u32--;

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
            }
        }

        if (nrUsFrmRmn_u32 > 0uL)
        {
            // set "upstream timeout error" flag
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
        }

        // prepare complete stop bits using timeout interrupt
        // -> this was required for JDP device 4 cut 1
        // -> it is still required for JDP device 3 cut2, JDP device 4 cut2 and ST device 3+ cut1 because in those
        //    devices the number of stop bits is set to 1 to overcome LINFlex erratum e8731
        // -> be careful when removing this additional SW wait for the final stop bits!
        adrUartHwUnit_pst->UARTPTO = 3uL;

        // dummy read the timeout counter to ensure that the TO flag is cleared below
        // -> this problem has been found and reported to JDP (will be fixed with cut 2)
        (void)adrUartHwUnit_pst->UARTCTO;

        // clear pending timeout flag
        adrUartHwUnit_pst->UARTSR = rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_TO);

        // wait until stop bits are received
        while ((adrUartHwUnit_pst->UARTSR & rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_TO)) == 0uL)
        {
            // waist some time to prevent continuous polling of the status register
            // -> continuous polling of the status register would cause heavy internal bus load
            //    and therefore also affect the other CPUs in a multi core system as well as the DMA
            Mcu_Rb_WaitNop(16uL);
        }
    }

    if ((xErr_u32 & RBA_MSC_ST_ERR_MASK) == 0uL)
    {
        // command is completed successfully
        rba_Msc_Prv_xCmd_ast[idxCmd_uo].stCmd_en = rba_Msc_CmdOk_e;
    }
    else
    {
        // set command status to failed
        rba_Msc_Prv_xCmd_ast[idxCmd_uo].stCmd_en = rba_Msc_CmdFailed_e;
    }

    // write flags to command structure
    rba_Msc_Prv_xCmd_ast[idxCmd_uo].xErr_u8 = (uint8)xErr_u32;
}

#define  RBA_MSC_STOP_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

// #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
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
