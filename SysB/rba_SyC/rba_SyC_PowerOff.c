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


/**
 * \rba_comp rba_SyC_Power
 * \ingroup rba_SyC
 * \brief Implementation of system control's service to switch off the ECU in Shutdown
 *
 *  @{
 */

#include "Std_Types.h"

#include "rba_SyC_PowerOff.h"
#include "rba_SyC_ShutdownServices.h"

#include "rba_IoSigPwr.h"
#include "WdgIf.h"


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/**
 * \brief System Control Power Supply Device Shut Off runnable for ShutDown
 *
 * \rba_service_id 83
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * Shut Off the ECU by switching off the voltage regulator (e.g. PSOFF bit in CY327).
 * \internal This function is only reached on PSS (NPSS is swicthed off before when MRly is opened) or NPSS with a sticky MRly.
 */
NORETURN FUNC(void, AUTOMATIC) rba_SyC_PowerOff(void)
{
    while (1 == 1)
    {
        /** Shut off power supply via PSOFF. */
        #ifndef RBA_SYC_USE_PWR_BIT_API
        (void)rba_IoSigPwr_SwitchOffPwrSply();
        #else
        (void)rba_IoSigPwr_SetReg_PsOff(TRUE);
        #endif

        /** Increase error counter of monitoring module. This mechanism shall ensure that the
            power supply is shut off via AB1 if PSOFF doesn't work.                           */
        (void)WdgIf_Rb_SetResponseTime(1600UL); // value taken from MoCCom_IncErrCnt internal implementation

        /** Check if there was a new wakeup event and generate a reset if a new wakeup exists. */
        rba_SyC_ShutdownServices_CheckWakeup();
    }
}

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
