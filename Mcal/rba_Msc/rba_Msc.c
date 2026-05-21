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

/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
*/

#define  RBA_MSC_START_SEC_VAR_CLEARED_8
#include "rba_Msc_Cfg_MemMap.h"

// MSC initialization status
// -> since cleared RAM is used this is equivalent to initialization with FALSE
boolean rba_Msc_Prv_stInitialized_b;

// MSC downstream status
// -> since cleared RAM is used this is equivalent to initialization with FALSE
boolean rba_Msc_Prv_stDsEnabled_b;

// MSC operation mode
// -> since cleared RAM is used this is equivalent to initialization with FALSE
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
boolean rba_Msc_Prv_stInterruptMode_b;
#endif

#define  RBA_MSC_STOP_SEC_VAR_CLEARED_8
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

// pointer to post build specific signal configuration structure
const rba_Msc_Prv_xSigCfg_tst *    rba_Msc_Prv_xSigCfg_pcst;

#define  RBA_MSC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

// pointer to post build specific command configuration structure
// -> since cleared RAM is used this is equivalent to initialization with NULL_PTR
// -> the command configuration pointer is used to detect an invalid post build configuration by
//    rba_Msc_PostPort_Init(), e.g. in case rba_Msc_PostPort_Init() is called before rba_Msc_Init()
const rba_Msc_Prv_xCmdCfg_tst *    rba_Msc_Prv_xCmdCfg_pcst;

// pointer to post build specific HW unit configuration structure
const rba_Msc_Prv_xHwUnitCfg_tst * rba_Msc_Prv_xHwUnitCfg_pcst;

// pointer to post build specific device configuration structure
const rba_Msc_Prv_xDevCfg_tst *    rba_Msc_Prv_xDevCfg_pcst;

// MSC HW unit status
// -> this status is related to the MSC handler and only present if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
rba_Msc_Prv_xHwUnit_tst rba_Msc_Prv_xHwUnit_ast[RBA_MSC_CFG_NR_HWUNIT_MAX];
#endif

// command table with status and command value
rba_Msc_Prv_xCmd_tst rba_Msc_Prv_xCmd_ast[RBA_MSC_CFG_NR_CMD_MAX];

#if (RBA_MSC_CFG_MON_LVL > 0u)
// HW unit specific error counters
rba_Msc_Prv_xHwUnitMon_tst rba_Msc_Prv_xHwUnitMon_ast[RBA_MSC_CFG_NR_HWUNIT_MAX];
#endif

#if (RBA_MSC_CFG_MON_LVL > 1u)
// command specific error counters
rba_Msc_Prv_xCmdMon_tst rba_Msc_Prv_xCmdMon_ast[RBA_MSC_CFG_NR_CMD_MAX];
#endif

#if ((RBA_MSC_CFG_ASYNC_MODE == STD_ON) && defined(RBA_MSC_CFG_MON_MAX_CMD_LTCY))
// monitoring of maximum command latency
rba_Msc_Prv_xMonCmdLtcy_tst rba_Msc_Prv_xMonCmdLtcy_aast[RBA_MSC_CFG_NR_HWUNIT_MAX][RBA_MSC_CFG_NR_PRIO_MAX];
#endif

#define  RBA_MSC_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

// common upstream buffer
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
// rba_MemLay macro is used here to ensure proper DMA operation on JDP cut1 devices and IFX dev3 A
// -> these devices require a specific allocation which is ensured by the rba_MemLay macro
RBA_MEMLAY_USE_RAM_DMA_BUFFER(uint8, rba_Msc_Prv_xUsBuf_au8[RBA_MSC_CFG_NR_US_FRMS_ALL_MAX]);
#else
#define  RBA_MSC_START_SEC_VAR_CLEARED_8
#include "rba_Msc_Cfg_MemMap.h"

uint8 rba_Msc_Prv_xUsBuf_au8[RBA_MSC_CFG_NR_US_FRMS_ALL_MAX];

#define  RBA_MSC_STOP_SEC_VAR_CLEARED_8
#include "rba_Msc_Cfg_MemMap.h"
#endif


/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
*/

#define  RBA_MSC_START_SEC_CODE_SLOW
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \brief First part of the MSC initialization to be placed before the Port initialization.
 *
 * This part sets the configuration pointers to selected post build variant. It also sets the correct polarity for all
 * MSC bus signals (FCL, SO, EN) which must be done before the Port initialization to prevent incorrect signal levels.
 *
 * \param[in]   xPbCfg_pcen Pointer to post build configuration
 ***********************************************************************************************************************
*/
void rba_Msc_Init(const rba_Msc_ConfigType* xPbCfg_pcen)
{
    uint32 idxHwUnit_u32;
    uint32 idxCmd_u32;

    // check driver state
    if (rba_Msc_Prv_stInitialized_b)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_INIT,
                              RBA_MSC_E_ALREADY_INITIALIZED);
#endif
        return;
    }

    // check for valid post build configuration pointer
    if (xPbCfg_pcen == NULL_PTR)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_INIT,
                              RBA_MSC_E_PARAM_IS_NULL);
#endif
        return;
    }

    // check for valid post build configuration
    if (*xPbCfg_pcen >= rba_Msc_Cfg_nrPbCfg_e)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_INIT,
                              RBA_MSC_E_PARAM_PB_CFG_IDX);
#endif
        return;
    }

    // set configuration pointers to selected post build variant
    rba_Msc_Prv_xCmdCfg_pcst    = rba_Msc_Prv_xCmdCfg_aacst[*xPbCfg_pcen];
    rba_Msc_Prv_xSigCfg_pcst    = rba_Msc_Prv_xSigCfg_aacst[*xPbCfg_pcen];
    rba_Msc_Prv_xHwUnitCfg_pcst = rba_Msc_Prv_xHwUnitCfg_aacst[*xPbCfg_pcen];
    rba_Msc_Prv_xDevCfg_pcst    = rba_Msc_Prv_xDevCfg_aacst[*xPbCfg_pcen];

    // process all HW units
    for (idxHwUnit_u32 = 0uL; idxHwUnit_u32 < RBA_MSC_CFG_NR_HWUNIT_MAX; idxHwUnit_u32++)
    {
        // check if HW unit is configured in current PB variant
        if (rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrHwUnit_pst != NULL_PTR)
        {
            // call HW dependent part of the initialisation
            rba_Msc_Prv_HwDpdtInit(idxHwUnit_u32);
        }


        // set handler state to off for all HW units regardless if configured or not
        // -> handler state is only present if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
        rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven = rba_Msc_HndlrOff_e;
#endif
    }

    // initialize command status structure table
    for (idxCmd_u32 = 0uL; idxCmd_u32 < RBA_MSC_CFG_NR_CMD_MAX; idxCmd_u32++)
    {
        // check if command is configured in current PB variant
        if (rba_Msc_Prv_xCmdCfg_pcst[idxCmd_u32].idxDev_u8 < RBA_MSC_CFG_NR_DEV_MAX)
        {
            rba_Msc_Prv_xCmd_ast[idxCmd_u32].nrUsFrm_u8    = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_u32].nrUsFrmMax_u8;
            rba_Msc_Prv_xCmd_ast[idxCmd_u32].xCmdVal_uo    = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_u32].xCmdInitVal_uo;
            rba_Msc_Prv_xCmd_ast[idxCmd_u32].stCmd_en      = rba_Msc_CmdNotUsdYet_e;
            rba_Msc_Prv_xCmd_ast[idxCmd_u32].idxNextCmd_uo = RBA_MSC_CFG_NR_CMD_MAX;
        }
        else
        {
            rba_Msc_Prv_xCmd_ast[idxCmd_u32].stCmd_en = rba_Msc_CmdNotCfg_e;
        }
    }

    // MSC driver is now initialized
    rba_Msc_Prv_stInitialized_b = TRUE;
}


/*!
 ***********************************************************************************************************************
 * \brief Second part of the MSC initialization.
 *
 * This part of the MSC initialization has to be called after the Port initialisation. It initializes all configured
 * MSC HW units, starts the data frame transmission and initializes the command status structure.
 ***********************************************************************************************************************
*/
void rba_Msc_PostPort_Init(void)
{
    uint32 idxHwUnit_u32;

    // check if rba_Msc_PostPort_Init() is already called
    if (rba_Msc_Prv_stDsEnabled_b)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_POST_PORT_INIT,
                              RBA_MSC_E_ALREADY_INITIALIZED);
#endif
        return;
    }

    // check if MSC is initialized
    if (!rba_Msc_Prv_stInitialized_b)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_POST_PORT_INIT,
                              RBA_MSC_E_UNINIT);
#endif
        return;
    }

    // process all HW units
    for (idxHwUnit_u32 = 0uL; idxHwUnit_u32 < RBA_MSC_CFG_NR_HWUNIT_MAX; idxHwUnit_u32++)
    {
        // check if HW unit is configured in current PB variant
        if (rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrHwUnit_pst != NULL_PTR)
        {
            // call HW dependent part of the initialisation
            rba_Msc_Prv_PostPort_HwDpdtInit(idxHwUnit_u32);
        }
    }

    // MSC downstream is now enabled
    // -> command frames can now be transmitted
    rba_Msc_Prv_stDsEnabled_b = TRUE;
}


// rba_Msc_End_Init() to switch form synchronous to asynchronous mode is only present if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)

/*!
 ***********************************************************************************************************************
 * \brief Third part of the MSC initialization to switch form synchronous to asynchronous mode.
 *
 * This part prepares the usage of the interrupt driven command queue handler and enables it.
 * It shall be called after interrupts are enabled.
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 ***********************************************************************************************************************
*/
void rba_Msc_End_Init(void)
{
    uint32 idxHwUnit_u32;

    // check if rba_Msc_End_Init() is already called
    if (rba_Msc_Prv_stInterruptMode_b)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_END_INIT,
                              RBA_MSC_E_ALREADY_INITIALIZED);
#endif
        return;
    }

    // check if MSC is initialized and downstream is enabled
    if (!rba_Msc_Prv_stDsEnabled_b)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_END_INIT,
                              RBA_MSC_E_UNINIT);
#endif
        return;
    }

    // process all HW units
    for (idxHwUnit_u32 = 0uL; idxHwUnit_u32 < RBA_MSC_CFG_NR_HWUNIT_MAX; idxHwUnit_u32++)
    {
        // check if HW unit is configured in current PB variant
        if (rba_Msc_Prv_xHwUnitCfg_pcst[idxHwUnit_u32].adrHwUnit_pst != NULL_PTR)
        {
            rba_Msc_Prv_xHwUnit_tst * xHwUnit_pst = &rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32];

            uint32 idxPrio_u32;

            // prepare queue anchors for all priorities
            for (idxPrio_u32 = 0uL; idxPrio_u32 < RBA_MSC_CFG_NR_PRIO_MAX; idxPrio_u32++)
            {
                // set start and end anchor to invalid
                xHwUnit_pst->xQueAnchr_ast[idxPrio_u32].idxStrt_uo = RBA_MSC_CFG_NR_CMD_MAX;
                xHwUnit_pst->xQueAnchr_ast[idxPrio_u32].idxEnd_uo  = RBA_MSC_CFG_NR_CMD_MAX;
            }

            // set command index on HW unit to invalid
            xHwUnit_pst->idxCmd_uo = RBA_MSC_CFG_NR_CMD_MAX;

            // set handler state to idle
            xHwUnit_pst->stHndlr_ven = rba_Msc_HndlrIdle_e;

            // call HW dependent part of the initialisation
            rba_Msc_Prv_End_HwDpdtInit(idxHwUnit_u32);
        }
    }

    // switch to interrupt mode
    rba_Msc_Prv_stInterruptMode_b = TRUE;
}

// #if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
#endif

#define  RBA_MSC_STOP_SEC_CODE_SLOW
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
