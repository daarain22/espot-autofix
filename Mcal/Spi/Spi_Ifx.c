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
 * \file Spi_Ifx.c
 * \brief Implementation of the Infineon TC2xx family SPI functionality.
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

// code in this file is only valid for IFX family
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "Spi_Prv_Inl.h"


/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
*/

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
// dummy destination for DMA in case a NULL_PTR is given as destination buffer address
// -> rba_MemLay macro is used to ensure correct allocation for DMA usage
// -> Spi_DftDataType is used as this data type reflects the largest possible DMA transmission
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DftDataType, Spi_Prv_xRxDummy_uo);

RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint32, Spi_Prv_xTxInterBuf_au32[SPI_ABS_MAX_HWUNIT][2]);
#endif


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

    uint32 idxHwUnit_u32;

    for (idxHwUnit_u32 = 0uL; idxHwUnit_u32 < SPI_ABS_MAX_HWUNIT; idxHwUnit_u32++)
    {
        uint32 idxPhyHwUnit_u32;

        // get HW unit index
        idxPhyHwUnit_u32 = Spi_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].idxPhyHwUnit_u8;

        // check if HW configuration is active in this PB variant
        if (idxPhyHwUnit_u32 != SPI_PRV_IDX_PHY_HWUNIT_INVLD)
        {
            const Spi_Prv_xHwUnitCfg_tst * xHwUnitCfg_pcst = &Spi_Prv_xHwUnitCfg_pcst[idxHwUnit_u32];
            Spi_Prv_xHwUnit_tst *          xHwUnit_pst     = &Spi_Prv_xHwUnit_ast[idxHwUnit_u32];

            uint32  tiStrtTicks_u32;

            // initialize HW unit status to idle
            xHwUnit_pst->stHwUnit_vu8 = SPI_PRV_ST_IDLE;

            // enable QSPI clock -> enable QSPI HW module
            while (QSPI[idxPhyHwUnit_u32].CLC != 0uL)
            {
                Mcu_Rb_ResetEndInit();
                QSPI[idxPhyHwUnit_u32].CLC = 0uL;
                Mcu_Rb_SetEndInit();
            }

            // reset the QSPI module to get a defined state
            QSPI[idxPhyHwUnit_u32].GLOBALCON = 0xF0000000uL;

            // wait 5 system ticks (or longer) to ensure that the reset is complete
            tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();
            while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) <= 5uL)
            {
                // intentionally left blank, just wait for 5 ticks
            }

            // initialize QSPI module
            QSPI[idxPhyHwUnit_u32].PISEL      = xHwUnitCfg_pcst->regPiselMris_u8;
            QSPI[idxPhyHwUnit_u32].SSOC       = xHwUnitCfg_pcst->regSsoc_u32;
            QSPI[idxPhyHwUnit_u32].GLOBALCON1 = ( (1uL << RBA_REG_QSPI_GLOBALCON1_TXEN_POS) // enable TX interrupt
                                                | (1uL << RBA_REG_QSPI_GLOBALCON1_RXEN_POS) // enable RX interrupt
                                                | (1uL << RBA_REG_QSPI_GLOBALCON1_PT1EN_POS)// enable PT1 interrupt
                                                | (5uL << RBA_REG_QSPI_GLOBALCON1_PT1_POS));// PT1 = EOF (End Of Frame)
            QSPI[idxPhyHwUnit_u32].GLOBALCON  = xHwUnitCfg_pcst->regGlobalcon_u32;

            // store index of physical HW unit to reduce flash access in ISRs
            xHwUnit_pst->idxPhyHwUnit_u8 = (uint8)idxPhyHwUnit_u32;

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
            // get DMA units and channels and initialize DMA registers which are not changed during runtime
            {
                const Spi_Prv_xGlbHwUnitCfg_tst * xGlbHwUnitCfg_pcst = &Spi_Prv_xGlbHwUnitCfg_acst[idxHwUnit_u32];

                uint8 idxDmaUnit_u8;
                uint8 idxDmaCh_u8;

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

                    // set source address to RX FIFO
                    // -> this is fixed and not changed during runtime
                    DMA.CH[idxDmaCh_u8].SADR = (uint32)&QSPI[idxPhyHwUnit_u32].RXEXIT;

                    // connect QSPI with RX DMA channel
                    // -> also clear any pending requests
                    // -> SRN will be enabled later depending on state of SPI driver/handler
                    SRC.QSPI[idxPhyHwUnit_u32].RX
                        = ((uint32)idxDmaCh_u8 << RBA_REG_SRC_SRPN_POS) // service request priority number
                        | (3uL << RBA_REG_SRC_TOS_POS)                  // type of service (here: DMA)
                        | (1uL << RBA_REG_SRC_CLRR_POS)                 // clear pending request
                        | (1uL << RBA_REG_SRC_IOVCLR_POS)               // clear interrupt overflow bit
                        | (1uL << RBA_REG_SRC_SWSCLR_POS);              // clear SW sticky bit

                    // connect DMA RX channel with handler
                    // -> this is done by OS IRS configuration, no action required here

#ifdef SPI_CFG_ENA_CS_EMULN
                    // disable PT SRN used to trigger the handler in case CS emulation is used
                    // -> also clear any pending requests
                    // -> SRPN/TOS are no longer copied from SRC.DMACH because the CS emulation ISR
                    //    needs to be configured at OS in order that the OS knows all used SRNs
                    // -> SRN will be enabled just before a transmission to an emulated CS
                    SRC.QSPI[idxPhyHwUnit_u32].PT
                        = (SRC.QSPI[idxPhyHwUnit_u32].PT
                           & (uint32)(~(1uL << RBA_REG_SRC_SRE_POS)))   // disable SRN
                        | (1uL << RBA_REG_SRC_CLRR_POS)                 // clear pending request
                        | (1uL << RBA_REG_SRC_IOVCLR_POS)               // clear interrupt overflow bit
                        | (1uL << RBA_REG_SRC_SWSCLR_POS);              // clear SW sticky bit
#endif
                }

                // get DMA module and channel for TX1 channel
                if (rba_Dma_GetIdx(xGlbHwUnitCfg_pcst->idxTx1_en, &idxDmaUnit_u8, &idxDmaCh_u8) != E_OK)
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
                    xHwUnit_pst->idxDmaUnitTx1_u8 = idxDmaUnit_u8;
                    xHwUnit_pst->idxDmaChTx1_u8   = idxDmaCh_u8;

                    // connect QSPI with TX DMA channel
                    // -> also clear any pending requests
                    // -> SRN will be enabled later depending on state of SPI driver/handler
                    SRC.QSPI[idxPhyHwUnit_u32].TX
                        = ((uint32)idxDmaCh_u8 << RBA_REG_SRC_SRPN_POS) // service request priority number
                        | (3uL << RBA_REG_SRC_TOS_POS)                  // type of service (here: DMA)
                        | (1uL << RBA_REG_SRC_CLRR_POS)                 // clear pending request
                        | (1uL << RBA_REG_SRC_IOVCLR_POS)               // clear interrupt overflow bit
                        | (1uL << RBA_REG_SRC_SWSCLR_POS);              // clear SW sticky bit
                }

                // get DMA module and channel for TX2 channel
                if (rba_Dma_GetIdx(xGlbHwUnitCfg_pcst->idxTx2_en, &idxDmaUnit_u8, &idxDmaCh_u8) != E_OK)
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
                    xHwUnit_pst->idxDmaUnitTx2_u8 = idxDmaUnit_u8;
                    xHwUnit_pst->idxDmaChTx2_u8   = idxDmaCh_u8;
                }

                // in case all DMA channels are valid ...
                if (stRet == E_OK)
                {
                    // ... connect 1st and 2nd TX DMA
                    // -> also clear any pending requests
                    // -> enabled SRN

                    uint32 idxDmaChTx1_u32 = xHwUnit_pst->idxDmaChTx1_u8;
                    uint32 idxDmaChTx2_u32 = xHwUnit_pst->idxDmaChTx2_u8;

                    SRC.DMACH[idxDmaChTx1_u32]
                        = (idxDmaChTx2_u32 << RBA_REG_SRC_SRPN_POS)     // service request priority number
                        | (3uL << RBA_REG_SRC_TOS_POS)                  // type of service (here: DMA)
                        | (1uL << RBA_REG_SRC_CLRR_POS)                 // clear pending request
                        | (1uL << RBA_REG_SRC_IOVCLR_POS)               // clear interrupt overflow bit
                        | (1uL << RBA_REG_SRC_SWSCLR_POS)               // clear SW sticky bit
                        | (1uL << RBA_REG_SRC_SRE_POS);                 // enable SRN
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
    uint32                      idxPhyHwUnit_u32;
    uint32                      idxEcon_u32;
    const Spi_Prv_xDevCfg_tst * xDevCfg_pcst;
    Spi_Prv_xHwUnit_tst *       xHwUnit_pst;
    uint32                      regBacon_u32;
    uint32                      idxDevCfg_u32;

    // parameter checks for idxHwUnit_u8 and idxJob_uo are omitted intentionally to safe resources
    // -> this interface is called internally by the HW independent layer
    // -> idxHwUnit_u8 and idxJob_uo validity at this point is ensured by the configuration processors

    // get device index
    idxDevCfg_u32 = Spi_Prv_xJobCfg_pcst[idxJob_uo].idxDevCfg_u8;

    // get pointer to device configuration and HW unit state info
    xDevCfg_pcst = &Spi_Prv_xDevCfg_acst[idxDevCfg_u32];
    xHwUnit_pst  = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // get index of the physical HW unit
    idxPhyHwUnit_u32 = xHwUnit_pst->idxPhyHwUnit_u8;

    // get BACON register value
    regBacon_u32 = xDevCfg_pcst->regBacon_u32;

    // only use the lower 3 bits of bit field CS to determine the ECON index because CS 8 to 15 use ECON0 to 7
    idxEcon_u32 = (regBacon_u32 & 0x70000000uL) >> 28uL;
    QSPI[idxPhyHwUnit_u32].ECON[idxEcon_u32] = xDevCfg_pcst->regEcon_u16;

    // store job specific BACON register value for usage during transmission
    xHwUnit_pst->regBacon_u32 = regBacon_u32;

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
        xHwUnit_pst->tiInactDlyTicks_u16 = (uint16)((MCU_RB_TICKS_PER_US_U32 * xDevCfg_pcst->tiInactDly_u16) / 1000uL);

        // extract transmission mode from BACON value (LAST bit)
        // -> TRUE := single, FALSE := continuous
        if ((regBacon_u32 & rba_Reg_Mask(QSPI, BACON, BACON_LAST)) != 0uL)
        {
            xHwUnit_pst->stSngTrf_b = TRUE;
        }
        else
        {
            xHwUnit_pst->stSngTrf_b = FALSE;
        }
    }
#endif

    // store transfer type for usage during transmission
    xHwUnit_pst->xTrfTyp_u8 = xDevCfg_pcst->xTrfTyp_u8;

    if (stSyncTrf_b)
    {
        // synchronous transfer

        // disconnect QSPI from DMA channel
        // -> disable SRN
        SRC.QSPI[idxPhyHwUnit_u32].RX &= (uint32)(~(1uL << RBA_REG_SRC_SRE_POS));
        SRC.QSPI[idxPhyHwUnit_u32].TX &= (uint32)(~(1uL << RBA_REG_SRC_SRE_POS));
    }
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
    else
    {
        // asynchronous transfer

        // get RX DMA indices
        uint32 idxDmaChRx_u32 = xHwUnit_pst->idxDmaChRx_u8;

        // connect QSPI RX with DMA RX channel
        // -> type of service and priority is set during initialization
        // -> enable SRN and clear pending requests
        SRC.QSPI[idxPhyHwUnit_u32].RX |= (1uL << RBA_REG_SRC_SRE_POS)       // enable SRN
                                       | (1uL << RBA_REG_SRC_CLRR_POS);     // clear pending request

        // connect QSPI TX with DMA TX channel
        // -> type of service and priority is set during initialization
        // -> enable SRN and clear pending requests
        SRC.QSPI[idxPhyHwUnit_u32].TX |= (1uL << RBA_REG_SRC_SRE_POS)       // enable SRN
                                       | (1uL << RBA_REG_SRC_CLRR_POS);     // clear pending request

        // depending on asynchronous mode (interrupt or polling) enable interrupts or not
        if (Spi_Prv_stIntrptMode_b)
        {
            // enable interrupt after DMA RX completion
            DMA.CH[idxDmaChRx_u32].ADICR
                = ( (0uL << RBA_REG_DMA_ADICRx_IRDV_POS)    // set interrupt raise detect value to 0
                  | (2uL << RBA_REG_DMA_ADICRx_INTCT_POS)   // raise interrupt on end of transaction (TCOUNT == IRDV)
                  | (1uL << RBA_REG_DMA_ADICRx_DCBE_POS)    // enable destination circular buffer
                  | (1uL << RBA_REG_DMA_ADICRx_SCBE_POS)    // enable source circular buffer
                  | (0uL << RBA_REG_DMA_ADICRx_CBLD_POS)    // set destination circular buffer to minimum size
                                                            // -> do not modify destination address if DCBE  = 1
                  | (0uL << RBA_REG_DMA_ADICRx_CBLS_POS)    // set source circular buffer to minimum size
                                                            // -> do not modify source address if SCBE  = 1
                  | (1uL << RBA_REG_DMA_ADICRx_INCD_POS)    // increment destination address
                  | (0uL << RBA_REG_DMA_ADICRx_DMF_POS)     // destination address offset = 1 x CHDW
                  | (1uL << RBA_REG_DMA_ADICRx_INCS_POS)    // increment source address
                  | (0uL << RBA_REG_DMA_ADICRx_SMF_POS));   // source address offset = 1 x CHDW
        }
        else
        {
            // do not enable interrupt after DMA RX completion
            DMA.CH[idxDmaChRx_u32].ADICR
                = ( (0uL << RBA_REG_DMA_ADICRx_IRDV_POS)    // set interrupt raise detect value to 0
                  | (0uL << RBA_REG_DMA_ADICRx_INTCT_POS)   // no interrupt on end of transaction (TCOUNT == IRDV)
                  | (1uL << RBA_REG_DMA_ADICRx_DCBE_POS)    // enable destination circular buffer
                  | (1uL << RBA_REG_DMA_ADICRx_SCBE_POS)    // enable source circular buffer
                  | (0uL << RBA_REG_DMA_ADICRx_CBLD_POS)    // set destination circular buffer to minimum size
                                                            // -> do not modify destination address if DCBE  = 1
                  | (0uL << RBA_REG_DMA_ADICRx_CBLS_POS)    // set source circular buffer to minimum size
                                                            // -> do not modify source address if SCBE  = 1
                  | (1uL << RBA_REG_DMA_ADICRx_INCD_POS)    // increment destination address
                  | (0uL << RBA_REG_DMA_ADICRx_DMF_POS)     // destination address offset = 1 x CHDW
                  | (1uL << RBA_REG_DMA_ADICRx_INCS_POS)    // increment source address
                  | (0uL << RBA_REG_DMA_ADICRx_SMF_POS));   // source address offset = 1 x CHDW
        }

        // clear ICH flag
        DMA.CH[idxDmaChRx_u32].CHCSR = (1uL << RBA_REG_DMA_CHCSRx_CICH_POS);
    }
#endif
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
    Spi_Prv_xHwUnit_tst * xHwUnit_pst;
    uint32                idxPhyHwUnit_u32;
    uint32                idxDmaChRx_u32;
    uint32                idxDmaChTx1_u32;
    uint32                idxDmaChTx2_u32;
    uint32                regBacon_u32;
    uint32                xTrfTyp_u32;
    boolean               stEndCont_b;

    // parameter check for idxHwUnit_u8 is omitted intentionally to safe resources
    // -> this interface is called internally by the HW independent layer
    // -> idxHwUnit_u8 validity at this point is ensured by the configuration processors

    // get pointer to HW unit state info for faster access
    xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // get HW unit index
    idxPhyHwUnit_u32 = xHwUnit_pst->idxPhyHwUnit_u8;

#ifdef SPI_CFG_ENA_CS_EMULN
    // select emulated CS if the current job uses CS emulation
    if (xHwUnit_pst->stCsEmuln_b)
    {
        // select emulated CS
        // -> this selects the emulated CS at the start of transmission
        // -> it is done for all channels regardless if the emulated CS is already selected or not
        // -> selecting an already selected CS is not a problem
        Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioSelLvl_u8);

        // clear the EOF flag (clear PT1 flag because EOF will be signaled on PT1)
        // -> EOF will be set after the trailing delay of the word which has LAST=1
        // -> this flag will be used to wait for the trailing delay before deselecting the emulated CS
        QSPI[idxPhyHwUnit_u32].FLAGSCLEAR = rba_Reg_Mask(QSPI, FLAGSCLEAR, FLAGSCLEAR_PT1C);
    }
#endif

    // get the transfer type
    // -> the transfer type value corresponds directly to the required DMA channel data width value
    xTrfTyp_u32 = xHwUnit_pst->xTrfTyp_u8;

    //------------------------------------------------------------------------------------------------------------------
    // setup RX

    // get RX DMA channel
    idxDmaChRx_u32 = xHwUnit_pst->idxDmaChRx_u8;

    // setup dynamic parts of RX DMA channel
    if (dataRx_pv != NULL_PTR)
    {
        /* MR12 RULE 11.4, 11.6 VIOLATION:
           The pointer is assigned to a register of type uint32 -> cast is required. */
        DMA.CH[idxDmaChRx_u32].DADR = (uint32)dataRx_pv;

        // disable destination circular buffer
        DMA.CH[idxDmaChRx_u32].ADICR &= (uint32)~(1uL << RBA_REG_DMA_ADICRx_DCBE_POS);
    }
    else
    {
        /* MR12 RULE 11.4, 11.6 VIOLATION:
           The pointer is assigned to a register of type uint32 -> cast is required. */
        DMA.CH[idxDmaChRx_u32].DADR = (uint32)&Spi_Prv_xRxDummy_uo;

        // enable destination circular buffer
        // -> with CBLD = 0 the destination address is not changed
        DMA.CH[idxDmaChRx_u32].ADICR |= (1uL << RBA_REG_DMA_ADICRx_DCBE_POS);
    }

    // set number of words to transfer and channel data width
    DMA.CH[idxDmaChRx_u32].CHCFGR
        = ( (0uL                << RBA_REG_DMA_CHCFGRx_DMAPRIO_POS) // choose low DMA priority
          | (0uL                << RBA_REG_DMA_CHCFGRx_PRSEL_POS)   // use HW trigger
          | (0uL                << RBA_REG_DMA_CHCFGRx_PATSEL_POS)  // disable pattern selection
          | (xTrfTyp_u32        << RBA_REG_DMA_CHCFGRx_CHDW_POS)    // set channel data width
          | (0uL                << RBA_REG_DMA_CHCFGRx_CHMODE_POS)  // channel operation mode is single
          | (0uL                << RBA_REG_DMA_CHCFGRx_RROAT_POS)   // transfer request required for each transfer
          | (0uL                << RBA_REG_DMA_CHCFGRx_BLKM_POS)    // 1 DMA move per transfer
          | ((uint32)nrData_u16 << RBA_REG_DMA_CHCFGRx_TREL_POS));  // number of transfers per transaction

    // enable HW requests for RX channel
    DMA.TSR[idxDmaChRx_u32] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);

    //------------------------------------------------------------------------------------------------------------------
    // setup TX

    // get BACON value
    // -> will be modified below in case of continuous transmission mode and last transfer
    regBacon_u32 = xHwUnit_pst->regBacon_u32;

#ifdef SPI_CFG_ENA_CS_EMULN
    if ((xHwUnit_pst->stCsEmuln_b == FALSE) || (xHwUnit_pst->stSngTrf_b == FALSE))
#endif
    {
        // no CS emulation used or continuous transfer
        // -> setup TX1 DMA channel

        // prepare DMA address and interrupt control register with common bit field settings
        // -> bit field INTCT will be modified below depending on if TX2 DMA channel is required or not
        // -> bit field SCBE will be modified below depending on TX data buffer pointer
        uint32 regTx1Adicr_u32
            = ( (0uL << RBA_REG_DMA_ADICRx_IRDV_POS)    // set interrupt raise detect value to 0
              | (0uL << RBA_REG_DMA_ADICRx_INTCT_POS)   // no interrupt on end of transaction (TCOUNT == IRDV)
                                                        // -> may be changed below to "raise interrupt"
              | (1uL << RBA_REG_DMA_ADICRx_DCBE_POS)    // enable destination circular buffer
              | (0uL << RBA_REG_DMA_ADICRx_SCBE_POS)    // disable source circular buffer
                                                        // -> may be changed below to "enable"
              | (0uL << RBA_REG_DMA_ADICRx_CBLD_POS)    // set destination circular buffer to minimum size
                                                        // -> do not modify destination address if DCBE  = 1
              | (0uL << RBA_REG_DMA_ADICRx_CBLS_POS)    // set source circular buffer to minimum size
                                                        // -> do not modify source address if SCBE  = 1
              | (1uL << RBA_REG_DMA_ADICRx_INCD_POS)    // increment destination address
              | (0uL << RBA_REG_DMA_ADICRx_DMF_POS)     // destination address offset = 1 x CHDW
              | (1uL << RBA_REG_DMA_ADICRx_INCS_POS)    // increment source address
              | (0uL << RBA_REG_DMA_ADICRx_SMF_POS));   // source address offset = 1 x CHDW

        // prepare DMA channel configuration register with common bit field settings
        // -> bit field TREL will be modified below depending on if TX2 DMA channel is required or not
        uint32 regTx1Chcfgr_u32
            = ( (0uL         << RBA_REG_DMA_CHCFGRx_DMAPRIO_POS)    // choose low DMA priority
              | (0uL         << RBA_REG_DMA_CHCFGRx_PRSEL_POS)      // use HW trigger
              | (0uL         << RBA_REG_DMA_CHCFGRx_PATSEL_POS)     // disable pattern selection
              | (xTrfTyp_u32 << RBA_REG_DMA_CHCFGRx_CHDW_POS)       // set channel data width
              | (0uL         << RBA_REG_DMA_CHCFGRx_CHMODE_POS)     // channel operation mode is single
              | (0uL         << RBA_REG_DMA_CHCFGRx_RROAT_POS)      // transfer request required for each transfer
              | (0uL         << RBA_REG_DMA_CHCFGRx_BLKM_POS)       // 1 DMA move per transfer
              | (0uL         << RBA_REG_DMA_CHCFGRx_TREL_POS));     // number of transfers per transaction

        // get TX1 DMA channel
        idxDmaChTx1_u32 = xHwUnit_pst->idxDmaChTx1_u8;

        // make sure that LAST = 1 in case only 1 SPI word shall be transmitted and it's the last channel of a job
        if ((nrData_u16 == 1u) && (xHwUnit_pst->stLstCh_b))
        {
            // set LAST = 1
            regBacon_u32 |= rba_Reg_Mask(QSPI, BACON, BACON_LAST);
        }

        // get status if this is the end of a job with continuous transmission mode
        // -> end continuous mode
        // -> stEndCont_b is not TRUE in case nrData_u16 == 1 (see above, where LAST is set to 1)
        stEndCont_b = ((boolean)(   (regBacon_u32 & rba_Reg_Mask(QSPI, BACON, BACON_LAST)) == 0uL)
                                 && (xHwUnit_pst->stLstCh_b));

        // set destination address to QSPI FIFO entry for data
        /* MR12 RULE 11.4, 11.6 VIOLATION:
           The pointer is assigned to a register of type uint32 -> cast is required. */
        DMA.CH[idxDmaChTx1_u32].DADR = (uint32)&QSPI[idxPhyHwUnit_u32].DATAENTRY[0u];

        // check if TX data buffer is present
        if (dataTx_pcv != NULL_PTR)
        {
            // TX data buffer is present -> use it

            // set source address to TX data buffer
            /* MR12 RULE 11.4, 11.6 VIOLATION:
               The pointer is assigned to a register of type uint32 -> cast is required. */
            DMA.CH[idxDmaChTx1_u32].SADR = (uint32)dataTx_pcv;

            // no need to change prepared DMA address and interrupt control register

            if (stEndCont_b)
            {
                // transmission mode continuous and last transfer
                // -> prepare last TX SPI word in intermediate buffer used by TX2 DMA channel
                // -> use Spi_PrvGetTxData() to reuse transfer type handling code although default data will
                //    never be used here since we are in the branch where the TX buffer is defined
                Spi_Prv_xTxInterBuf_au32[idxHwUnit_u8][1u] = Spi_PrvGetTxData(dataTx_pcv,
                                                                              xTrfTyp_u32,
                                                                              (nrData_u16 - 1u),
                                                                              0uL);
            }
        }
        else
        {
            // TX data buffer is not present -> use default data

            // set default data in intermediate TX buffer, this will also be used by TX2 DMA channel if required
            Spi_Prv_xTxInterBuf_au32[idxHwUnit_u8][1u] = xDftData_uo;

            // set source address to intermediate TX buffer
            /* MR12 RULE 11.4, 11.6 VIOLATION:
               The pointer is assigned to a register of type uint32 -> cast is required. */
            DMA.CH[idxDmaChTx1_u32].SADR = (uint32)&Spi_Prv_xTxInterBuf_au32[idxHwUnit_u8][1u];

            // enable source circular buffer to not modify the source address
            regTx1Adicr_u32 |= (1uL << RBA_REG_DMA_ADICRx_SCBE_POS);
        }

        if (stEndCont_b)
        {
            // transmission mode continuous and nrData_u16 > 1 and last transfer
            // -> end continuous transmission
            // -> setup TX2 DMA channel to update the configuration before the last transfer
            // -> TX2 DMA channel will also transfer the last word to the QSPI data FIFO

            // prepare number of data for TX1 DMA channel
            // -> -1 because the last word is transferred by TX2
            // -> result will always be positive (>= 1) as nrData_u16 is > 1 at this point
            uint32 nrTx1Data_u32 = nrData_u16 - 1u;

            // prepare BACON value with LAST set in intermediate buffer used for TX2 DMA channel
            Spi_Prv_xTxInterBuf_au32[idxHwUnit_u8][0u] = regBacon_u32 | rba_Reg_Mask(QSPI, BACON, BACON_LAST);

            // TX1 channel shall trigger TX2 channel
            // -> raise interrupt on end of transaction (TCOUNT == IRDV)
            regTx1Adicr_u32 |= (2uL << RBA_REG_DMA_ADICRx_INTCT_POS);

            // set number of SPI words to transfer for TX1 channel
            regTx1Chcfgr_u32 |= (nrTx1Data_u32 << RBA_REG_DMA_CHCFGRx_TREL_POS);

            // setup TX2 DMA channel
            // -> always 32bit, 2 moves, increment source and destination

            // get TX2 DMA channel
            idxDmaChTx2_u32 = xHwUnit_pst->idxDmaChTx2_u8;

            /* MR12 RULE 11.4, 11.6 VIOLATION:
               The pointer is assigned to a register of type uint32 -> cast is required. */
            DMA.CH[idxDmaChTx2_u32].SADR = (uint32)&Spi_Prv_xTxInterBuf_au32[idxHwUnit_u8][0u];
            DMA.CH[idxDmaChTx2_u32].DADR = (uint32)&QSPI[idxPhyHwUnit_u32].BACONENTRY;

            DMA.CH[idxDmaChTx2_u32].ADICR
                = ( (0uL << RBA_REG_DMA_ADICRx_IRDV_POS)        // set interrupt raise detect value to 0
                  | (0uL << RBA_REG_DMA_ADICRx_INTCT_POS)       // no interrupt on end of transaction (TCOUNT == IRDV)
                  | (0uL << RBA_REG_DMA_ADICRx_DCBE_POS)        // disable destination circular buffer
                  | (0uL << RBA_REG_DMA_ADICRx_SCBE_POS)        // disable source circular buffer
                  | (0uL << RBA_REG_DMA_ADICRx_CBLD_POS)        // destination circular buffer not used
                  | (0uL << RBA_REG_DMA_ADICRx_CBLS_POS)        // source circular buffer not used
                  | (1uL << RBA_REG_DMA_ADICRx_INCD_POS)        // increment destination address
                  | (0uL << RBA_REG_DMA_ADICRx_DMF_POS)         // destination address offset = 1 x CHDW
                  | (1uL << RBA_REG_DMA_ADICRx_INCS_POS)        // increment source address
                  | (0uL << RBA_REG_DMA_ADICRx_SMF_POS));       // source address offset = 1 x CHDW

            DMA.CH[idxDmaChTx2_u32].CHCFGR
                = ( (0uL << RBA_REG_DMA_CHCFGRx_DMAPRIO_POS)    // choose low DMA priority
                  | (0uL << RBA_REG_DMA_CHCFGRx_PRSEL_POS)      // use HW trigger
                  | (0uL << RBA_REG_DMA_CHCFGRx_PATSEL_POS)     // disable pattern selection
                  | (2uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)       // set channel data width to 32bit
                  | (0uL << RBA_REG_DMA_CHCFGRx_CHMODE_POS)     // channel operation mode is single
                  | (0uL << RBA_REG_DMA_CHCFGRx_RROAT_POS)      // transfer request required for each transfer
                  | (1uL << RBA_REG_DMA_CHCFGRx_BLKM_POS)       // 2 moves per transfer
                  | (1uL << RBA_REG_DMA_CHCFGRx_TREL_POS));     // 1 transfer per transaction

            // enable HW requests for TX2 channel
            DMA.TSR[idxDmaChTx2_u32] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);
        }
        else
        {
            // transmission mode single or nrData_u16 == 1 or not last transfer
            // -> do not setup TX2 DMA channel

            // no need to change prepared DMA address and interrupt control register

            // set number of SPI words to transfer for TX1 channel
            regTx1Chcfgr_u32 |= ((uint32)nrData_u16 << RBA_REG_DMA_CHCFGRx_TREL_POS);
        }

        // complete TX1 configuration
        DMA.CH[idxDmaChTx1_u32].ADICR  = regTx1Adicr_u32;
        DMA.CH[idxDmaChTx1_u32].CHCFGR = regTx1Chcfgr_u32;

        // enable HW requests for TX1 channel
        DMA.TSR[idxDmaChTx1_u32] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);

        // start transfer by writing to BACONENTRY
        // -> this will cause a read from the FIFO and trigger the TX DMA channel to copy the data to the FIFO
        QSPI[idxPhyHwUnit_u32].BACONENTRY = regBacon_u32;
    }
#ifdef SPI_CFG_ENA_CS_EMULN
    else
    {
        // CS emulation in single transfer mode

        // check if more than one word has to be transmitted
        if (nrData_u16 > 1u)
        {
            // yes, there is more than one word to be transmitted

            // in case interrupt mode is active ...
            if (Spi_Prv_stIntrptMode_b)
            {
                // ... enable SRN used for CS emulation
                // -> type of service and priority is set during initialization
                // -> enable SRN and clear pending requests
                // -> if polling mode is active the state switch will be handled by Spi_MainFunction_Handling()
                // -> the corresponding EOF status flag is already cleared at point of CS selection
                SRC.QSPI[idxPhyHwUnit_u32].PT |= (1uL << RBA_REG_SRC_SRE_POS)   // enable SRN
                                               | (1uL << RBA_REG_SRC_CLRR_POS); // clear pending request
            }

            // set number of words to be transmitted for usage in CS emulation state
            xHwUnit_pst->nrData_u16 = nrData_u16;

            // set index to access the transmit data to 1 for usage in CS emulation state
            // -> the 1st word will be transmitted below
            xHwUnit_pst->idxTxBuf_u16 = 1u;

            // store TX data pointer for usage in CS emulation state
            xHwUnit_pst->dataTx_pcv = dataTx_pcv;

            // store default data for usage in CS emulation state
            xHwUnit_pst->xDftData_uo = xDftData_uo;

            // set state to process the emulated CS
            // -> use sequence point to ensure that all previous variables are written at this point
            // -> use sync write to ensure that the state (and all other variables) are written
            //    before the interrupt is triggered below
            RBA_BSWSRV_SET_SEQUENCE_POINT();
            rba_BswSrv_SyncWrite8(&(xHwUnit_pst->stHwUnit_vu8), SPI_PRV_ST_ASYNC_PROC_CS_EMU);
        }

        // set BACON by writing to BACONENTRY
        QSPI[idxPhyHwUnit_u32].BACONENTRY = regBacon_u32;

        // transmit the 1st word (taken from TX buffer index 0)
        QSPI[idxPhyHwUnit_u32].DATAENTRY[0u] = Spi_PrvGetTxData(dataTx_pcv,
                                                                xTrfTyp_u32,
                                                                0uL,
                                                                xDftData_uo);
    }
#endif
}
#endif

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
 * The function initiates a synchronous transmission on the selected HW unit. This is a blocking call whch will return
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
    Spi_Prv_xHwUnit_tst * xHwUnit_pst;
    uint32                idxPhyHwUnit_u32;
    uint32                regBacon_u32;
    uint32                xTrfTyp_u32;

    uint32 idxRxData_u32 = 0uL;
    uint32 idxTxData_u32 = 0uL;

    // parameter check for idxHwUnit_u8 is omitted intentionally to safe resources
    // -> this interface is called internally by the HW independent layer
    // -> idxHwUnit_u8 validity at this point is ensured by the configuration processors

    // get pointer to HW unit state info for faster access
    xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // get index of physical HW unit
    idxPhyHwUnit_u32 = xHwUnit_pst->idxPhyHwUnit_u8;

    // get BACON value
    regBacon_u32 = xHwUnit_pst->regBacon_u32;

    // set initial BACON value
    QSPI[idxPhyHwUnit_u32].BACONENTRY = regBacon_u32;

    // get transfer type
    xTrfTyp_u32 = xHwUnit_pst->xTrfTyp_u8;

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

            // clear the EOF flag (clear PT1 flag because EOF will be signaled on PT1)
            // -> EOF will be set after the trailing delay of the last word (which has LAST=1)
            // -> this flag will be used to wait for the trailing delay after the last transfer
            QSPI[idxPhyHwUnit_u32].FLAGSCLEAR = rba_Reg_Mask(QSPI, FLAGSCLEAR, FLAGSCLEAR_PT1C);
        }
#endif

        while (idxRxData_u32 < nrData_u16)
        {
            uint32 regStatus_u32;

            // get FIFO states
            regStatus_u32 = QSPI[idxPhyHwUnit_u32].STATUS;

            // handle receive data

            // check if there are new entries in the RX FIFO
            if ((regStatus_u32 & rba_Reg_Mask(QSPI, STATUS, STATUS_RXFIFOLEVEL)) != 0uL)
            {
                // read and store RX data
                Spi_PrvStoreRxData(QSPI[idxPhyHwUnit_u32].RXEXIT,
                                   dataRx_pv,
                                   xTrfTyp_u32,
                                   idxRxData_u32);

                idxRxData_u32++;
            }

            // handle transmit data

            // check if more data needs to be transmitted and if there is at least 1 entry available in the TX FIFO
            // -> info: FIFO size is 4
            if ((idxTxData_u32 < nrData_u16) &&
                (((regStatus_u32 & rba_Reg_Mask(QSPI, STATUS, STATUS_TXFIFOLEVEL))
                  >> rba_Reg_Shift(QSPI, STATUS, STATUS_TXFIFOLEVEL)) < 3uL))
            {
                // in case this is the last word of the last channel ...
                if (stLstCh_b && (idxTxData_u32 == (uint32)(nrData_u16 - 1u)))
                {
                    // ... set the LAST flag in the BACON register
                    // -> this would not be necessary for single transmission mode as LAST is already set
                    //    but it also does not harm therefore there is no need to add a condition for that
                    QSPI[idxPhyHwUnit_u32].BACONENTRY = (regBacon_u32 | rba_Reg_Mask(QSPI, BACON, BACON_LAST));
                }

                // get and write TX data into data entry of TX FIFO
                QSPI[idxPhyHwUnit_u32].DATAENTRY[0u] = Spi_PrvGetTxData(dataTx_pcv,
                                                                        xTrfTyp_u32,
                                                                        idxTxData_u32,
                                                                        xDftData_uo);

                idxTxData_u32++;
            }

            // waist some time to prevent continuous polling of the QSPI status register
            // -> continuous polling of the QSPI status register would cause heavy internal bus load
            //    and therefore also affect the other CPUs in a multi core system as well as the DMA
            Mcu_Rb_WaitNop(16uL);
        }

#ifdef SPI_CFG_ENA_CS_EMULN
        // deselect emulated CS if this is the last channel of the current job and CS emulation is used
        if (stLstCh_b && xHwUnit_pst->stCsEmuln_b)
        {
            uint32 tiStrtTicks_u32;

            // deselect emulated CS
            // -> but first wait for EOF flag (PT1) which signals that the trailing delay has been finished
            while ((QSPI[idxPhyHwUnit_u32].STATUS & rba_Reg_Mask(QSPI, STATUS, STATUS_PT1F)) == 0uL)
            {
                // waist some time to prevent continuous polling of the QSPI status register
                // -> continuous polling of the QSPI status register would cause heavy internal bus load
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

            // clear the EOF flag (PT1 flag as EOF will be signaled on PT1)
            // -> this flag will be used to wait for the trailing delay
            QSPI[idxPhyHwUnit_u32].FLAGSCLEAR = rba_Reg_Mask(QSPI, FLAGSCLEAR, FLAGSCLEAR_PT1C);

            // get and write TX data into data entry of TX FIFO
            QSPI[idxPhyHwUnit_u32].DATAENTRY[0u] = Spi_PrvGetTxData(dataTx_pcv,
                                                                    xTrfTyp_u32,
                                                                    idxTxData_u32,
                                                                    xDftData_uo);

            idxTxData_u32++;

            // deselect emulated CS
            // -> but first wait for EOF flag (PT1) which signals that the trailing delay has been finished
            while ((QSPI[idxPhyHwUnit_u32].STATUS & rba_Reg_Mask(QSPI, STATUS, STATUS_PT1F)) == 0uL)
            {
                // waist some time to prevent continuous polling of the QSPI status register
                // -> continuous polling of the QSPI status register would cause heavy internal bus load
                //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                Mcu_Rb_WaitNop(8uL);
            }

            // deselect emulated CS
            Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioDeSelLvl_u8);

            // capture system ticks just after deselection of CS
            // -> this must be done immediately after deselecting the emulated CS
            tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();

            // read and store RX data
            Spi_PrvStoreRxData(QSPI[idxPhyHwUnit_u32].RXEXIT,
                               dataRx_pv,
                               xTrfTyp_u32,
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
    uint32 idxPhyHwUnit_u32 = SPI_CFG_SHDWN_TRANSMIT_PHY_HW_UNIT;

    // set ECON register
    QSPI[idxPhyHwUnit_u32].ECON[SPI_CFG_SHDWN_TRANSMIT_REG_IDX_ECON] = SPI_CFG_SHDWN_TRANSMIT_REG_ECON;

    // disable service request nodes
    SRC.QSPI[idxPhyHwUnit_u32].RX &= (uint32)(~(1uL << RBA_REG_SRC_SRE_POS));
    SRC.QSPI[idxPhyHwUnit_u32].TX &= (uint32)(~(1uL << RBA_REG_SRC_SRE_POS));
    SRC.QSPI[idxPhyHwUnit_u32].PT &= (uint32)(~(1uL << RBA_REG_SRC_SRE_POS));

    // set BACON register
    QSPI[idxPhyHwUnit_u32].BACONENTRY = SPI_CFG_SHDWN_TRANSMIT_REG_BACON;

    // set transmit data
    // -> as BACON is already set, this will start the transmission
    QSPI[idxPhyHwUnit_u32].DATAENTRY[0u] = (uint32)dataTx_uo;

    // wait for transmission to be completed
    while ((QSPI[idxPhyHwUnit_u32].STATUS & rba_Reg_Mask(QSPI, STATUS, STATUS_RXFIFOLEVEL)) == 0uL)
    {
        // intentionally left blank
    }

    // return received value
    return ((Spi_DataType)QSPI[idxPhyHwUnit_u32].RXEXIT);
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
        // -> a set ICH flag indicates that the DMA transfer of the RX channel is finished
        if ((DMA.CH[xHwUnit_pst->idxDmaChRx_u8].CHCSR & (1uL << RBA_REG_DMA_CHCSRx_ICH_POS)) != 0uL)
        {
            // ICH flag will be cleared by the handler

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
    else if (stHwUnit_u32 == SPI_PRV_ST_ASYNC_PROC_CS_EMU)
    {
        // check if EOF flag is set (EOF is mapped to PT1)
        // -> this indicated that the end of frame is reached and the next SPI word with emulated CS can be sent
        if ((QSPI[xHwUnit_pst->idxPhyHwUnit_u8].STATUS & rba_Reg_Mask(QSPI, STATUS, STATUS_PT1F)) != 0uL)
        {
            // EOF flag will be cleared by the handler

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
    // get pointer to HW unit state info for faster access
    Spi_Prv_xHwUnit_tst * xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // trigger Rx DMA SRN to start handler by interrupt
    SRC.DMACH[xHwUnit_pst->idxDmaChRx_u8] |= RBA_REG_SRC_SETR_MSK;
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
    // -> for IFX there is no need to acknowledge SRNs because they are acknowledged by HW

    // check if handler is in state to check queue
    if (stHwUnit_u32 == SPI_PRV_ST_ASYNC_CHK_QUE)
    {
        // nothing to do for IFX
        // -> branch is present for compatibility purposes with JDP and also to be able to report
        //    an unexpected interrupt source to DET (see final else branch)
    }

    // check if handler is in state to finish a channel
    else if (stHwUnit_u32 == SPI_PRV_ST_ASYNC_FIN_CH)
    {
        // clear ICH flag of the RX DMA channel
        DMA.CH[xHwUnit_pst->idxDmaChRx_u8].CHCSR = (1uL << RBA_REG_DMA_CHCSRx_CICH_POS);

        // in case the transition from interrupt to polling mode is going on (using API Spi_RbSwtToPolling())
        // a pending interrupt may remain in the DMA SRN
        // -> this is the same behavior as with JDP, but for JDP it is not possible to clear the pending interrupt
        // -> this is not critical because
        //    - interrupts will no longer be active after Spi_RbSwtToPolling() is called
        //    - even if the SPI ISR is called the only fault reaction are two DET entries because of an unexpected state
        // -> to safe runtime during normal operation the decision is to not clear the pending interrupt in the DMA SRN
    }

#ifdef SPI_CFG_ENA_CS_EMULN
    // check if handler is in state to process CS emulation
    else if (stHwUnit_u32 == SPI_PRV_ST_ASYNC_PROC_CS_EMU)
    {
        // clear the EOF flag
        QSPI[xHwUnit_pst->idxPhyHwUnit_u8].FLAGSCLEAR = rba_Reg_Mask(QSPI, FLAGSCLEAR, FLAGSCLEAR_PT1C);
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
    uint32                idxPhyHwUnit_u32;
    uint32                tiStrtTicks_u32;
    uint32                regDataEntry_u32;
    uint32                idxTxBuf_u32;
    uint32                stHwUnit_u32;

    // get pointer to HW unit state info for faster access
    xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // deselect emulated CS
    // -> this must be done as early as possible in this ISR as the trailing delay has already passed (handled by HW)
    Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioDeSelLvl_u8);

    // capture system ticks just after deselection of CS
    // -> this must be done immediately after deselecting the emulated CS
    // -> this is the start time for the inactive delay
    // -> all other calculations shall be done below this line of code to do something useful during the wait
    tiStrtTicks_u32 = Mcu_Rb_GetSysTicks();

    // get the index for the next word to be transmitted
    idxTxBuf_u32 = xHwUnit_pst->idxTxBuf_u16;

    // get HW unit index
    idxPhyHwUnit_u32 = xHwUnit_pst->idxPhyHwUnit_u8;

    // get the next data word to be transmitted
    regDataEntry_u32 = Spi_PrvGetTxData(xHwUnit_pst->dataTx_pcv,
                                        xHwUnit_pst->xTrfTyp_u8,
                                        idxTxBuf_u32,
                                        xHwUnit_pst->xDftData_uo);

    idxTxBuf_u32++;

    // write back the incremented index for the next call of the handler ISR
    xHwUnit_pst->idxTxBuf_u16 = (uint16)idxTxBuf_u32;

    // clear the EOF flag (PT1 flag as EOF will be signaled on PT1)
    // -> this flag will be used to wait for the trailing delay in Spi_PrvHwDpdtCsEmulnEndCh()
    // -> this flag will also be used in case of async polling mode with transmission mode single
    QSPI[idxPhyHwUnit_u32].FLAGSCLEAR = rba_Reg_Mask(QSPI, FLAGSCLEAR, FLAGSCLEAR_PT1C);

    // check if this is the last word of the current channel
    if (idxTxBuf_u32 >= xHwUnit_pst->nrData_u16)
    {
        // the last word is about to be transmitted below
        // -> the final interrupt will be triggered by the RX DMA
        // -> therefore disable the PT SRN by clearing the SRE flag
        // -> it does not harm to clear the SRE flag also in case async polling mode is used
        SRC.QSPI[idxPhyHwUnit_u32].PT &= (uint32)(~(1uL << RBA_REG_SRC_SRE_POS));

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

    // wait until inactive delay has passed
    while ((Mcu_Rb_GetSysTicks() - tiStrtTicks_u32) < xHwUnit_pst->tiInactDlyTicks_u16)
    {
        // waist some time to prevent continuous polling of the system timer
        // -> continuous polling of the system timer would cause heavy internal bus load
        //    and therefore also affect the other CPUs in a multi core system as well as the DMA
        Mcu_Rb_WaitNop(8);
    }

    // select emulated CS
    Dio_WriteChannel(xHwUnit_pst->idDio_u16, xHwUnit_pst->xDioSelLvl_u8);

    // transmit next data word
    // -> this will result in an interrupt
    QSPI[idxPhyHwUnit_u32].DATAENTRY[0u] = regDataEntry_u32;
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
    uint32                idxPhyHwUnit_u32;

    // get pointer to HW unit state info for faster access
    xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // get index of physical HW unit
    idxPhyHwUnit_u32 = xHwUnit_pst->idxPhyHwUnit_u8;

    // check if this is the last channel of the job
    if (xHwUnit_pst->stLstCh_b)
    {
        uint32 tiStrtTicks_u32;

        // this is the last channel
        // -> deselect emulated CS after the last channel (regardless of transmission mode)
        // -> but first wait for trailing delay because this function is reached upon a DMA interrupt which may be
        //    triggered before the trailing delay has finished

        // wait for EOF flag (PT1) which signals that the trailing delay has been finished
        while ((QSPI[idxPhyHwUnit_u32].STATUS & rba_Reg_Mask(QSPI, STATUS, STATUS_PT1F)) == 0uL)
        {
            // waist some time to prevent continuous polling of the QSPI status register
            // -> continuous polling of the QSPI status register would cause heavy internal bus load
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
        // -> take care of CS in case of single transmission mode where a deselect between each SPI word is required

        if (xHwUnit_pst->stSngTrf_b)
        {
            uint32 tiStrtTicks_u32;

            // transmission mode is single
            // -> deselect emulated CS between between two channels
            // -> but first wait for trailing delay because this function is reached upon a DMA interrupt which may be
            //    triggered before the trailing delay has finished

            // wait for EOF flag (PT1) which signals that the trailing delay has been finished
            while ((QSPI[idxPhyHwUnit_u32].STATUS & rba_Reg_Mask(QSPI, STATUS, STATUS_PT1F)) == 0uL)
            {
                // waist some time to prevent continuous polling of the QSPI status register
                // -> continuous polling of the QSPI status register would cause heavy internal bus load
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

// #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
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
