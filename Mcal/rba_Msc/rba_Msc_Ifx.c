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

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)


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
    uint32 idxPhyHwUnit_u32 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].idxPhyHwUnit_u8;

    // enable MSC clock -> enable MSC HW module
    while (MSC[idxPhyHwUnit_u32].CLC != 0uL)
    {
        Mcu_Rb_ResetEndInit();
        MSC[idxPhyHwUnit_u32].CLC = 0uL;
        Mcu_Rb_SetEndInit();
    }

    // set fractional divider
    Mcu_Rb_ResetEndInit();
    MSC[idxPhyHwUnit_u32].FDR = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regFdr_u32;
    Mcu_Rb_SetEndInit();

    // pre-initialize OCR
    // -> this will ensure that the internal MSC bus signals are set to the correct idle polarity
    // -> do not start continuous clock yet, because downstream shall not be activated here
    MSC[idxPhyHwUnit_u32].OCR = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regOcrIni_u32;

    // initialize MSC registers related to data frames
    // -> this includes signal values and multiplexer settings
    MSC[idxPhyHwUnit_u32].DD     = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDd_u32;
    MSC[idxPhyHwUnit_u32].DSDSL  = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDsdsl_u32;
    MSC[idxPhyHwUnit_u32].DSDSH  = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDsdsh_u32;
#ifdef RBA_MSC_CFG_ENA_64_BIT_EXTN
    MSC[idxPhyHwUnit_u32].DDE    = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDde_u32;
    MSC[idxPhyHwUnit_u32].DSDSLE = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDsdsle_u32;
    MSC[idxPhyHwUnit_u32].DSDSHE = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDsdshe_u32;
#endif
    MSC[idxPhyHwUnit_u32].ICR    = (3uL << RBA_REG_MSC_ICR_EDIP_POS)    // select SR3 (not used) for data frame int.
                                 | (1uL << RBA_REG_MSC_ICR_EDIE_POS);   // enable data frame interrupt
    MSC[idxPhyHwUnit_u32].DSS    = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDss_u32;
    MSC[idxPhyHwUnit_u32].DSCE   = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDsce_u32;

    // disable MSC SRN SR0 by clearing SRE
    SRC.MSC[idxPhyHwUnit_u32].SR0 &= (uint32)~RBA_REG_SRC_SRE_MSK;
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
    uint32 idxPhyHwUnit_u32 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].idxPhyHwUnit_u8;

    // enable continuous clock for downstream
    MSC[idxPhyHwUnit_u32].OCR = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regOcrPostPortIni_u32;

    // by writing DSC the MSC downstream is fully activated and starts to send continuous data frames
    MSC[idxPhyHwUnit_u32].DSC = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].regDsc_u32;
}


// rba_Msc_End_Init() to switch form synchronous to asynchronous mode is only present if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)

/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief HW dependent part of the last part of the MSC initialization to switch form synchronous to asynchronous mode.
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
    const rba_Msc_Prv_xHwUnitCfg_tst * xHwUnitCfg_pcst  = &rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32];
    rba_Msc_Prv_xHwUnit_tst *          xHwUnit_pst      = &rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32];
    uint32                             idxPhyHwUnit_u32 = xHwUnitCfg_pcst->idxPhyHwUnit_u8;

    uint8 idxDmaUnit_u8;
    uint8 idxDmaCh_u8;

    // disable any MSC HW requests
    MSC[idxPhyHwUnit_u32].ICR = 0uL;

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

        // connect MSC with DMA channel
        // -> also clear any pending requests and enable SRN
        SRC.MSC[idxPhyHwUnit_u32].SR1
            = ((uint32)idxDmaCh_u8 << RBA_REG_SRC_SRPN_POS) // service request priority number
            | (3uL << RBA_REG_SRC_TOS_POS)                  // type of service (here: DMA)
            | (1uL << RBA_REG_SRC_SRE_POS)                  // enable SRN
            | (1uL << RBA_REG_SRC_CLRR_POS)                 // clear pending request
            | (1uL << RBA_REG_SRC_IOVCLR_POS)               // clear interrupt overflow bit
            | (1uL << RBA_REG_SRC_SWSCLR_POS);              // clear SW sticky bit

        // In a previous implementation the priority and type of service (TOS) where copied from MSC SRN SR0 to DMA SRN
        // at this point. This was necessary because originally the OS did not support interrupt groups which would
        // have prevented that the MSC ISR interrupts itself when both interrupt sources (MSC SR0 and DMA) are pending
        // at the same time. Hence the only way to prevent this was by setting the same priority for both interrupt
        // sources (SRN of MSC SR0 and DMA).
        // Later in MDG1 the OS allowed to create interrupt groups by configuring the same priority to multiple ISRs.
        // Although this was possible the copy method was still a valid approach.
        // However when OS introduced the interrupt disable macros which were first used with shutdown v2.0 it is now
        // essential that the OS knows all SRNs which trigger a ISR. Therefore the OS configuration of all SRNs
        // triggering an ISR is now mandatory.
        // Although an OS configuration of the DMA ISR with the DMA SRN would be sufficient, the copy method is removed
        // to be sure that the correct OS configuration (2 ISRs per MSC) is present. With the copy method removed the
        // MSC driver/handler will not operate properly if the OS configuration is not correct.
        // There would also be no need to enable the SRN because this is done by OS. It is done anyway to be able to
        // switch from asynchronous mode to synchronous mode and back during drive for testing purposes.
        SRC.DMACH[idxDmaCh_u8]
            = SRC.DMACH[idxDmaCh_u8]
            | (1uL << RBA_REG_SRC_SRE_POS)                  // enable SRN
            | (1uL << RBA_REG_SRC_CLRR_POS)                 // clear pending request
            | (1uL << RBA_REG_SRC_IOVCLR_POS)               // clear interrupt overflow bit
            | (1uL << RBA_REG_SRC_SWSCLR_POS);              // clear SW sticky bit

        // prepare DMA channel to transfer upstream frames from the UD0 register to the DMA buffer
        // -> from the DMA buffer the data will be copied to the corresponding upstream buffer
        //    while checking the parity bit

        // set source address to UD0
        DMA.CH[idxDmaCh_u8].SADR = (uint32)&MSC[idxPhyHwUnit_u32].UD[0u];

        // set address and interrupt control register
        DMA.CH[idxDmaCh_u8].ADICR
            = (0uL << RBA_REG_DMA_ADICRx_IRDV_POS)          // set interrupt raise detect value to 0
            | (2uL << RBA_REG_DMA_ADICRx_INTCT_POS)         // raise interrupt on end of transaction (TCOUNT == IRDV)
            | (0uL << RBA_REG_DMA_ADICRx_DCBE_POS)          // disable destination circular buffer
            | (1uL << RBA_REG_DMA_ADICRx_SCBE_POS)          // enable source circular buffer
                                                            // -> do not modify source address as CBLS = 0
            | (0uL << RBA_REG_DMA_ADICRx_CBLD_POS)          // set destination circular buffer to minimum size
            | (0uL << RBA_REG_DMA_ADICRx_CBLS_POS)          // set source circular buffer to minimum size
            | (1uL << RBA_REG_DMA_ADICRx_INCD_POS)          // increment destination address
            | (0uL << RBA_REG_DMA_ADICRx_DMF_POS)           // destination address offset = 1 x CHDW
            | (1uL << RBA_REG_DMA_ADICRx_INCS_POS)          // increment source address
            | (0uL << RBA_REG_DMA_ADICRx_SMF_POS);          // source address offset = 1 x CHDW
    }

    // enable MSC SRN SR0 by setting SRE
    // -> also clear any pending requests
    SRC.MSC[idxPhyHwUnit_u32].SR0
        = SRC.MSC[idxPhyHwUnit_u32].SR0
        | (1uL << RBA_REG_SRC_SRE_POS)                      // enable SRN
        | (1uL << RBA_REG_SRC_CLRR_POS)                     // clear pending request
        | (1uL << RBA_REG_SRC_IOVCLR_POS)                   // clear interrupt overflow bit
        | (1uL << RBA_REG_SRC_SWSCLR_POS);                  // clear SW sticky bit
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
    uint32                    idxPhyHwUnit_u32 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].idxPhyHwUnit_u8;
    rba_Msc_Prv_xHwUnit_tst * xHwUnit_pst      = &rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32];

    // disable MSC SRN SR0 by clearing SRE
    // -> this disables the ISR triggered by command sent interrupt or timeout interrupt
    // -> not really necessary since the interrupts are disabled also in ICR and USCE by the queue handler
    //    when the last state is processed (at the entry the interrupts are disabled and not enabled anymore)
    // -> still done to be clean and on the safe side
    SRC.MSC[idxPhyHwUnit_u32].SR0 &= (uint32)~(1uL << RBA_REG_SRC_SRE_POS);

    // disable MSC SRN SR1 by clearing SRE
    // -> this disables the DMA connection (DMA trigger by UDx reception)
    // -> not really necessary since the DMA HW request will not be enabled and therefore requests are ignored by DMA
    // -> still done to be clean and on the safe side
    SRC.MSC[idxPhyHwUnit_u32].SR1 &= (uint32)~(1uL << RBA_REG_SRC_SRE_POS);

    // disable DMA SRN by clearing SRE
    // -> this disables the ISR triggered by DMA interrupt (all upstream frames received)
    // -> not really necessary since the DMA not be utilized and therefore not trigger interrupts
    // -> still done to be clean and on the safe side
    // -> but first make sure that a valid DMA channel is present
    if (xHwUnit_pst->stDmaVld_b)
    {
        SRC.DMACH[xHwUnit_pst->idxDmaCh_u8] &= (uint32)~(1uL << RBA_REG_SRC_SRE_POS);
    }
}

// #if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
#endif

#define  RBA_MSC_STOP_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

// #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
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
