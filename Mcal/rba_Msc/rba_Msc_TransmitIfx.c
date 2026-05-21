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
    uint32            idxDev_u32    = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].idxDev_u8;
    rba_Reg_MSC_tst * adrHwUnit_pst = rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrHwUnit_pst;
    uint32            xErr_u32      = 0uL;

    // wait until a pending command is being transmitted
    while ((adrHwUnit_pst->DSC & (1uL << RBA_REG_MSC_DSC_CP_POS)) != 0uL)
    {
        // this is only done during initialization
    }

    // command/data frame interleaving is ensured by HW
    // -> its no longer necessary to wait until a data frame has been sent

    // set MSC registers to device specific configuration
    adrHwUnit_pst->OCR = rba_Msc_Prv_xDevCfg_pcst[idxDev_u32].regOcr_u32;
    adrHwUnit_pst->DSC = rba_Msc_Prv_xDevCfg_pcst[idxDev_u32].regDsc_u32;

    // check for upstream frames
    if (rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8 == 0u)
    {
        // no upstream frames expected, just transmit the command

        // initiate transmission by copying command from command table to DC register
        adrHwUnit_pst->DC = rba_Msc_Prv_xCmd_ast[idxCmd_uo].xCmdVal_uo;

#if (RBA_MSC_CFG_MON_LVL > 1u)
        // update command counter in command specific monitoring
        rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctCmd_u16++;
#endif
    }
    else
    {
        // upstream frames expected

        uint32  nrUsFrmRmn_u32; // number of remaining upstream frames
        boolean stUsPnd_b;      // state indicating if a pending US byte was found
        uint8 * xUsBuf_pu8;     // pointer to upstream buffer
        uint32  idxUd_u32;      // index of UD register
        uint32  nrUd_u32;       // number of UD registers used
        uint32  regUd_u32;      // content of UD register
        uint32  regUsce_u32;    // value for timeout

        // set upstream status register to device specific configuration
        adrHwUnit_pst->USR = rba_Msc_Prv_xDevCfg_pcst[idxDev_u32].regUsr_u32;

        // get number of upstream frames
        nrUsFrmRmn_u32 = rba_Msc_Prv_xCmd_ast[idxCmd_uo].nrUsFrm_u8;

        // initialize values depending on the upstream frame type
        if ((rba_Msc_Prv_xDevCfg_pcst[idxDev_u32].regUsr_u32 & rba_Reg_Mask(MSC, USR, USR_UFT)) == 0uL)
        {
            // upstream frames without address used

            // number of used UD registers is 1 (UD0)
            nrUd_u32 = 1uL;

            // prepare timeout value for upstream frames without address
            // -> timeout = bit time * (2 ^ (USTOPRE + 1)) * (USTOVAL + 1)
            // -> prescaler USTOPRE is set in such a way that one USTOVAL corresponds to 16 bit
            // -> USTOVAL is set to number of upstream frames which adds automatically 1 extra frame
            //    to the timeout (as additional safety)
            regUsce_u32
                = (3uL << RBA_REG_MSC_USCE_USTOPRE_POS) // 16 bit times per USTOVAL
                | (nrUsFrmRmn_u32 << RBA_REG_MSC_USCE_USTOVAL_POS)
                | (0uL << RBA_REG_MSC_USCE_USTOEN_POS)  // disable upstream timeout interrupt
                | (0uL << RBA_REG_MSC_USCE_USTF_POS)    // upstream timeout flag (read only)
                | (1uL << RBA_REG_MSC_USCE_USTC_POS)    // clear a pending upstream timeout
                | (0uL << RBA_REG_MSC_USCE_USTS_POS)    // do not set upstream timeout flag by SW
                | (0uL << RBA_REG_MSC_USCE_USTOIP_POS); // not used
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
                | (0uL << RBA_REG_MSC_USCE_USTOEN_POS)  // disable upstream timeout interrupt
                | (0uL << RBA_REG_MSC_USCE_USTF_POS)    // upstream timeout flag (read only)
                | (1uL << RBA_REG_MSC_USCE_USTC_POS)    // clear a pending upstream timeout
                | (0uL << RBA_REG_MSC_USCE_USTS_POS)    // do not set upstream timeout flag by SW
                | (0uL << RBA_REG_MSC_USCE_USTOIP_POS); // not used
        }

        // check if an upstream frame has been received (but not processed!)
        // -> clear valid flag to be able to receive new upstream frames
        stUsPnd_b = FALSE;
        for (idxUd_u32 = 0uL; idxUd_u32 < nrUd_u32; idxUd_u32++)
        {
            regUd_u32 = adrHwUnit_pst->UD[idxUd_u32];

            // check data valid flag
            if ((regUd_u32 & rba_Reg_Mask(MSC, UDx, UDx_V)) != 0uL)
            {
                // clear valid flag by writing '1' to the clear bit
                adrHwUnit_pst->UD[idxUd_u32] = rba_Reg_Mask(MSC, UDx, UDx_C);

                stUsPnd_b = TRUE;
            }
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

        // initiate transmission by copying command from command table to DC register
        adrHwUnit_pst->DC = rba_Msc_Prv_xCmd_ast[idxCmd_uo].xCmdVal_uo;

        // set and start timeout
        adrHwUnit_pst->USCE = regUsce_u32;

#if (RBA_MSC_CFG_MON_LVL > 1u)
        // update command counter in command specific monitoring
        rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctCmd_u16++;
#endif

        // receive upstream frames

        // get pointer to upstream buffer
        xUsBuf_pu8 = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xUsBuf_pu8;

        // start with reception in UD0
        idxUd_u32 = 0uL;

        // loop until all upstream frames are received and no upstream timeout occurred
        while (   (nrUsFrmRmn_u32 > 0uL)
               && ((xErr_u32 & (1uL << RBA_MSC_ST_ERR_TOUT_BP)) == 0uL))
        {
            // wait until an upstream frame has been received or a timeout occurred
            while (   ((adrHwUnit_pst->UD[idxUd_u32] & rba_Reg_Mask(MSC, UDx, UDx_V)) == 0uL)
                   && ((adrHwUnit_pst->USCE & rba_Reg_Mask(MSC, USCE, USCE_USTF)) == 0uL))
            {
                // waist some time to prevent continuous polling of the MSC registers
                // -> continuous polling of the MSC registers would cause heavy internal bus load
                //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                Mcu_Rb_WaitNop(16uL);
            }

            // get value from UD0 register
            regUd_u32 = adrHwUnit_pst->UD[idxUd_u32];

            // check valid flag
            if ((regUd_u32 & rba_Reg_Mask(MSC, UDx, UDx_V)) != 0uL)
            {
                // upstream frame received
                // -> decrement remaining upstream frame counter
                nrUsFrmRmn_u32--;

                // clear valid flag by writing '1' to the clear bit
                adrHwUnit_pst->UD[idxUd_u32] = rba_Reg_Mask(MSC, UDx, UDx_C);

                // copy frame data to upstream buffer
                // -> masking of the 8 data bits is implicitly done by the type cast
                *xUsBuf_pu8 = (uint8)regUd_u32;
                xUsBuf_pu8++;

                // check if an upstream parity error occurred
                if ((regUd_u32 & rba_Reg_Mask(MSC, UDx, UDx_PERR)) != 0uL)
                {
                    // set "upstream parity error" flag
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

                // increment UD register index and limit it to number of used UD registers
                idxUd_u32++;
                if (idxUd_u32 >= nrUd_u32)
                {
                    idxUd_u32 = 0uL;
                }
            }
            else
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
        }

        // prepare complete stop bits using timeout interrupt
        // -> timeout = bit time * (2 ^ (USTOPRE + 1)) * (USTOVAL + 1)
        // -> prescaler USTOPRE is set in such a way that one USTOVAL corresponds to 2 bit
        // -> USTOVAL is set to 1 which results in a timeout of 4 bit times
        // -> the next lower value would be USTOVAL = 0 which results in a timeout of 2 bit times
        // -> as 3 bit times are required, 4 bit times are chosen
        adrHwUnit_pst->USCE
            = (0uL << RBA_REG_MSC_USCE_USTOPRE_POS) // 2 bit times per USTOVAL
            | (1uL << RBA_REG_MSC_USCE_USTOVAL_POS) // timeout = 2^1 * 2 = 4 bit times
            | (0uL << RBA_REG_MSC_USCE_USTOEN_POS)  // disable upstream timeout interrupt
            | (0uL << RBA_REG_MSC_USCE_USTF_POS)    // upstream timeout flag (read only)
            | (1uL << RBA_REG_MSC_USCE_USTC_POS)    // clear a pending upstream timeout
            | (0uL << RBA_REG_MSC_USCE_USTS_POS)    // do not set upstream timeout flag by SW
            | (0uL << RBA_REG_MSC_USCE_USTOIP_POS); // not used

        // wait until stop bits are received
        while ((adrHwUnit_pst->USCE & rba_Reg_Mask(MSC, USCE, USCE_USTF)) == 0uL)
        {
            // waist some time to prevent continuous polling of the MSC registers
            // -> continuous polling of the MSC registers would cause heavy internal bus load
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
