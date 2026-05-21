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
 * \rba_comp Spi
 * @{
*/

/*!
 ***********************************************************************************************************************
 * \file Spi_Jdp.c
 * \brief Implementation of the JDP MPC57xx family SPI functionality.
 *
 * The SPI low level driver module handles the controller specific communication aspects of the SPI protocol.
 * Combining the low level SPI driver with the AUTOSAR SPI module creates a platform AUTOSAR SPI driver.
 * The platform specific interface and some AUTOSAR extensions are implemented in this module.
 ***********************************************************************************************************************
 */


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "Spi.h"

// code is only present if SPI is configured
#ifdef SPI_CFG_RB_SPI_IS_CONFIGURED

#include "Spi_Prv.h"

// code in this file is only valid for JDP family
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "Spi_Prv_Inl.h"

#include "Os.h"


/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
*/

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
// dummy destination for DMA in case a NULL_PTR is given as destination buffer address
// -> rba_MemLay macro is used to ensure usage of system RAM in case of CUT1
// -> Spi_DftDataType is used as this data type reflects the largest possible DMA transmission
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DftDataType, Spi_Prv_xRxDummy_uo);
#endif


/*
 ***********************************************************************************************************************
 * Prototypes
 ***********************************************************************************************************************
*/

static void Spi_PrvHwDpdtPrepCmdFifo(const Spi_Prv_xHwUnit_tst * xHwUnit_pcst,
                                     uint32                      nrData_u32,
                                     boolean                     stLstCh_b);
static void Spi_PrvHwDpdtSetDataFifo(const rba_Reg_DSPI_tst *    adrPhyHwUnit_pcst,
                                     const void *                dataTx_pcv,
                                     uint32                      xTrfTyp_u32,
                                     uint32                      idxTxBuf_u32,
                                     uint32                      xDftData_u32);


/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
*/

#define  SPI_START_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent part of the SPI handler/driver initialization.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_PrvHwDpdtInit(void)
{
    Std_ReturnType stRet = E_OK;

    uint32  idxHwUnit_u32;

    for (idxHwUnit_u32 = 0uL; idxHwUnit_u32 < SPI_ABS_MAX_HWUNIT; idxHwUnit_u32++)
    {
        rba_Reg_DSPI_tst * adrPhyHwUnit_pst;

        // get base address of HW unit
        adrPhyHwUnit_pst = Spi_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrPhyHwUnit_pst;

        // check if HW configuration is active in this PB variant
        if (adrPhyHwUnit_pst != NULL_PTR)
        {
            Spi_Prv_xHwUnit_tst * xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u32];

            // initialize HW unit status to idle
            xHwUnit_pst->stHwUnit_vu8 = SPI_PRV_ST_IDLE;

            // initialize previous transfer type DOFF value
            xHwUnit_pst->xTrfTypDoffPrev_u8 = SPI_PRV_TRF_TYP_INVLD;

            // set MCR
            adrPhyHwUnit_pst->MCR = Spi_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regMcr_u32;

            // store base address of physical HW unit to reduce flash access in ISRs
            xHwUnit_pst->adrPhyHwUnit_pst = adrPhyHwUnit_pst;

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))

#if (SPI_CFG_ENA_32_BIT == STD_ON)
            // make sure that TX buffer reload is disabled
            xHwUnit_pst->stPrepBufRld_b = FALSE;
#endif
            // get DMA units and channels and initialize DMA registers which are not changed during runtime
            {
                const Spi_Prv_xGlbHwUnitCfg_tst * xGlbHwUnitCfg_pcst = &Spi_Prv_xGlbHwUnitCfg_acst[idxHwUnit_u32];

                rba_Reg_DMA_Tcd_Reg_tst * xTcd_pst;
                uint8                     idxDmaUnit_u8;
                uint8                     idxDmaCh_u8;

                // get DMA module and channel for RX channel
                if (rba_Dma_GetIdx(xGlbHwUnitCfg_pcst->idxRx_en, &idxDmaUnit_u8, &idxDmaCh_u8) != E_OK)
                {
                    // could not get DMA module and channel
                    stRet = E_NOT_OK;

#if (SPI_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_INIT, SPI_E_RB_DMA_INVALID);
#endif
                }
                else
                {
                    // store DMA module and channel
                    xHwUnit_pst->idxDmaUnitRx_u8 = idxDmaUnit_u8;
                    xHwUnit_pst->idxDmaChRx_u8   = idxDmaCh_u8;

                    // set pointer to TCD of RX channel
                    xTcd_pst = &(eDMA_PTR(idxDmaUnit_u8)->TCD[idxDmaCh_u8]);

                    // set up constant parameters of RX DMA channel
                    xTcd_pst->SOFF     = 0u;    // do not change source address
                    xTcd_pst->SLAST    = 0uL;   // do not change source address after completion of major loop
                    xTcd_pst->DLASTSGA = 0uL;   // do not change destination address after completion of major loop
                }

                // get DMA module and channel for TX channel
                if (rba_Dma_GetIdx(xGlbHwUnitCfg_pcst->idxTx_en, &idxDmaUnit_u8, &idxDmaCh_u8) != E_OK)
                {
                    // could not get DMA module and channel
                    stRet = E_NOT_OK;

#if (SPI_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_INIT, SPI_E_RB_DMA_INVALID);
#endif
                }
                else
                {
                    // store DMA module and channel
                    xHwUnit_pst->idxDmaUnitTx_u8 = idxDmaUnit_u8;
                    xHwUnit_pst->idxDmaChTx_u8   = idxDmaCh_u8;

                    // set pointer to TCD of TX channel
                    xTcd_pst = &(eDMA_PTR(idxDmaUnit_u8)->TCD[idxDmaCh_u8]);

                    // set up constant parameters of TX DMA channel
                    xTcd_pst->DOFF     = 0u;    // do not change destination address
                    xTcd_pst->SLAST    = 0uL;   // do not change source address after completion of major loop
                    xTcd_pst->DLASTSGA = 0uL;   // do not change destination address after completion of major loop
                }
            }
#endif
        }
    }

    return(stRet);
}

#define  SPI_STOP_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent private interface to prepare job related parameters.
 *
 * This function prepares the HW unit for the transmission of channels.
 *
 * \param idxHwUnit_u8     This value selects the HW unit to be prepared.
 *
 * \param idxJob_uo        This parameter is the index of the job for which the HW unit shall be prepared.
 *
 * \param stSyncTrf_b      Prepare the HW unit for synchronous transfer with ::TRUE.
 *                         If the value is ::FALSE the HW unit is prepared for asynchronous transfer.
 ***********************************************************************************************************************
 */
void Spi_PrvHwDpdtPrepJob(Spi_HWUnitType idxHwUnit_u8,
                          Spi_JobType idxJob_uo,
                          boolean stSyncTrf_b)
{
    rba_Reg_DSPI_tst *          adrPhyHwUnit_pst;
    uint32                      regMcr_u32;
    const Spi_Prv_xDevCfg_tst * xDevCfg_pcst;
    Spi_Prv_xHwUnit_tst *       xHwUnit_pst;
    uint32                      idxDevCfg_u32;

    // parameter checks for idxHwUnit_u8 and idxJob_uo are omitted intentionally to safe resources
    // -> this interface is called internally by the HW independent layer
    // -> idxHwUnit_u8 and idxJob_uo validity at this point is ensured by the configuration processors

    // get device index
    idxDevCfg_u32 = Spi_Prv_xJobCfg_pcst[idxJob_uo].idxDevCfg_u8;

    // get pointer to device configuration and HW unit state info
    xDevCfg_pcst = &Spi_Prv_xDevCfg_acst[idxDevCfg_u32];
    xHwUnit_pst  = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // get base address of physical HW unit
    adrPhyHwUnit_pst = xHwUnit_pst->adrPhyHwUnit_pst;

    // read MCR and set halt and FIFO flush bits
    regMcr_u32 = adrPhyHwUnit_pst->MCR;
    regMcr_u32 |= rba_Reg_Mask(DSPI, MCR, MCR_CLR_TXF)
                | rba_Reg_Mask(DSPI, MCR, MCR_CLR_RXF)
                | rba_Reg_Mask(DSPI, MCR, MCR_HALT);

    // flush RX and TX FIFO
    adrPhyHwUnit_pst->MCR = regMcr_u32;

    // waist some time to make sure that the 2nd flush below really works
    // ToDo wait for response from JDP on how to do this properly
    Mcu_Rb_WaitNop(16uL);

    // flush RX and TX FIFO again to clear shift register data
    adrPhyHwUnit_pst->MCR = regMcr_u32;

    // clear flags
    adrPhyHwUnit_pst->SR = rba_Reg_Mask(DSPI, SR, SR_TCF)
                         | rba_Reg_Mask(DSPI, SR, SR_EOQF)
                         | rba_Reg_Mask(DSPI, SR, SR_TFUF)
                         | rba_Reg_Mask(DSPI, SR, SR_TFFF)
                         | rba_Reg_Mask(DSPI, SR, SR_RFOF)
                         | rba_Reg_Mask(DSPI, SR, SR_RFDF);

    // clear transfer counter
    adrPhyHwUnit_pst->TCR = 0;

    // configure CTAR
    // -> use the same timing for all SPI words
    adrPhyHwUnit_pst->CTAR[0] = xDevCfg_pcst->regCtar_u32;
    adrPhyHwUnit_pst->CTAR[1] = xDevCfg_pcst->regCtar_u32;

    // store job specific PUSHR config value to be used for the upcoming transfer
    xHwUnit_pst->regPushrCfg_u16 = xDevCfg_pcst->regPushrCfg_u16;

#ifdef SPI_CFG_ENA_CS_EMULN
    // check for CS emulation
    if (xDevCfg_pcst->stCsEmuln_b)
    {
        // CS emulation used
        // -> copy Dio signal ID and the corresponding selection/deselection values into
        //    the HW unit state info for fast access
        // -> convert trailing and inactive delay from ns to ticks
        xHwUnit_pst->stCsEmuln_b         = xDevCfg_pcst->stCsEmuln_b;
        xHwUnit_pst->idDio_u16           = xDevCfg_pcst->idDio_u16;
        xHwUnit_pst->xDioSelLvl_u8       = xDevCfg_pcst->xDioSelLvl_u8;
        xHwUnit_pst->xDioDeSelLvl_u8     = xDevCfg_pcst->xDioDeSelLvl_u8;
        xHwUnit_pst->tiTrailDlyTicks_u16 = (uint16)((MCU_RB_TICKS_PER_US_U32 * xDevCfg_pcst->tiTrailDly_u16) / 1000uL);
        xHwUnit_pst->tiInactDlyTicks_u16 = (uint16)((MCU_RB_TICKS_PER_US_U32 * xDevCfg_pcst->tiInactDly_u16) / 1000uL);
    }
#endif

    // extract transmission mode from PUSHR configuration value (CONT bit)
    // -> TRUE := single, FALSE := continuous
    if (((((uint32)xDevCfg_pcst->regPushrCfg_u16) << 16uL) & rba_Reg_Mask(DSPI, PUSHR, PUSHR_CONT)) == 0uL)
    {
        xHwUnit_pst->stSngTrf_b = TRUE;
    }
    else
    {
        xHwUnit_pst->stSngTrf_b = FALSE;
    }

    // store transfer type for usage during transmission
    xHwUnit_pst->xTrfTyp_u8 = xDevCfg_pcst->xTrfTyp_u8;

    if (stSyncTrf_b)
    {
        // synchronous transfer

        // disable SPI DMA read/write FIFO requests (and all other interrupts)
        adrPhyHwUnit_pst->RSER = 0uL;
    }
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
    else
    {
        // asynchronous transfer

        rba_Reg_DMA_Tcd_Reg_tst * xTcd_pst;
        uint32                    xTrfTypDoff_u32;

        // get pointer to TCD of RX channel
        xTcd_pst = &(eDMA_PTR(xHwUnit_pst->idxDmaUnitRx_u8)->TCD[xHwUnit_pst->idxDmaChRx_u8]);

        // enable SPI DMA read/write FIFO requests
        // -> in asynchronous mode DMA is used for transfer and reception
        // -> consideration for CS emulation:
        //    The connection to the TX DMA is not required in case of CS emulation with single transmission mode
        //    and number of SPI words > 1. In this case the transfer from the TX buffer to PUSHR is done by the CPU
        //    using Spi_CsEmulnIsr(). However this connection may be active as in this case the HW request
        //    of the TX DMA channel is not enabled.
        adrPhyHwUnit_pst->RSER = ( (1uL << RBA_REG_DSPI_RSER_TFFF_RE_POS)
                                 | (1uL << RBA_REG_DSPI_RSER_TFFF_DIRS_POS)
                                 | (1uL << RBA_REG_DSPI_RSER_RFDF_RE_POS)
                                 | (1uL << RBA_REG_DSPI_RSER_RFDF_DIRS_POS));

        // get transfer type and mask out the DOFF part
        // -> by the DOFF part the other configuration register for the DMA RX channel can be determined
        xTrfTypDoff_u32 = (xHwUnit_pst->xTrfTyp_u8 & SPI_PRV_TRF_TYP_DOFF_MSK);

        // check if DMA RX channel configuration has changed
        // -> this is determined by the DOFF part of the transfer type
        if (xTrfTypDoff_u32 != xHwUnit_pst->xTrfTypDoffPrev_u8)
        {
            // DMA RX channel configuration changed

            // setup RX DMA channel depending on transfer type
            // -> match 16bit transfer type 1st because it is the most likely transfer type
            // -> second is 32bit
            // -> last is 8bit transfer type because it is the least likely transfer type
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT16))
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT32) || defined(SPI_CFG_ENA_TRF_TYP_UINT8))
            if (xTrfTypDoff_u32 == SPI_PRV_TRF_TYP_UINT16)
#endif
            {
                // 16bit transfer type
                // -> this branch will also be reached in case of 32bit data width
                /* MR12 RULE 11.4, 11.6 VIOLATION:
                   The pointer is assigned to a register of type uint32 -> cast is required. */
                xTcd_pst->SADDR = ((uint32)&adrPhyHwUnit_pst->POPR + 2uL);
                xTcd_pst->ATTR  = (uint16)( (0uL << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)
                                          | (1uL << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)
                                          | (0uL << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)
                                          | (1uL << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));
                xTcd_pst->NBYTES_MLX = 2uL;
            }
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT32) || defined(SPI_CFG_ENA_TRF_TYP_UINT8))
            else
#endif
#endif
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT32))
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT8))
            if (xTrfTypDoff_u32 == SPI_PRV_TRF_TYP_UINT32)
#endif
            {
                // 32bit transfer type
                /* MR12 RULE 11.4, 11.6 VIOLATION:
                   The pointer is assigned to a register of type uint32 -> cast is required. */
                xTcd_pst->SADDR = (uint32)&adrPhyHwUnit_pst->POPR;
                xTcd_pst->ATTR  = (uint16)( (0uL << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)
                                          | (2uL << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)
                                          | (0uL << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)
                                          | (2uL << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));
                xTcd_pst->NBYTES_MLX = 4uL;
            }
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT8))
            else
#endif
#endif
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT8))
            {
                // 8bit transfer type
                /* MR12 RULE 11.4, 11.6 VIOLATION:
                   The pointer is assigned to a register of type uint32 -> cast is required. */
                xTcd_pst->SADDR = ((uint32)&adrPhyHwUnit_pst->POPR + 3uL);
                xTcd_pst->ATTR  = (uint16)( (0uL << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)
                                          | (0uL << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)
                                          | (0uL << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)
                                          | (0uL << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));
                xTcd_pst->NBYTES_MLX = 1uL;
            }
#endif

            // store last programmed DMA RX channel configuration
            xHwUnit_pst->xTrfTypDoffPrev_u8 = (uint8)xTrfTypDoff_u32;
        }

        // depending on asynchronous mode (interrupt or polling) enable interrupts or not
        if (Spi_Prv_stIntrptMode_b)
        {
            // enable interrupt after DMA RX completion
            xTcd_pst->CSR = (uint16)
                ( (0uL << RBA_REG_DMA_TCDx_CSR_BWC_POS)         // do not stall
                | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS) // not used
                | (0uL << RBA_REG_DMA_TCDx_CSR_DONE_POS)        // clear DONE flag
                | (0uL << RBA_REG_DMA_TCDx_CSR_ACTIVE_POS)
                | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS)  // no channel to channel linking
                | (0uL << RBA_REG_DMA_TCDx_CSR_ESG_POS)         // no scatter/gather processing
                | (1uL << RBA_REG_DMA_TCDx_CSR_DREQ_POS)        // disable requests after major loop
                | (0uL << RBA_REG_DMA_TCDx_CSR_INTHALF_POS)     // no half-point interrupt
                | (1uL << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS)    // end-of-major-loop interrupt
                | (0uL << RBA_REG_DMA_TCDx_CSR_START_POS));     // no initial SW service request
        }
        else
        {
            // do not enable interrupt after DMA RX completion
            xTcd_pst->CSR = (uint16)
                ( (0uL << RBA_REG_DMA_TCDx_CSR_BWC_POS)         // do not stall
                | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS) // not used
                | (0uL << RBA_REG_DMA_TCDx_CSR_DONE_POS)        // clear DONE flag
                | (0uL << RBA_REG_DMA_TCDx_CSR_ACTIVE_POS)
                | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS)  // no channel to channel linking
                | (0uL << RBA_REG_DMA_TCDx_CSR_ESG_POS)         // no scatter/gather processing
                | (1uL << RBA_REG_DMA_TCDx_CSR_DREQ_POS)        // disable requests after major loop
                | (0uL << RBA_REG_DMA_TCDx_CSR_INTHALF_POS)     // no half-point interrupt
                | (0uL << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS)    // no end-of-major-loop interrupt
                | (0uL << RBA_REG_DMA_TCDx_CSR_START_POS));     // no initial SW service request
        }
    }
#endif

    // clear HALT to enable transfer as soon as data is put into TX FIFO
    adrPhyHwUnit_pst->MCR &= (uint32)~rba_Reg_Mask(DSPI, MCR, MCR_HALT);
}


#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent private interface to transmit a channel in asynchronous mode.
 *
 * The function initiates a asynchronous transmission on the selected HW unit. It prepares the DMA and triggers the
 * start of the transmission.
 * Before this function is called for a new job it is necessary to call Spi_PrvHwDpdtPrepJob to prepare the HW unit.
 *
 * This interface is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param idxHwUnit_u8  This parameter selects the logical HW unit to be used for the transfer.
 *
 * \param dataTx_pcv    Pointer to the transmit data buffer.
 *                      If the pointer is ::NULL_PTR the default data xDftData_uo is used as transmit data.
 *
 * \param dataRx_pv     Pointer to the receive data buffer.
 *                      If this pointer is ::NULL_PTR the received data is ignored.
 *
 * \param nrData_u16    Number of words to transmit.
 *
 * \param xDftData_uo   This parameter defines the default data which is used for transmission if dataTx_pcv
 *                      is ::NULL_PTR. Otherwise the value is ignored.
 ***********************************************************************************************************************
 */
/* MR12 RULE 8.13 VIOLATION:
   The object addressed by pointer dataRx_pv will be modified using DMA.
   Therefore it makes no sense to use a pointer to const as QAC suggests. */
void Spi_PrvHwDpdtTransmitChAsync(Spi_HWUnitType idxHwUnit_u8,
                                  const void * dataTx_pcv,
                                  void * dataRx_pv,
                                  Spi_NumberOfDataType nrData_u16,
                                  Spi_DftDataType xDftData_uo)
{
    Spi_Prv_xHwUnit_tst *     xHwUnit_pst;
    rba_Reg_DMA_Tcd_Reg_tst * xTcd_pst;
    uint32                    xTrfTyp_u32;
    uint32                    idxDmaChRx_u32;
    uint32                    idxDmaUnitRx_u32;

    // parameter check for idxHwUnit_u8 is omitted intentionally to safe resources
    // -> this interface is called internally by the HW independent layer
    // -> idxHwUnit_u8 validity at this point is ensured by the configuration processors

    // get pointer to HW unit state info for faster access
    xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

#ifdef SPI_CFG_ENA_CS_EMULN
    // select emulated CS if necessary
    if (xHwUnit_pst->stCsEmuln_b)
    {
        // select emulated CS
        Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioSelLvl_u8);
    }
#endif

    // get the transfer type
    xTrfTyp_u32 = xHwUnit_pst->xTrfTyp_u8;

    // update HW unit specific info required by Spi_PrvHwDpdtPrepTx() (called here and by TX interrupt)
    xHwUnit_pst->nrData_u16   = nrData_u16;
    xHwUnit_pst->idxTxBuf_u16 = 0;
    xHwUnit_pst->dataTx_pcv   = dataTx_pcv;
    xHwUnit_pst->xDftData_uo  = xDftData_uo;

    //------------------------------------------------------------------------------------------------------------------
    // setup RX

    // get RX DMA indices
    idxDmaUnitRx_u32 = xHwUnit_pst->idxDmaUnitRx_u8;
    idxDmaChRx_u32   = xHwUnit_pst->idxDmaChRx_u8;

    // set pointer to TCD of RX channel
    xTcd_pst = &(eDMA_PTR(idxDmaUnitRx_u32)->TCD[idxDmaChRx_u32]);

    // setup dynamic parts of RX DMA channel
    if (dataRx_pv != NULL_PTR)
    {
        // set destination address of DMA channel to destination buffer
        /* MR12 RULE 11.4, 11.6 VIOLATION:
           The pointer is assigned to a register of type uint32 -> cast is required. */
        xTcd_pst->DADDR = (uint32)dataRx_pv;

        // set destination address increment
        // -> this is encoded in the transfer type
        xTcd_pst->DOFF = (uint16)(xTrfTyp_u32 & SPI_PRV_TRF_TYP_DOFF_MSK);
    }
    else
    {
        /* MR12 RULE 11.4, 11.6 VIOLATION:
           The pointer is assigned to a register of type uint32 -> cast is required. */
        xTcd_pst->DADDR = (uint32)&Spi_Prv_xRxDummy_uo;     // set destination address to dummy memory
        xTcd_pst->DOFF  = 0u;                               // do not change destination address
    }

    // set number of words to transfer
    xTcd_pst->CITER_ELINKX = (uint16)( (0uL << RBA_REG_DMA_TCDx_CITER_ELINKNO_ELINK_POS)
                                     | ((uint32)nrData_u16 << RBA_REG_DMA_TCDx_CITER_ELINKNO_CITER_POS));
    xTcd_pst->BITER_ELINKX = (uint16)( (0uL << RBA_REG_DMA_TCDx_BITER_ELINKNO_ELINK_POS)
                                     | ((uint32)nrData_u16 << RBA_REG_DMA_TCDx_BITER_ELINKNO_BITER_POS));

    // enable HW requests for RX channel
    eDMA_PTR(idxDmaUnitRx_u32)->SERQ = (uint8)idxDmaChRx_u32;

    //------------------------------------------------------------------------------------------------------------------
    // setup TX

    // prepare command FIFO for transmission of the channel
    Spi_PrvHwDpdtPrepCmdFifo(xHwUnit_pst, nrData_u16, xHwUnit_pst->stLstCh_b);

    // check for CS emulation
#ifdef SPI_CFG_ENA_CS_EMULN
    if ((xHwUnit_pst->stCsEmuln_b == FALSE) || (xHwUnit_pst->stSngTrf_b == FALSE))
#endif
    {
        // no CS emulation or CS emulation with continuous transmission mode

        rba_Reg_DSPI_tst * adrPhyHwUnit_pst;
        uint32             idxDmaChTx_u32;
        uint32             idxDmaUnitTx_u32;
        uint32             nrDataFitToFifo_u32;

        // get base address of physical HW unit
        adrPhyHwUnit_pst = xHwUnit_pst->adrPhyHwUnit_pst;

        // set compare value of how many SPI words fit into the data FIFO
        // -> depending on this compare value it is decided if TX DMA is used or not
        // -> info: FIFO size is 4
#if (SPI_CFG_ENA_32_BIT == STD_ON)
        if (xTrfTyp_u32 != SPI_PRV_TRF_TYP_UINT32_DW32)
#endif
        {
            // data width <= 16
            // -> up to 4 SPI words fit into the FIFO
            nrDataFitToFifo_u32 = 4uL;
        }
#if (SPI_CFG_ENA_32_BIT == STD_ON)
        else
        {
            // data width > 16
            // -> up to 2 SPI words fit into the FIFO
            nrDataFitToFifo_u32 = 2uL;
        }
#endif

        // check if data fits completely into FIFO
        if (nrData_u16 <= nrDataFitToFifo_u32)
        {
            // data fits into TX FIFO
            // -> put the TX data directly into the FIFO

            uint32 idxData_u32 = 0uL;

            // process all TX SPI words
            while(idxData_u32 < nrData_u16)
            {
                // put data into the FIFO
                Spi_PrvHwDpdtSetDataFifo(adrPhyHwUnit_pst,
                                         dataTx_pcv,
                                         xTrfTyp_u32,
                                         idxData_u32,
                                         xDftData_uo);

                idxData_u32++;
            }
        }
        else
        {
            // data does not completely fit into TX FIFO
            // -> set up DMA to transfer data form transmit buffer (or prepare buffer) to TX data FIFO

            uint32 xPushrOffs_u32;
            uint32 xDftDataOffs_u32;
            uint16 regAttr_u16;
            uint16 regSoff_u16;
            uint32 regNbytes_u32;

            // TX DMA (used to transfer data form transmit buffer (or prepare buffer) to TX data FIFO)
            idxDmaChTx_u32   = xHwUnit_pst->idxDmaChTx_u8;
            idxDmaUnitTx_u32 = xHwUnit_pst->idxDmaUnitTx_u8;

            // set pointer to TCD of TX channel
            xTcd_pst = &(eDMA_PTR(idxDmaUnitTx_u32)->TCD[idxDmaChTx_u32]);

            // depending on transfer type set DMA destination address and transfer attributes
            // -> match 16bit transfer type 1st because it is the most likely transfer type
            // -> second is 32bit
            // -> last is 8bit transfer type because it is the least likely transfer type
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT16))
            if (xTrfTyp_u32 == SPI_PRV_TRF_TYP_UINT16)
            {
                // address offset which needs to be applied to address of PUSHR register
                xPushrOffs_u32 = 2uL;

                // address offset which needs to be applied to the default data address
                // -> the size of Spi_DftDataType may vary depending on the maximum used transfer type
                xDftDataOffs_u32 = sizeof(Spi_DftDataType) - 2uL;

                // values to be applied to the appropriate DMA TCD registers
                regAttr_u16   = (uint16)
                                ( (0uL << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)       // source: no circular buffer
                                | (1uL << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)      // source: 16 bit
                                | (0uL << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)       // destination: no circular buffer
                                | (1uL << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));    // destination: 16 bit
                regSoff_u16   = 2u;                                             // increment source address by 16bit
                regNbytes_u32 = 2uL;                                            // minor loop is 2 bytes (for 16bit)
            }
            else
#endif
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT32))
            if (xTrfTyp_u32 == SPI_PRV_TRF_TYP_UINT32)
            {
                // address offset which needs to be applied to address of PUSHR register
                xPushrOffs_u32 = 2uL;

                // address offset which needs to be applied to the default data address
                xDftDataOffs_u32 = 0uL;

                // values to be applied to the appropriate DMA TCD registers
                regAttr_u16   = (uint16)
                                ( (0uL << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)       // source: no circular buffer
                                | (2uL << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)      // source: 32 bit
                                | (0uL << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)       // destination: no circular buffer
                                | (1uL << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));    // destination: 16 bit
                regSoff_u16   = 4u;                                             // increment source address by 32bit
                regNbytes_u32 = 2uL;                                            // minor loop is 2 bytes (for 16bit)
            }
            else
            if (xTrfTyp_u32 == SPI_PRV_TRF_TYP_UINT32_DW32)
            {
                // address offset which needs to be applied to address of PUSHR register
                xPushrOffs_u32 = 2uL;

                // address offset which needs to be applied to the default data address
                xDftDataOffs_u32 = 0uL;

                // values to be applied to the appropriate DMA TCD registers
                regAttr_u16   = (uint16)
                                ( (0uL << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)       // source: no circular buffer
                                | (1uL << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)      // source: 16 bit
                                | (0uL << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)       // destination: no circular buffer
                                | (1uL << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));    // destination: 16 bit
                regSoff_u16   = 2u;                                             // increment source address by 16bit
                regNbytes_u32 = 2uL;                                            // minor loop is 2 bytes (for 16bit)
            }
            else
#endif
#if (defined(SPI_CFG_ENA_TRF_TYP_UINT8))
            if (xTrfTyp_u32 == SPI_PRV_TRF_TYP_UINT8)
            {
                // address offset which needs to be applied to address of PUSHR register
                xPushrOffs_u32 = 3uL;

                // address offset which needs to be applied to the default data address
                // -> the size of Spi_DftDataType may vary depending on the maximum used transfer type
                xDftDataOffs_u32 = sizeof(Spi_DftDataType) - 1uL;

                // values to be applied to the appropriate DMA TCD registers
                regAttr_u16   = (uint16)
                                ( (0uL << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)       // source: no circular buffer
                                | (0uL << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)      // source: 8 bit
                                | (0uL << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)       // destination: no circular buffer
                                | (0uL << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));    // destination: 8 bit
                regSoff_u16   = 1u;                                             // increment source address by 8bit
                regNbytes_u32 = 1uL;                                            // minor loop is 1 bytes (for 8bit)
            }
            else
#endif
            {
                // default else branch, will never be reached
                // -> set dummy values to satisfy MISRA
                xPushrOffs_u32   = 0uL;
                xDftDataOffs_u32 = 0uL;
                regAttr_u16      = 0u;
                regSoff_u16      = 0u;
                regNbytes_u32    = 0uL;
            }

            // apply the values determined above to the DMA TCD of the TX channel
            /* MR12 RULE 11.4, 11.6 VIOLATION:
               The pointer is assigned to a register of type uint32 -> cast is required. */
            xTcd_pst->DADDR      = (uint32)&adrPhyHwUnit_pst->PUSHR + xPushrOffs_u32;
            xTcd_pst->ATTR       = regAttr_u16;
            xTcd_pst->SOFF       = regSoff_u16;
            xTcd_pst->NBYTES_MLX = regNbytes_u32;

#if (SPI_CFG_ENA_32_BIT == STD_ON)
            if (xTrfTyp_u32 != SPI_PRV_TRF_TYP_UINT32_DW32)
#endif
            {
                // set number of TX words to transfer by DMA
                xTcd_pst->CITER_ELINKX = (uint16)( (0uL << RBA_REG_DMA_TCDx_CITER_ELINKNO_ELINK_POS)
                                                 | ((uint32)nrData_u16 << RBA_REG_DMA_TCDx_CITER_ELINKNO_CITER_POS));
                xTcd_pst->BITER_ELINKX = (uint16)( (0uL << RBA_REG_DMA_TCDx_BITER_ELINKNO_ELINK_POS)
                                                 | ((uint32)nrData_u16 << RBA_REG_DMA_TCDx_BITER_ELINKNO_BITER_POS));

                // set source address
                if (dataTx_pcv == NULL_PTR)
                {
                    // default data is used
                    // -> set source address to default data and do not increment source address
                    // -> depending on the size of Spi_DftDataType an offset must be added
                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                       The pointer is assigned to a register of type uint32 -> cast is required. */
                    xTcd_pst->SADDR = (uint32)&xHwUnit_pst->xDftData_uo + xDftDataOffs_u32;
                    xTcd_pst->SOFF  = 0u;
                }
                else
                {
                    // set source address to TX buffer
                    // -> increment of source address is already set above
                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                       The pointer is assigned to a register of type uint32 -> cast is required. */
                    xTcd_pst->SADDR = (uint32)dataTx_pcv;
                }

                // do not trigger interrupt when TX DMA has finished
                xTcd_pst->CSR = (uint16)
                                ( (0uL << RBA_REG_DMA_TCDx_CSR_BWC_POS)         // do not stall
                                | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS) // not used
                                | (0uL << RBA_REG_DMA_TCDx_CSR_DONE_POS)        // clear DONE flag
                                | (0uL << RBA_REG_DMA_TCDx_CSR_ACTIVE_POS)
                                | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS)  // no channel to channel linking
                                | (0uL << RBA_REG_DMA_TCDx_CSR_ESG_POS)         // no scatter/gather processing
                                | (1uL << RBA_REG_DMA_TCDx_CSR_DREQ_POS)        // disable requests after major loop
                                | (0uL << RBA_REG_DMA_TCDx_CSR_INTHALF_POS)     // no half-point interrupt
                                | (0uL << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS)    // no end-of-major-loop interrupt
                                | (0uL << RBA_REG_DMA_TCDx_CSR_START_POS));     // no initial SW service request

                // clear pending interrupt
                eDMA_PTR(idxDmaUnitTx_u32)->CINT = (uint8)idxDmaChTx_u32;

                // enable HW requests for TX channel
                eDMA_PTR(idxDmaUnitTx_u32)->SERQ = (uint8)idxDmaChTx_u32;
            }
#if (SPI_CFG_ENA_32_BIT == STD_ON)
            else
            {
                // prepare swapped TX data in prepare buffer
                // -> this will also handle default data in case dataTx_pcv == NULL_PTR
                // -> also remaining TX DMA registers are set up (depending on the need to re-fill the prepare buffer)
                Spi_PrvHwDpdtPrepTx(idxHwUnit_u8);
            }
#endif
        }
    }
#ifdef SPI_CFG_ENA_CS_EMULN
    else
    {
        // CS emulation in single transfer mode

        // get base address of physical HW unit
        rba_Reg_DSPI_tst * adrPhyHwUnit_pst = xHwUnit_pst->adrPhyHwUnit_pst;

        // check if more than one word has to be transmitted
        if (nrData_u16 > 1u)
        {
            // yes, there is more than one word to be transmitted

            // acknowledge a pending TCF interrupt flag
            // -> this is most likely pending from previous SPI transmissions and needs to be cleared because
            //    it will be used by CS emulation with multiple words to detect that the SPI word is transmitted
            //    and the emulated CS can be switched by SW
            // -> this flag is used by async polling and async interrupt mode
            adrPhyHwUnit_pst->SR = rba_Reg_Mask(DSPI, SR, SR_TCF);

            // in case interrupt mode is active ...
            if (Spi_Prv_stIntrptMode_b)
            {
                // ... enable SPI transfer complete interrupt (TCF) required for CS emulation with multiple words
                // -> TCF interrupt flag will be set after each SPI word
                // -> if polling mode is active the state switch will be handled by Spi_MainFunction_Handling()
                adrPhyHwUnit_pst->RSER |= rba_Reg_Mask(DSPI, RSER, RSER_TCF_RE);
            }

            // set index to access the transmit data to 1
            // -> the 1st word will be transmitted below
            xHwUnit_pst->idxTxBuf_u16 = 1u;

            // set state to process the emulated CS
            // -> use sequence point to ensure that all previous variables are written at this point
            // -> use sync write to ensure that the state (and all other variables) are written
            //    before the interrupt is triggered below
            RBA_BSWSRV_SET_SEQUENCE_POINT();
            rba_BswSrv_SyncWrite8(&(xHwUnit_pst->stHwUnit_vu8), SPI_PRV_ST_ASYNC_PROC_CS_EMU);
        }

        // put the 1st word into the TX FIFO to start the transmission
        // -> the index for the TX buffer is hard-coded to 0 because the 1st word shall be transmitted
        Spi_PrvHwDpdtSetDataFifo(adrPhyHwUnit_pst,
                                 dataTx_pcv,
                                 xTrfTyp_u32,
                                 0uL,
                                 xDftData_uo);
    }
#endif
}
#endif


#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Private interface to prepare the intermediate TX buffer to be transferred by DMA to the data FIFO.
 *
 * The function copies up to SPI_CFG_SIZE_PUSHR_PREP SPI words into an intermediate TX buffer while swapping
 * the lower 16bit and upper 16bits. This is necessary for all SPI transmissions using a data width > 16bit where
 * two 16bit writes to the data FIFO (lower 16bit of the PUSHR register) are needed to transmit one SPI word.
 * Background: The XSPI implementation by JDP did not consider big endianness properly which causes problems in case
 * DMA is used. Since DMA increments addresses from the bottom of the transmit buffer a transfer of a 32bit word
 * separated into two 16bit transfers will always transfer the upper 16bits and then the lower 16bit (big endian).
 * However the data FIFO expects the data in the reversed order (1st lower 16bit, then upper 16bit). Therefore the
 * workaround for transmissions with data width > 16bit is to swap the transmit data by CPU before DMA transfers the
 * data into the data FIFO.
 * In case not all SPI words to be transmitted will fit into the intermediate TX buffer, this function will be
 * called again from the TX ISR triggered by the TX DMA channel until all SPI words are transmitted.
 * After the last call of this function the TX DMA channel will not trigger an interrupt. Instead the RX DMA channel
 * triggers the interrupt to complete the channel/job/sequence.
 *
 * This interface is only present if SpiLevelDelivered is configured to level 1 or level 2 and if 32bit support is used.
 *
 * \param idxHwUnit_u8  This parameter selects the HW unit for the transfer.
 ***********************************************************************************************************************
 */
void Spi_PrvHwDpdtPrepTx(Spi_HWUnitType idxHwUnit_u8)
{
#if (SPI_CFG_ENA_32_BIT == STD_ON)
    Spi_Prv_xHwUnit_tst * xHwUnit_pst       = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];
    uint32                xTrfTyp_u32       = xHwUnit_pst->xTrfTyp_u8;
    uint32                nrDmaTrf_u32      = 0uL;
    uint32                idxTxBuf_u32      = xHwUnit_pst->idxTxBuf_u16;
    uint32                nrData_u32        = xHwUnit_pst->nrData_u16;
    uint32 *              dataPrepBuf_pu32  = &(xHwUnit_pst->dataPrepBuf_au32[0u]);
    const void *          dataTx_pcv        = xHwUnit_pst->dataTx_pcv;
    Spi_DftDataType       xDftData_uo       = xHwUnit_pst->xDftData_uo;

    rba_Reg_DMA_Tcd_Reg_tst * xTcd_pst;
    uint32                    idxDmaChTx_u32;
    uint32                    idxDmaUnitTx_u32;
    boolean                   stPrepBufRld_b;

    // copy swapped data into the prepare buffer
    do
    {
        // copy swapped data into the prepare buffer
        dataPrepBuf_pu32[nrDmaTrf_u32] = Spi_PrvSwapTxData(Spi_PrvGetTxData(dataTx_pcv,
                                                                            (xTrfTyp_u32 & SPI_PRV_TRF_TYP_DOFF_MSK),
                                                                            idxTxBuf_u32,
                                                                            xDftData_uo));

        // increment TX buffer index (used for the complete transmission)
        idxTxBuf_u32++;

        // increment counter for current TX DMA transfer
        nrDmaTrf_u32++;

    } while (   (nrDmaTrf_u32 < SPI_CFG_SIZE_PREP_BUF)
             && (idxTxBuf_u32 < nrData_u32));

    // update TX buffer index
    xHwUnit_pst->idxTxBuf_u16 = (uint16)idxTxBuf_u32;

    // set up DMA to transfer data form prepare buffer to data FIFO

    // get TX DMA channel
    idxDmaChTx_u32   = xHwUnit_pst->idxDmaChTx_u8;
    idxDmaUnitTx_u32 = xHwUnit_pst->idxDmaUnitTx_u8;

    // set pointer to TCD of TX DMA channel
    xTcd_pst = &(eDMA_PTR(idxDmaUnitTx_u32)->TCD[idxDmaChTx_u32]);

    // (re-)set source address to the start of the prepare buffer
    /* MR12 RULE 11.4, 11.6 VIOLATION:
       The pointer is assigned to a register of type uint32 -> cast is required. */
    xTcd_pst->SADDR = (uint32)dataPrepBuf_pu32;

    // set number of TX words to transfer by DMA
    // -> multiply by 2 because 2 x 16bit DMA transfers are needed for each SPI word
    xTcd_pst->CITER_ELINKX = (uint16)( (0uL << RBA_REG_DMA_TCDx_CITER_ELINKNO_ELINK_POS)
                                     | ((nrDmaTrf_u32 * 2uL) << RBA_REG_DMA_TCDx_CITER_ELINKNO_CITER_POS));
    xTcd_pst->BITER_ELINKX = (uint16)( (0uL << RBA_REG_DMA_TCDx_BITER_ELINKNO_ELINK_POS)
                                     | ((nrDmaTrf_u32 * 2uL) << RBA_REG_DMA_TCDx_BITER_ELINKNO_BITER_POS));

    // check if a reload of the prepare buffer is necessary or not
    if (idxTxBuf_u32 >= nrData_u32)
    {
        // all TX data has fit into the prepare buffer
        // -> no reload is necessary
        stPrepBufRld_b = FALSE;
    }
    else
    {
        // not all TX data has fit into the prepare buffer
        // -> reload is necessary as soon as the prepare buffer is sent
        stPrepBufRld_b = TRUE;
    }

    // store the reload state
    xHwUnit_pst->stPrepBufRld_b = stPrepBufRld_b;

    // depending on reload state and asynchronous mode disable or enable interrupt after TX DMA completes
    if ((stPrepBufRld_b == FALSE) || (Spi_Prv_stIntrptMode_b == FALSE))
    {
        // reload of the prepare buffer is not necessary or interrupts are not used
        // -> do not trigger interrupt when TX DMA completes
        xTcd_pst->CSR = (uint16)
                        ( (0uL << RBA_REG_DMA_TCDx_CSR_BWC_POS)         // do not stall
                        | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS) // not used
                        | (0uL << RBA_REG_DMA_TCDx_CSR_DONE_POS)        // clear DONE flag
                        | (0uL << RBA_REG_DMA_TCDx_CSR_ACTIVE_POS)
                        | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS)  // no channel to channel linking
                        | (0uL << RBA_REG_DMA_TCDx_CSR_ESG_POS)         // no scatter/gather processing
                        | (1uL << RBA_REG_DMA_TCDx_CSR_DREQ_POS)        // disable requests after major loop
                        | (0uL << RBA_REG_DMA_TCDx_CSR_INTHALF_POS)     // no half-point interrupt
                        | (0uL << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS)    // no end-of-major-loop interrupt
                        | (0uL << RBA_REG_DMA_TCDx_CSR_START_POS));     // no initial SW service request
    }
    else
    {
        // reload of the prepare buffer is necessary and interrupts are used
        // -> trigger interrupt when TX DMA completes
        xTcd_pst->CSR = (uint16)
                        ( (0uL << RBA_REG_DMA_TCDx_CSR_BWC_POS)         // do not stall
                        | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS) // not used
                        | (0uL << RBA_REG_DMA_TCDx_CSR_DONE_POS)        // clear DONE flag
                        | (0uL << RBA_REG_DMA_TCDx_CSR_ACTIVE_POS)
                        | (0uL << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS)  // no channel to channel linking
                        | (0uL << RBA_REG_DMA_TCDx_CSR_ESG_POS)         // no scatter/gather processing
                        | (1uL << RBA_REG_DMA_TCDx_CSR_DREQ_POS)        // disable requests after major loop
                        | (0uL << RBA_REG_DMA_TCDx_CSR_INTHALF_POS)     // no half-point interrupt
                        | (1uL << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS)    // end-of-major-loop interrupt
                        | (0uL << RBA_REG_DMA_TCDx_CSR_START_POS));     // no initial SW service request
    }

    // acknowledge interrupt source
    // -> necessary in case this interface was called from ISR upon DMA interrupt
    eDMA_PTR(idxDmaUnitTx_u32)->CINT = (uint8)idxDmaChTx_u32;

    // enable HW requests for TX channel
    eDMA_PTR(idxDmaUnitTx_u32)->SERQ = (uint8)idxDmaChTx_u32;
#else
    // provide this interface even if it is technically not needed to be compatible with existing OS configurations
    // -> ToDo can be removed as soon as projects agree to configuration changes
    // -> parameter is not used
    (void)idxHwUnit_u8;
#endif
}
#endif


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Private interface to prepare the command FIFO.
 *
 * The function writes the upper 16bit of the PUSHR register containing the configuration info into the command FIFO.
 * It also sets up the CTARE registers used by the XSPI mode.
 *
 * \param xHwUnit_pcst  Pointer to the HW unit data structure for job specific settings.
 *
 * \param nrData_u32    Number of SPI words to transmit.
 *
 * \param stLstCh_b     Last channel status.
 *                      If the value is ::TRUE the last channel of the current job is prepared.
 ***********************************************************************************************************************
 */
static void Spi_PrvHwDpdtPrepCmdFifo(const Spi_Prv_xHwUnit_tst * xHwUnit_pcst,
                                     uint32                      nrData_u32,
                                     boolean                     stLstCh_b)
{
    rba_Reg_DSPI_tst *  adrPhyHwUnit_pst;
    uint32              adrPushr_u32;
    uint16              regPushrCfg_u16;

    // get base address of physical HW unit
    adrPhyHwUnit_pst = xHwUnit_pcst->adrPhyHwUnit_pst;

    // get configuration part for PUSHR register (to be placed in command FIFO)
    regPushrCfg_u16 = xHwUnit_pcst->regPushrCfg_u16;

    // get address of PUSHR register (used to enter data into the data FIFO)
    // -> this address is used below to achieve a 16bit write to the upper 16bit of the PUSHR register
    // -> construct using uint32 variable instead of direct cast is needed to remove compiler warning
    adrPushr_u32 = (uint32)&(adrPhyHwUnit_pst->PUSHR);

    // check if only one command FIFO entry is needed
    if ((xHwUnit_pcst->stSngTrf_b) || (stLstCh_b == FALSE) || (nrData_u32 == 1uL))
    {
        // only one command FIFO entry is needed because this channel...
        // ... uses single transmission mode (CONT = 0 for all words)
        // ... uses continuous transmission mode but it is not the last channel (CONT = 1 for all words)
        // ... uses continuous transmission mode but has only one word (CONT = 0 or 1 depending on last channel)

        uint32 regCtare0_u32;

        // set number of words in CTARE[0]
        // -> CTAR[0] is already set
        regCtare0_u32 = nrData_u32;

#if (SPI_CFG_ENA_32_BIT == STD_ON)
        // in case 32 bit transmission is used set the extended frame size bit
        if (xHwUnit_pcst->xTrfTyp_u8 == SPI_PRV_TRF_TYP_UINT32_DW32)
        {
            regCtare0_u32 |= rba_Reg_Mask(DSPI, CTAREx, CTAREx_FMSZE);
        }
#endif
        // write prepared value to CTARE[0] register
        adrPhyHwUnit_pst->CTARE[0u] = regCtare0_u32;

        // if this is the last transfer make sure to clear the CONT bit
        // -> necessary in case of continuous transmission with nrData_u16 = 1
        if (stLstCh_b)
        {
            // clear CONT bit
            regPushrCfg_u16 &= 0x7FFFu;
        }

        // write PUSHR config part to command FIFO
        // -> this references CTAR[0] by default
        // -> use 16bit write to upper 16bit of PUSHR register to fill the command FIFO
        *(volatile uint16*)adrPushr_u32 = regPushrCfg_u16;
    }
    else
    {
        // last continuous transfer with more than 1 word (CONT = 0 for the last word, CONT = 1 for all others)

        uint32 regCtare0_u32;
        uint32 regCtare1_u32;

        // set number of words in CTARE[0]
        // -> CTAR[0] and CTARE[0] are used for all words but the last
        regCtare0_u32 = nrData_u32 - 1uL;

        // set number of words in CTARE[1]
        // -> CTAR[1] and CTARE[1] are used for the last word
        regCtare1_u32 = 1uL;

#if (SPI_CFG_ENA_32_BIT == STD_ON)
        // in case 32 bit transmission is used set the extended frame size bit
        if (xHwUnit_pcst->xTrfTyp_u8 == SPI_PRV_TRF_TYP_UINT32_DW32)
        {
            regCtare0_u32 |= rba_Reg_Mask(DSPI, CTAREx, CTAREx_FMSZE);
            regCtare1_u32 |= rba_Reg_Mask(DSPI, CTAREx, CTAREx_FMSZE);
        }
#endif
        // write prepared values to CTARE registers
        adrPhyHwUnit_pst->CTARE[0u] = regCtare0_u32;
        adrPhyHwUnit_pst->CTARE[1u] = regCtare1_u32;

        // write first PUSHR config part to command FIFO
        // -> this references CTAR[0] by default
        // -> CONT bit is set by default (since this branch is only reached in case of continuous transmission)
        // -> use 16bit write to upper 16bit of PUSHR register to fill the command FIFO
        *(volatile uint16*)adrPushr_u32 = regPushrCfg_u16;

        // write last PUSHR config part to command FIFO
        // -> reference CTAR[1]
        // -> clear CONT bit as this is the last channel
        // -> use 16bit write to upper 16bit of PUSHR register to fill the command FIFO
        *(volatile uint16*)adrPushr_u32 = ((regPushrCfg_u16 | 0x1000u) & 0x7FFFu);
    }
}


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Private interface to set the data FIFO.
 *
 * The function writes data to the lower 16bit of the PUSHR register. In case data width > 16bit the data is split
 * into two half words and written back to back into the data FIFO, 1st the lower 16bits and 2nd the upper 16bits.
 *
 * \param adrPhyHwUnit_pcst Pointer to the physical HW unit.
 *
 * \param dataTx_pcv        Pointer to a transmit data buffer.
 *                          If the pointer is ::NULL_PTR xDftData_uo is used as transmit data.
 *
 * \param xTrfTyp_u32       Transfer type (uint8, uint16 or uint32).
 *
 * \param idxTxBuf_u32      Index of TX buffer.
 *
 * \param xDftData_u32      Default data to be used if dataTx_pcv is ::NULL_PTR.
 ***********************************************************************************************************************
 */
static void Spi_PrvHwDpdtSetDataFifo(const rba_Reg_DSPI_tst * adrPhyHwUnit_pcst,
                                     const void *             dataTx_pcv,
                                     uint32                   xTrfTyp_u32,
                                     uint32                   idxTxBuf_u32,
                                     uint32                   xDftData_u32)
{
    uint32 adrPushr_u32;
    uint32 dataTx_u32;

    // get address of PUSHR register (used to enter data into the data FIFO)
    // -> this address is used below to achieve a 16bit write to the lower 16bit of the PUSHR register
    // -> construct using uint32 variable instead of direct cast is needed to remove compiler warning
    adrPushr_u32 = (uint32)&(adrPhyHwUnit_pcst->PUSHR);

    // get the next data word to be transmitted
    // -> the index for the TX buffer is hard-coded to 0 because the 1st word shall be transmitted
    dataTx_u32 = Spi_PrvGetTxData(dataTx_pcv,
                                  (xTrfTyp_u32 & SPI_PRV_TRF_TYP_DOFF_MSK),
                                  idxTxBuf_u32,
                                  xDftData_u32);

    // put TX data into the data FIFO
#if (SPI_CFG_ENA_32_BIT == STD_ON)
    if (xTrfTyp_u32 != SPI_PRV_TRF_TYP_UINT32_DW32)
#endif
    {
        // data width is <= 16bit
        // -> 1 data FIFO entry is used per SPI word

        // write lower 16bit of TX data to data FIFO
        // -> use 16bit write to lower 16bit of PUSHR register to fill the data FIFO
        *(volatile uint16*)(adrPushr_u32 + 2uL) = (uint16)dataTx_u32;
    }
#if (SPI_CFG_ENA_32_BIT == STD_ON)
    else
    {
        // data width is > 16 bit
        // -> 2 data FIFO entries are used per SPI word (1st lower half word, 2nd upper half word)

        // write lower 16bit of TX data to data FIFO
        // -> use 16bit write to lower 16bit of PUSHR register to fill the data FIFO
        *(volatile uint16*)(adrPushr_u32 + 2uL) = (uint16)dataTx_u32;

        // write upper 16bit of TX data to data FIFO
        // -> use 16bit write to lower 16bit of PUSHR register to fill the data FIFO
        *(volatile uint16*)(adrPushr_u32 + 2uL) = (uint16)(dataTx_u32 >> 16uL);
    }
#endif

}

#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"

#if ((SPI_LEVEL_DELIVERED == 0u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent private interface to transmit a channel in synchronous mode (blocking call).
 *
 * The function initiates a synchronous transmission on the selected HW unit. This is a blocking call which will return
 * after the last data word has been transmitted. The transmission is done in polling mode and does not use DMA or
 * interrupts.
 * Before this function is called for a new job it is necessary to call Spi_PrvHwDpdtPrepJob to prepare the HW unit.
 *
 * This API is only present if SpiLevelDelivered is configured to level 0 or level 2.
 *
 * \param idxHwUnit_u8  This parameter selects the logical HW unit to be used for the transfer.
 *
 * \param dataTx_pcv    Pointer to the transmit data buffer.
 *                      If the pointer is ::NULL_PTR the default data xDftData_uo is used as transmit data.
 *
 * \param dataRx_pv     Pointer to the receive data buffer.
 *                      If this pointer is ::NULL_PTR the received data is ignored.
 *
 * \param nrData_u16    Number of words to transmit.
 *
 * \param xDftData_uo   This parameter defines the default data which is used for transmission if dataTx_pcv
 *                      is ::NULL_PTR. Otherwise the value is ignored.
 *
 * \param stLstCh_b     Last channel status.
 *                      If the value is ::TRUE the last channel of the current job is transmitted.
 *
 * \return The function returns ::E_OK if the operation was successful.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_PrvHwDpdtTransmitChSync(Spi_HWUnitType idxHwUnit_u8,
                                           const void * dataTx_pcv,
                                           void * dataRx_pv,
                                           Spi_NumberOfDataType nrData_u16,
                                           Spi_DftDataType xDftData_uo,
                                           boolean stLstCh_b)
{
    rba_Reg_DSPI_tst *    adrPhyHwUnit_pst;
    uint32                xTrfTyp_u32;
    Spi_Prv_xHwUnit_tst * xHwUnit_pst;

    uint32 idxRxData_u32 = 0uL;
    uint32 idxTxData_u32 = 0uL;

    // parameter check for idxHwUnit_u8 is omitted intentionally to safe resources
    // -> this interface is called internally by the HW independent layer
    // -> idxHwUnit_u8 validity at this point is ensured by the configuration processors

    // get pointer to HW unit state info for faster access
    xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // get base address of physical HW unit
    adrPhyHwUnit_pst = xHwUnit_pst->adrPhyHwUnit_pst;

    // get transfer type
    xTrfTyp_u32 = xHwUnit_pst->xTrfTyp_u8;

    // prepare command FIFO for transmission of the channel
    Spi_PrvHwDpdtPrepCmdFifo(xHwUnit_pst, nrData_u16, stLstCh_b);

    // handle TX and RX data
#ifdef SPI_CFG_ENA_CS_EMULN
    // check for CS emulation
    if ((xHwUnit_pst->stCsEmuln_b == FALSE) || (xHwUnit_pst->stSngTrf_b == FALSE))
#endif
    {
        // no CS emulation or CS emulation with continuous transmission mode
        // -> use FIFOs
        // -> this ensures that there are no additional gaps between SPI words of a channel since the next
        //    SPI word to transmit is available in the FIFO

#ifdef SPI_CFG_ENA_CS_EMULN
        // select emulated CS if the current job uses CS emulation
        if (xHwUnit_pst->stCsEmuln_b)
        {
            // select emulated CS
            // -> this selects the emulated CS at the start of transmission in case of continuous transmission mode
            // -> it is done for all channels regardless if the emulated CS is already selected or not
            // -> selecting an already selected CS is not a problem
            Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioSelLvl_u8);
        }
#endif

        while (idxRxData_u32 < nrData_u16)
        {
            uint32 regStatus_u32;

            // get FIFO states
            regStatus_u32 = adrPhyHwUnit_pst->SR;

            // handle receive data

            // check if there are new entries in the RX FIFO
            if ((regStatus_u32 & rba_Reg_Mask(DSPI, SR, SR_RXCTR)) != 0uL)
            {
                // read and store RX data
                Spi_PrvStoreRxData(adrPhyHwUnit_pst->POPR,
                                   dataRx_pv,
                                   (xTrfTyp_u32 & SPI_PRV_TRF_TYP_DOFF_MSK),
                                   idxRxData_u32);

                idxRxData_u32++;
            }

            // handle transmit data

            // check if more data needs to be transmitted and if there are at least 2 entries available in the TX FIFO
            // -> info: FIFO size is 4
            // -> 2 entries are needed to support data width > 16bit
            if ((idxTxData_u32 < nrData_u16) &&
                (((regStatus_u32 & rba_Reg_Mask(DSPI, SR, SR_TXCTR)) >> rba_Reg_Shift(DSPI, SR, SR_TXCTR)) < 2uL))
            {
                // put TX data into the data FIFO
                Spi_PrvHwDpdtSetDataFifo(adrPhyHwUnit_pst,
                                         dataTx_pcv,
                                         xTrfTyp_u32,
                                         idxTxData_u32,
                                         xDftData_uo);

                idxTxData_u32++;
            }

            // waist some time to prevent continuous polling of the DSPI status register
            // -> continuous polling of the DSPI status register would cause heavy internal bus load
            //    and therefore also affect the other CPUs in a multi core system as well as the DMA
            Mcu_Rb_WaitNop(16uL);
        }

#ifdef SPI_CFG_ENA_CS_EMULN
        // deselect emulated CS if this is the last channel of the current job and CS emulation is used
        if (stLstCh_b && xHwUnit_pst->stCsEmuln_b)
        {
            uint32 tiStrtTicks_u32;

            // deselect emulated CS
            // -> but first wait for trailing delay
            tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();
            while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiTrailDlyTicks_u16)
            {
                // waist some time to prevent continuous polling of the system timer
                // -> continuous polling of the system timer would cause heavy internal bus load
                //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                Mcu_Rb_WaitNop(8uL);
            }

            // deselect emulated CS
            Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioDeSelLvl_u8);

            // capture system ticks just after deselection of CS
            // -> this must be done immediately after deselecting the emulated CS
            tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();

            // disable CS emulation
            xHwUnit_pst->stCsEmuln_b = FALSE;

            // wait until inactive delay has passed
            while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiInactDlyTicks_u16)
            {
                // waist some time to prevent continuous polling of the system timer
                // -> continuous polling of the system timer would cause heavy internal bus load
                //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                Mcu_Rb_WaitNop(8uL);
            }
        }
#endif
    }
#ifdef SPI_CFG_ENA_CS_EMULN
    else
    {
        // CS emulation with transmission mode single
        // -> FIFOs are not filled completely because manual control of CS pin is necessary in-between SPI words

        while (idxRxData_u32 < nrData_u16)
        {
            uint32 tiStrtTicks_u32;

            // select emulated CS
            Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioSelLvl_u8);

            // clear the RFDF flag
            // -> this flag will be used to wait for the received word
            adrPhyHwUnit_pst->SR = rba_Reg_Mask(DSPI, SR, SR_RFDF);

            // put TX data into the data FIFO
            // -> since FIFO is only holding the data for one SPI word at a time it is not necessary to check
            //    if there is enough space in the FIFO
            Spi_PrvHwDpdtSetDataFifo(adrPhyHwUnit_pst,
                                     dataTx_pcv,
                                     xTrfTyp_u32,
                                     idxTxData_u32,
                                     xDftData_uo);

            idxTxData_u32++;

            // wait for completion of transmission
            while ((adrPhyHwUnit_pst->SR & rba_Reg_Mask(DSPI, SR, SR_RFDF)) == 0uL)
            {
                // waist some time to prevent continuous polling of the DSPI status register
                // -> continuous polling of the DSPI status register would cause heavy internal bus load
                //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                Mcu_Rb_WaitNop(16uL);
            }

            // deselect emulated CS
            // -> but first wait for trailing delay
            tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();

            // wait until trailing delay has passed
            while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiTrailDlyTicks_u16)
            {
                // waist some time to prevent continuous polling of the system timer
                // -> continuous polling of the system timer would cause heavy internal bus load
                //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                Mcu_Rb_WaitNop(8uL);
            }

            // deselect emulated CS
            Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioDeSelLvl_u8);

            // capture system ticks just after deselection of CS
            // -> this must be done immediately after deselecting the emulated CS
            tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();

            // read and store RX data
            Spi_PrvStoreRxData(adrPhyHwUnit_pst->POPR,
                               dataRx_pv,
                               (xTrfTyp_u32 & SPI_PRV_TRF_TYP_DOFF_MSK),
                               idxRxData_u32);

            idxRxData_u32++;

            // wait until inactive delay has passed
            while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiInactDlyTicks_u16)
            {
                // waist some time to prevent continuous polling of the system timer
                // -> continuous polling of the system timer would cause heavy internal bus load
                //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                Mcu_Rb_WaitNop(8uL);
            }
        }

        // disable CS emulation if this is the last channel of the current job
        // -> CS emulation will be set again if necessary for the next job
        if (stLstCh_b)
        {
            xHwUnit_pst->stCsEmuln_b = FALSE;
        }
    }
#endif

    return(E_OK);
}
#endif


#ifdef SPI_CFG_RB_SHDWN_TRANSMIT_API
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Interface for RAM and interrupt free transmission of a single SPI word to a single device.
 *
 * The function is enabled by configuration tag SpiRbShDwnTransmit in container SpiExternalDevice of the desired
 * SPI device. It can only be enabled once.
 * The function is hard coded to be suitable for that SPI device. This includes CS, timing, baudrate, SPI bus.
 * This hard coding allows to use no RAM at all. Therefore this interface may be called while a RAM test is ongoing.
 * The function will return after the transmission is complete. No interrupts are used.
 *
 * \param dataTx_uo     SPI word to be transmitted
 *
 * \return Returns the received SPI word.
 ***********************************************************************************************************************
 */
Spi_DataType Spi_PrvHwDpdtShDwnTransmit(Spi_DataType dataTx_uo)
{
    rba_Reg_DSPI_tst * adrPhyHwUnit_pst;
    uint32             regMcr_u32;

    // get base address of HW unit
    adrPhyHwUnit_pst = &SPI_CFG_SHDWN_TRANSMIT_HW_UNIT;

    // read MCR and set halt and FIFO flush bits
    regMcr_u32 = adrPhyHwUnit_pst->MCR;
    regMcr_u32 |= rba_Reg_Mask(DSPI, MCR, MCR_CLR_TXF)
                | rba_Reg_Mask(DSPI, MCR, MCR_CLR_RXF)
                | rba_Reg_Mask(DSPI, MCR, MCR_HALT);

    // flush RX and TX FIFO
    adrPhyHwUnit_pst->MCR = regMcr_u32;

    // flush RX and TX FIFO again to clear shift register data
    adrPhyHwUnit_pst->MCR = regMcr_u32;

    // clear flags
    adrPhyHwUnit_pst->SR = rba_Reg_Mask(DSPI, SR, SR_TCF)
                         | rba_Reg_Mask(DSPI, SR, SR_EOQF)
                         | rba_Reg_Mask(DSPI, SR, SR_TFUF)
                         | rba_Reg_Mask(DSPI, SR, SR_TFFF)
                         | rba_Reg_Mask(DSPI, SR, SR_RFOF)
                         | rba_Reg_Mask(DSPI, SR, SR_RFDF);

    // configure transfer
    adrPhyHwUnit_pst->CTAR[0u] = SPI_CFG_SHDWN_TRANSMIT_REG_CTAR;

    // disable SPI DMA read/write FIFO requests (and all other interrupts)
    adrPhyHwUnit_pst->RSER = 0uL;

    // clear HALT to enable transfer as soon as data is put into TX FIFO
    adrPhyHwUnit_pst->MCR &= (uint32)~rba_Reg_Mask(DSPI, MCR, MCR_HALT);

    // start transmission
    adrPhyHwUnit_pst->PUSHR = SPI_CFG_SHDWN_TRANSMIT_REG_PUSHR | (uint32)dataTx_uo;

    // wait for transmission to be completed
    while ((adrPhyHwUnit_pst->SR & rba_Reg_Mask(DSPI, SR, SR_RXCTR)) == 0uL)
    {
        // intentionally left blank
    }

    // return received value
    return((Spi_DataType)adrPhyHwUnit_pst->POPR);
}
#endif


#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Check if the specified hardware unit has finished a transfer.
 *
 * This function may be called while interrupts are disabled to do the asynchronous handshake.
 * It must not be called while interrupts are enabled.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param idxHwUnit_u8  This parameter selects the hardware unit.
 ***********************************************************************************************************************
 */
void Spi_PrvHwDpdtChkHwUnitSt(Spi_HWUnitType idxHwUnit_u8)
{
    // get pointer to HW unit state info
    Spi_Prv_xHwUnit_tst * xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // get current handler/driver state
    uint32 stHwUnit_u32 = xHwUnit_pst->stHwUnit_vu8;

    // parameter check for idxHwUnit_u8 is omitted intentionally to safe resources
    // -> this interface is called internally by the HW independent layer
    // -> the HW independent layer already ensures that the asynchronous mode is polling (not interrupt)
    // -> idxHwUnit_u8 validity at this point is ensured by the caller as the interface is only called for
    //    a busy HW unit and the HW unit can only be busy if it is present

    // check if handler is in state to finish a channel
    if (stHwUnit_u32 == SPI_PRV_ST_ASYNC_FIN_CH)
    {
        // check if an ongoing channel is finished
        // -> a set DONE flag indicates that the DMA transfer of the RX channel is finished
        if ((  eDMA_PTR(xHwUnit_pst->idxDmaUnitRx_u8)->TCD[xHwUnit_pst->idxDmaChRx_u8].CSR
             & rba_Reg_Mask(DMA, TCD_CSR, TCDx_CSR_DONE)) != 0uL)
        {
            // no need to clear DONE flag here, it will be cleared where interrupts are acknowledged by the handler

            // call the handler to finish the channel
            Spi_PrvHndlr(idxHwUnit_u8);
        }
    }

    // check if a new queue entry needs to be processed
    else if (stHwUnit_u32 == SPI_PRV_ST_ASYNC_CHK_QUE)
    {
        // call the handler to process the new queue entry
        Spi_PrvHndlr(idxHwUnit_u8);
    }

#ifdef SPI_CFG_ENA_CS_EMULN
    // check if handler is in state to process CS emulation
    // -> this state is only active in case CS emulation AND single transmission mode is used
    // -> this check is done before the next check below because it is only one condition to check and
    //    if CS emulation is used it is more likely that this condition will be true rather than the next
    else if (stHwUnit_u32 == SPI_PRV_ST_ASYNC_PROC_CS_EMU)
    {
        // handler is in state to process CS emulation

        // get base address of physical HW unit
        rba_Reg_DSPI_tst * adrPhyHwUnit_pst = xHwUnit_pst->adrPhyHwUnit_pst;

        // check if the previous frame has been transmitted
        if ((adrPhyHwUnit_pst->SR & rba_Reg_Mask(DSPI, SR, SR_TCF)) != 0uL)
        {
            // call handler to process the next SPI word using CS emulation
            Spi_PrvHndlr(idxHwUnit_u8);
        }
    }
#endif

    // mandatory else branch
    else
    {
        // nothing to do here as the HW unit is obviously not yet ready for the next state
    }

#if (SPI_CFG_ENA_32_BIT == STD_ON)
    // check if Spi_PrvHwDpdtPrepTx() needs to be called
    // -> precondition: not all TX words are copied yet and TX DMA is done
    if (   (xHwUnit_pst->stPrepBufRld_b)
        && ((  eDMA_PTR(xHwUnit_pst->idxDmaUnitTx_u8)->TCD[xHwUnit_pst->idxDmaChTx_u8].CSR
             & rba_Reg_Mask(DMA, TCD_CSR, TCDx_CSR_DONE)) != 0uL))
    {
        // no need to clear DONE flag here, it will be cleared when the next TX copy round is prepared below

        // call Spi_PrvHwDpdtPrepTx() for the next TX copy round
        Spi_PrvHwDpdtPrepTx(idxHwUnit_u8);
    }
#endif
}
#endif

#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Check if the specified hardware unit has detected a transfer error during asynchronous transmission.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param idxHwUnit_u8  This parameter selects the hardware unit.
 *
 * \return Returns ::E_OK if no error was detected.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_PrvHwDpdtChkAsyncErr(Spi_HWUnitType idxHwUnit_u8)
{
    (void)idxHwUnit_u8;

    // nothing to check

    return(E_OK);
}
#endif


#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent private interface to trigger a SW interrupt to start the SPI queue handler.
 *
 * This interface is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param idxHwUnit_u8  This parameter selects the HW unit for which the SW interrupt shall be triggered.
 ***********************************************************************************************************************
 */
void Spi_PrvHwDpdtTrigHndlr(Spi_HWUnitType idxHwUnit_u8)
{
    // trigger SW interrupt to start handler
#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    // for ST device 3 plus cut1 it is necessary to use the correct INTC module
    // -> if this ST specific code is removed also remove #include "Os.h"
    if (Spi_Prv_xGlbHwUnitCfg_acst[idxHwUnit_u8].idOsCore_u8 == OS_CORE_ID_0)
    {
        INTC_1.SSCIR[Spi_Prv_xGlbHwUnitCfg_acst[idxHwUnit_u8].nrSwIntrpt_u8] =
            (uint8)(1uL << RBA_REG_INTC_SSCIRx_SET_POS);
    }
    else
    {
        INTC_0.SSCIR[Spi_Prv_xGlbHwUnitCfg_acst[idxHwUnit_u8].nrSwIntrpt_u8] =
            (uint8)(1uL << RBA_REG_INTC_SSCIRx_SET_POS);
    }
#else
    INTC.SSCIR[Spi_Prv_xGlbHwUnitCfg_acst[idxHwUnit_u8].nrSwIntrpt_u8] = (uint8)(1uL << RBA_REG_INTC_SSCIRx_SET_POS);
#endif
}
#endif


#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent private interface to acknowledge interrupts.
 *
 * This interface is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param idxHwUnit_u8  This parameter selects the HW unit for which the interrupts shall be acknowledged.
 ***********************************************************************************************************************
 */
void Spi_PrvHwDpdtAckIntrpts(Spi_HWUnitType idxHwUnit_u8)
{
    // get pointer to HW unit state info for faster access
    Spi_Prv_xHwUnit_tst * xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // get current HW unit state
    uint32 stHwUnit_u32 = xHwUnit_pst->stHwUnit_vu8;

    // acknowledge interrupts and flags depending on current HW unit state

    // check if handler is in state to check queue
    if (stHwUnit_u32 == SPI_PRV_ST_ASYNC_CHK_QUE)
    {
        // interrupt was caused by SW
#if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
        // for ST device 3 plus cut1 it is necessary to use the correct INTC module
        // -> if this ST specific code is removed also remove #include "Os.h"
        if (Spi_Prv_xGlbHwUnitCfg_acst[idxHwUnit_u8].idOsCore_u8 == OS_CORE_ID_0)
        {
            INTC_1.SSCIR[Spi_Prv_xGlbHwUnitCfg_acst[idxHwUnit_u8].nrSwIntrpt_u8] =
                (uint8)(1uL << RBA_REG_INTC_SSCIRx_CLR_POS);
        }
        else
        {
            INTC_0.SSCIR[Spi_Prv_xGlbHwUnitCfg_acst[idxHwUnit_u8].nrSwIntrpt_u8] =
                (uint8)(1uL << RBA_REG_INTC_SSCIRx_CLR_POS);
        }
#else
        INTC.SSCIR[Spi_Prv_xGlbHwUnitCfg_acst[idxHwUnit_u8].nrSwIntrpt_u8] =
            (uint8)(1uL << RBA_REG_INTC_SSCIRx_CLR_POS);
#endif
    }

    // check if handler is in state to finish a channel
    else if (stHwUnit_u32 == SPI_PRV_ST_ASYNC_FIN_CH)
    {
        // interrupt was caused by DMA
        eDMA_PTR(xHwUnit_pst->idxDmaUnitRx_u8)->CINT = xHwUnit_pst->idxDmaChRx_u8;

        // also clear DONE flag, needed here to be able to switch to polling mode during an ongoing transmission
        eDMA_PTR(xHwUnit_pst->idxDmaUnitRx_u8)->CDNE = xHwUnit_pst->idxDmaChRx_u8;

        // in case the transition from interrupt to polling mode is going on (using API Spi_RbSwtToPolling())
        // there is a chance that the DMA interrupt cleared above will be still pending in the interrupt controller
        // -> this is a known behavior of JDP, such a pending interrupt can not be cleared
        // -> this is not critical because
        //    - interrupts will no longer be active after Spi_RbSwtToPolling() is called
        //    - even if the SPI ISR is called the only fault reaction are two DET entries because of an unexpected state
    }

#ifdef SPI_CFG_ENA_CS_EMULN
    // check if handler is in state to process CS emulation
    else if (stHwUnit_u32 == SPI_PRV_ST_ASYNC_PROC_CS_EMU)
    {
        // get base address of physical HW unit
        rba_Reg_DSPI_tst * adrPhyHwUnit_pst = xHwUnit_pst->adrPhyHwUnit_pst;

        // interrupt was caused by DSPI (TCF)
        adrPhyHwUnit_pst->SR = rba_Reg_Mask(DSPI, SR, SR_TCF);
    }
#endif

    // found an unexpected interrupt source
    else
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        // report DET error as this branch should never be reached
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID,
                              SPI_APIID_PRV_HW_DPDT_ACK_INTRPTS, SPI_E_RB_INTRPT_SRC_UKWN);
#endif
    }
}
#endif


#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
#ifdef SPI_CFG_ENA_CS_EMULN
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Process next SPI word of a channel using CS emulation.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param idxHwUnit_u8  This parameter selects the hardware unit.
 ***********************************************************************************************************************
 */
void Spi_PrvHwDpdtCsEmulnProcCh(Spi_HWUnitType idxHwUnit_u8)
{
    Spi_Prv_xHwUnit_tst * xHwUnit_pst;
    rba_Reg_DSPI_tst *    adrPhyHwUnit_pst;
    uint32                tiStrtTicks_u32;
    uint32                dataTx_u32;
    uint32                idxTxBuf_u32;
    uint32                stHwUnit_u32;
    uint32                xTrfTyp_u32;
    uint32                adrPushr_u32;

    // get pointer to HW unit state info for faster access
    xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // deselect emulated CS
    // -> but first wait for trailing delay
    tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();
    while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiTrailDlyTicks_u16)
    {
        // waist some time to prevent continuous polling of the system timer
        // -> continuous polling of the system timer would cause heavy internal bus load
        //    and therefore also affect the other CPUs in a multi core system as well as the DMA
        Mcu_Rb_WaitNop(8uL);
    }

    // deselect emulated CS
    Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioDeSelLvl_u8);

    // capture system ticks just after deselection of CS
    // -> this must be done immediately after deselecting the emulated CS
    // -> this is the start time for the inactive delay
    // -> all other calculations shall be done below this line of code to do something useful during the wait
    tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();

    // get the index for the next word to be transmitted
    idxTxBuf_u32 = xHwUnit_pst->idxTxBuf_u16;

    // get base address of physical HW unit
    adrPhyHwUnit_pst = xHwUnit_pst->adrPhyHwUnit_pst;

    // get transfer type
    xTrfTyp_u32 = xHwUnit_pst->xTrfTyp_u8;

    // get the next data word to be transmitted
    dataTx_u32 = Spi_PrvGetTxData(xHwUnit_pst->dataTx_pcv,
                                  (xTrfTyp_u32 & SPI_PRV_TRF_TYP_DOFF_MSK),
                                  idxTxBuf_u32,
                                  xHwUnit_pst->xDftData_uo);

    idxTxBuf_u32++;

    // write back the incremented index for the next call of the handler ISR
    xHwUnit_pst->idxTxBuf_u16 = (uint16)idxTxBuf_u32;

    // check if this is the last word of the current channel
    if (idxTxBuf_u32 >= xHwUnit_pst->nrData_u16)
    {
        // the last word is about to be transmitted below
        // -> set next state to finish the channel
        // -> the final interrupt will be triggered by the RX DMA
        // -> it does not harm to clear the TCF_RE flag also in case async polling mode is used
        adrPhyHwUnit_pst->RSER &= (uint32)~rba_Reg_Mask(DSPI, RSER, RSER_TCF_RE);

        // set next state to finish the channel
        stHwUnit_u32 = SPI_PRV_ST_ASYNC_FIN_CH;
    }
    else
    {
        // keep state to process next word with CS emulation
        stHwUnit_u32 = SPI_PRV_ST_ASYNC_PROC_CS_EMU;
    }

    // set next state
    // -> write state even if it is not changed (allows better tracing)
    // -> use sequence point to ensure that all previous variables are written at this point
    // -> use sync write to ensure that the state (and all other variables) are written
    //    before the interrupt is triggered below
    RBA_BSWSRV_SET_SEQUENCE_POINT();
    rba_BswSrv_SyncWrite8(&(xHwUnit_pst->stHwUnit_vu8), (uint8)stHwUnit_u32);

    // get address of PUSHR register (used to enter data into the data FIFO)
    // -> construct using uint32 variable instead of direct cast is needed to remove compiler warning
    adrPushr_u32 = (uint32)&(adrPhyHwUnit_pst->PUSHR);

    // wait until inactive delay has passed
    while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiInactDlyTicks_u16)
    {
        // waist some time to prevent continuous polling of the system timer
        // -> continuous polling of the system timer would cause heavy internal bus load
        //    and therefore also affect the other CPUs in a multi core system as well as the DMA
        Mcu_Rb_WaitNop(8uL);
    }

    // select emulated CS
    Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioSelLvl_u8);

    // transmit next data word
    // -> this will result in an interrupt
    // -> Spi_PrvHwDpdtSetDataFifo() is not used here intentionally because to optimize runtime reading the data
    //    and writing to the FIFO must be split (see above for reading the data)
#if (SPI_CFG_ENA_32_BIT == STD_ON)
    if (xTrfTyp_u32 != SPI_PRV_TRF_TYP_UINT32_DW32)
#endif
    {
        // data width is <= 16bit
        // -> 1 data FIFO entry is used per SPI word

        // 16bit write to lower 16bit of PUSHR register to fill the data FIFO
        // -> use 16bit write to lower 16bit of PUSHR register to fill the data FIFO
        *(volatile uint16*)(adrPushr_u32 + 2uL) = (uint16)dataTx_u32;
    }
#if (SPI_CFG_ENA_32_BIT == STD_ON)
    else
    {
        // data width is > 16 bit
        // -> 2 data FIFO entries are used per SPI word (1st lower half word, 2nd upper half word)

        // write lower 16bit of TX data to data FIFO
        // -> use 16bit write to lower 16bit of PUSHR register to fill the data FIFO
        *(volatile uint16*)(adrPushr_u32 + 2uL) = (uint16)dataTx_u32;

        // write upper 16bit of TX data to data FIFO
        // -> use 16bit write to lower 16bit of PUSHR register to fill the data FIFO
        *(volatile uint16*)(adrPushr_u32 + 2uL) = (uint16)(dataTx_u32 >> 16uL);
    }
#endif

}


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Control emulated CS at the end of a channel
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param idxHwUnit_u8  This parameter selects the hardware unit that finished the transfer.
 ***********************************************************************************************************************
 */
void Spi_PrvHwDpdtCsEmulnEndCh(Spi_HWUnitType idxHwUnit_u8)
{
    Spi_Prv_xHwUnit_tst * xHwUnit_pst;

    // get pointer to HW unit state info for faster access
    xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // check if this is the last transfer of the job
    if (xHwUnit_pst->stLstCh_b)
    {
        uint32 tiStrtTicks_u32;

        // this is the last transfer
        // -> deselect emulated CS after the last channel
        // -> but first wait for trailing delay

        // wait for trailing delay
        tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();
        while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiTrailDlyTicks_u16)
        {
            // waist some time to prevent continuous polling of the system timer
            // -> continuous polling of the system timer would cause heavy internal bus load
            //    and therefore also affect the other CPUs in a multi core system as well as the DMA
            Mcu_Rb_WaitNop(8uL);
        }

        // deselect emulated CS
        // -> deselection of the emulated CS must be done here for both single and continuous transfer
        //    because we reached the end of the job
        Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioDeSelLvl_u8);

        // capture system ticks just after deselection of CS
        // -> this must be done immediately after deselecting the emulated CS
        tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();

        // disable CS emulation
        xHwUnit_pst->stCsEmuln_b = FALSE;

        // wait until inactive delay has passed
        while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiInactDlyTicks_u16)
        {
            // waist some time to prevent continuous polling of the system timer
            // -> continuous polling of the system timer would cause heavy internal bus load
            //    and therefore also affect the other CPUs in a multi core system as well as the DMA
            Mcu_Rb_WaitNop(8uL);
        }
    }
    else
    {
        // there are more channels to come

        if (xHwUnit_pst->stSngTrf_b)
        {
            uint32 tiStrtTicks_u32;

            // transmission mode is single
            // -> deselect emulated CS between between two channels
            // -> but first wait for trailing delay

            // wait for trailing delay
            tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();
            while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiTrailDlyTicks_u16)
            {
                // waist some time to prevent continuous polling of the system timer
                // -> continuous polling of the system timer would cause heavy internal bus load
                //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                Mcu_Rb_WaitNop(8uL);
            }

            // deselect emulated CS
            Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioDeSelLvl_u8);

            // capture system ticks just after deselection of CS
            // -> this must be done immediately after deselecting the emulated CS
            // -> this is the start time for the inactive delay
            tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();

            // wait until inactive delay has passed
            while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiInactDlyTicks_u16)
            {
                // waist some time to prevent continuous polling of the system timer
                // -> continuous polling of the system timer would cause heavy internal bus load
                //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                Mcu_Rb_WaitNop(8uL);
            }
        }
    }
}
#endif
#endif

#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"

// #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#endif

// #ifdef SPI_CFG_RB_SPI_IS_CONFIGURED
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
