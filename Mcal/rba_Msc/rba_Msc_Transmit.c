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

#include "SchM_rba_Msc.h"

#define  RBA_MSC_START_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \brief Transmit a MSC command.
 *
 * This interface has two operation modes: polling and interrupt mode. Polling mode is used as long as interrupts
 * are not available. As soon as interrupts are available the process rba_Msc_End_Init() shall be called which switches
 * the mode from polling to interrupt.
 * In polling mode the MSC command is transmitted immediately and possible upstream frames are received by polling
 * the HW units registers. The API acts in a synchronous manner which means that the call will not return before the
 * command is sent and its corresponding upstream frames are received.
 * In interrupt mode the MSC command is added to a queue with respect to the commands priority. The interrupt driven
 * queue handler will take care of the transmission of the command and also of the reception of the corresponding
 * upstream frames.
 *
 * \param[in]   idxCmd_uo   Index of the command which shall be transmitted.
 *
 * \retval  E_OK        The command is transmitted successfully (polling mode) or
 *                      added to the queue successfully (interrupt mode).
 * \retval  E_NOT_OK    The command could not be transmitted or added to the queue because the MSC driver is not
 *                      initialized or the MSC command index idxCmd_uo is not valid or the command is already
 *                      pending for transmission (interrupt mode only).
 *
 * \rba_example
 * \code
 *  #include "rba_Msc.h"
 *  void main(void)
 *  {
 *      Std_ReturnType      stRet;
 *      rba_Msc_idxCmd_tuo  idxCmd_uo;
 *
 *      idxCmd_uo = rba_MscConf_rba_Msc_Cmd_My_Msc_Command;

 *      stRet = rba_Msc_Transmit(idxCmd_uo);
 *      ...
 *  }
 * \endcode
 ***********************************************************************************************************************
*/
Std_ReturnType rba_Msc_Transmit(rba_Msc_idxCmd_tuo idxCmd_uo)
{
    Std_ReturnType  stRet = E_OK;

    // check if MSC is initialized and downstream is enabled
    if (!rba_Msc_Prv_stDsEnabled_b)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_TRANSMIT,
                              RBA_MSC_E_UNINIT);
#endif
        stRet = E_NOT_OK;
    }

    // check if command index exceeds limit or if command ID is not valid in the current PB configuration
    else if (   (idxCmd_uo >= RBA_MSC_CFG_NR_CMD_MAX)
             || (rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].idxDev_u8 >= RBA_MSC_CFG_NR_DEV_MAX))
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_TRANSMIT,
                              RBA_MSC_E_PARAM_CMD_IDX);
#endif
        stRet = E_NOT_OK;
    }

    // now the driver can operate
    else
    {
        uint32 idxHwUnit_u32;

        // enter lock
        // -> consistency of command result and state of handler
        // -> in polling mode lock is maintained until command is fully transmitted (including upstream)
        //    -> lock is required to ensure re-entrance especially after switching from interrupt to polling mode
        //    -> also during shutdown this interface may be called from a cyclic interrupt as well which could
        //       interrupt a lower priority call to this interface
        SchM_Enter_rba_Msc_Driver();

        // get HW unit on which the command shall be transmitted
        idxHwUnit_u32 = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].idxHwUnit_u8;

        // check if the command is already pending
        if (rba_Msc_Prv_xCmd_ast[idxCmd_uo].stCmd_en == rba_Msc_CmdPending_e)
        {
            // command is already pending
            // -> the command can not be transmitted while it is already pending
            // -> exit lock, report DET and return with E_NOT_OK
            SchM_Exit_rba_Msc_Driver();
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
            (void)Det_ReportError(RBA_MSC_MODULE_ID,
                                  RBA_MSC_INSTANCE_ID,
                                  RBA_MSC_SERVICE_ID_TRANSMIT,
                                  RBA_MSC_E_CMD_PENDING);
#endif

            // update monitoring variables
#if (RBA_MSC_CFG_MON_LVL > 1u)
            // update command specific monitoring
            rba_Msc_Prv_xCmdMon_ast[idxCmd_uo].ctErrCmdPnd_u16++;
#endif
#if (RBA_MSC_CFG_MON_LVL > 0u)
            // update HW unit specific monitoring
            rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].idxCmdLstErr_uo = idxCmd_uo;
            rba_Msc_Prv_xHwUnitMon_ast[idxHwUnit_u32].ctErrCmdPnd_u16++;
#endif

            stRet = E_NOT_OK;
        }
        else
        {
            // command is not yet pending and may be transmitted
            // -> set the command state to pending to indicate that the command transmission is in progress
            rba_Msc_Prv_xCmd_ast[idxCmd_uo].stCmd_en = rba_Msc_CmdPending_e;

            // clear error flags
            rba_Msc_Prv_xCmd_ast[idxCmd_uo].xErr_u8 = 0u;

#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
            // if asynchronous mode is enabled, check if interrupt mode is active
            // -> in interrupt mode use asynchronous transmission therefore add command to queue
            if (rba_Msc_Prv_stInterruptMode_b)
            {
#ifdef RBA_MSC_CFG_MON_MAX_CMD_LTCY
                // store timestamp for command latency monitoring
                rba_Msc_Prv_xCmd_ast[idxCmd_uo].tiEntry_u32 = Mcu_Rb_GetSysTicks();
#endif
                // append command to the queue
                rba_Msc_Prv_AppendCmd(idxHwUnit_u32, idxCmd_uo);

                // start queue handler for HW unit if not running
                if (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven == rba_Msc_HndlrIdle_e)
                {
                    // set state to check queue
                    // -> use sync write to ensure that the state is really written to RAM
                    //    before the interrupt to start the handler is triggered
                    rba_Msc_SyncWriteStHndlr(&rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven,
                                             rba_Msc_HndlrChkQue_e);

                    // trigger handler for current HW unit
                    rba_Msc_Prv_TrigHndlr(idxHwUnit_u32);
                }

                // exit lock
                SchM_Exit_rba_Msc_Driver();
            }
            else
#endif
            {
                // transmit command in polling mode
                rba_Msc_Prv_HwDpdtTransmit(idxHwUnit_u32, idxCmd_uo);

                // exit lock
                SchM_Exit_rba_Msc_Driver();

                // call notification if present
                if (rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xCmdEndNotif_pfct != NULL_PTR)
                {
                    (*rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xCmdEndNotif_pfct)();
                }
            }

            // return value is E_OK as initialized
            // -> possible upstream errors are signaled via command state rba_Msc_CmdFailed_e
        }
    }

    return(stRet);
}

#define  RBA_MSC_STOP_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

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
