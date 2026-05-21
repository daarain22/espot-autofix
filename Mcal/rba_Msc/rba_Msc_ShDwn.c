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


#define  RBA_MSC_START_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \brief Shut down the MSC command queue handling and switch to polling mode.
 *
 * To be able to use the MSC driver during shut down phase all command queues on all MSC HW units are cleared and
 * the MSC driver is switched to polling mode. During shut down only synchronous transmissions are possible because
 * there are no interrupts available.
 *
 * This function must be called just before interrupts are disabled. Interrupts are required to allow the handler to
 * complete an ongoing transmission and all pending transmissions. The function will return to the caller after all
 * transmissions are completed.
 *
 * This API is only present if asynchronous mode is enabled by configuration.
 ***********************************************************************************************************************
*/
void rba_Msc_ShDwn(void)
{
    // check if MSC is initialized and downstream is enabled
    if (!rba_Msc_Prv_stDsEnabled_b)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_SHDWN,
                              RBA_MSC_E_UNINIT);
#endif
    }
    else
    {
        // check if interrupt mode is set and poll until switch to polling mode was possible
        /* MR12 RULE 14.2 VIOLATION:
           File scope of the loop control variable is intended. It will be modified within the loop. */
        while (rba_Msc_Prv_stInterruptMode_b)
        {
            uint32  idxHwUnit_u32 = 0uL;
            boolean stBusy_b      = FALSE;

            // enter lock
            // -> necessary to ensure consistency between state of all HW units and interrupt mode
            SchM_Enter_rba_Msc_Driver();

            // loop over all HW units but stop at the 1st busy HW unit
            while ((idxHwUnit_u32 < RBA_MSC_CFG_NR_HWUNIT_MAX) && (stBusy_b == FALSE))
            {
                // get current handler status
                rba_Msc_Prv_stHndlr_ten stHndlr_en = rba_Msc_Prv_xHwUnit_ast[idxHwUnit_u32].stHndlr_ven;

                // check if queue handler is running on the current HW unit
                // -> this is the case if state is not off (not used in current PB variant) and not idle
                if ((stHndlr_en != rba_Msc_HndlrOff_e) && (stHndlr_en != rba_Msc_HndlrIdle_e))
                {
                    // yes, queue handler is running -> set busy marker
                    stBusy_b = TRUE;
                }

                idxHwUnit_u32++;
            }

            // if all HW units are not busy ...
            if (stBusy_b == FALSE)
            {
                // ... switch from interrupt mode to polling mode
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

            // exit lock
            SchM_Exit_rba_Msc_Driver();

            // at this point the queue handler ISRs can operate and continue to clear the queues if necessary
        }
    }
}


#define  RBA_MSC_STOP_SEC_CODE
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
