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
 * \rba_comp rba_SyC_EcuOffTime
 * \ingroup rba_SyC
 * \brief Implementation of system control's EcuOffTime calculation
 *  @{
 */


#include "rba_SyC.h"
#include "rba_SyC_Cfg_SchM.h"

/* check configuration */
#ifndef RBA_SYC_ECUOFFTIME_MODE
    #error Configuration of RBA_SYC_ECUOFFTIME_MODE is missing.
#else
    #if   (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_DISABLED)
    #elif (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_ACTIVE)
    #else
        #error Configuration of RBA_SYC_ECUOFFTIME_MODE is wrong.
    #endif
#endif
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#define RBA_SYC_ECUOFFTIME_DEBUG 0 //for local debugging

#if (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_ACTIVE)
#include "Bfx.h"
#include "rba_IoSigRtc.h"
#include "rba_IoSigPwr.h"
#include "rba_EepAdaptDGS.h"
#include "rba_SyC_Prv.h"

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// error ids
#define RBA_SYC_ECUOFFTIME_INIT_ERROR_ACCESS_RTC                (0)           /// EcuOffTime could not read or write from/to hardware via rba_IoSigRtc
#define RBA_SYC_ECUOFFTIME_MAINFUNCTION_ERROR_ACCESS_RTC        (0)           /// Rtc hardware cannot be accessed
#define RBA_SYC_ECUOFFTIME_MAINFUNCTION_INVALID_STATE           (1)           /// State is invalid
#define RBA_SYC_ECUOFFTIME_MAINFUNCTION_ERROR_SUPPLYMEM         (2)           /// Problem with Supply Mem usage
#define RBA_SYC_ECUOFFTIME_SHUTDOWN_ERROR_ACCESS_RTC            (0)           /// Rtc hardware cannot be accessed

#endif

#endif


/* private data */
#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
#if (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_ACTIVE)
static VAR(boolean, AUTOMATIC) rba_SyC_EcuOffTime_Prv_isInitialized_b = FALSE;
#endif
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"


#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_32
#include "rba_SyC_Cfg_MemMap.h"
#if (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_ACTIVE)
static VAR(uint32, AUTOMATIC) rba_SyC_EcuOffTime_Prv_Value_u32;   //ECU Off Time in seconds
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_32
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
#if (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_ACTIVE)
static VAR(rba_SyC_EcuOffTime_Validity_ten, AUTOMATIC)  rba_SyC_EcuOffTime_Prv_Validity;          //indicate the validity of the ECU Off Time
static VAR(rba_SyC_EcuOffTime_States_ten, AUTOMATIC)    rba_SyC_EcuOffTime_Prv_CurrentState;      //Current state
static VAR(rba_SyC_EcuOffTime_States_ten, AUTOMATIC)    rba_SyC_EcuOffTime_Prv_PreviousState;     //Previous state
static VAR(rba_SyC_Time_Ticks_t, AUTOMATIC)             rba_SyC_EcuOffTime_Prv_Timestamp_ticks;   //ECU Off Time in seconds
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
/* MISRA RULE 8.8 VIOLATION:  measurement point is not declared in header file because usage is only in this file */
VAR(uint8, AUTOMATIC) rba_SyC_EcuOffTime_Validity_MP;                //indicate the validity of the ECU Off Time
#define RBA_SYC_STOP_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_MEASUREMENT_32
#include "rba_SyC_Cfg_MemMap.h"
/* MISRA RULE 8.8 VIOLATION: measurement point is not declared in header file because usage is only in this file */
VAR(uint32, AUTOMATIC) rba_SyC_EcuOffTime_Value_MP;                  //ECU Off Time in seconds
#define RBA_SYC_STOP_SEC_MEASUREMENT_32
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_SUPPLY_MEM
#include "rba_SyC_Cfg_MemMap.h"
#if (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_ACTIVE)
#if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
VAR(uint32, AUTOMATIC) rba_SyC_Rtc_Prv_RamBuf_u32;                    //Stop counter value in ram buffer
#endif
VAR(uint8, AUTOMATIC) rba_SyC_EcuOffTime_Prv_Bits_u8;                 //bitfield for WakeupTimer
#endif
#define RBA_SYC_STOP_SEC_VAR_SUPPLY_MEM
#include "rba_SyC_Cfg_MemMap.h"

/* ids of critical sections */
#define RBA_SYC_ECUOFFTIME_SECTION_1 1

/* configured requested range */
#define RBA_SYC_ECUOFFTIME_RANGE (8640000)
/* = 100 days; has to be <= what is configured to rba_IoSigRtc as Signal Request -> Required minimum range */
#define RBA_SYC_ECUOFFTIME_72HOURS (259200)

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

#if (RBA_SYC_ECUOFFTIME_MODE != RBA_SYC_ECUOFFTIME_MODE_DISABLED)
//prototype of internal functions
static void rba_SyC_EcuOffTime_Prv_StartRtcWhenNotRunning(boolean* rba_SyC_EcuOffTime_Prv_Main_error_pb);

// Check if Rtc is running and start it if necessary
static void rba_SyC_EcuOffTime_Prv_StartRtcWhenNotRunning(boolean* rba_SyC_EcuOffTime_Prv_Main_error_pb)
{
    #if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
    #endif
    Std_ReturnType                  rba_SyC_EcuOffTime_Prv_Main_retRtcGet;
    #if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
    #endif
    rba_IoSigRtc_stCounter_tu32     rba_SyC_EcuOffTime_Prv_Main_counterState_u32; //is the counter running?
    #if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
    #endif
    rba_IoSigRtc_tiCounter_tu32     rba_SyC_EcuOffTime_Prv_Main_tiRemaining_u32;
    #if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
    #endif
    rba_IoSigRtc_stCntrModes_ten    rba_SyC_EcuOffTime_Prv_Main_counterMode_en;   //is the counter in the correct mode?
    #if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
    #endif
    Std_ReturnType                  rba_SyC_EcuOffTime_Prv_Main_retRtcStop;
    #if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
    #endif
    Std_ReturnType                  rba_SyC_EcuOffTime_Prv_Main_retRtcSet;
    #if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
    #endif
    Std_ReturnType                  rba_SyC_EcuOffTime_Prv_Main_retRtcStart;


    /* default statements */
    rba_SyC_EcuOffTime_Prv_Main_retRtcGet   = E_NOT_OK;
    rba_SyC_EcuOffTime_Prv_Main_retRtcStop  = E_NOT_OK;
    rba_SyC_EcuOffTime_Prv_Main_retRtcSet   = E_NOT_OK;
    rba_SyC_EcuOffTime_Prv_Main_retRtcStart = E_NOT_OK;

    /* get external data from rtc */
    rba_SyC_EcuOffTime_Prv_Main_retRtcGet = rba_IoSigRtc_GetCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter,
                                                 &rba_SyC_EcuOffTime_Prv_Main_tiRemaining_u32, &rba_SyC_EcuOffTime_Prv_Main_counterMode_en, &rba_SyC_EcuOffTime_Prv_Main_counterState_u32);
    /* continue only if access to rba_IoSig_Rtc was successfull */
    if(rba_SyC_EcuOffTime_Prv_Main_retRtcGet == E_OK)
    {

        /* check rtc is running or not */
        if(    (Bfx_TstBitMask_u32u32_u8(rba_SyC_EcuOffTime_Prv_Main_counterState_u32, RBA_IOSIGRTC_ST_MASK_IS_COUNTING) != TRUE)
                 /* restart rtc is configured */
            #if (RBA_SYC_RESTART_RTC == 1)
                 /* remaining time is less then 72h */
              || (rba_SyC_EcuOffTime_Prv_Main_tiRemaining_u32 < (uint32)RBA_SYC_ECUOFFTIME_72HOURS)
            #endif
          )
        {
            /* stop timer */
            rba_SyC_EcuOffTime_Prv_Main_retRtcStop = rba_IoSigRtc_StopCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter);
            /* continue only if access to rba_IoSig_Rtc was successfull */
            if (rba_SyC_EcuOffTime_Prv_Main_retRtcStop == E_OK)
            {
                /* set timer */
                rba_SyC_EcuOffTime_Prv_Main_retRtcSet = rba_IoSigRtc_SetCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter,
                                                                            RBA_SYC_ECUOFFTIME_RANGE, rba_IoSigRtc_EcuOffTimeMeas_e);
                /* continue only if access to rba_IoSig_Rtc was successfull */
                if (rba_SyC_EcuOffTime_Prv_Main_retRtcSet == E_OK)
                {
                    /* start timer */
                    rba_SyC_EcuOffTime_Prv_Main_retRtcStart = rba_IoSigRtc_StartCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter);
                    /* continue only if access to rba_IoSig_Rtc was successfull */
                    if (rba_SyC_EcuOffTime_Prv_Main_retRtcStart == E_OK)
                    {
                        /* interaction with rba_IoSigRtc was successfull */
                        (*rba_SyC_EcuOffTime_Prv_Main_error_pb) = FALSE;

                        /* Set bit for start counter during normal operation */
                        Bfx_SetBit_u8u8(&rba_SyC_EcuOffTime_Prv_Bits_u8, (uint8)RBA_SYC_ECUOFFTIME_START_NORMAL_OPERATION);
                    }
                }
            }
        }
        /* rtc was running (or remaining time was higher then 72h if Restart_Rtc was enabled) */
        else
        {
            /* interaction with rba_IoSigRtc was successfull */
            (*rba_SyC_EcuOffTime_Prv_Main_error_pb) = FALSE;

            /* Clear bit because rtc is was not restarted */
            Bfx_ClrBit_u8u8(&rba_SyC_EcuOffTime_Prv_Bits_u8, (uint8)RBA_SYC_ECUOFFTIME_START_NORMAL_OPERATION);
        }
    }
}
#endif //#if (RBA_SYC_ECUOFFTIME_MODE != RBA_SYC_ECUOFFTIME_MODE_DISABLED)


/**
 * \brief System control entity for initializing the EcuOffTime calculation.
 *
 * \rba_service_id 150
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * ECU Off time initialization
 */
FUNC(void, AUTOMATIC) rba_SyC_EcuOffTime_Init(void)
{
    /* mode independend variables */
    rba_SyC_EcuOffTime_Validity_ten timerValidity;
    uint32                          timerValue_u32;

#if (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_DISABLED)
    {
        /* the module is disabled so set it to a defined invalid state */
        timerValidity  = RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_DISABLED;
        timerValue_u32 = 0;
    }
#elif (RBA_SYC_ECUOFFTIME_MODE == RBA_SYC_ECUOFFTIME_MODE_ACTIVE)

    /* variables */
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    Std_ReturnType                  rba_SyC_EcuOffTime_Prv_Init_retRtc;
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    rba_IoSigRtc_tiCounter_tu32     rba_SyC_EcuOffTime_Prv_Init_tiRemaining_u32;
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    rba_IoSigRtc_stCntrModes_ten    rba_SyC_EcuOffTime_Prv_Init_counterMode_en;   //is the counter in the correct mode?
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    rba_IoSigRtc_stCounter_tu32     rba_SyC_EcuOffTime_Prv_Init_counterState_u32; //is the counter running?

    Std_ReturnType                  PwrWak_StdRet;
    uint8                           PwrWakSrc_u8;

    boolean                         isCounting_b;
    boolean                         isUnderflow_b;
    boolean                         isOverflow_b;
    boolean                         isDiagDone_b;
    boolean                         isDiagSuccess_b;
    boolean                         isTimerWakeup_b;

    /* get internal data*/
    RBA_SYC_ECUOFFTIME_ENTER_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);
    {
        timerValidity  = rba_SyC_EcuOffTime_Prv_Validity;
        timerValue_u32 = rba_SyC_EcuOffTime_Prv_Value_u32;
    }
    RBA_SYC_ECUOFFTIME_LEAVE_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);


    /* get external data */
    rba_SyC_EcuOffTime_Prv_Init_retRtc = rba_IoSigRtc_GetCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter,
                                     &rba_SyC_EcuOffTime_Prv_Init_tiRemaining_u32, &rba_SyC_EcuOffTime_Prv_Init_counterMode_en, &rba_SyC_EcuOffTime_Prv_Init_counterState_u32);

    PwrWak_StdRet                   = rba_IoSigPwr_ReadWakeUpSources(   &PwrWakSrc_u8);

    isCounting_b                    = Bfx_TstBitMask_u32u32_u8(rba_SyC_EcuOffTime_Prv_Init_counterState_u32, RBA_IOSIGRTC_ST_MASK_IS_COUNTING);
    isUnderflow_b                   = Bfx_TstBitMask_u32u32_u8(rba_SyC_EcuOffTime_Prv_Init_counterState_u32, RBA_IOSIGRTC_ST_MASK_COUNTER_UNDERFLOW);
    isOverflow_b                    = Bfx_TstBitMask_u32u32_u8(rba_SyC_EcuOffTime_Prv_Init_counterState_u32, RBA_IOSIGRTC_ST_MASK_COUNTER_OVERFLOW);
    isDiagDone_b                    = Bfx_TstBitMask_u32u32_u8(rba_SyC_EcuOffTime_Prv_Init_counterState_u32, RBA_IOSIGRTC_ST_MASK_COUNTER_DIAG_DONE);
    isDiagSuccess_b                 = Bfx_TstBitMask_u32u32_u8(rba_SyC_EcuOffTime_Prv_Init_counterState_u32, RBA_IOSIGRTC_ST_MASK_COUNTER_DIAG_SUCCESS);
    isTimerWakeup_b                 = Bfx_TstBitMask_u8u8_u8(PwrWakSrc_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_TIMER);


    /* evaluate timer only on power-on */
    if(timerValidity == RBA_SYC_ECUOFFTIME_VALIDITY_UNKNOWN)
    {
        /* check if the device could be read */
        if((rba_SyC_EcuOffTime_Prv_Init_retRtc == E_NOT_OK) || (PwrWak_StdRet == E_NOT_OK))
        {
            timerValidity = RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_READ_ERROR;

            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Hardware cannot be accessed
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_ECUOFFTIME_INIT_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_ECUOFFTIME_INIT_ERROR_ACCESS_RTC);
            #endif
        }
        /* check if there was a fail of the supply */
        else if(rba_SyC_PowerOn_GetPowerFailInformation() != RBA_SYC_POWERON_POWERFAIL_FALSE)
        {
            timerValidity = RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_POWERFAIL;
        }
        /* check if shutdown was not reached before */
        else if(rba_SyC_ObservationCounter_IrrSwOff_GetLastEvent() != RBA_SYC_OBSERVATIONCOUNTER_EVENT_OK)
        {
            timerValidity = RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_IRRSWOFF;
        }
        /* check if the counter is in the correct mode */
        else if (         (rba_SyC_EcuOffTime_Prv_Init_counterMode_en != rba_IoSigRtc_EcuOffTimeMeas_e)
                    #if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
                       && (rba_SyC_EcuOffTime_Prv_Init_counterMode_en != rba_IoSigRtc_EcuWakeUp_e)
                    #endif
                 )
        {
            timerValidity = RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_WRONG_MODE;
        }
        /* ENVRAM invalid: no need to read, data will be marked as invalid   */
        else if (rba_EepAdaptDGS_SupplyMemInVld_u8 == 1)
        {
            timerValidity = RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_STORAGE_ERROR;
        }
        /* check if the counter is running or stopped (and not zero) */
       else if (      (isCounting_b    != TRUE)
                   && (isUnderflow_b   != TRUE)
                   && (isOverflow_b    != TRUE)
                 #if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
                   && (isTimerWakeup_b != TRUE)
                 #endif

               )
       {
           timerValidity = RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_NOT_RUNNING;
       }
       else if(   (isDiagDone_b    != TRUE)
               || (isDiagSuccess_b != TRUE)
               || (rba_SyC_Rtc_Prv_RamBuf_u32 < rba_SyC_EcuOffTime_Prv_Init_tiRemaining_u32)
              )
       {
           timerValidity = RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_DATA;
       }
        /* check if the counter is stopped (and expired) */
        else if (           (isCounting_b    != TRUE)
                    && (    (isUnderflow_b   == TRUE)
                        ||  (isOverflow_b    == TRUE)
                       )
                    && (     isDiagDone_b    == TRUE)
                    && (     isDiagSuccess_b == TRUE)
                  #if (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_ENABLED)
                    && (     isTimerWakeup_b != TRUE)
                  #endif
                )
       {
           timerValidity = RBA_SYC_ECUOFFTIME_VALIDITY_VALID_EXPIRED;

       }
        /* counter seems to be valid */
        else
        {
            timerValidity = RBA_SYC_ECUOFFTIME_VALIDITY_VALID;
        }

        /* set/calculate value */
        /* diagnosis of rtc must be successfull for the calculation */
        if((timerValidity == RBA_SYC_ECUOFFTIME_VALIDITY_VALID) || (timerValidity == RBA_SYC_ECUOFFTIME_VALIDITY_VALID_EXPIRED))
        {
            timerValue_u32 = rba_SyC_Rtc_Prv_RamBuf_u32 - rba_SyC_EcuOffTime_Prv_Init_tiRemaining_u32;
        }
        else
        {
            /* in case the counter is not valid set the value to zero */
            timerValue_u32 = 0;
        }

    } // end if validity unknown

    /* update internal data*/
    RBA_SYC_ECUOFFTIME_ENTER_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);
    {
        rba_SyC_EcuOffTime_Prv_Validity             = timerValidity;
        rba_SyC_EcuOffTime_Prv_Value_u32            = timerValue_u32;
        rba_SyC_EcuOffTime_Prv_isInitialized_b      = TRUE;
    }
    RBA_SYC_ECUOFFTIME_LEAVE_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);
#else
    #error RBA_SYC_ECUOFFTIME_MODE: unknown or unsupported timer mode.
#endif

    /* update measurement points */
    rba_SyC_EcuOffTime_Validity_MP  = (uint8)timerValidity;
    rba_SyC_EcuOffTime_Value_MP     = (uint32)timerValue_u32;

}




/**
 * \brief System control runnable which processes the EcuOffTime calculation.
 *
 * \internal Must be scheduled every 10 miliseconds.
 *
 * \rba_service_id 151
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * ECU Off time cyclic tasks
 */
FUNC(void, AUTOMATIC) rba_SyC_EcuOffTime_MainFunction(void)
{
#if (RBA_SYC_ECUOFFTIME_MODE != RBA_SYC_ECUOFFTIME_MODE_DISABLED)

    /* check if sub-component is initialized */
    if(rba_SyC_EcuOffTime_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // An Det error is not reported because it can regularily happen to call this MainFunction before the
        // Init function was called in state STARTUP2
        #endif
        return;
    }

    // check if EcuOffTime is evaluated
    if(rba_SyC_EcuOffTime_Prv_Validity == RBA_SYC_ECUOFFTIME_VALIDITY_UNKNOWN)
    {
        // return immediately if not evaluated
        return;
        // hint: the initialization happens in cyclic execution after IrrSwOff is available; after NvM is available
    }

    {
        /* constants */
        CONST(rba_SyC_Time_10ms_t, AUTOMATIC) wait_cu32  = 500; /* time in 10 ms */

        /* variables */
        VAR(rba_SyC_EcuOffTime_States_ten, AUTOMATIC)    current_state;
        VAR(rba_SyC_EcuOffTime_States_ten, AUTOMATIC)    previous_state;
        VAR(rba_SyC_EcuOffTime_States_ten, AUTOMATIC)    next_state;

        VAR(rba_SyC_States_States_ten, AUTOMATIC)        current_system_control_state;

        VAR(rba_SyC_Time_Ticks_t, AUTOMATIC)             elapsed_ticks;
        VAR(rba_SyC_Time_Ticks_t, AUTOMATIC)             wait_ticks;

        VAR(boolean, AUTOMATIC)                          wait_time_elapsed_b;
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
        static
#endif
        boolean                         rba_SyC_EcuOffTime_Prv_Main_error_b;


        /* get internal data*/
        RBA_SYC_ECUOFFTIME_ENTER_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);
        {
            current_state  = rba_SyC_EcuOffTime_Prv_CurrentState;
            previous_state = rba_SyC_EcuOffTime_Prv_PreviousState;
        }
        RBA_SYC_ECUOFFTIME_LEAVE_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);

        current_system_control_state = rba_SyC_States_GetCurrentState();

        /* default statement */
        next_state                              = current_state;
        wait_time_elapsed_b                     = FALSE;
        rba_SyC_EcuOffTime_Prv_Main_error_b     = TRUE;

        if((current_system_control_state != RBA_SYC_STATES_DRIVE) && (current_state == RBA_SYC_ECUOFFTIME_WAIT))
        {
            wait_ticks    = rba_SyC_Time_ConvertMsToTicks(wait_cu32 * (uint32)10);
            elapsed_ticks = rba_SyC_Time_GetTicks() - rba_SyC_EcuOffTime_Prv_Timestamp_ticks;

            /* calculate wait time */
            if(elapsed_ticks >= wait_ticks)
            {
                wait_time_elapsed_b = TRUE;
            }
        }


        switch(current_state)
        {
            /******************************************************************************************/
            case RBA_SYC_ECUOFFTIME_NOT_ACTIVE:
            /******************************************************************************************/
            {
                /* calculate next state when entering PostDrive*/
                if(current_system_control_state == RBA_SYC_STATES_POSTDRIVE)
                {
                    next_state = RBA_SYC_ECUOFFTIME_WAIT;
                }
            }
            break;
            /******************************************************************************************/

            /******************************************************************************************/
            case RBA_SYC_ECUOFFTIME_WAIT:
            /******************************************************************************************/
            {
                if(current_system_control_state == RBA_SYC_STATES_DRIVE)
                {
                    next_state = RBA_SYC_ECUOFFTIME_NOT_ACTIVE;
                }
                /* calculate next state */
                else if(wait_time_elapsed_b == TRUE)
                {
                    next_state = RBA_SYC_ECUOFFTIME_CHECK;
                }
                else
                {
                    //do nothing
                }
            }
            break;
            /******************************************************************************************/

            case RBA_SYC_ECUOFFTIME_CHECK:
            /******************************************************************************************/
            {   /* calculate next state */
                if(current_system_control_state == RBA_SYC_STATES_DRIVE)
                {
                    next_state = RBA_SYC_ECUOFFTIME_NOT_ACTIVE;
                }

                /* start usage of real-time clock */
                else
                {

                    rba_SyC_EcuOffTime_Prv_StartRtcWhenNotRunning(&rba_SyC_EcuOffTime_Prv_Main_error_b);

                    next_state = RBA_SYC_ECUOFFTIME_DONE;
                }

            }
            break;
            /******************************************************************************************/

            case RBA_SYC_ECUOFFTIME_DONE:
            /******************************************************************************************/
            {
                /* calculate next state */
                if(current_system_control_state == RBA_SYC_STATES_DRIVE)
                {
                    next_state = RBA_SYC_ECUOFFTIME_NOT_ACTIVE;
                }

            }
            break;
            /******************************************************************************************/

            /******************************************************************************************/
            default:
            /******************************************************************************************/
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_ECUOFFTIME_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_ECUOFFTIME_MAINFUNCTION_INVALID_STATE);
                #endif
                next_state = RBA_SYC_ECUOFFTIME_NOT_ACTIVE;

            }
            break;
            /******************************************************************************************/

        }

        /* detect leaving of RBA_SYC_ECUOFFTIME_NOT_ACTIVE */
        if((current_state == RBA_SYC_ECUOFFTIME_NOT_ACTIVE) && (next_state != RBA_SYC_ECUOFFTIME_NOT_ACTIVE))
        {
            /*take timestamp to calculate the wait time */
            RBA_SYC_ECUOFFTIME_ENTER_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);
            {
                rba_SyC_EcuOffTime_Prv_Timestamp_ticks = rba_SyC_Time_GetTicks();
            }
            RBA_SYC_ECUOFFTIME_LEAVE_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);
        }

        /* detect leaving of RBA_SYC_ECUOFFTIME_CHECK */
        if((current_state == RBA_SYC_ECUOFFTIME_CHECK) && (next_state != RBA_SYC_ECUOFFTIME_CHECK))
        {
            if(rba_SyC_EcuOffTime_Prv_Main_error_b == TRUE)
            {
                /* Set bit for access error of rba_IoSigRtc */
                Bfx_SetBit_u8u8(&rba_SyC_EcuOffTime_Prv_Bits_u8, (uint8)RBA_SYC_ECUOFFTIME_ERROR_ACCESS);

                /* Clear bit because StopCounter status is unknown */
                Bfx_ClrBit_u8u8(&rba_SyC_EcuOffTime_Prv_Bits_u8, (uint8)RBA_SYC_ECUOFFTIME_START_NORMAL_OPERATION);

                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_ECUOFFTIME_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_ECUOFFTIME_MAINFUNCTION_ERROR_ACCESS_RTC);
                #endif
            }
            else
            {
                /* Clear bit because access to rba_IoSigRtc was successfull */
                Bfx_ClrBit_u8u8(&rba_SyC_EcuOffTime_Prv_Bits_u8, (uint8)RBA_SYC_ECUOFFTIME_ERROR_ACCESS);
            }

            // Store information of StopCounter
            {
                Std_ReturnType retEepSupplyMem;
                retEepSupplyMem = rba_EepAdaptDGS_WriteSupplyMem();

                if(retEepSupplyMem != E_OK)
                {
                    #if (RBA_SYC_DEVERRORDETECT == 1)
                    (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                    (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                    (VAR(uint8, AUTOMATIC))RBA_SYC_ECUOFFTIME_MAINFUNCTION_SERVICE_ID,
                                    (VAR(uint8, AUTOMATIC))RBA_SYC_ECUOFFTIME_MAINFUNCTION_ERROR_SUPPLYMEM);
                    #endif
                }
            }
        }


        /* calculate data to be updated */
        if(next_state != current_state)
        {
            previous_state    = current_state;
            current_state     = next_state;
        }

        /*****************************************************************************************
         * Section 3: update and store data
         *****************************************************************************************/
        /* update internal data */
        RBA_SYC_ECUOFFTIME_ENTER_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);
        {
            rba_SyC_EcuOffTime_Prv_CurrentState   = current_state;
            rba_SyC_EcuOffTime_Prv_PreviousState  = previous_state;
        }
        RBA_SYC_ECUOFFTIME_LEAVE_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);

    }

#endif //#if (RBA_SYC_ECUOFFTIME_MODE != RBA_SYC_ECUOFFTIME_MODE_DISABLED)
}




/**
 * \brief System control API for Shutdown which is needed by the EcuOffTime calculation.
 * \ingroup grp_Proc_Cycl
 * \internal Must be scheduled every 10 miliseconds.
 *
 * \rba_service_id 152
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * Starts the StopCounter at the end of ShutDown.
 *
 */
FUNC(void, AUTOMATIC) rba_SyC_EcuOffTime_Shutdown(void)
{

#if ((RBA_SYC_ECUOFFTIME_MODE != RBA_SYC_ECUOFFTIME_MODE_DISABLED) && (RBA_SYC_WAKEUPTIMER_MODE == RBA_SYC_WAKEUPTIMER_MODE_DISABLED))

{


#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    Std_ReturnType                  rba_SyC_EcuOffTime_Prv_Shutdown_retRtcGet;
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    Std_ReturnType                  rba_SyC_EcuOffTime_Prv_Shutdown_retRtcStop;
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    Std_ReturnType                  rba_SyC_EcuOffTime_Prv_Shutdown_retRtcSet;
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    Std_ReturnType                  rba_SyC_EcuOffTime_Prv_Shutdown_retRtcStart;
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    rba_IoSigRtc_tiCounter_tu32     rba_SyC_EcuOffTime_Prv_Shutdown_tiRemaining_u32;
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    rba_IoSigRtc_stCntrModes_ten    rba_SyC_EcuOffTime_Prv_Shutdown_counterMode_en;   //is the counter in the correct mode?
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    rba_IoSigRtc_stCounter_tu32     rba_SyC_EcuOffTime_Prv_Shutdown_counterState_u32; //is the counter running?
#if (RBA_SYC_ECUOFFTIME_DEBUG == 1)
    static
#endif
    boolean                         rba_SyC_EcuOffTime_Prv_Shutdown_error_b = TRUE;

    /* get external data */
    rba_SyC_EcuOffTime_Prv_Shutdown_retRtcGet = rba_IoSigRtc_GetCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter,
                                     &rba_SyC_EcuOffTime_Prv_Shutdown_tiRemaining_u32, &rba_SyC_EcuOffTime_Prv_Shutdown_counterMode_en, &rba_SyC_EcuOffTime_Prv_Shutdown_counterState_u32);
    if(rba_SyC_EcuOffTime_Prv_Shutdown_retRtcGet == E_NOT_OK)
    {
        rba_SyC_EcuOffTime_Prv_Shutdown_error_b = TRUE;
    }
    else if (    (Bfx_TstBitMask_u32u32_u8(rba_SyC_EcuOffTime_Prv_Shutdown_counterState_u32, RBA_IOSIGRTC_ST_MASK_IS_COUNTING) != TRUE)
            /* restart rtc is configured */
            #if (RBA_SYC_RESTART_RTC == 1)
                 /* remaining time is less then 72h */
              || (rba_SyC_EcuOffTime_Prv_Shutdown_tiRemaining_u32 < RBA_SYC_ECUOFFTIME_72HOURS)
            #endif
            )
    {
        /* stop timer */
        rba_SyC_EcuOffTime_Prv_Shutdown_retRtcStop = rba_IoSigRtc_StopCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter);
        /* continue only if access to rba_IoSig_Rtc was successfull */
        if (rba_SyC_EcuOffTime_Prv_Shutdown_retRtcStop == E_OK)
        {
            /* set timer */
            rba_SyC_EcuOffTime_Prv_Shutdown_retRtcSet = rba_IoSigRtc_SetCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter,
                                                                        RBA_SYC_ECUOFFTIME_RANGE, rba_IoSigRtc_EcuOffTimeMeas_e);
            /* continue only if access to rba_IoSig_Rtc was successfull */
            if (rba_SyC_EcuOffTime_Prv_Shutdown_retRtcSet == E_OK)
            {
                /* start timer */
                rba_SyC_EcuOffTime_Prv_Shutdown_retRtcStart = rba_IoSigRtc_StartCounter(rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_StopCounter);
                /* continue only if access to rba_IoSig_Rtc was successfull */
                if (rba_SyC_EcuOffTime_Prv_Shutdown_retRtcStart == E_OK)
                {
                    /* interaction with rba_IoSigRtc was successfull */
                    rba_SyC_EcuOffTime_Prv_Shutdown_error_b = FALSE;

                    /* Set bit for start counter in shutdown */
                    Bfx_SetBit_u8u8(&rba_SyC_EcuOffTime_Prv_Bits_u8, RBA_SYC_ECUOFFTIME_START_SHUTDOWN);

                    /* store loaded value */
                    rba_SyC_Rtc_Prv_RamBuf_u32 = RBA_SYC_ECUOFFTIME_RANGE;
                }
            }
        }
    }
    else
    {
        /* interaction with rba_IoSigRtc was successfull */
        rba_SyC_EcuOffTime_Prv_Shutdown_error_b = FALSE;

        /* Clear bit because rtc is was not restarted */
        Bfx_ClrBit_u8u8(&rba_SyC_EcuOffTime_Prv_Bits_u8, RBA_SYC_ECUOFFTIME_START_SHUTDOWN);

        /* store read value */
        rba_SyC_Rtc_Prv_RamBuf_u32 = rba_SyC_EcuOffTime_Prv_Shutdown_tiRemaining_u32;
    }


    if(rba_SyC_EcuOffTime_Prv_Shutdown_error_b == TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_ECUOFFTIME_SHUTDOWN_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_ECUOFFTIME_SHUTDOWN_ERROR_ACCESS_RTC);
        #endif

        /* Set bit for access error of rba_IoSigRtc */
        Bfx_SetBit_u8u8(&rba_SyC_EcuOffTime_Prv_Bits_u8, RBA_SYC_ECUOFFTIME_ERROR_ACCESS);

        /* store default value because of unknown status of StopCounter */
        rba_SyC_Rtc_Prv_RamBuf_u32 = 0;
    }
    else
    {
        /* Clear bit because interaction with rba_IoSigRtc was successfull */
        Bfx_ClrBit_u8u8(&rba_SyC_EcuOffTime_Prv_Bits_u8, RBA_SYC_ECUOFFTIME_ERROR_ACCESS);
    }
}

#endif
}


/* APIs */


/**
 * \brief System control API of the EcuOffTime calculation to get the ECU Off time.
 *
 * \rba_service_id 153
 * \rba_reentrant
 * \rba_sync
 *
 * \return ECU Off time in seconds.
 *
 * \par Description:
 * Always check if there was an error before using the retuned value.
 */
FUNC(uint32,                          AUTOMATIC) rba_SyC_EcuOffTime_GetValue(void)
{
#if (RBA_SYC_ECUOFFTIME_MODE != RBA_SYC_ECUOFFTIME_MODE_DISABLED)
    uint32 value_u32;

    RBA_SYC_ECUOFFTIME_ENTER_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);
    {
        value_u32 = rba_SyC_EcuOffTime_Prv_Value_u32;
    }
    RBA_SYC_ECUOFFTIME_LEAVE_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);

    return value_u32;
#else
    return 0;
#endif
}




/**
 * \brief System control API of the EcuOffTime calculation to get the last error.
 *
 * \rba_service_id 154
 * \rba_reentrant
 * \rba_sync
 *
 * \return Last error while calculation the ECU Off time.
 *
 * \par Description:
 * Get the information of the last occured error.
 */
FUNC(rba_SyC_EcuOffTime_Validity_ten, AUTOMATIC) rba_SyC_EcuOffTime_GetLastError(void)
{
#if (RBA_SYC_ECUOFFTIME_MODE != RBA_SYC_ECUOFFTIME_MODE_DISABLED)
    rba_SyC_EcuOffTime_Validity_ten validity;

    RBA_SYC_ECUOFFTIME_ENTER_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);
    {
        validity = rba_SyC_EcuOffTime_Prv_Validity;
    }
    RBA_SYC_ECUOFFTIME_LEAVE_CRITICAL_SECTION(RBA_SYC_ECUOFFTIME_SECTION_1);

    return validity;
#else
    return RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_DISABLED;
#endif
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
