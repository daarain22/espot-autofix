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
 * \rba_comp rba_SyC_ShutdownServices
 * \ingroup rba_SyC
 * \brief Implementation of system control's ShutdownServices
 *  @{
 */

#include "Std_Types.h"

#include "rba_SyC_Cfg_SchM.h"

#include "rba_SyC.h"

#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#include "rba_SyC_Prv_Time.h"
#include "rba_SyC_ShutdownServices.h"

#include "rba_SyC_Cbk.h"

#include "rba_T15.h"

#include "rba_BswSrv.h"
#include "NvM.h"
#include "rba_Reset.h"
#include "rba_IoSigPwr.h"
#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// error ids
#define RBA_SYC_SHUTDOWNSERVICES_MAINFUNCTION_ERROR_NOT_INITIALIZED        (0)           /// Sub-Module is not initialized

#endif



/* local types */


/**
 * \brief Enumeration for different reset-user-ids used by the Shudtwon services.
 *
 * \warning Do not rely on the numerical values. They may change in future.
 * They are only given here to help you debugging.
 */
typedef enum
{
    RBA_SYC_SHUTDOWNSERVICES_RESET_T15              = 1, //!< 1: Reset-id when Terminal 15 "on" was detected
    RBA_SYC_SHUTDOWNSERVICES_RESET_WAKEUP           = 2, //!< 2: Reset-id when standard wakup-events were detected
    RBA_SYC_SHUTDOWNSERVICES_RESET_NETWORK          = 3, //!< 3: Reset-id when a network-events were detected
    RBA_SYC_SHUTDOWNSERVICES_RESET_CUSTOMWAKEUP     = 4  //!< 4: Reset-id when custom wakup-events were detected
} rba_SyC_ShutdownServices_Reset_ten;


/**
 * \brief Enumeration for internal NvM handling.
 */
typedef enum
{
    RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_UNKNOWN    = 0,//!< RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_UNKNOWN
    RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READING    = 1,//!< RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READING
    RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READ_DONE  = 2,//!< RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READ_DONE
    RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_ERROR      = 3 //!< RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_ERROR
} rba_SyC_ShutdownServices_StorageState_ten;


/**
 * \brief Datatype for NvM handling
 */
typedef struct
{
    rba_SyC_ShutdownServices_StorageState_ten       state_en;           //!< State of NvM handling
    NvM_RequestResultType                           nvmResult;          //!< Last NvM result
} rba_SyC_ShutdownServices_NvM_tst;


/**
 * \brief Datatype for shutdown time calculation.
 */
typedef struct
{
    rba_SyC_ShutdownServices_NvM_tst                nvm_st;             //!< NvM handling
    rba_SyC_Time_HiRes_Ticks_t                      value_ticks_hires;  //!< Shutdown time in ticks
    rba_SyC_Time_HiRes_Ticks_t                      stamp_ticks_hires;  //!< Timestamp at begin of Shutdown in ticks
} rba_SyC_ShutdownServices_Time_tst;


/**
 * \brief Datatype for shutdown counter calculation.
 */
typedef struct
{
    rba_SyC_ShutdownServices_NvM_tst                nvm_st;             //!< NvM handling
    uint16                                          value_u16;          //!< Counter value
} rba_SyC_ShutdownServices_Counter_tst;


#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
static VAR(boolean, AUTOMATIC) rba_SyC_ShutdownServices_Prv_isInitialized_b = FALSE;
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_ShutdownServices_Counter_tst, AUTOMATIC) rba_SyC_ShutdownServices_Prv_Counter; // = {0, RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_UNKNOWN, NVM_REQ_OK};
static VAR(rba_SyC_ShutdownServices_Time_tst,    AUTOMATIC) rba_SyC_ShutdownServices_Prv_Time;    // = {0, 0, RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_UNKNOWN, NVM_REQ_OK};
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


// prototypes of local functions
static void rba_SyC_ShutdownServices_Prv_EvalNvMJobResult(rba_SyC_ShutdownServices_NvM_tst* const nvm_pst);
static void rba_SyC_ShutdownServices_Prv_ReadCounterFromNvM(void);
static void rba_SyC_ShutdownServices_Prv_ReadTimeFromNvM(void);

// Evaluate the Job Reault of an NvM operation (e.g. from NvM_GetErrorStatus)
static void rba_SyC_ShutdownServices_Prv_EvalNvMJobResult(rba_SyC_ShutdownServices_NvM_tst* const nvm_pst)
{
    switch(nvm_pst->nvmResult)
    {
        case NVM_REQ_OK:
        {
            // Last asynchronous read/write/control request finished successfully
            nvm_pst->state_en = RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READ_DONE;
        }
        break;

        case NVM_REQ_NOT_OK:
        {
            // Last asynchronous read/write/control request finished unsuccessfully
            nvm_pst->state_en = RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_ERROR;
        }
        break;

        case NVM_REQ_PENDING:
        {
            // An asynchronous read/write/control request is currently pending
        }
        break;

        case NVM_REQ_INTEGRITY_FAILED:
        {
            // Data integrity failure for last read operation
            nvm_pst->state_en = RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_ERROR;
        }
        break;

        case NVM_REQ_BLOCK_SKIPPED:
        {
            // Referenced block skipped in NvM_ReadAll or NvM_WriteAll (not supported)
        }
        break;

        case NVM_REQ_NV_INVALIDATED:
        {
            // The reference block is invalidated
            nvm_pst->state_en = RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_ERROR;
        }
        break;

        case NVM_REQ_CANCELED:
        {
            // Multi-block write request is canceled (not supported)
        }
        break;

        default:
        {
            // error: program flow should never reach this
            nvm_pst->state_en = RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_ERROR;
        }
        break;
    }
}


// read counter from NvM
static void rba_SyC_ShutdownServices_Prv_ReadCounterFromNvM(void)
{
    /* =====================================================================================================================
     *                                                     Counter
     * =====================================================================================================================
     */

    // do only place a request and check result if not done already
    if(    (rba_SyC_ShutdownServices_Prv_Counter.nvm_st.state_en != RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READ_DONE)
        && (rba_SyC_ShutdownServices_Prv_Counter.nvm_st.state_en != RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_ERROR)
       )
    {

        //place request only if not placed previously
        if(rba_SyC_ShutdownServices_Prv_Counter.nvm_st.state_en != RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READING)
        {
            if(NvM_ReadBlock(NvMConf_NvMBlockDescriptor_rba_SyC_ShutdownCounter_Blk, (void*)&(rba_SyC_ShutdownServices_Prv_Counter.value_u16)) == E_OK)
            {
                // request accepted
                rba_SyC_ShutdownServices_Prv_Counter.nvm_st.state_en = RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READING;
            }
            else
            {
                // request not accepted (e.g. wrong block id or a read operation is already pending)
            }
        }
        else
        // check result only if a request was placed previously
        {
            if(NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_SyC_ShutdownCounter_Blk, &(rba_SyC_ShutdownServices_Prv_Counter.nvm_st.nvmResult)) == E_OK)
            {
                // block id accepted

                rba_SyC_ShutdownServices_Prv_EvalNvMJobResult(&(rba_SyC_ShutdownServices_Prv_Counter.nvm_st));
            }
            else
            {
                //block id was not accepted
            }

            // in case of an error set counter to zero
            if(rba_SyC_ShutdownServices_Prv_Counter.nvm_st.state_en == RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_ERROR)
            {
                rba_SyC_ShutdownServices_Prv_Counter.value_u16 = 0;
            }

        } // end if
    } // end if
}


// read Shutdown-Time from NvM
static void rba_SyC_ShutdownServices_Prv_ReadTimeFromNvM(void)
{
    /* =====================================================================================================================
       *                                                     Time
       * =====================================================================================================================
       */

      // do only place a request and check result if not done already
      if(    (rba_SyC_ShutdownServices_Prv_Time.nvm_st.state_en != RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READ_DONE)
          && (rba_SyC_ShutdownServices_Prv_Time.nvm_st.state_en != RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_ERROR)
         )
      {

          //place request only if not placed previously
          if(rba_SyC_ShutdownServices_Prv_Time.nvm_st.state_en != RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READING)
          {
              if(NvM_ReadBlock(NvMConf_NvMBlockDescriptor_rba_SyC_ShutdownTime_Blk, (void*)&(rba_SyC_ShutdownServices_Prv_Time.value_ticks_hires)) == E_OK)
              {
                  // request accepted
                  rba_SyC_ShutdownServices_Prv_Time.nvm_st.state_en = RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_READING;
              }
              else
              {
                  // request not accepted (e.g. wrong block id or a read operation is already pending)
              }
          }
          else
          // check result only if a request was placed previously
          {
              if(NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_SyC_ShutdownTime_Blk, &(rba_SyC_ShutdownServices_Prv_Time.nvm_st.nvmResult)) == E_OK)
              {
                  // block id accepted

                  rba_SyC_ShutdownServices_Prv_EvalNvMJobResult(&(rba_SyC_ShutdownServices_Prv_Time.nvm_st));
              }
              else
              {
                  //block id was not accepted
              }

              // in case of an error set time to zero
              if(rba_SyC_ShutdownServices_Prv_Time.nvm_st.state_en == RBA_SYC_SHUTDOWNSERVICES_STORAGESTATE_ERROR)
              {
                  rba_SyC_ShutdownServices_Prv_Time.value_ticks_hires = 0;
              }

          } // end if
      } // end if
}


/**
 * \brief System Control Initialization for ShutdownService
 *
 * \rba_service_id 110
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 */
FUNC(void, AUTOMATIC) rba_SyC_ShutdownServices_Init(void)
{
    rba_SyC_ShutdownServices_Prv_isInitialized_b = TRUE;
}


/**
 * \brief System Control MainFunction for ShutdownServices
 *
 * \rba_service_id 111
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * Read out some NvM blocks in cyclic execution like Shutdown time and Shutdown counter.
 * This is necessary if the blocks could not be read in Initialization.
 */
FUNC(void, AUTOMATIC) rba_SyC_ShutdownServices_MainFunction(void)
{
    /* check if sub-component is initialized */
    if(rba_SyC_ShutdownServices_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_SHUTDOWNSERVICES_MAINFUNCTION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_SHUTDOWNSERVICES_MAINFUNCTION_ERROR_NOT_INITIALIZED);
        #endif
        return;
    }


    rba_SyC_ShutdownServices_Prv_ReadCounterFromNvM();
    rba_SyC_ShutdownServices_Prv_ReadTimeFromNvM();
}


/**
 * \brief Internal fucntion to detect wakeup-reasons and trigger resets
 *
 * \rba_service_id 112
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * This function is used by rba_SyC_ShutdownServices_Isr and rba_SyC_ShutdownServices_CheckWakeup.
 * Note: The ISR can interrupt the service.
 */
LOCAL_INLINE FUNC(void, AUTOMATIC) rba_SyC_ShutdownServices_CheckWakeup_inl(void)
{
    if (rba_SyC_ShutdownServices_NetworkWakupDetected() == TRUE)
    {
        /* there was a CAN-wakeup event => trigger SoftReset */
        rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_WAKEUP, (uint32)RBA_SYC_SHUTDOWNSERVICES_RESET_NETWORK);
    }

    if (rba_SyC_ShutdownServices_CustomWakeupDetected() == TRUE)
    {
        /* there was a second wakeup source event => trigger SoftReset */
        rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_WAKEUP, (uint32)RBA_SYC_SHUTDOWNSERVICES_RESET_CUSTOMWAKEUP);
    }

    /* Test of EIN/ON pin of the power supply module */
    /* Normally the interrupt service routine would generate a reset. If ISR does not work and T15 is on,
    the ECU can not be shut down. As a precaution we handle T15 signal here also as redundancy */
    if (rba_T15_Signal_GetShDwn() == rba_T15_Signal_On_e)
    {
        /* EIN/ON pin became high.*/
        /* Trigger a SoftwareReset, which subtitutes T15 reset, if t15 becomes active again.
        !! ATTENTION; the reset group SWRESET_GRP_SYC_KL15RST_E is not allowed to be evaluated after
        the reset, as it will be overwritten during startup phase of the ECU !! */
        rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_T15, (uint32)RBA_SYC_SHUTDOWNSERVICES_RESET_T15);
    }


    /* check if there is new wakeup event (1s-pulse active).
       Communication error (=0xFF) will not cause a reset */
    {
        rba_IoSigPwr_stWakeUpSources_tu8 stWakeUpSources;
        Std_ReturnType retPwrVal ;

        #ifndef RBA_SYC_USE_PWR_BIT_API
        retPwrVal = rba_IoSigPwr_ReadWakeUpSources(&stWakeUpSources);
        #else
        retPwrVal = rba_IoSigPwr_ReadWakeUpSources(&stWakeUpSources);
        #endif

        /* Any valid wake up was detected */
        if ((retPwrVal == E_OK) && ( stWakeUpSources != RBA_IOSIGPWR_MSK_WAKEUPSOURCE_NONE))
        {
            /* trigger SoftReset */
            rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_WAKEUP, (uint32)RBA_SYC_SHUTDOWNSERVICES_RESET_WAKEUP);
        }
    }
}

/**
 * \brief API which can be called in shutdown to detect wakeup- and swoch-on events in Shutdown.
 *
 * \rba_service_id 113
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * Normally the ISR rba_SyC_ShutdownServices_Isr() sould detect wakeup- and swoch-on events in Shutdown
 * correctly. As a Fallback an for robustness this API is provided to check them also manually.
 *
 * This API can be entered by the integrator in e.g. EcuM_OnGoOffTwo
 * at at several places.
 *
 * \internal This API is also used by some other functions which may be called in e.g. EcuM_OnGoOffTwo,
 * e.g the EEP storage can call it in polling-mode because EEP sorage can take several seconds
 * if there is a sector change and the reaction to wakeup- and switch-on evnts shall not be delayed so long.
 */
void rba_SyC_ShutdownServices_CheckWakeup(void)
{
    RBA_SYC_SHUTDOWNSERVICES_ENTER_CRITICAL_SECTION(42);
    /* the interrupts must be disabled only for the new t15 reset handling because the user specific
    function called via pointer may be not reentrant and they are also called in the Isr_proc*/

    rba_SyC_ShutdownServices_CheckWakeup_inl();

    RBA_SYC_SHUTDOWNSERVICES_LEAVE_CRITICAL_SECTION(42);
}


/**
 * \brief API to store a counter how often Shutdown was reached at the end of Shutdown.
 *
 *
 * \rba_service_id 114
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * This API can be entered by the integrator in e.g. EcuM_OnGoOffTwo
 * at the end.
 */
void rba_SyC_ShutdownServices_StoreShutdownCounter(void)
{
    /* increment read counter */
    rba_SyC_ShutdownServices_Prv_Counter.value_u16++;

    /* store counter */
    (void)NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_SyC_ShutdownCounter_Blk, (void*)&(rba_SyC_ShutdownServices_Prv_Counter.value_u16));
    // attention: this write is also for first initialization of the block; do not cover it with a condition
}


/**
 * \brief API to store the measured shudown time at the end of Shutdown.
 *
 *
 * \rba_service_id 115
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * This API can be entered by the integrator in e.g. EcuM_OnGoOffTwo
 * at the end.
 * The time between the call of rba_SyC_ShutdownServices_FetchTimestamp()
 * and this API will the measured shutdown time.
 */
void rba_SyC_ShutdownServices_StoreTimestamp(void)
{
    /* calculate shutdown time */
    rba_SyC_ShutdownServices_Prv_Time.value_ticks_hires = rba_SyC_Time_HiRes_GetTicks() - rba_SyC_ShutdownServices_Prv_Time.stamp_ticks_hires;

    /* store shutdown time */
    (void)NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_SyC_ShutdownTime_Blk, (void*)&(rba_SyC_ShutdownServices_Prv_Time.value_ticks_hires));
    // attention: this write is also for first initialization of the block; do not cover it with a condition
}


/**
 * \brief API to store the current time at the beginning of Shutdown.
 *
 * \rba_service_id 116
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * This API can be entered by the integrator in e.g. EcuM_OnGoOffTwo
 * at the very begining.
 * The time between the call of this API and the call of rba_SyC_ShutdownServices_StoreTimestamp()
 * will the measured shutdown time.
 */
void rba_SyC_ShutdownServices_FetchTimestamp(void)
{
    /* fetch time */
    rba_SyC_ShutdownServices_Prv_Time.stamp_ticks_hires = rba_SyC_Time_HiRes_GetTicks();
}

uint32 rba_SyC_ShutdownServices_GetTimestamp(void)
{
   /* fetch time */
    return rba_SyC_Time_HiRes_ConvertTicksTo1Us(rba_SyC_ShutdownServices_Prv_Time.value_ticks_hires);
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
