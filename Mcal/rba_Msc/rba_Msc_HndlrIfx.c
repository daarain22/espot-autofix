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

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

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
    // use SRN to trigger interrupt by SW

    // get index of physical HW unit
    uint32 idxPhyHwUnit_u32 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].idxPhyHwUnit_u8;

    // set interrupt request in SRN
    SRC.MSC[idxPhyHwUnit_u32].SR0 |= (1uL << RBA_REG_SRC_SETR_POS);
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

    // get index of physical HW unit
    uint32 idxPhyHwUnit_u32 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].idxPhyHwUnit_u8;

    // check if a DMA interrupt occurred
    // -> this indicates that upstream reception is complete
    // -> it is important that this check is done first to make sure that the DMA SRN is acknowledged also in a
    //    situation where DMA *and* timeout interrupt are pending at the same time
    //    (the timeout interrupt is always acknowledged by the handler)
    if (   (xHwUnit_pst->stDmaVld_b)
        && ((SRC.DMACH[xHwUnit_pst->idxDmaCh_u8] & (1uL << RBA_REG_SRC_SRR_POS)) != 0uL))
    {
        // if the handler is in an expected state ...
        if (stHndlr_en == rba_Msc_HndlrEvalUs_e)
        {
            // ... acknowledge the SRN ...
            SRC.DMACH[xHwUnit_pst->idxDmaCh_u8] |= (1uL << RBA_REG_SRC_CLRR_POS);

            // ... and call the handler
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

    // check if a MSC interrupt occurred
    // -> this indicates that
    //    - a SW interrupt was triggered to initially start the handler, or
    //    - a command without upstream is successfully placed onto the MSC downstream, or
    //    - a timeout occurred during upstream reception
    else if ((SRC.MSC[idxPhyHwUnit_u32].SR0 & (1uL << RBA_REG_SRC_SRR_POS)) != 0uL)
    {
        // if the handler is in an expected state ...
        if (   (stHndlr_en == rba_Msc_HndlrCmdCmpl_e)
            || (stHndlr_en == rba_Msc_HndlrEvalUs_e)
            || (stHndlr_en == rba_Msc_HndlrChkQue_e))
        {
            // ... acknowledge the SRN ...
            SRC.MSC[idxPhyHwUnit_u32].SR0 |= (1uL << RBA_REG_SRC_CLRR_POS);

            // ... and call the handler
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

    // get index of physical HW unit
    uint32 idxPhyHwUnit_u32 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].idxPhyHwUnit_u8;

    // check if HW unit is active in this PB variant
    if (idxPhyHwUnit_u32 != RBA_MSC_IDX_PHY_HWUNIT_INVLD)
    {
        // disable any MSC HW requests including timeout interrupt
        MSC[idxPhyHwUnit_u32].ICR = 0uL;

        // disable timeout interrupt
        // -> set max timeout value
        // -> clear a pending request
        // -> previous solution with USCE = 0 seemed to cause unexpected interrupts when timeout is enabled again
        MSC[idxPhyHwUnit_u32].USCE
            = (15uL << RBA_REG_MSC_USCE_USTOPRE_POS)    // max value
            | (15uL << RBA_REG_MSC_USCE_USTOVAL_POS)    // max value
            | (0uL  << RBA_REG_MSC_USCE_USTOEN_POS)     // disable upstream timeout interrupt
            | (0uL  << RBA_REG_MSC_USCE_USTF_POS)       // upstream timeout flag (read only)
            | (1uL  << RBA_REG_MSC_USCE_USTC_POS)       // clear a pending upstream timeout
            | (0uL  << RBA_REG_MSC_USCE_USTS_POS)       // do not set upstream timeout flag by SW
            | (0uL  << RBA_REG_MSC_USCE_USTOIP_POS);    // interrupt not used

        // clear pending requests
        // -> new requests could have occurred until ICR is cleared above
        SRC.MSC[idxPhyHwUnit_u32].SR0 |= (1uL << RBA_REG_SRC_CLRR_POS);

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

                        // set MSC registers to device specific configuration
                        MSC[idxPhyHwUnit_u32].OCR = xDevCfg_pcst->regOcr_u32;
                        MSC[idxPhyHwUnit_u32].DSC = xDevCfg_pcst->regDsc_u32;

                        if (rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8 == 0u)
                        {
                            // command without upstream

                            // enable interrupt on command frame sent
                            MSC[idxPhyHwUnit_u32].ICR = (0uL << RBA_REG_MSC_ICR_ECIP_POS)   // use SR0
                                                      | (1uL << RBA_REG_MSC_ICR_ECIE_POS);  // enable interrupt

                            // set next state to complete the command
                            // -> this must be set before writing to DC as transmitting a command will trigger
                            //    an interrupt and the queue handler state must be in the correct state when that
                            //    interrupt is handled
                            // -> use sync write to ensure that the state is really written to RAM
                            //    before the command is sent
                            rba_Msc_SyncWriteStHndlr(&rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven,
                                                     rba_Msc_HndlrCmdCmpl_e);

                            // send command frame by writing command value to MSCx.DC
                            MSC[idxPhyHwUnit_u32].DC = rba_Msc_Prv_xCmd_ast[idxCmd_uo].xCmdVal_uo;
                        }
                        else
                        {
                            // command with upstream

                            uint32  idxUd_u32 = 0uL;
                            boolean stUsPnd_b;
                            uint32  nrUd_u32;
                            uint32  regUsce_u32;

                            // set upstream status register to device specific configuration
                            MSC[idxPhyHwUnit_u32].USR = xDevCfg_pcst->regUsr_u32;

                            // initialize values depending on the upstream frame type
                            if ((xDevCfg_pcst->regUsr_u32 & rba_Reg_Mask(MSC, USR, USR_UFT)) == 0uL)
                            {
                                // upstream frames without address used

                                // number of used UD registers is 1 (UD0)
                                nrUd_u32 = 1uL;

                                // prepare timeout value for upstream frames without address
                                // -> timeout = bit time * (2 ^ (USTOPRE + 1)) * (USTOVAL + 1)
                                // -> prescaler USTOPRE is set in such a way that one USTOVAL corresponds to 16 bit
                                // -> USTOVAL is set to number of upstream frames which adds automatically
                                //    1 extra frame to the timeout (as additional safety)
                                regUsce_u32
                                    = (3uL << RBA_REG_MSC_USCE_USTOPRE_POS) // 16 bit times per USTOVAL
                                    | ((uint32)rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8
                                           << RBA_REG_MSC_USCE_USTOVAL_POS) // set USTOVAL to number of upstream frames
                                    | (1uL << RBA_REG_MSC_USCE_USTOEN_POS)  // enable upstream timeout interrupt
                                    | (0uL << RBA_REG_MSC_USCE_USTF_POS)    // upstream timeout flag (read only)
                                    | (1uL << RBA_REG_MSC_USCE_USTC_POS)    // clear a pending upstream timeout
                                    | (0uL << RBA_REG_MSC_USCE_USTS_POS)    // do not set upstream timeout flag by SW
                                    | (0uL << RBA_REG_MSC_USCE_USTOIP_POS); // use SR0 for the timeout interrupt
                            }
                            else
                            {
                                // upstream frames with address used

                                // number of used UD registers is 4 (UD0 ... UD3)
                                nrUd_u32 = 4uL;

                                // prepare timeout value for 4 frames (with address always 4 frames are received)
                                // -> timeout = bit time * (2 ^ (USTOPRE + 1)) * (USTOVAL + 1)
                                // -> prescaler USTOPRE is set in such a way that one USTOVAL corresponds to 16 bit
                                // -> USTOVAL is set to 5 which results in a timeout of (5 + 1) * 16 = 96 bit times
                                // -> the worst case number of bits is 4 * 17 = 68 -> 96 - 68 = 28 bit times safety
                                regUsce_u32
                                    = (3uL << RBA_REG_MSC_USCE_USTOPRE_POS) // 16 bit times per USTOVAL
                                    | (5uL << RBA_REG_MSC_USCE_USTOVAL_POS) // resulting timeout = 6 * 16 bit times
                                    | (1uL << RBA_REG_MSC_USCE_USTOEN_POS)  // enable upstream timeout interrupt
                                    | (0uL << RBA_REG_MSC_USCE_USTF_POS)    // upstream timeout flag (read only)
                                    | (1uL << RBA_REG_MSC_USCE_USTC_POS)    // clear a pending upstream timeout
                                    | (0uL << RBA_REG_MSC_USCE_USTS_POS)    // do not set upstream timeout flag by SW
                                    | (0uL << RBA_REG_MSC_USCE_USTOIP_POS); // use SR0 for the timeout interrupt
                            }

                            // check if an upstream frame has been received (but not processed!)
                            // -> clear valid flag to be able to receive new upstream
                            stUsPnd_b = FALSE;
                            while (idxUd_u32 < nrUd_u32)
                            {
                                uint32 regUd_u32 = MSC[idxPhyHwUnit_u32].UD[idxUd_u32];

                                // check UDx data valid flag
                                if ((regUd_u32 & rba_Reg_Mask(MSC, UDx, UDx_V)) != 0uL)
                                {
                                    stUsPnd_b = TRUE;

                                    // clear UDx.V flag by writing '1' to the clear bit
                                    MSC[idxPhyHwUnit_u32].UD[idxUd_u32] |= rba_Reg_Mask(MSC, UDx, UDx_C);
                                }
                                idxUd_u32++;
                            }

                            // check if a pending upstream frame was there
                            if (stUsPnd_b != FALSE)
                            {
                                // pending upstream frame was found, where no data should be available at this stage
                                // -> set upstream pending error flag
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

                            // prepare upstream reception depending on upstream frame type
                            if (nrUd_u32 == 1uL)
                            {
                                // upstream frames without address used
                                // -> upstream frames are all received in UD0
                                // -> DMA is used to transfer the received upstream frames to RAM

                                // check if DMA module and channel are valid
                                if (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stDmaVld_b != FALSE)
                                {
                                    // configure DMA channel for upstream reception

                                    uint32 idxDmaCh_u32 = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaCh_u8;

                                    // set destination address to upstream buffer address
                                    /* MR12 RULE 11.4, 11.6 VIOLATION:
                                       The pointer is assigned to a register of type uint32 -> cast is required. */
                                    DMA.CH[idxDmaCh_u32].DADR
                                        = (uint32)rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrDmaUsBuf_pu32;

                                    // clear interrupt flag ICH
                                    // -> interrupt flag must be cleared at this point to be able to distinguish
                                    //    between DMA and timeout interrupt in the evaluate upstream state
                                    DMA.CH[idxDmaCh_u32].CHCSR = (1uL << RBA_REG_DMA_CHCSRx_CICH_POS);

                                    // set channel configuration register
                                    DMA.CH[idxDmaCh_u32].CHCFGR
                                        = (0uL << RBA_REG_DMA_CHCFGRx_DMAPRIO_POS)  // choose low DMA priority
                                        | (0uL << RBA_REG_DMA_CHCFGRx_PRSEL_POS)    // use HW trigger
                                        | (0uL << RBA_REG_DMA_CHCFGRx_PATSEL_POS)   // disable pattern selection
                                        | (2uL << RBA_REG_DMA_CHCFGRx_CHDW_POS)     // set channel data width
                                        | (0uL << RBA_REG_DMA_CHCFGRx_CHMODE_POS)   // channel operation mode is single
                                        | (0uL << RBA_REG_DMA_CHCFGRx_RROAT_POS)    // 1 transfer per request
                                        | (0uL << RBA_REG_DMA_CHCFGRx_BLKM_POS)     // 1 DMA move per transfer
                                        | ((uint32)rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8
                                               << RBA_REG_DMA_CHCFGRx_TREL_POS);    // set number of upstream frames

                                    // enable HW requests
                                    DMA.TSR[idxDmaCh_u32] = (1uL << RBA_REG_DMA_TSRx_ECH_POS);
                                }
                                // there is intentionally no else branch to deal with invalid DMA configuration
                                // -> in case DMA is not configured a timeout will occur which is a valid scenario
                                //    and indicates that something goes wrong
                                // -> DET error has been reported during initialization in case of invalid DMA config

                                // enable DMA request (SR1) on upstream received
                                MSC[idxPhyHwUnit_u32].ICR = (1uL << RBA_REG_MSC_ICR_RDIP_POS)   // SR1 (connects to DMA)
                                                          | (1uL << RBA_REG_MSC_ICR_RDIE_POS);  // interrupt when data
                                                                                                // is written to UDx
                            }
                            else
                            {
                                // upstream frames with address used
                                // -> upstream frames are received in UD0 ... UD3 depending on the address
                                // -> with this frame type all 4 UD registers are used in the order UD0 to UD3
                                // -> when UD3 has received an upstream frame it is the last frame -> trigger interrupt

                                // enable interrupt on upstream received in UD3
                                MSC[idxPhyHwUnit_u32].ICR = (0uL << RBA_REG_MSC_ICR_RDIP_POS)   // SR0
                                                          | (3uL << RBA_REG_MSC_ICR_RDIE_POS);  // interrupt when data
                                                                                                // is written to UD3
                            }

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

                            // send command frame by writing command value to MSCx.DC
                            MSC[idxPhyHwUnit_u32].DC = rba_Msc_Prv_xCmd_ast[idxCmd_uo].xCmdVal_uo;

                            // set and start timeout
                            MSC[idxPhyHwUnit_u32].USCE = regUsce_u32;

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

                    // get index of current command, error state and device index
                    rba_Msc_idxCmd_tuo idxCmd_uo   = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxCmd_uo;
                    uint32             xErr_u32    = rba_Msc_Prv_xCmd_ast[idxCmd_uo].xErr_u8;
                    uint32             idxDev_u32  = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].idxDev_u8;
                    boolean            stTimeout_b = FALSE;

                    // depending on frame type check for timeout and copy data to upstream buffer
                    if ((  rba_Msc_Prv_xDevCfg_pcst[idxDev_u32].regUsr_u32
                         & rba_Reg_Mask(MSC, USR, USR_UFT)) == 0uL)
                    {
                        // upstream frames without address
                        // -> DMA used to transfer data from UD0 to internal RAM buffer

                        // check if DMA module and channel are valid
                        if (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stDmaVld_b != FALSE)
                        {
                            // check if a timeout has occurred

                            uint32 idxDmaCh_u32 = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaCh_u8;

                            if ((DMA.CH[idxDmaCh_u32].CHCSR & rba_Reg_Mask(DMA, CHCSRx, CHCSRx_ICH)) == 0uL)
                            {
                                // no interrupt from DMA -> timeout
                                stTimeout_b = TRUE;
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

                            // get pointers to interim DMA upstream buffer and common upstream buffer
                            uint32 * xDmaUsBuf_pu32 = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrDmaUsBuf_pu32;
                            uint8 *  xUsBuf_pu8     = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xUsBuf_pu8;
                            uint32   idxUsBuf_u32;

                            // loop over all upstream frames received
                            for (idxUsBuf_u32 = 0uL;
                                 idxUsBuf_u32 < rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8;
                                 idxUsBuf_u32++)
                            {
                                uint32 regUd_u32 = xDmaUsBuf_pu32[idxUsBuf_u32];

                                // check valid flag to check if US frame is available
                                if ((regUd_u32 & rba_Reg_Mask(MSC, UDx, UDx_V)) == 0uL)
                                {
                                    // no US frame is available
                                    // -> set US frame not available error
                                    xErr_u32 |= (1uL << RBA_MSC_ST_ERR_US_NOT_AVL_BP);

                                    // update monitoring variables
#if (RBA_MSC_CFG_MON_LVL > 1u)
                                    // update command specific monitoring
                                    rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctErrUsNotAvl_u16++;
#endif
#if (RBA_MSC_CFG_MON_LVL > 0u)
                                    // update HW unit specific monitoring
                                    rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].idxCmdLstErr_uo = idxCmd_uo;
                                    rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].ctErrUsNotAvl_u16++;
#endif
                                }

                                // check parity error
                                if ((regUd_u32 & rba_Reg_Mask(MSC, UDx, UDx_PERR)) != 0uL)
                                {
                                    // parity error occurred, set parity error flag
                                    xErr_u32 |= (1uL << RBA_MSC_ST_ERR_PAR_BP);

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

                                // copy data to command specific upstream buffer
                                xUsBuf_pu8[idxUsBuf_u32] = (uint8)(regUd_u32 & rba_Reg_Mask(MSC, UDx, UDx_DATA));
                            }
                        }
                        else
                        {
                            // oops, there was a timeout
                            // -> disable DMA including its interrupt and clear pending interrupts

                            // check if DMA module and channel are valid
                            if (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stDmaVld_b != FALSE)
                            {
                                uint32 idxDmaCh_u32 = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxDmaCh_u8;

                                // disable HW requests
                                DMA.TSR[idxDmaCh_u32] = (1uL << RBA_REG_DMA_TSRx_DCH_POS);

                                // trigger reset
                                DMA.TSR[idxDmaCh_u32] = (1uL << RBA_REG_DMA_TSRx_RST_POS);

                                // poll until reset is complete
                                while ((DMA.TSR[idxDmaCh_u32] & (1uL << RBA_REG_DMA_TSRx_RST_POS)) != 0uL)
                                {
                                    // waist some time to prevent continuous polling of the DMA register
                                    // -> continuous polling of the register would cause heavy internal bus load
                                    //    and therefore also affect the other CPUs in a multi core system and DMA
                                    // -> expected wait time is very low
                                    Mcu_Rb_WaitNop(8uL);
                                }

                                // clear a possibly pending interrupt from DMA
                                SRC.DMACH[idxDmaCh_u32] |= (1uL << RBA_REG_SRC_CLRR_POS);
                            }
                        }

                        // clear valid flag
                        // -> DMA can not deal with the V flag
                        // -> to be able to find unwanted upstream frames, the V flag is cleared here
                        //    and checked if still clear before the next intended upstream frame
                        // -> the valid flag is also cleared in case of timeout otherwise an upstream pending error
                        //    would be reported for the next command with upstream in case some but not all upstream
                        //    frames are received when the timeout occurred
                        MSC[idxPhyHwUnit_u32].UD[0u] = rba_Reg_Mask(MSC, UDx, UDx_C);
                    }
                    else
                    {
                        // upstream frames with address
                        // -> upstream data is stored in UD0 ... UD3
                        // -> if UD3 has no valid data a timeout occurred

                        if ((MSC[idxPhyHwUnit_u32].UD[3u] & rba_Reg_Mask(MSC, UDx, UDx_V)) != 0uL)
                        {
                            // UD3 has valid data
                            // -> no timeout occurred
                            // -> copy data from UD0 ... UD3 to RAM

                            // get pointer to common upstream buffer
                            uint8 * xUsBuf_pu8 = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xUsBuf_pu8;
                            uint32  idxUd_u32;

                            // loop over all UDx registers
                            for (idxUd_u32 = 0uL; idxUd_u32 < 4uL; idxUd_u32++)
                            {
                                uint32 regUd_u32 = MSC[idxPhyHwUnit_u32].UD[idxUd_u32];

                                // check valid flag
                                if ((regUd_u32 & rba_Reg_Mask(MSC, UDx, UDx_V)) == 0uL)
                                {
                                    // set valid flag not set error
                                    xErr_u32 |= (1uL << RBA_MSC_ST_ERR_US_NOT_AVL_BP);

                                    // update monitoring variables
#if (RBA_MSC_CFG_MON_LVL > 1u)
                                    // update command specific monitoring
                                    rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctErrUsNotAvl_u16++;
#endif
#if (RBA_MSC_CFG_MON_LVL > 0u)
                                    // update HW unit specific monitoring
                                    rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].idxCmdLstErr_uo = idxCmd_uo;
                                    rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].ctErrUsNotAvl_u16++;
#endif
                                }

                                // check parity error
                                if ((regUd_u32 & rba_Reg_Mask(MSC, UDx, UDx_PERR)) != 0uL)
                                {
                                    // parity error occurred, set parity error flag
                                    xErr_u32 |= (1uL << RBA_MSC_ST_ERR_PAR_BP);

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

                                // clear valid flag
                                MSC[idxPhyHwUnit_u32].UD[idxUd_u32] = rba_Reg_Mask(MSC, UDx, UDx_C);

                                // copy data to command specific upstream buffer
                                xUsBuf_pu8[idxUd_u32] = (uint8)(regUd_u32 & rba_Reg_Mask(MSC, UDx, UDx_DATA));
                            }
                        }
                        else
                        {
                            // no valid data in UD3
                            // -> timeout occurred
                            stTimeout_b = TRUE;
                        }
                    }

                    if (!stTimeout_b)
                    {
                        // set next state to complete the command
                        // -> transition to next state via timeout interrupt (wait for the final upstream stop bits)
                        // -> use sync write to ensure that the state is really written to RAM
                        //    before the timeout to complete stop bits is started
                        rba_Msc_SyncWriteStHndlr(&rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven,
                                                 rba_Msc_HndlrCmdCmpl_e);

                        // prepare complete stop bits using timeout interrupt
                        // -> timeout = bit time * (2 ^ (USTOPRE + 1)) * (USTOVAL + 1)
                        // -> prescaler USTOPRE is set in such a way that one USTOVAL corresponds to 2 bit
                        // -> USTOVAL is set to 1 which results in a timeout of 4 bit times
                        // -> the next lower value would be USTOVAL = 0 which results in a timeout of 2 bit times
                        // -> as 3 bit times are required, 4 bit times are chosen
                        MSC[idxPhyHwUnit_u32].USCE
                            = (0uL << RBA_REG_MSC_USCE_USTOPRE_POS) // 2 bit times per USTOVAL
                            | (1uL << RBA_REG_MSC_USCE_USTOVAL_POS) // timeout = 2^1 * 2 = 4 bit times
                            | (1uL << RBA_REG_MSC_USCE_USTOEN_POS)  // enable upstream timeout interrupt
                            | (0uL << RBA_REG_MSC_USCE_USTF_POS)    // upstream timeout flag (read only)
                            | (1uL << RBA_REG_MSC_USCE_USTC_POS)    // clear a pending upstream timeout
                            | (0uL << RBA_REG_MSC_USCE_USTS_POS)    // do not set upstream timeout flag by SW
                            | (0uL << RBA_REG_MSC_USCE_USTOIP_POS); // use SR0 for the timeout interrupt
                    }
                    else
                    {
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

// #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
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
