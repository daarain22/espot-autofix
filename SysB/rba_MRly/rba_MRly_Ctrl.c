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
 * \rba_comp rba_MRly_Ctrl
 * \ingroup rba_MRly
 * \brief Main relay control
 * Calculation of the main relay target state.
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_MRly.h"
#include "rba_MRly_Prv.h"
#include "rba_MRly_Cfg_SchM.h"
#include "rba_MRly_PBcfg.h"
#include "rba_IoSigPwr.h"
#include "rba_SyC.h"

#ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
#include "Det.h"

// error ids
    #define RBA_MRLY_DET_ERROR_ID_NO_REACTION   (0)    /// rba_IoSigPwr_OpenMrly or rba_IoSigPwr_CloseMrly returns rba_IoSigPwr_stFailed_e unexpected
    #define RBA_MRLY_DET_ERROR_STATE_INVALID    (1)    /// State not defined

#endif

#include "rba_MRly_Environment_Cfg.h"   /* Added to switch between Abstarct and Bit API's*/

/*
 ***************************************************************************************************
 * Post Build configuration: Main relay Ctrl Switch Behaviour
 ***************************************************************************************************
 */

#ifndef RBA_MRLY_USE_PWR_ABSTRACT_API
static void rba_MRly_Ctlr_HwIf_Close(void);
static void rba_MRly_Ctlr_HwIf_Open(void);
static void rba_MRly_Ctrl_SetNl(boolean NL);
#endif


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define RBA_MRLY_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H

/* Main relay state machine for target state */
static VAR(rba_MRly_Ctrl_States_ten, AUTOMATIC) rba_MRly_Ctrl_State_en = rba_MRly_Ctrl_Open_e;

#define RBA_MRLY_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H


/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */
#define RBA_MRLY_START_SEC_MEASUREMENT_8
#include RBA_MRLY_MEMMAP_H
VAR(uint8, AUTOMATIC) rba_MRly_Ctrl_State_MP;
#define RBA_MRLY_STOP_SEC_MEASUREMENT_8
#include RBA_MRLY_MEMMAP_H


#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H

FUNC(void, AUTOMATIC) rba_MRly_Ctrl_Ini(void)
{

Std_ReturnType  pwrValid = E_NOT_OK;
boolean        pwrSignal = TRUE;

    #ifdef RBA_MRLY_USE_PWR_ABSTRACT_API
    /*Variable to check the return value from Pwr module*/
    rba_IoSigPwr_ReturnType_ten retVal = rba_IoSigPwr_stPending_e;
    #endif

    /* Check for the MRly switch behavior */
    switch (rba_MRly_Pbcfg_Get_Ctrl_SwitchBehaviour())
    {
        /* Configuration set to always on */
        case rba_MRly_Ctrl_Cfg_AlwaysOn_e:
        {
            /* Target state to closed always */
            rba_MRly_Ctrl_State_en = rba_MRly_Ctrl_Close_e;
        }
        break;
        /* Configuration set to Open In Wait */
        case rba_MRly_Ctrl_Cfg_OpenInWait_e:
        {
            /* Target state to open always */
            rba_MRly_Ctrl_State_en = rba_MRly_Ctrl_Open_e;
        }
        break;

        /* Configuration set to Open In PrepareShutdown */
        case rba_MRly_Ctrl_Cfg_OpenInPrepareShutdown_e:
        {
            /* Target state to closed */
            rba_MRly_Ctrl_State_en = rba_MRly_Ctrl_Close_e;
        }
        break;

        /* Configuration set to Callout */
        case rba_MRly_Ctrl_Cfg_CallOut_e:
        {
            /* Target state is decided by the callouts*/
            rba_MRly_Ctrl_State_en = rba_MRly_Ctrl_Callout_State_Ini();
        }
        break;
        default:
        {
            /* This path shall not be reached. The MRly Ctrl State is set to Closed for safety reasons*/
            rba_MRly_Ctrl_State_en = rba_MRly_Ctrl_Close_e;

            #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
            Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_CTRL_INI_SERVICE_ID,
                    RBA_MRLY_DET_ERROR_STATE_INVALID);
            #endif
        }
        break;
    }


    /* Send command to voltage regulator depending on state */
    if(rba_MRly_Ctrl_State_en == rba_MRly_Ctrl_Close_e)
    {
        /*Switch between Abstract APIs and Bit APIs of Pwr module*/
        #ifdef RBA_MRLY_USE_PWR_ABSTRACT_API

        /*Call to Pwr module to close the MRly*/
        retVal = rba_IoSigPwr_CloseMrly();
        #else
        rba_MRly_Ctlr_HwIf_Close();
        #endif
    }
    else
    {
        /*Care should be taken to open Main Relay only when Terminal 15 is in OFF position*/

        pwrValid = rba_IoSigPwr_GetReg_St(&pwrSignal) ;

        if((pwrValid == E_OK) && (pwrSignal == FALSE))
        {
            /*Switch between Abstract APIs and Bit APIs of Pwr module*/
            #ifdef RBA_MRLY_USE_PWR_ABSTRACT_API

            /*Call to Pwr module to open the MRly*/
            retVal = rba_IoSigPwr_OpenMrly();

            #else
            rba_MRly_Ctlr_HwIf_Open();
            #endif
        }
    }

    /*Switch between Abstract APIs and Bit APIs of Pwr module*/
    #ifdef RBA_MRLY_USE_PWR_ABSTRACT_API

    /*If the operation is failed, raise an error to DET*/
    if (retVal == rba_IoSigPwr_stFailed_e)
    {
        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
        Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_CTRL_INI_SERVICE_ID, RBA_MRLY_DET_ERROR_ID_NO_REACTION);
       #endif
    }
    #endif

}
FUNC(void, AUTOMATIC) rba_MRly_Ctrl_Proc_10ms(void)
{

Std_ReturnType  pwrValid = E_NOT_OK;
boolean        pwrSignal = TRUE;

    /* Target states of the main relay */
    rba_MRly_Ctrl_States_ten nextState;
    /*Variable to store the current system state*/
    rba_SyC_States_States_ten   SystemState;
    #ifdef RBA_MRLY_USE_PWR_ABSTRACT_API
    /*Variable to check the return value from Pwr module*/
    rba_IoSigPwr_ReturnType_ten retVal = rba_IoSigPwr_stPending_e;
    #endif

    /* Get static values */
    SchM_Enter_rba_MRly_Ctrl();
    nextState = rba_MRly_Ctrl_State_en;
    SchM_Exit_rba_MRly_Ctrl();

    /*Get the current system state for further reference. This is done to reduce the runtime by avoiding multiple calls*/
    SystemState =   rba_SyC_States_GetCurrentState();

    /* Check for the MRly switch behavior */
    switch (rba_MRly_Pbcfg_Get_Ctrl_SwitchBehaviour())
    {
        /* Configuration set to always on */
        case rba_MRly_Ctrl_Cfg_AlwaysOn_e:
        {
            /* Target state to closed always */
            nextState = rba_MRly_Ctrl_Close_e;
        }
        break;

        /* Configuration set to Open In Wait */
        case rba_MRly_Ctrl_Cfg_OpenInWait_e:
        {
            if ((SystemState == RBA_SYC_STATES_PREPARE_SHUTDOWN) ||(SystemState == RBA_SYC_STATES_SHUTDOWN) ||
                (SystemState == RBA_SYC_STATES_INIT)||(SystemState == RBA_SYC_STATES_WAIT))
            {
                nextState  =   rba_MRly_Ctrl_Open_e;
              }
              else
              {
                  nextState    =   rba_MRly_Ctrl_Close_e;
              }
        }
        break;

        /* Configuration set to Open In PrepareShutdown */
        case rba_MRly_Ctrl_Cfg_OpenInPrepareShutdown_e:
        {
            // Open main relay if Wait is active or if Prepare Shutdown is active or if ShutDown is active
            if ((SystemState == RBA_SYC_STATES_PREPARE_SHUTDOWN) ||(SystemState == RBA_SYC_STATES_SHUTDOWN))
              {
                nextState  =   rba_MRly_Ctrl_Open_e;
              }
              else
              {
                  nextState    =   rba_MRly_Ctrl_Close_e;
              }
        }
        break;

        /* Configuration set to Callout */
        case rba_MRly_Ctrl_Cfg_CallOut_e:
        {
            /* Target state is decided by the callouts*/
            nextState = rba_MRly_Ctrl_Callout_State();
        }
        break;
        default:
        {
            #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
            Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_CTRL_PROC_SERVICE_ID,
                    RBA_MRLY_DET_ERROR_STATE_INVALID);
            #endif
        }
        break;
    }

    /* Send command to voltage regulator depending on state */
    if(nextState == rba_MRly_Ctrl_Close_e)
    {
        #ifdef RBA_MRLY_USE_PWR_ABSTRACT_API

        /*Call to Pwr module to close the MRly*/
        retVal = rba_IoSigPwr_CloseMrly();
        #else
        rba_MRly_Ctlr_HwIf_Close();
        #endif
    }
    else
    {
        /*Care should be taken to open Main Relay only when Terminal 15 is in OFF position*/

        pwrValid = rba_IoSigPwr_GetReg_St(&pwrSignal) ;

        if((pwrValid == E_OK) && (pwrSignal == FALSE))
        {
            /*Switch between Abstract APIs and Bit APIs of Pwr module*/
            #ifdef RBA_MRLY_USE_PWR_ABSTRACT_API

            /*Call to Pwr module to open the MRly*/
            retVal = rba_IoSigPwr_OpenMrly();
            #else
            rba_MRly_Ctlr_HwIf_Open();
            #endif
        }
    }
    /*Switch between Abstract APIs and Bit APIs of Pwr module*/
    #ifdef RBA_MRLY_USE_PWR_ABSTRACT_API

    /*If the operation is failed, raise an error to DET*/
    if (retVal == rba_IoSigPwr_stFailed_e)
    {
        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
        Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_CTRL_PROC_SERVICE_ID, RBA_MRLY_DET_ERROR_ID_NO_REACTION);
        #endif
    }
    #endif

    /* Set static values */
    SchM_Enter_rba_MRly_Ctrl();
    rba_MRly_Ctrl_State_en = nextState;
    SchM_Exit_rba_MRly_Ctrl();


    /* update measurement points */
    rba_MRly_Ctrl_State_MP = (uint8)rba_MRly_Ctrl_State_en;
}

#ifndef RBA_MRLY_USE_PWR_ABSTRACT_API

/**
 * @brief Configuration Interface to open the main relay
 * Abstract order to open the main relay. This interface shall be mapped to DIO / Pwr-Layer / ....
 * In this example configuration the comand is sent to external voltage regulator to set NL-Bit
 */
static void rba_MRly_Ctlr_HwIf_Close(void)
{
    rba_MRly_Ctrl_SetNl(FALSE);
}


/**
 * @brief Configuration Interface to close the main relay
 * Abstract order to close the main relay. This interfaces shall be mapped to DIO / Pwr-Layer / ....
 * In this example configuration the comand is sent to external voltage regulator to set NL-Bit
 */
static void rba_MRly_Ctlr_HwIf_Open(void)
{
    rba_MRly_Ctrl_SetNl(TRUE);
}


static void rba_MRly_Ctrl_SetNl(boolean NL)
{
    Std_ReturnType retVal;

    retVal = rba_IoSigPwr_SetReg_Nl(NL);

    if (retVal == E_NOT_OK)
        {
        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
        Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_CTRL_SETNL_SERVICE_ID, RBA_MRLY_DET_ERROR_ID_NO_REACTION);
        #endif
        }

}

#endif

/*
 ***********************************************************************************************************************
 * APIs
 ***********************************************************************************************************************
 */

/**
 * @brief Interface to open the main relay in ShutDown
 *
 * This interface must only be called during ShutDown Phase. The ECU is switched off immediately in case of a non permanently supplied systems.
 *
 * * \rba_example
 * \code
 * #include "rba_MRly.h"
 *
 * void EcuM_AL_SwitchOff(void )
 * {
 *      rba_MRly_Diag_Stk_ShutDownPreparation();
 *      rba_MRly_Ctrl_OpenShDwn();
 *      rba_MRly_Diag_Stk_ShutDown();
 * }
 * \endcode
 */
FUNC(void, AUTOMATIC) rba_MRly_Ctrl_OpenShDwn(void)
{

    #ifdef RBA_MRLY_USE_PWR_ABSTRACT_API
    Std_ReturnType  pwrValid = E_NOT_OK;
    boolean        pwrSignal = TRUE;

    /*Variable to check the return value from Pwr module*/
    rba_IoSigPwr_ReturnType_ten retVal = rba_IoSigPwr_stPending_e;

    /*Care should be taken to open Main Relay only when Terminal 15 is in OFF position*/

    pwrValid = rba_IoSigPwr_GetReg_St(&pwrSignal) ;

    if((pwrValid == E_OK) && (pwrSignal == FALSE))
    {
        retVal = rba_IoSigPwr_OpenMrly();                // switch off main relay (NPSS should be switched off here)
    }

    /*If the operation is failed, raise an error to DET*/
    if (retVal == rba_IoSigPwr_stFailed_e)
    {
        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
        Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_CTRL_OPENSHDWN_SERVICE_ID, RBA_MRLY_DET_ERROR_ID_NO_REACTION);
        #endif
    }
    #else
    rba_MRly_Ctrl_SetNl(TRUE);
    #endif

}



/**
 * @brief Main relay target state
 *
 * @return: Target state of the main relay.
 *
 * @note: The main relay target state is the state the main relay @a should have. It does not
 * represent the actual state (which is measured or simulated).
 *
 * \rba_example
 * \code
 * #include "rba_MRly.h"
 *
 * void main(void )
 * {
 *      switch (rba_MRly_Ctrl_Get())
 *      {
 *          case rba_MRly_Ctrl_Close_e:
 *          // Main relay should be closed
 *          break;
 *
 *          case rba_MRly_Ctrl_Open_e:
 *          // Main relay should be open
 *          break;
 *      }

 * }
 * \endcode
 */
FUNC(rba_MRly_Ctrl_States_ten, AUTOMATIC) rba_MRly_Ctrl_Get(void)
{
    rba_MRly_Ctrl_States_ten currentState;

    SchM_Enter_rba_MRly_Ctrl();
    currentState = rba_MRly_Ctrl_State_en;
    SchM_Exit_rba_MRly_Ctrl();

    return currentState;
}

#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

//! @}

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

