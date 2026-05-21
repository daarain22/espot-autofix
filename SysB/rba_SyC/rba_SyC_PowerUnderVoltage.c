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
 * \brief Implementation of system control's PowerUnderVoltage
 *  @{
 */


#include "rba_SyC_Environment_Cfg.h"
#include "Std_Types.h"

#include "rba_SyC_Cfg_SchM.h"

#include "rba_SyC.h"
#include "rba_SyC_States.h"
#include "rba_SyC_PowerUnderVoltage.h"

#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#include "rba_SyC_Environment_Cfg.h"

#include "rba_Reset.h"
#include "rba_IoMcuDio.h"
#include "rba_Gtm.h"
#include "Efx.h"

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// error ids
#define RBA_SYC_POWERUNDERVOLTAGE_INIT_ERROR_INVALID_STATE                (0)           /// Invlid state of PowerUnderVoltage
#define RBA_SYC_POWERUNDERVOLTAGE_INIT_ERROR_GTM_SETUP                    (1)           /// PowerUnderVoltage could not setup to GTM
#define RBA_SYC_POWERUNVERVOLTAGE_MAINFUNCTION_ERROR_NOT_INITIALIZED      (0)           /// Sub-Module is not initialized

#endif


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
static VAR(boolean, AUTOMATIC) rba_SyC_PowerUnderVoltage_Prv_isInitialized_b = FALSE;
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
static VAR(uint8,  AUTOMATIC) rba_SyC_PowerUnderVoltage_Prv_counter;     // count how often 5V undervoltage has happened
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_32
#include "rba_SyC_Cfg_MemMap.h"
/* MISRA RULE VIOLATION: Variable is read via debugger. */
static VAR(uint32, AUTOMATIC) rba_SyC_PowerUnderVoltage_Prv_time_ms_u32; // time in milliseconds how long 5V undervoltage occoured
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_32
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_PowerUnderVoltage_state_ten,    AUTOMATIC) rba_SyC_PowerUnderVoltage_Prv_state_en;       // current state of 5V undervolate detection
static VAR(rba_SyC_Time_HiRes_Ticks_t,             AUTOMATIC) rba_SyC_PowerUnderVoltage_Prv_timestamp;      // timestamp in ticks when last undervoltage was detected
/* MISRA RULE VIOLATION: Variable is read via debugger. */
static VAR(rba_SyC_PowerUnderVoltage_recovery_ten, AUTOMATIC) rba_SyC_PowerUnderVoltage_Prv_recovery_en;    // indicator if recovery was ok or not
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define RBA_SYC_POWERUNDERVOLATGE_CRITICAL_SECTION_ID 1


/*
 * ======================= undervolatge detection ===========================
 *
 * reset type:  SoftReset
 * reset id:    RBA_SYC_POWERUNDERVOLTAGE_RSTID_UV_DETECTED
 */

/* reset user-id if 5V undervoltage was detected in interrupt service routine */
#define RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_ISR 0

/* reset user-id if 5V undervoltage was detected in initialization before the interrupts are enabled */
#define RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_INIT 1

/* reset user-id if 5V undervoltage was detected during cyclic execution */
#define RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_CYCL 2
/* hint: normally this should never happen because ISR is triggerd before; this is a fallback */


/*
 * ========================== voltage recovery ==============================
 *
 * reset type:  SoftwareReset
 * resetid:     RBA_SYC_POWERUNDERVOLTAGE_RSTID_RECOVERY_FAILED
 */

/* wait 200 ms for voltage revocery after a 5V undervoltage event */
#define RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_TIME_MS 200
#define RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_TIME_TICKS MCU_RB_MS_TO_TICKS(RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_TIME_MS)

/* reset user-id if recovery failes within 200ms */
#define RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_RECOVERY_TIMEOUT 0

/* reset user-id if recovery failes after 200ms */
#define RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_RECOVERY_ERROR 1



#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/* workaround begin: wait for RST5 recovery -> should be done in SB */
#ifdef RBA_SYC_POWERUNDERVOLTAGE_WORKAROUND
static void rba_SyC_PowerUnderVoltage_Wait(void)
{
    {
        Std_ReturnType              retDio;
        rba_IoSigDio_stSignal_ten   stSignal_en;
        do
        {
            retDio = rba_IoMcuDio_Get(rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_RST5_IN_DIO, &stSignal_en);
        }
        while ((retDio == E_OK) && (rba_IoSigDio_stIdle_e == stSignal_en));
    }
}
#endif
/* workaround end */


//prototypes of internal functions
static void rba_SyC_PowerUnderVoltage_Prv_CalcNextState(rba_SyC_PowerUnderVoltage_state_ten* next_state_pen);

// Calculate the state of the 5V undervoltage based on Dio input
static void rba_SyC_PowerUnderVoltage_Prv_CalcNextState(rba_SyC_PowerUnderVoltage_state_ten* next_state_pen)
{
    /* variables */
    Std_ReturnType              retDio;
    rba_IoSigDio_stSignal_ten   stSignal_en;

    /* get external data */
    retDio             = rba_IoMcuDio_Get(rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_RST5_IN_DIO, &stSignal_en);

    if(retDio == E_OK)
    {
        if(stSignal_en == rba_IoSigDio_stIdle_e)
        {
            *next_state_pen = RBA_SYC_POWERUNDERVOLTAGE_STATE_5VUNDERVOLTAGE_OCCOURED;
        }
        else
        {
            *next_state_pen = RBA_SYC_POWERUNDERVOLTAGE_STATE_NO_5VUNDERVOLTAGE;
        }
    }
    else
    {
        *next_state_pen = RBA_SYC_POWERUNDERVOLTAGE_STATE_UNKNOWN;

        /* Reading from DIO failed. Jump back to SB */
        rba_Reset_Request(RBA_SYC_POWERUNDERVOLTAGE_RSTGRP,
                          RBA_SYC_POWERUNDERVOLTAGE_RSTID_DIO_READ_FAILED,
                          RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_INIT);

    }
}


/**
 * \brief System control runnable for initializing the PowerUnderVoltage calculation.
 *
 * \rba_service_id 90
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * PowerUnderVoltage calculation and triggering of resets during initialization.
 * \internal Must be called once in the very early initialization.
 *
 */
FUNC(void, AUTOMATIC) rba_SyC_PowerUnderVoltage_Init(void)
{
    /* variables */
    rba_SyC_PowerUnderVoltage_state_ten current_state_en;
    rba_SyC_PowerUnderVoltage_state_ten next_state_en;

    /* workaround begin: wait for RST5 recovery -> should be done in SB */
    #ifdef RBA_SYC_POWERUNDERVOLTAGE_WORKAROUND
    rba_SyC_PowerUnderVoltage_Wait();
    #endif
    /* workaround end */

    /* get internal data */
    current_state_en = rba_SyC_PowerUnderVoltage_Prv_state_en; // no critical section because OS is not running

    /* calculate next state */
    rba_SyC_PowerUnderVoltage_Prv_CalcNextState(&next_state_en);


    /* calculation of reaction */
    switch(next_state_en)
    {
        case RBA_SYC_POWERUNDERVOLTAGE_STATE_UNKNOWN:
        {
            rba_SyC_PowerUnderVoltage_Prv_recovery_en  = RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_UNKNOWN;

            if(current_state_en == RBA_SYC_POWERUNDERVOLTAGE_STATE_5VUNDERVOLTAGE_OCCOURED)
            {
                // undervoltage was before

                if((uint32)(rba_SyC_Time_HiRes_GetTicks() - rba_SyC_PowerUnderVoltage_Prv_timestamp) > RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_TIME_TICKS)
                {
                    // recovery NOT in time
                    rba_SyC_PowerUnderVoltage_Prv_recovery_en   = RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_NOT_OK;
                    /* calculate time */
                    rba_SyC_PowerUnderVoltage_Prv_time_ms_u32 = (uint32)(rba_SyC_Time_HiRes_ConvertTicksTo1Us(rba_SyC_Time_HiRes_GetTicks() - rba_SyC_PowerUnderVoltage_Prv_timestamp) / 1000);

                    /* jump back to SB */
                    rba_SyC_PowerUnderVoltage_Prv_state_en      = RBA_SYC_POWERUNDERVOLTAGE_STATE_UNKNOWN;
                    rba_Reset_Request(RBA_SYC_POWERUNDERVOLTAGE_RSTGRP,
                                      RBA_SYC_POWERUNDERVOLTAGE_RSTID_RECOVERY_FAILED,
                                      RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_RECOVERY_TIMEOUT);
                }
                else
                {
                    /* assume recovery is ok -> calculate time */
                    rba_SyC_PowerUnderVoltage_Prv_time_ms_u32 = (uint32)(rba_SyC_Time_HiRes_ConvertTicksTo1Us(rba_SyC_Time_HiRes_GetTicks() - rba_SyC_PowerUnderVoltage_Prv_timestamp) / 1000);
                }
            }
        }
        break; // end RBA_SYC_POWERUNDERVOLTAGE_STATE_UNKNOWN

        case RBA_SYC_POWERUNDERVOLTAGE_STATE_NO_5VUNDERVOLTAGE:
        {
            if(current_state_en == RBA_SYC_POWERUNDERVOLTAGE_STATE_5VUNDERVOLTAGE_OCCOURED)
            {
                // undervoltage was before

                if((uint32)(rba_SyC_Time_HiRes_GetTicks() - rba_SyC_PowerUnderVoltage_Prv_timestamp) > RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_TIME_TICKS)
                {
                    // recovery NOT in time
                    rba_SyC_PowerUnderVoltage_Prv_recovery_en   = RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_NOT_OK;
                    /* calculate time */
                    rba_SyC_PowerUnderVoltage_Prv_time_ms_u32 = (uint32)(rba_SyC_Time_HiRes_ConvertTicksTo1Us(rba_SyC_Time_HiRes_GetTicks() - rba_SyC_PowerUnderVoltage_Prv_timestamp) / 1000);

                    /* jump back to SB */
                    rba_SyC_PowerUnderVoltage_Prv_state_en      = RBA_SYC_POWERUNDERVOLTAGE_STATE_NO_5VUNDERVOLTAGE;
                    rba_Reset_Request(RBA_SYC_POWERUNDERVOLTAGE_RSTGRP,
                                      RBA_SYC_POWERUNDERVOLTAGE_RSTID_RECOVERY_FAILED,
                                      RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_RECOVERY_TIMEOUT);
                }
                else
                {
                    // recovery in time
                    rba_SyC_PowerUnderVoltage_Prv_recovery_en  = RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_OK;
                    /* calculate time */
                    rba_SyC_PowerUnderVoltage_Prv_time_ms_u32 = (uint32)(rba_SyC_Time_HiRes_ConvertTicksTo1Us(rba_SyC_Time_HiRes_GetTicks() - rba_SyC_PowerUnderVoltage_Prv_timestamp) / 1000);
                }

            }
        }
        break; // end RBA_SYC_POWERUNDERVOLTAGE_STATE_NO_VUNDERVOLTAGE

        case RBA_SYC_POWERUNDERVOLTAGE_STATE_5VUNDERVOLTAGE_OCCOURED:
        {
            if(current_state_en == RBA_SYC_POWERUNDERVOLTAGE_STATE_5VUNDERVOLTAGE_OCCOURED)
            {
                // undervoltage occured and was also before

               if((uint32)(rba_SyC_Time_HiRes_GetTicks() - rba_SyC_PowerUnderVoltage_Prv_timestamp) > RBA_SYC_POWERUNDERVOLTAGE_RECOVERY_TIME_TICKS)
               {
                   // undervoltage duration is too long

                   /* jump back to SB */
                   rba_Reset_Request(RBA_SYC_POWERUNDERVOLTAGE_RSTGRP,
                                     RBA_SYC_POWERUNDERVOLTAGE_RSTID_RECOVERY_FAILED,
                                     RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_RECOVERY_TIMEOUT);
               }
               else
               {
                   // undervoltage duration is still ok

                   /* jump back to SB */
                   rba_Reset_Request(RBA_SYC_POWERUNDERVOLTAGE_RSTGRP,
                                       RBA_SYC_POWERUNDERVOLTAGE_RSTID_UV_DETECTED,
                                       RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_INIT);
               }
            }
            else
            {
                // undervoltage occured but was not before

                /* count the 5V undervoltage cases */
                rba_SyC_PowerUnderVoltage_Prv_counter++;

                /* safe current state */
                rba_SyC_PowerUnderVoltage_Prv_state_en      = RBA_SYC_POWERUNDERVOLTAGE_STATE_5VUNDERVOLTAGE_OCCOURED;
                rba_SyC_PowerUnderVoltage_Prv_timestamp     = rba_SyC_Time_HiRes_GetTicks();
                rba_SyC_PowerUnderVoltage_Prv_time_ms_u32   = 0;

                /* trigger reset */
                rba_Reset_Request(RBA_SYC_POWERUNDERVOLTAGE_RSTGRP,
                                    RBA_SYC_POWERUNDERVOLTAGE_RSTID_UV_DETECTED,
                                    RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_INIT);
            }
        }
        break; // end RBA_SYC_POWERUNDERVOLTAGE_STATE_UNDERVOLTAGE_OCCOURED

        default:
        {
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Invlid state
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_POWERUNDERVOLTAGE_INIT_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_POWERUNDERVOLTAGE_INIT_ERROR_INVALID_STATE);
            #endif
        }
        break;
    } // end switch



    /* ========================================================================================
     * the code below is only reached if no 5V undervoltage was detected during initialization
     * ========================================================================================
     */

#ifdef RBA_SYC_POWERUNDERVOLTAGE_USE_GTM
    /* prepare GTM interrupt */
    {
        Std_ReturnType   RetVal;

        /* clear interrupt request at TIM */
        RetVal = rba_Gtm_SetTimReg(rba_Gtm_Tim_RST5_IN_GTM,
                                   RBA_GTM_TIM_CH_IRQ_NOTIFY,
                                   (0x1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)
                                   );

        /* activate interrupt reguest TIM */
        RetVal = rba_Gtm_SetTimReg(rba_Gtm_Tim_RST5_IN_GTM,
                                   RBA_GTM_TIM_CH_IRQ_EN,
                                   (0x1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)
                                   );

        if(RetVal == E_NOT_OK)
        {
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Could not setup to GTM
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_POWERUNDERVOLTAGE_INIT_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_POWERUNDERVOLTAGE_INIT_ERROR_GTM_SETUP);
            #endif
        }
    }
#endif


    /* update current state */
    current_state_en = next_state_en;

    /* update internal data */
    rba_SyC_PowerUnderVoltage_Prv_state_en = current_state_en;

    rba_SyC_PowerUnderVoltage_Prv_isInitialized_b = TRUE;
}


/**
 * \brief System Control Runnable to trigger a Reset in case of 5V Unservoltage
 *
 * \rba_service_id 91
 * \rba_reentrant
 * \rba_async
 *
 * \par Description:
 * PowerUnderVoltage calculation and triggering of resets during normal operation.
 */
FUNC(void, AUTOMATIC) rba_SyC_PowerUnderVoltage_MainFunction(void)
{
    /*The precompile switch should be enabled when there is no dedicated line is available for detection of 5v undervlotage*/
    #ifndef    RBA_SYC_POWERUNDERVOLTAGE_DISABLE_MAINFUNCTION

    /* variables */
    Std_ReturnType              retDio;
    rba_IoSigDio_stSignal_ten   stSignal_en;


    /* check if sub-component is initialized */
    if(rba_SyC_PowerUnderVoltage_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_POWERUNVERVOLTAGE_MAINFUNCTION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_POWERUNVERVOLTAGE_MAINFUNCTION_ERROR_NOT_INITIALIZED);
        #endif
        return;
    }


    /* read Dio */
    retDio = rba_IoMcuDio_Get(rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_RST5_IN_DIO, &stSignal_en);

    /* check if Dio could be read */
    if (retDio == E_OK)
    {

        /* check Dio is low => RST5 is active */
        if (rba_IoSigDio_stIdle_e == stSignal_en)
        { /* undervoltage is active */

            // lock to avoid inconsistent data which is also written in ISR
            RBA_SYC_POWERUNDERVOLATGE_ENTER_CRITICAL_SECTION(RBA_SYC_POWERUNDERVOLATGE_CRITICAL_SECTION_ID);
            {
                /* count the 5V undervoltage cases */
                rba_SyC_PowerUnderVoltage_Prv_counter++;

                /* safe current state */
                rba_SyC_PowerUnderVoltage_Prv_state_en      = RBA_SYC_POWERUNDERVOLTAGE_STATE_5VUNDERVOLTAGE_OCCOURED;
                rba_SyC_PowerUnderVoltage_Prv_timestamp     = rba_SyC_Time_HiRes_GetTicks();
                rba_SyC_PowerUnderVoltage_Prv_time_ms_u32   = 0;
            }
            RBA_SYC_POWERUNDERVOLATGE_LEAVE_CRITICAL_SECTION(RBA_SYC_POWERUNDERVOLATGE_CRITICAL_SECTION_ID);

            /* trigger reset */
            rba_Reset_Request(RBA_SYC_POWERUNDERVOLTAGE_RSTGRP,
                                RBA_SYC_POWERUNDERVOLTAGE_RSTID_UV_DETECTED,
                                RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_CYCL);
        }

    }

    else
    {
        /* Reading from DIO failed. Jump back to SB */
        rba_Reset_Request(RBA_SYC_POWERUNDERVOLTAGE_RSTGRP,
                          RBA_SYC_POWERUNDERVOLTAGE_RSTID_DIO_READ_FAILED,
                          RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_CYCL);

    }
    #endif
}


/**
 * \brief System Control Interrupt Service Routine to trigger a Reset in case of 5V Unservoltage
 *
 * \rba_service_id 92
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * PowerUnderVoltage calculation and triggering of resets in normal operation.
 */
FUNC(void, AUTOMATIC) rba_SyC_PowerUnderVoltage_Isr(void)
{

#ifdef RBA_SYC_POWERUNDERVOLTAGE_USE_GTM
    /* clear interrupt request at TIM */
    rba_Gtm_SetTimReg( rba_Gtm_Tim_RST5_IN_GTM,
                       RBA_GTM_TIM_CH_IRQ_NOTIFY,
                       (0x1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)
                       );
#endif

    // lock to avoid inconsistent data which is also written in MainFunction
    RBA_SYC_POWERUNDERVOLATGE_ENTER_CRITICAL_SECTION(RBA_SYC_POWERUNDERVOLATGE_CRITICAL_SECTION_ID);
    {
        /* count the 5V undervoltage cases */
        rba_SyC_PowerUnderVoltage_Prv_counter++;

        /* safe current state */
        rba_SyC_PowerUnderVoltage_Prv_state_en      = RBA_SYC_POWERUNDERVOLTAGE_STATE_5VUNDERVOLTAGE_OCCOURED;
        rba_SyC_PowerUnderVoltage_Prv_timestamp     = rba_SyC_Time_HiRes_GetTicks();
        rba_SyC_PowerUnderVoltage_Prv_time_ms_u32   = 0;
    }
    RBA_SYC_POWERUNDERVOLATGE_LEAVE_CRITICAL_SECTION(RBA_SYC_POWERUNDERVOLATGE_CRITICAL_SECTION_ID);

    /* trigger reset */
    rba_Reset_Request(RBA_SYC_POWERUNDERVOLTAGE_RSTGRP,
                        RBA_SYC_POWERUNDERVOLTAGE_RSTID_UV_DETECTED,
                        RBA_SYC_POWERUNDERVOLTAGE_RSTUSR_ISR);
}


/**
 * \brief System Control API to get the last 5V Unservoltage recovery status
 *
 * \rba_service_id 93
 * \rba_reentrant
 * \rba_sync
 *
 * \param[out] recovery_cpen Status of recovery from last occoured 5V undervoltage event
 *
 * \retval E_OK API was called sucessfully
 * \retval E_NOT_OK API was not called sucessfully (e.g. sub-module wa snot initialized before)
 *
 * \par Description:
 * System Control API to get the last 5V Unservoltage recovery status.
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_PowerUnderVoltage_GetLastRecovery(rba_SyC_PowerUnderVoltage_recovery_ten* const recovery_cpen)
{
    Std_ReturnType ret;

    /* check if sub-component is initialized */
    if(rba_SyC_PowerUnderVoltage_Prv_isInitialized_b != TRUE)
    {
        ret = E_NOT_OK;
    }
    else
    {
        ret = E_OK;
        *recovery_cpen = rba_SyC_PowerUnderVoltage_Prv_recovery_en; // no critial section needed because variable is written in initialization when OS is not running
    }

    return ret;
}


/**
 * \brief System Control API to get the last 5V Unservoltage time in milliseconds
 *
 * \rba_service_id 94
 * \rba_reentrant
 * \rba_sync
 *
 * \param[out] time_cpu32 Time in milliseconds of the last 5V undervoltage event
 *
 * \retval E_OK API was called sucessfully
 * \retval E_NOT_OK API was not called sucessfully (e.g. sub-module wa snot initialized before)
 *
 * \par Description:
 * System Control API to get the last 5V Unservoltage time in milliseconds.
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_PowerUnderVoltage_GetLastTime(uint32* const time_cpu32)
{
    Std_ReturnType ret;

    /* check if sub-component is initialized */
    if(rba_SyC_PowerUnderVoltage_Prv_isInitialized_b != TRUE)
    {
        ret = E_NOT_OK;
    }
    else
    {
        ret = E_OK;
        *time_cpu32 = rba_SyC_PowerUnderVoltage_Prv_time_ms_u32; // no critial section needed because variable is written in initialization when OS is not running
    }

    return ret;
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
