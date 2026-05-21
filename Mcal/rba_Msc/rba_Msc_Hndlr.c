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

#include "SchM_rba_Msc.h"

#define  RBA_MSC_START_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Append a command to the corresponding queue.
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit where the command shall be queued.
 * \param[in]   idxCmd_uo       Index of the command that should be appended to the queue.
 ***********************************************************************************************************************
*/
void rba_Msc_Prv_AppendCmd(uint32             idxHwUnit_u32,
                           rba_Msc_idxCmd_tuo idxCmd_uo)
{
    rba_Msc_idxCmd_tuo idxLastCmd_uo;
    uint32             idxPrio_u32;

    // get command priority from constant configuration structure
    idxPrio_u32 = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].idxPrio_u8;

    // enter lock
    // -> consistency between queue anchors is crucial
    SchM_Enter_rba_Msc_Driver();

    if (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].xQueAnchr_ast[idxPrio_u32].idxEnd_uo >= RBA_MSC_CFG_NR_CMD_MAX)
    {
        // in case the end anchor is not set, the queue is empty
        // -> set new command in start anchor
        rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].xQueAnchr_ast[idxPrio_u32].idxStrt_uo = idxCmd_uo;
    }
    else
    {
        // get last command in queue which is stored in the end anchor
        idxLastCmd_uo = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].xQueAnchr_ast[idxPrio_u32].idxEnd_uo;
        // link new command to the last command
        rba_Msc_Prv_xCmd_ast[idxLastCmd_uo].idxNextCmd_uo = idxCmd_uo;
    }

    // update end anchor to the newly appended command
    rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].xQueAnchr_ast[idxPrio_u32].idxEnd_uo = idxCmd_uo;

    // exit lock
    SchM_Exit_rba_Msc_Driver();
}


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Get the next command from the queues while checking highest priority first.
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit for which the queues shall be checked.
 *
 * \return      Returns the command index of the next command to be processed.
 *              In case no command is pending RBA_MSC_CFG_NR_CMD_MAX is returned.
 ***********************************************************************************************************************
*/
rba_Msc_idxCmd_tuo rba_Msc_Prv_GetNxtCmd(uint32 idxHwUnit_u32)
{
    rba_Msc_idxCmd_tuo idxCmd_uo;
    uint32             idxPrio_u32;

    // enter lock
    // -> consistency between queue check and handler state rba_Msc_HndlrIdle_e is crucial
    SchM_Enter_rba_Msc_Driver();

    // find next command in queue, start with the highest priority
    idxPrio_u32 = (RBA_MSC_CFG_NR_PRIO_MAX - 1uL);
    do
    {
        idxCmd_uo = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].xQueAnchr_ast[idxPrio_u32].idxStrt_uo;

        // decrement priority
        // -> in the last loop this produces an underflow
        // -> the result is a large unsigned integer >> RBA_MSC_CFG_NR_PRIO_MAX
        idxPrio_u32--;

    } while ((idxCmd_uo >= RBA_MSC_CFG_NR_CMD_MAX) && (idxPrio_u32 < RBA_MSC_CFG_NR_PRIO_MAX));

    if (idxCmd_uo >= RBA_MSC_CFG_NR_CMD_MAX)
    {
        // if no entry is found in queue set state to idle
        // -> use sync write to ensure that the state is really written to RAM when the lock is left
        rba_Msc_SyncWriteStHndlr(&rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven, rba_Msc_HndlrIdle_e);
    }

    // schedule the command on the hardware unit
    rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].idxCmd_uo = idxCmd_uo;

    // exit lock
    SchM_Exit_rba_Msc_Driver();

    return(idxCmd_uo);
}


/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Remove a command from the corresponding queue.
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 *
 * \param[in]   idxHwUnit_u32   Index of the hardware unit where the command is queued.
 * \param[in]   idxCmd_uo       Index of the command that should be removed from the queue.
 ***********************************************************************************************************************
*/
void rba_Msc_Prv_RemoveCmd(uint32             idxHwUnit_u32,
                           rba_Msc_idxCmd_tuo idxCmd_uo)
{
    rba_Msc_idxCmd_tuo idxCurrCmd_uo;
    rba_Msc_idxCmd_tuo idxNextCmd_uo;
    uint32             idxPrio_u32;

    // get command priority from constant configuration structure
    idxPrio_u32 = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].idxPrio_u8;

    // enter lock
    // -> consistency between queue anchors is crucial
    SchM_Enter_rba_Msc_Driver();

    // get current command
    idxCurrCmd_uo = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].xQueAnchr_ast[idxPrio_u32].idxStrt_uo;

    // check if the current command is the command to be removed
    if (idxCurrCmd_uo == idxCmd_uo)
    {
        // remove link to next command
        idxNextCmd_uo = rba_Msc_Prv_xCmd_ast[idxCurrCmd_uo].idxNextCmd_uo;
        rba_Msc_Prv_xCmd_ast[idxCurrCmd_uo].idxNextCmd_uo = RBA_MSC_CFG_NR_CMD_MAX;

        // update start anchor
        rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].xQueAnchr_ast[idxPrio_u32].idxStrt_uo = idxNextCmd_uo;

        // check if the last command of the list was removed
        if (idxNextCmd_uo >= RBA_MSC_CFG_NR_CMD_MAX)
        {
            // adapt the end anchor
            rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].xQueAnchr_ast[idxPrio_u32].idxEnd_uo = RBA_MSC_CFG_NR_CMD_MAX;
        }

        // exit lock
        SchM_Exit_rba_Msc_Driver();
    }
    else
    {
        // exit lock
        SchM_Exit_rba_Msc_Driver();

#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        // report DET error
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_PRV_REMOVE_CMD,
                              RBA_MSC_E_PARAM_CMD_IDX);
#endif
    }
}

#define  RBA_MSC_STOP_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"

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
