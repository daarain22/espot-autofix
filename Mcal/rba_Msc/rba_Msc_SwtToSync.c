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


#define  RBA_MSC_START_SEC_CODE_SLOW
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \brief Switch to synchronous mode.
 *
 * Switch the MSC driver/handler from interrupt driven asynchronous mode to interrupt and DMA free synchronous mode
 * when interrupts are already disabled. This API will be able to complete an ongoing transmission regardless of the
 * current state of the MSC driver/handler.
 * Also all pending transmissions will be completed before the API returns to the caller.
 *
 * In contrast to rba_Msc_ShDwn this function must be called under lock or with disabled interrupts. To ensure that no
 * ISR of the MSC driver/handler is active it must be called only at lowest CPU priority.
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 ***********************************************************************************************************************
*/
void rba_Msc_SwtToSync(void)
{
    // check if MSC is initialized and downstream is enabled
    if (!rba_Msc_Prv_stDsEnabled_b)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_SWTTOSYNC,
                              RBA_MSC_E_UNINIT);
#endif
    }
    else
    {
        // check if asynchronous mode is active and poll until switch to synchronous mode was possible
        // -> rba_Msc_Prv_stInterruptMode_b == TRUE indicates that asynchronous mode is active
        /* MR12 RULE 14.2 VIOLATION:
           File scope of the loop control variable is intended. It will be modified within the loop. */
        while (rba_Msc_Prv_stInterruptMode_b)
        {
            uint32  idxHwUnit_u32;
            boolean stBusy_b = FALSE;

            // process all HW units
            for (idxHwUnit_u32 = 0uL; idxHwUnit_u32 < RBA_MSC_CFG_NR_HWUNIT_MAX; idxHwUnit_u32++)
            {
                // get current handler status
                rba_Msc_Prv_stHndlr_ten stHndlr_en = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven;

                // check if queue handler is running on the current HW unit
                // -> this is the case if state is not off (not used in current PB variant) and not idle
                if ((stHndlr_en != rba_Msc_HndlrOff_e) && (stHndlr_en != rba_Msc_HndlrIdle_e))
                {
                    // yes, queue handler is running -> set busy marker
                    stBusy_b = TRUE;

                    // check if the HW unit is ready for the next state
                    // -> this will call the handler whenever appropriate
                    rba_Msc_Prv_ChkHwUnitSt(idxHwUnit_u32);
                }
            }

            // if all HW units are not busy ...
            if (stBusy_b == FALSE)
            {
                // ... switch from interrupt driven asynchronous mode to interrupt free synchronous mode
                rba_Msc_Prv_stInterruptMode_b = FALSE;

                // process all HW units
                for (idxHwUnit_u32 = 0uL; idxHwUnit_u32 < RBA_MSC_CFG_NR_HWUNIT_MAX; idxHwUnit_u32++)
                {
                    // check if HW unit is configured in current PB variant
                    if (rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven != rba_Msc_HndlrOff_e)
                    {
                        // call HW dependent part for shutdown
                        rba_Msc_Prv_HwDpdtShDwn(idxHwUnit_u32);
                    }
                }
            }
        }
    }
}


#define  RBA_MSC_STOP_SEC_CODE_SLOW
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
