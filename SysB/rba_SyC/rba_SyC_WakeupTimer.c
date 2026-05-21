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
 * \rba_comp rba_SyC_WakeupTimer
 * \ingroup rba_SyC
 * \brief Implementation of system control's Wakeup Timer
 *  @{
 */

#include "rba_SyC.h"

/* check configuration */
#ifndef RBA_SYC_WAKEUPTIMER_MODE
    #error rba_SyC: configuration of RBA_SYC_WAKEUPTIMER_MODE is not available
#endif
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

/* configured requested range */
#define RBA_SYC_WAKEUPTIMER_MAXIMUM_RANGE_CFG (8640000)
/* = 100 days; has to be <= what is configured to rba_IoSigRtc as Signal Request -> Required minimum range */
#define RBA_SYC_WAKEUPTIMER_MINIMUM_RANGE_CFG (5)
#define RBA_SYC_WAKEUPTIMER_72HOURS (259200)

#include "rba_SyC_Cfg_SchM.h"
#define RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID 1

#define RBA_SYC_WAKEUPTIMER_DEBUG 0 //for local debugging

#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
#include "Bfx.h"
#include "rba_IoSigRtc.h"
#include "rba_SyC_Prv.h"

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// error ids
#define RBA_SYC_WAKEUPTIMER_SHUTDOWN_ERROR_ACCESS_RTC            (0)           /// WakeupTimer could not be read or written from/to hardware via rba_IoSigRtc in Shutdown
#define RBA_SYC_WAKEUPTIMER_SHUTDOWN_ERROR_ACCESS_FIM            (1)           /// WakeupTimer cannot access FiM in Shutdown

#endif

#endif

/**
 * \brief Datatype for state of the Wakeup Timer
 *
 * Datatype for state of the Wakeup Timer.
 */
typedef enum
{
    RBA_SYC_WAKEUPTIMER_STATE_OFF = 0, //!< Wakeup Timer is off
    RBA_SYC_WAKEUPTIMER_STATE_ON  = 1  //!< Wakeup Timer is on
} rba_SyC_WakeupTimer_state_ten;

/* configured requested range */
#define RBA_SYC_WAKEUPTIMER_RANGE (8640000)
/* = 100 days; has to be <= what is configured to rba_IoSigRtc as Signal Request -> Required minimum range */

/* private data */
#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
static VAR(boolean, AUTOMATIC) rba_SyC_WakeupTimer_Prv_isInitialized_b = FALSE;
#endif
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
static VAR(rba_SyC_WakeupTimer_state_ten, AUTOMATIC) rba_SyC_WakeupTimer_Prv_state;
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_32
#include "rba_SyC_Cfg_MemMap.h"
#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
static VAR(uint32, AUTOMATIC) rba_SyC_WakeupTimer_Prv_time_u32;
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_32
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_SUPPLY_MEM
#include "rba_SyC_Cfg_MemMap.h"
#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
VAR(uint32, AUTOMATIC) rba_SyC_Rtc_Prv_RamBuf_u32;                        //Stop counter value in ram buffer
VAR(uint8, AUTOMATIC) rba_SyC_WakeupTimer_Prv_Bits_u8;                    //bitfield for WakeupTimer
#endif
#define RBA_SYC_STOP_SEC_VAR_SUPPLY_MEM
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

//prototypes of internal functions
#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
static void rba_SyC_WakeupTimer_Prv_StopSetStartRtc(uint32 value_u32, rba_IoSigRtc_stCntrModes_ten mode_en, boolean* error_pb);
#endif


#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
static void rba_SyC_WakeupTimer_Prv_StopSetStartRtc(uint32 value_u32, rba_IoSigRtc_stCntrModes_ten mode_en, boolean* error_pb)
{
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    Std_ReturnType                      rba_SyC_WakeupTimer_Prv_retRtcStop;
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    Std_ReturnType                      rba_SyC_WakeupTimer_Prv_retRtcSet;
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    Std_ReturnType                      rba_SyC_WakeupTimer_Prv_retRtcStart;

    /* dfault statements */
    rba_SyC_WakeupTimer_Prv_retRtcStop    = E_NOT_OK;
    rba_SyC_WakeupTimer_Prv_retRtcSet     = E_NOT_OK;
    rba_SyC_WakeupTimer_Prv_retRtcStart   = E_NOT_OK;


    /* stop counter */
    rba_SyC_WakeupTimer_Prv_retRtcStop = rba_IoSigRtc_StopCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter);
    /* continue only if access to rba_IoSig_Rtc was successfull */
    if((rba_SyC_WakeupTimer_Prv_retRtcStop == E_OK))
    {
        /* set timer mode and value */
        rba_SyC_WakeupTimer_Prv_retRtcSet = rba_IoSigRtc_SetCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter,
                                                                    value_u32, mode_en);
        /* continue only if access to rba_IoSig_Rtc was successfull */
        if((rba_SyC_WakeupTimer_Prv_retRtcSet == E_OK))
        {
            /* start counter */
            rba_SyC_WakeupTimer_Prv_retRtcStart = rba_IoSigRtc_StartCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter);
            /* continue only if access to rba_IoSig_Rtc was successfull */
            if((rba_SyC_WakeupTimer_Prv_retRtcStart == E_OK))
            {
                (*error_pb) = FALSE;

                /* start bit is already set, no additional task necessary */
            }
        }
    }
}
#endif


#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
/**
 * \brief System Control's Wakeup Timer Runnable for Initialization
 *
 * \rba_service_id 160
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * Wakeup Timer initialization
 */
FUNC(void, AUTOMATIC) rba_SyC_WakeupTimer_Init(void)
{

    rba_SyC_WakeupTimer_Prv_isInitialized_b = TRUE;
}
#endif



#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
FUNC(void, AUTOMATIC) rba_SyC_WakeupTimer_MainFunction(void)
{
    /* check if sub-component is initialized */
    if(rba_SyC_WakeupTimer_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // An Det error is not reported because it can regularily happen to call this MainFunction before the
        // Init function was called in state STARTUP2
        #endif
        return;
    }

}
#endif //#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)


#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
/**
 * \brief System Control's Wakeup Timer Runnable for Shutdown
 *
 * \rba_service_id 161
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * Wakeup Timer shutdown
 */
FUNC(void, AUTOMATIC) rba_SyC_WakeupTimer_Shutdown(void)
{
    /* variables */

#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    uint32                              rba_SyC_WakeupTimer_Prv_currentTime_u32;
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    rba_SyC_WakeupTimer_state_ten   rba_SyC_WakeupTimer_Prv_currentState;
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    boolean                             rba_SyC_WakeupTimer_Prv_error_b;
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    Std_ReturnType                      rba_SyC_WakeupTimer_Prv_retRtcGet;
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    rba_IoSigRtc_tiCounter_tu32         rba_SyC_WakeupTimer_Prv_tiRemaining_u32;
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    rba_IoSigRtc_stCntrModes_ten        rba_SyC_WakeupTimer_Prv_counterMode_en;   //is the counter in the correct mode?
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    rba_IoSigRtc_stCounter_tu32         rba_SyC_WakeupTimer_Prv_counterState_u32; //is the counter running?
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    rba_IoSigRtc_stCntrModes_ten        rba_SyC_WakeupTimer_Prv_timer_mode_en;
#if (RBA_SYC_WAKEUPTIMER_DEBUG == 1)
    static
#endif
    boolean                             rba_SyC_WakeupTimer_Prv_timer_start_b;


    /* get internal data */
    RBA_SYC_WAKEUPTIMER_ENTER_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);
    {
        rba_SyC_WakeupTimer_Prv_currentState    = rba_SyC_WakeupTimer_Prv_state;
        rba_SyC_WakeupTimer_Prv_currentTime_u32 = rba_SyC_WakeupTimer_Prv_time_u32;
    }
    RBA_SYC_WAKEUPTIMER_LEAVE_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);

    /* default statement */
    rba_SyC_WakeupTimer_Prv_error_b       = TRUE;
    rba_SyC_WakeupTimer_Prv_retRtcGet     = E_NOT_OK;
    rba_SyC_WakeupTimer_Prv_timer_mode_en = rba_IoSigRtc_EcuOffTimeMeas_e;
    rba_SyC_WakeupTimer_Prv_timer_start_b = FALSE;

    /* get external data */
    rba_SyC_WakeupTimer_Prv_retRtcGet = rba_IoSigRtc_GetCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter,
                                     &rba_SyC_WakeupTimer_Prv_tiRemaining_u32, &rba_SyC_WakeupTimer_Prv_counterMode_en, &rba_SyC_WakeupTimer_Prv_counterState_u32);

    if(rba_SyC_WakeupTimer_Prv_retRtcGet == E_NOT_OK)
    {
        // no setup of the timer due to no access to rba_IoSigRtc
        // StopCounter shall not be influenced
        rba_SyC_WakeupTimer_Prv_error_b = TRUE;
    }

    // Normal case
    else
    {
        if(     (rba_SyC_WakeupTimer_Prv_currentState    == RBA_SYC_WAKEUPTIMER_STATE_ON)                     // check whether wakeup timer started (via API e.g. by ASW)
             && (rba_SyC_WakeupTimer_Prv_currentTime_u32 >= (uint32)RBA_SYC_WAKEUPTIMER_MINIMUM_RANGE_CFG)    // check set time is within the minimum range
             && (rba_SyC_WakeupTimer_Prv_currentTime_u32 <= (uint32)RBA_SYC_WAKEUPTIMER_MAXIMUM_RANGE_CFG)    // check set time is within the maximum range
           )
        {
            /* setup the timer for Wakeup */
            rba_SyC_WakeupTimer_Prv_timer_mode_en       = rba_IoSigRtc_EcuWakeUp_e;                   // choose the mode used for switching on the ECU
            rba_SyC_WakeupTimer_Prv_timer_start_b       = TRUE;                                       // start the timer with sequence stop/set/start
            rba_SyC_Rtc_Prv_RamBuf_u32                  = rba_SyC_WakeupTimer_Prv_currentTime_u32;    // timer value for wakeup

            /* Set bit for start counter in shutdown for Wakeup */
            Bfx_SetBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_START_ECUWAKEUP);

            /* Clear bit because StopCounter will not be used only for EcuOffTime  */
            Bfx_ClrBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_START_ECUOFFTIME);

        }
        // if wakeuptimer is not activated and set correctly during runtime but EcuOffTime is configured
        #if (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_ACTIVE)
        else if (    (Bfx_TstBitMask_u32u32_u8(rba_SyC_WakeupTimer_Prv_counterState_u32, RBA_IOSIGRTC_ST_MASK_IS_COUNTING) != TRUE)
                /* restart rtc is configured */
                #if (RBA_SYC_RESTART_RTC == 1)
                     /* remaining time is less then 72h */
                  || (rba_SyC_WakeupTimer_Prv_tiRemaining_u32 < (uint32)RBA_SYC_WAKEUPTIMER_72HOURS)
                #endif
                )
        {
            /* setup the timer for Ecu Off Time measurement without wakeup the ECU */
            rba_SyC_WakeupTimer_Prv_timer_mode_en       = rba_IoSigRtc_EcuOffTimeMeas_e;           // choose a mode used for Ecu Off Time measurement and not used for switching on or off the ECU
            rba_SyC_WakeupTimer_Prv_timer_start_b       = TRUE;                                    // start the timer with sequence stop/set/start
            rba_SyC_Rtc_Prv_RamBuf_u32                  = RBA_SYC_WAKEUPTIMER_RANGE;               // high timer value

            /* Set bit for start counter in shutdown for EcuOffTime */
            Bfx_SetBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_START_ECUOFFTIME);

            /* Clear bit because StopCounter will not be used for Wakeup*/
            Bfx_ClrBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_START_ECUWAKEUP);
        }
        else
        {
            /* timer is already running */
            rba_SyC_WakeupTimer_Prv_timer_start_b        = FALSE;                                   // do not start the timer
            rba_SyC_Rtc_Prv_RamBuf_u32                   = rba_SyC_WakeupTimer_Prv_tiRemaining_u32; // read value shall be stored


            /* Clear bit because StopCounter will not be started for EcuOffTime, only time will be stored  */
            Bfx_ClrBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_START_ECUOFFTIME);
            /* Clear bit because StopCounter will not be used for Wakeup*/
            Bfx_ClrBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_START_ECUWAKEUP);
        }
        #else
        else
        {
            /* store default value because the wakeup timer was not started or the set time is not in range */
            rba_SyC_Rtc_Prv_RamBuf_u32 = 0;

            /* StopCounter shall not be influenced because the wakeup timer was not started or the set time is not in range */
            /* Clear bit because StopCounter shall not be used */
            Bfx_ClrBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_START_ECUWAKEUP);
            /* Clear bit because StopCounter shall not be used */
            Bfx_ClrBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_START_ECUOFFTIME);

        }
        #endif

        /* start sequence stop/set/start */
        /* sequence will be aborted if access problems occur */
        if(rba_SyC_WakeupTimer_Prv_timer_start_b == TRUE)
        {

            rba_SyC_WakeupTimer_Prv_StopSetStartRtc(rba_SyC_Rtc_Prv_RamBuf_u32,rba_SyC_WakeupTimer_Prv_timer_mode_en,&rba_SyC_WakeupTimer_Prv_error_b);

        }
        /* no start sequence */
        else
        {
            /*no start sequence but access to rba_IoSigRtc was successfull */
            rba_SyC_WakeupTimer_Prv_error_b = FALSE;
        }
    }


    if(rba_SyC_WakeupTimer_Prv_error_b == TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_WAKEUPTIMER_SHUTDOWN_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_WAKEUPTIMER_SHUTDOWN_ERROR_ACCESS_RTC);
        #endif

        /* Set bit for access error of rba_IoSigRtc */
        Bfx_SetBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_ERROR_ACCESS);

        /* Clear bit because StopCounter state is unknown */
        Bfx_ClrBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_START_ECUWAKEUP);
        /* Clear bit because StopCounter state is unknown */
        Bfx_ClrBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_START_ECUOFFTIME);

        /* store default value because of unknown status of StopCounter */
        rba_SyC_Rtc_Prv_RamBuf_u32 = 0;
    }
    else
    {
        /* Clear bit because access to rba_IoSigRtc was successfull */
        Bfx_ClrBit_u8u8(&rba_SyC_WakeupTimer_Prv_Bits_u8, (uint8)RBA_SYC_WAKEUPTIMER_ERROR_ACCESS);
    }

}
#endif


/* APIs */

#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
/**
 * \brief System Control's Wakeup Timer API to switch on the timer
 *
 * \rba_service_id 162
 * \rba_reentrant
 * \rba_sync
 *
 * \retval E_OK Timer was switched on sucessfully
 * \retval E_NOT_OK The timer could not be switched on
 *
 * \par Description:
 * API to switch on the timer
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_On(void)
{

    /* variables */
    Std_ReturnType                  retval;
    rba_SyC_WakeupTimer_state_ten   new_state;
    uint32                          time_u32;

    /* default statements */
    retval      = E_NOT_OK;
    new_state   = RBA_SYC_WAKEUPTIMER_STATE_OFF;

    /* get internal data */
    RBA_SYC_WAKEUPTIMER_ENTER_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);
    {
        time_u32 = rba_SyC_WakeupTimer_Prv_time_u32;
    }
    RBA_SYC_WAKEUPTIMER_LEAVE_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);

    /* get external data */
      // nothing

    /* check range */
    if( (time_u32 <= (uint32)RBA_SYC_WAKEUPTIMER_MAXIMUM_RANGE_CFG) && (time_u32 >= (uint32)RBA_SYC_WAKEUPTIMER_MINIMUM_RANGE_CFG) )
    {
        /* range is ok */
        new_state = RBA_SYC_WAKEUPTIMER_STATE_ON;
        retval = E_OK; //switch on was succesful
    }


    /* update internal data */
    RBA_SYC_WAKEUPTIMER_ENTER_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);
    {
        rba_SyC_WakeupTimer_Prv_state = new_state;
    }
    RBA_SYC_WAKEUPTIMER_LEAVE_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);

    return retval;
}
#endif


#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
/**
 * \brief System Control's Wakeup Timer API to switch off the timer
 *
 * \rba_service_id 163
 * \rba_reentrant
 * \rba_sync
 *
 * \retval E_OK Timer was switched off sucessfully
 * \retval E_NOT_OK The timer could not be switched off
 *
 * \par Description:
 * API to switch off the timer
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_Off(void)
{
    /* variables */
    Std_ReturnType retval;

    /* default statements */
    retval = E_NOT_OK;

    /* get internal data */
      // nothing

    /* get external data */
      // nothing

    /* calculation */
    retval = E_OK; //nothing to calculate, so nothing can go wrong

    /* update internal data */
    RBA_SYC_WAKEUPTIMER_ENTER_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);
    {
        rba_SyC_WakeupTimer_Prv_state = RBA_SYC_WAKEUPTIMER_STATE_OFF;
    }
    RBA_SYC_WAKEUPTIMER_LEAVE_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);

    return retval;
}
#endif


#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
/**
 * \brief System Control's Wakeup Timer API to query if the timer is switched on or off
 *
 * \rba_service_id 164
 * \rba_reentrant
 * \rba_sync
 *
 * \param[out] status_b TRUE = Timer is switched on
 *
 * \retval E_OK Timer state could be read sucessfully
 * \retval E_NOT_OK The timer state could not be read
 *
 * \par Description:
 * API to query if the timer is switched on or off
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_isOn(boolean* status_b)
{
    /* variables */
    Std_ReturnType retval;
    rba_SyC_WakeupTimer_state_ten state;

    /* default statements */
    retval = E_NOT_OK;

    /* get internal data */
    RBA_SYC_WAKEUPTIMER_ENTER_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);
    {
        state = rba_SyC_WakeupTimer_Prv_state;
    }
    RBA_SYC_WAKEUPTIMER_LEAVE_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);

    /* get external data */
      // nothing

    /* calculation */
    if(state == RBA_SYC_WAKEUPTIMER_STATE_ON)
    {
        *status_b = TRUE;
    }
    else
    {
        *status_b = FALSE;
    }

    retval = E_OK; //nothing to calculate, so nothing can go wrong

    /* update internal data */
      // nothing

    return retval;
}
#endif



#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
/**
 * \brief System Control's Wakeup Timer API to set the timer
 *
 * \rba_service_id 165
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] time_u32 Time value the timer to be set (in seconds)
 *
 * \retval E_OK New timer value set succesfully
 * \retval E_NOT_OK New timer value could not be set
 *
 * \par Description:
 *  API to set the timer
 *  A previous set value will be overwritten.
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_SetTime(uint32 time_u32)
{
    /* variables */
    Std_ReturnType retval;

    /* default statements */
    retval = E_NOT_OK;

    /* get internal data */
      // nothing

    /* get external data */
      // nothing

    /* calculation */
    if(time_u32 > (uint32)RBA_SYC_WAKEUPTIMER_MAXIMUM_RANGE_CFG)
    {
        /* time out of upper range */
        retval = E_NOT_OK;
    }
    else if(time_u32 < (uint32)RBA_SYC_WAKEUPTIMER_MINIMUM_RANGE_CFG)
    {
        /* time out of lower range */
        retval = E_NOT_OK;
    }
    else
    {
        /* time inside range */
        retval = E_OK;

        /* update internal data */
        RBA_SYC_WAKEUPTIMER_ENTER_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);
        {
            rba_SyC_WakeupTimer_Prv_time_u32 = time_u32;
        }
        RBA_SYC_WAKEUPTIMER_LEAVE_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);
    }
    return retval;
}
#endif


#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
/**
 * \brief System Control's Wakeup Timer API to get the current set timer value
 *
 * \rba_service_id 166
 * \rba_reentrant
 * \rba_sync
 *
 * \param[out] time_u32 Time value the timer (in seconds)
 *
 * \retval E_OK Timer value read succesfully
 * \retval E_NOT_OK Timer value could not be read
 *
 * \par Description:
 *  API to get the current set timer value
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_GetTime(uint32* time_pu32)
{
    /* variables */
    Std_ReturnType retval;

    /* default statements */
    retval = E_NOT_OK;

    /* get internal data */
    RBA_SYC_WAKEUPTIMER_ENTER_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);
    {
        *time_pu32 = rba_SyC_WakeupTimer_Prv_time_u32;
    }
    RBA_SYC_WAKEUPTIMER_LEAVE_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);

    /* get external data */
      // nothing

    /* calculation */
    retval = E_OK; //nothing to calculate, so nothing can go wrong

    /* update internal data */
      // nothing

    return retval;
}
#endif


#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
/**
 * \brief System Control's Wakeup Timer API to get the last set timer value
 *
 * \rba_service_id 167
 * \rba_reentrant
 * \rba_sync
 *
 * \param[out] time_u32 Last time value the timer (in seconds)
 *
 * \retval E_OK Timer value read succesfully
 * \retval E_NOT_OK Timer value could not be read
 *
 * \par Description:
 *  API to get the last set timer value
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_WakeupTimer_GetLastTime(uint32* time_pu32)
{
    /* variables */
    Std_ReturnType retval;

    /* default statements */
    retval = E_NOT_OK;

    /* get internal data */
    RBA_SYC_WAKEUPTIMER_ENTER_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);
    {
        *time_pu32 = rba_SyC_Rtc_Prv_RamBuf_u32;
    }
    RBA_SYC_WAKEUPTIMER_LEAVE_CRITICAL_SECTION(RBA_SYC_WAKEUPTIMER_CRITICAL_SECTION_ID);

    /* get external data */
      // nothing

    /* calculation */
    retval = E_OK; //nothing to calculate, so nothing can go wrong

    /* update internal data */
      // nothing

    return retval;
}
#endif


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
