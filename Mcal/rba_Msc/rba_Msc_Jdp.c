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


#define  RBA_MSC_START_SEC_CODE_SLOW
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent part of the MSC initialization.
 *
 * This interface is called from rba_Msc_Init().
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit to be initialized.
 ***********************************************************************************************************************
*/
void rba_Msc_Prv_HwDpdtInit(uint32 idxHwUnit_u32)
{
    rba_Reg_DSPI_tst *     adrDspiHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrHwUnit_pst;
    rba_Reg_LINFLEXD_tst * adrUartHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrUartHwUnit_pst;

    // DSPI module initialization - downstream communication
    // -> HALT bit is set, therefore transmission of data frames are not started yet
    adrDspiHwUnit_pst->MCR = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regMcrIni_u32;

    // initialize the control registers for data frames
    adrDspiHwUnit_pst->CTAR[6u] = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDataCtar_u32;

    adrDspiHwUnit_pst->DSICR0 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDsicr0_u32;
    adrDspiHwUnit_pst->DSICR1 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDsicr1_u32;

    adrDspiHwUnit_pst->SSR0  = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regSsr0_u32;
    adrDspiHwUnit_pst->ASDR0 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regAsdr0_u32;

#ifdef RBA_MSC_CFG_ENA_64_BIT_EXTN
    // if 64 bit mode is enabled ...
    if ((rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDsicr1_u32 & rba_Reg_Mask(DSPI, DSICR1, DSICR1_DSI64E)) != 0uL)
    {
        // ... set 64 bit extension registers as well
        // -> make sure that 64 bit extension registers are only written if 64 bit extension is enabled
        // -> not all DSPI modules have 64 bit support (e.g. DSPI_5 of JDP device 2 cut 1 does not have these registers)
        adrDspiHwUnit_pst->SSR1  = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regSsr1_u32;
        adrDspiHwUnit_pst->ASDR1 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regAsdr1_u32;
    }
#endif

    // clear flags
    adrDspiHwUnit_pst->SR = rba_Reg_Mask(DSPI, SR, SR_TCF)
                          | rba_Reg_Mask(DSPI, SR, SR_EOQF)
                          | rba_Reg_Mask(DSPI, SR, SR_TFUF)
                          | rba_Reg_Mask(DSPI, SR, SR_TFFF)
                          | rba_Reg_Mask(DSPI, SR, SR_RFOF)
                          | rba_Reg_Mask(DSPI, SR, SR_RFDF);

    // UART module initialization - upstream communication

    // switch LINFlex module to initialisation
    // -> only the INIT bit is used in this register
    adrUartHwUnit_pst->LINCR1 = rba_Reg_Mask(LINFLEXD, LINCR1, LINCR1_INIT);

    // first switch LINFlex module to UART mode ...
    adrUartHwUnit_pst->UARTCR = rba_Reg_Mask(LINFLEXD, UARTCR, UARTCR_UART);

    // ... then write the actual configuration to the UARTCR register
    // -> the initial configuration is chosen to be for upstream frames with address
    adrUartHwUnit_pst->UARTCR = ( (0uL << RBA_REG_LINFLEXD_UARTCR_DTU_POS)
                                | (2uL << RBA_REG_LINFLEXD_UARTCR_SBUR_POS)
                                | (1uL << RBA_REG_LINFLEXD_UARTCR_RFBM_POS)
                                | (1uL << RBA_REG_LINFLEXD_UARTCR_WL1_POS)
                                | (0uL << RBA_REG_LINFLEXD_UARTCR_WL0_POS)
                                | (1uL << RBA_REG_LINFLEXD_UARTCR_WLS_POS)
                                | (0uL << RBA_REG_LINFLEXD_UARTCR_PC1_POS)
                                | (0uL << RBA_REG_LINFLEXD_UARTCR_PC0_POS)
                                | (1uL << RBA_REG_LINFLEXD_UARTCR_PCE_POS)
                                | (1uL << RBA_REG_LINFLEXD_UARTCR_RXEN_POS)
                                | (1uL << RBA_REG_LINFLEXD_UARTCR_UART_POS));

    // switch LINFlex module from initialization to normal mode
    // -> only the INIT bit is used in this register therefore a register clear is OK
    adrUartHwUnit_pst->LINCR1 = 0uL;

    // make sure that the RX FIFO is cleared
    while ((adrUartHwUnit_pst->UARTSR & rba_Reg_Mask(LINFLEXD, UARTSR, UARTSR_RFNE)) != 0uL)
    {
        // force a 16 bit access to BDRM register
        // -> this is valid for upstream frames with address which is the initial UART configuration (see above)
        /* MR12 RULE 11.4, 11.6 VIOLATION:
           Cast is necessary to enforce 16bit read to the lower halfword address of BDRM. */
        volatile uint16 * adrBdrm_pu16 = (uint16*)((uint32)&adrUartHwUnit_pst->BDRM + 2uL);

        (void)*adrBdrm_pu16;
    }
}


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent part of the post port MSC initialization.
 *
 * This interface is called from rba_Msc_PostPort_Init().
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit to be initialized.
 ***********************************************************************************************************************
*/
void rba_Msc_Prv_PostPort_HwDpdtInit(uint32 idxHwUnit_u32)
{
    rba_Reg_DSPI_tst * adrDspiHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrHwUnit_pst;

    // enable DSPI module by switching to normal mode (clear HALT bit)
    // -> MCR and all other DSPI registers are already initialized by rba_Msc_Prv_HwDpdtInit()
    // -> this finally enables downstream and starts the transmission of data frames
    adrDspiHwUnit_pst->MCR &= (uint32)~rba_Reg_Mask(DSPI, MCR, MCR_HALT);
}


// rba_Msc_End_Init() to switch form synchronous to asynchronous mode is only present if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)

/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent part of the last part of the MSC initialization.
 *
 * This interface is called from rba_Msc_End_Init().
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit to be initialized.
 ***********************************************************************************************************************
*/
void rba_Msc_Prv_End_HwDpdtInit(uint32 idxHwUnit_u32)
{
    const rba_Msc_Prv_xHwUnitCfg_tst * xHwUnitCfg_pcst = &rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32];
    rba_Msc_Prv_xHwUnit_tst *          xHwUnit_pst     = &rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32];

    uint8 idxDmaUnit_u8;
    uint8 idxDmaCh_u8;

    // get DMA module and channel
    if (rba_Dma_GetIdx(xHwUnitCfg_pcst->idxDma_en, &idxDmaUnit_u8, &idxDmaCh_u8) != E_OK)
    {
        // could not get DMA module and channel
        // -> mark DMA as invalid
        xHwUnit_pst->stDmaVld_b = FALSE;

#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_INIT,
                              RBA_MSC_E_DMA_INVALID);
#endif
    }
    else
    {
        // store DMA module and channel and mark DMA as valid
        xHwUnit_pst->idxDmaUnit_u8 = idxDmaUnit_u8;
        xHwUnit_pst->idxDmaCh_u8   = idxDmaCh_u8;
        xHwUnit_pst->stDmaVld_b    = TRUE;

        // prepare DMA channel to transfer upstream frames from the BDRM0 register to the upstream buffer
        eDMA_PTR(idxDmaUnit_u8)->TCD[idxDmaCh_u8].SOFF     = 0u;    // do not increment source address
        eDMA_PTR(idxDmaUnit_u8)->TCD[idxDmaCh_u8].SLAST    = 0uL;   // do not adjust source address
        eDMA_PTR(idxDmaUnit_u8)->TCD[idxDmaCh_u8].DLASTSGA = 0uL;   // do not adjust destination address
    }
}

// #if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
#endif

#define  RBA_MSC_STOP_SEC_CODE_SLOW
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

// MSC shut down is only present if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)

/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent part of MSC shut down.
 *
 * This interface is called from rba_Msc_ShDwn(). It disables interrupts and disconnects the DMA.
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit to be initialized.
 ***********************************************************************************************************************
*/
void rba_Msc_Prv_HwDpdtShDwn(uint32 idxHwUnit_u32)
{
    // get base address of UART and DSPI HW unit
    rba_Reg_LINFLEXD_tst * adrUartHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrUartHwUnit_pst;
    rba_Reg_DSPI_tst *     adrDspiHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrHwUnit_pst;

    // disable timeout interrupt
    // -> other interrupts are not used so it is safe to clear the whole register
    // -> not really necessary since the interrupts are disabled also by the queue handler when the last
    //    state is processed (at the entry the interrupts are disabled and not enabled anymore)
    // -> still done to be clean and on the safe side
    adrUartHwUnit_pst->LINIER = 0uL;

    // disable DSPI command frame interrupt
    // -> other interrupts are not used so it is safe to clear the whole register
    // -> not really necessary since the interrupts are disabled also by the queue handler when the last
    //    state is processed (at the entry the interrupts are disabled and not enabled anymore)
    // -> still done to be clean and on the safe side
    adrDspiHwUnit_pst->RSER = 0uL;

    // reset DMA Rx state machine of the LINFlex module
    // -> this properly disconnects DMA from LINFlex module
    adrUartHwUnit_pst->DMARXE = 0uL;
}

// #if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
#endif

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
