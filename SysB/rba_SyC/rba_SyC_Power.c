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
 *
 * \image html cy327.png
 * \brief System Control Power Supply Device Handling Implementation
 *
 *  @{
 */

#include "Std_Types.h"

#include "rba_SyC.h"

#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#include "rba_SyC_Power.h"
#include "rba_SyC_States.h"

#include "rba_IoSigPwr.h"
#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

//error ids
#define RBA_SYC_POWER_MAINFUNCTION_ERROR_NOT_INITIALIZED        (0)           /// Sub-Module is not initialized

#endif

#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
static VAR(boolean, AUTOMATIC) rba_SyC_Power_Prv_isInitialized_b = FALSE;
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/**
 * \brief System Control Power Supply Device Initialization.
 *
 * \rba_service_id 80
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * Initialize Stabi-Handling.
 *
 */
FUNC(void, AUTOMATIC) rba_SyC_Power_Init(void)
{
    /* CY327 */
    {
        #ifdef RBA_SYC_DISABLE_CAN_WAKEUP
        /* disable wakeup via CAN */
        (void)rba_IoSigPwr_SetReg_Can_Wak_En(FALSE);
        (void)rba_IoSigPwr_SetReg_Can_Wak_Cond(FALSE);
        #endif

        /* enable power supply and avoid switch-off after a wakeup */
        #ifndef RBA_SYC_USE_PWR_BIT_API
        (void)rba_IoSigPwr_SwitchOnPwrSply();
        (void)rba_IoSigPwr_EnableWakeUp();
        #else
        (void)rba_IoSigPwr_SetReg_PsOff(FALSE);
        (void)rba_IoSigPwr_SetReg_Fin_Wak(FALSE);
        //rba_IoSigPwr_SetReg_Fin_Wak_E(FALSE);
        #endif

    }

    rba_SyC_Power_Prv_isInitialized_b = TRUE;
}


/**
 * \brief System Control Power Supply Device Main runnable.
 *
 * \rba_service_id 81
 * \rba_notreentrant
 * \rba_async
 *
 * \par Description:
 * This functions handles the FIN_WAK bit of CY327.
 * FIN_WAK is re-set by hardware and has to be set by software to
 * indicate the wakeup was handled by the software and is now finished.
 * This is needed to enable switching off the ECU again after a wakeup.
 * This function must be scheduled every 10 ms.
 */
FUNC(void, AUTOMATIC) rba_SyC_Power_MainFunction(void)
{
    /* variables */
    VAR(rba_SyC_States_States_ten, AUTOMATIC)      state;


    /* check if sub-component is initialized */
    if(rba_SyC_Power_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_POWER_MAINFUNCTION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_POWER_MAINFUNCTION_ERROR_NOT_INITIALIZED);
        #endif
        return;
    }


    /*****************************************************************************************
     * Section 1: fetch and initialize data
     *****************************************************************************************/
    /* get external data */
    state                       = rba_SyC_States_GetCurrentState();

    /*****************************************************************************************
     * Section 2: processing
     *****************************************************************************************/
    /* refresh configuration of power supply module */
    #ifndef RBA_SYC_USE_PWR_BIT_API
    (void)rba_IoSigPwr_SwitchOnPwrSply();
    #else
    (void)rba_IoSigPwr_SetReg_PsOff(FALSE);
    #endif

    /* Wakeup-Finishing handling */
    switch(state)
    {

        /******************************************************************************************/
        case RBA_SYC_STATES_DRIVE:
        case RBA_SYC_STATES_POSTDRIVE:
        case RBA_SYC_STATES_PREPARE_SHUTDOWN:
        /******************************************************************************************/
        {
            #ifndef RBA_SYC_USE_PWR_BIT_API
            (void)rba_IoSigPwr_FinishWakeUp();
            #else
            (void)rba_IoSigPwr_SetReg_Fin_Wak(TRUE);
            //rba_IoSigPwr_SetReg_Fin_Wak_E(FALSE);
            #endif

        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        default:
        /******************************************************************************************/
        {
            // do nothing
        }
        break;
        /******************************************************************************************/

    } // end switch


    /*****************************************************************************************
     * Section 3: update and store data
     *****************************************************************************************/

    //nothing to store

}

/*! @} */
#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
