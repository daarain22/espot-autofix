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
 * \rba_comp rba_SyC_ObservationCounter
 * \ingroup rba_SyC
 * \brief Implementation of system control's ObservationCounter
 *  @{
 */


#include "Std_Types.h"

#include "rba_SyC.h"
#include "rba_SyC_States.h"
#include "rba_SyC_Prv_ObservationCounter.h"

#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#include "NvM.h"
#include "Dem.h"

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// service id (of static functions)
#define RBA_SYC_OBSERVATIONCOUNTER_STORAGE_SERVICE_ID                       (123)
#define RBA_SYC_OBSERVATIONCOUNTER_PRV_STORAGE_WAIT_SERVICE_ID              (136)
#define RBA_SYC_OBSERVATIONCOUNTER_PRV_STORAGE_WAIT_ERRORHANDLER_SERVICE_ID (137)
#define RBA_SYC_OBSERVATIONCOUNTER_PRV_STORAGE_REQUEST_SERVICE_ID           (138)
#define RBA_SYC_OBSERVATIONCOUNTER_PRV_MAINFUNCTION_DIAGNOSIS_SERVICE_ID    (139)
#define RBA_SYC_OBSERVATIONCOUNTER_PRV_MAINFUNCTION_READ_SERVICE_ID         (140)
#define RBA_SYC_OBSERVATIONCOUNTER_DIAGNOSISREPORTERROR_SERVICE_ID          (141)
#define RBA_SYC_OBSERVATIONCOUNTER_DIAGNOSISHEALERROR_SERVICE_ID            (142)
#define RBA_SYC_OBSERVATIONCOUNTER_PRV_MAINFUNCTION_RESET_SERVICE_ID        (143)

// error ids
#define RBA_SYC_OBSERVATIONCOUNTER_NVM_SB_CBK_INIT_ERROR_NVM_READALL        (0)           /// The value of an ObservationCounter instance was not read via NvM_ReadAll sucessfully
#define RBA_SYC_OBSERVATIONCOUNTER_INIT_ERROR_VALUE_INCONSISTENT            (0)           /// An ObservationCounter instance has inconsitent data
#define RBA_SYC_OBSERVATIONCOUNTER_MAINFUNCTION_ERROR_INVALID_STATE         (0)           /// An ObservationCounter instance has an invalid state
#define RBA_SYC_OBSERVATIONCOUNTER_STORAGE_ERROR_NVM_OPERATION              (0)           /// An ObservationCounter instance could not read/write from/to NvM
#define RBA_SYC_OBSERVATIONCOUNTER_STORAGE_ERROR_UNKNOWN_OPERATION          (1)           /// An ObservationCounter requested an unknown storage operation
#define RBA_SYC_OBSERVATIONCOUNTER_STORAGE_ERROR_INVALID_STATE              (2)           /// An ObservationCounter instance has an invalid state during storage operation
#define RBA_SYC_OBSERVATIONCOUNTER_STORAGE_ERROR_NVM_OPERATION_FAILED       (3)           /// NvM_GetError Status call returned value other than E_OK
#define RBA_SYC_OBSERVATIONCOUNTER_DEM_GETFDC_CBK_ERROR_NO_DIAGNOSIS        (0)           /// The Callback for the Fault Detection Counter was called but the disgnosis is not enabled for this instance

//common error ids
#define RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER                       (0xFE)        /// An ObservationCounter function was called with a null pointer

#endif

#include "Mfx.h"

#define RBA_SYC_OBSERVATIONCOUNTER_STORAGE_MAX_READ_RETRYS      2
#define RBA_SYC_OBSERVATIONCOUNTER_STORAGE_MAX_WRITE_RETRYS     2

// 1 = for testing purposes; 0 = for series
#define RBA_SYC_OBSERVATIONCOUNTER_SHUTDOWN_INSTRUMENTATION 0

/**
 * \brief Internal Enumeration for triggering a read or write operation.
 *
 * Internal Enumeration for triggering a read or write operation.
 */
typedef enum
{
    RBA_SYC_OBSERVATIONCOUNTER_STORAGEOPERATION_READ = 0, //!< Read operation
    RBA_SYC_OBSERVATIONCOUNTER_STORAGEOPERATION_WRITE = 1 //!< Write oepration
} rba_SyC_ObservationCounter_StorageOperation_ten;


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/* prototypes of internal functions */
static FUNC(boolean, AUTOMATIC) rba_SyC_ObservationCounter_DiagnosisReportError(const rba_SyC_ObservationCounter_tst* const counter_cpc);
static FUNC(boolean, AUTOMATIC) rba_SyC_ObservationCounter_DiagnosisHealError(  const rba_SyC_ObservationCounter_tst* const counter_cpc);
static FUNC(boolean, AUTOMATIC) rba_SyC_ObservationCounter_Storage(                   rba_SyC_ObservationCounter_tst* const counter_cp, rba_SyC_ObservationCounter_StorageOperation_ten operation);

#if (RBA_SYC_OBSERVATIONCOUNTER_SHUTDOWN_INSTRUMENTATION == 1)
    #define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #include "rba_SyC_Cfg_MemMap.h"
        static volatile rba_SyC_ObservationCounter_tst* instr_rba_SyC_ObservationCounter_Shutdown_instance_ptr;
        static volatile uint8 instr_rba_SyC_ObservationCounter_Shutdown_reset_num_u8;
        static volatile uint8 instr_rba_SyC_ObservationCounter_Shutdown_reset_type_u8; // 1 = SoftReset, 2 = SoftwareReset
    #define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #include "rba_SyC_Cfg_MemMap.h"
#else
    #define RBA_SYC_PARAM_OBSERVATIONCOUNTER_UNUSED(X) (void)(X)
#endif

/* ------ internal implementation ------ */


// This instrumentation is to test the behaviour when resets occour.
static void rba_SyC_ObservationCounter_Prv_TriggerReset(const rba_SyC_ObservationCounter_tst* const counter_cpcst, uint8 id_u8)
{
    #if (RBA_SYC_OBSERVATIONCOUNTER_SHUTDOWN_INSTRUMENTATION == 1)

    // The variables which are read in this function have to be set via debugger before the call.

    if(    (instr_rba_SyC_ObservationCounter_Shutdown_instance_ptr == counter_cpcst)
        && (instr_rba_SyC_ObservationCounter_Shutdown_reset_num_u8 == id_u8)
       )
    {
        // clear power-on variables to avoid reset loops when called in MainFunction()
        instr_rba_SyC_ObservationCounter_Shutdown_instance_ptr = NULL_PTR;
        instr_rba_SyC_ObservationCounter_Shutdown_reset_num_u8 = 0;

        if(instr_rba_SyC_ObservationCounter_Shutdown_reset_type_u8 == 1)
        {
            rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_RESTART, (0xB0 + id_u8));
        }
        else if(instr_rba_SyC_ObservationCounter_Shutdown_reset_type_u8 == 2)
        {
            rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_T15, (0xB0 + id_u8));
        }
    }

    #else
    RBA_SYC_PARAM_OBSERVATIONCOUNTER_UNUSED(counter_cpcst);
    RBA_SYC_PARAM_OBSERVATIONCOUNTER_UNUSED(id_u8);
    return;
    #endif
}

// This instrumentation is to test the behaviour when resets occour.
// This function can be called once in shutdown to trigger a frist reset and afterwards
// in the MainFunction() an second reset can be triggered with rba_SyC_ObservationCounter_Prv_TriggerReset()
static void rba_SyC_ObservationCounter_Prv_TriggerReset_greater(const rba_SyC_ObservationCounter_tst* const counter_cpcst, uint8 id_u8)
{
    #if (RBA_SYC_OBSERVATIONCOUNTER_SHUTDOWN_INSTRUMENTATION == 1)

    // The variables which are read in this function have to be set via debugger before the call.

    if(    (instr_rba_SyC_ObservationCounter_Shutdown_instance_ptr == counter_cpcst)
        && (instr_rba_SyC_ObservationCounter_Shutdown_reset_num_u8 > id_u8)
       )
    {
        if(instr_rba_SyC_ObservationCounter_Shutdown_reset_type_u8 == 1)
        {
            rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_RESTART, (0xB0 + id_u8));
        }
        else if(instr_rba_SyC_ObservationCounter_Shutdown_reset_type_u8 == 2)
        {
            rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_T15, (0xB0 + id_u8));
        }
    }

    #else
    RBA_SYC_PARAM_OBSERVATIONCOUNTER_UNUSED(counter_cpcst);
    RBA_SYC_PARAM_OBSERVATIONCOUNTER_UNUSED(id_u8);
    return;
    #endif
}


/**
 * \brief Internal function to report an error to DEM.
 *
 * \rba_service_id 132
 * \rba_reentrant
 * \rba_sync
 *
 * \param counter_cpc[in] Pointer to counter-instance.
 *
 * \retval TRUE report to DEM done
 * \retval FALSE report to DEM not yet finished
 *
 * \par Description:
 * This function is called cyclically in DIAGNOSIS state until it returns TRUE.
 */
static FUNC(boolean, AUTOMATIC) rba_SyC_ObservationCounter_DiagnosisReportError(const rba_SyC_ObservationCounter_tst* const counter_cpc)
{
    boolean retval = FALSE;

    if(counter_cpc == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_DIAGNOSISREPORTERROR_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        Dem_ReportErrorStatus(counter_cpc->diagnosis_id, DEM_EVENT_STATUS_FAILED);
        retval = TRUE;
    }

    return retval;
}


/**
 * \brief Internal function to heal an error in DEM.
 *
 * \rba_service_id 131
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] counter_cpc Pointer to counter-instance.
 *
 * \retval TRUE report to DEM done
 * \retval FALSE report to DEM not yet finished
 *
 * \par Description:
 * This function is called cyclically in DIAGNOSIS state until it returns TRUE.
 */
static FUNC(boolean, AUTOMATIC) rba_SyC_ObservationCounter_DiagnosisHealError(const rba_SyC_ObservationCounter_tst* const counter_cpc)
{
    boolean retval = FALSE;

    if(counter_cpc == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_DIAGNOSISHEALERROR_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        Dem_ReportErrorStatus(counter_cpc->diagnosis_id, DEM_EVENT_STATUS_PASSED);
        retval = TRUE;
    }

    return retval;
}



/* ------ external implementation ------ */


/**
 * \brief Internal ObservationCounter function to read values from permanent storage via NvM_ReadAll.
 *
 * \rba_service_id 122
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in,out] counter_cp Pointer to counter instance
 * \param[in] RamBlock_cpcu8 NvM Ram block
 * \param[in] ServiceId NvM service id
 * \param[in] JobResult NvM job result
 *
 * \retval E_OK      Operation finished
 * \retval E_NOT_OK  not implemented
 *
 * \par Description:
 * Handles a state machine for the read or write storage operation to NvM.
 *
 */
FUNC(Std_ReturnType, AUTOMATIC)  rba_SyC_ObservationCounter_NvM_SB_Cbk(rba_SyC_ObservationCounter_tst* const counter_cp, const uint8* const RamBlock_cpcu8, uint8 ServiceId, NvM_RequestResultType JobResult )
{
    Std_ReturnType retVal = E_NOT_OK;

    if((counter_cp == NULL_PTR) || (RamBlock_cpcu8 == NULL_PTR))
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_NVM_SB_CBK_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        switch(ServiceId)
        {
            case NVM_SERVICE_ID_READ_ALL:
            {
                /* PowerOn reset or reset but counter was not sucessfully read before */
                if(counter_cp->state < RBA_SYC_OBSERVATIONCOUNTER_STATE_READ)
                {
                    // calculate next state which indicates reading has finished sucessfully via NvM_ReadAll in Init
                    /* check if diagnosis was configured for this counter */
                    if(counter_cp->diagnosis_entry == TRUE)
                    {
                        counter_cp->state = RBA_SYC_OBSERVATIONCOUNTER_STATE_DIAGNOSIS;
                    }
                    else
                    {
                        counter_cp->state = RBA_SYC_OBSERVATIONCOUNTER_STATE_WAIT;
                    }

                    /* check if block could was read sucessfully by NvM */
                    if(JobResult == NVM_REQ_OK)
                    {
                        // OK: block read sucessfully by NvM
                        counter_cp->internal_value  = *RamBlock_cpcu8;
                        counter_cp->value           = *RamBlock_cpcu8;
                        counter_cp->last_error      = RBA_SYC_OBSERVATIONCOUNTER_ERROR_NO_ERROR;
                    }
                    else
                    {
                        // ERROR: block NOT read sucessfully by NvM
                        counter_cp->internal_value  = 0;
                        counter_cp->value           = 0;
                        counter_cp->last_error      = RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_READ;

                        #if (RBA_SYC_DEVERRORDETECT == 1)
                        // Error: NvM_ReadAll not successfull
                        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_NVM_SB_CBK_SERVICE_ID,
                                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_NVM_SB_CBK_INIT_ERROR_NVM_READALL);
                        #endif
                    }
                }
                /* other resets (counter was sucessfully read before) */
                else
                {
                    // do nothing
                    // on "normal" resets the value shall not be taken from RAM block again because it could have been already modified on the media
                    // it is also not expected that NvM_ReadAll is executed on othe rresets than PowerOn or Traps
                }
            }
            break;

            default:
            {
                //unkown or un-handled service id
            }
            break;
        } // end switch


        // update measurement points
        *(counter_cp->value_mp_pu8) = counter_cp->value;

        retVal = E_OK;
    }

    return retVal;
}


/**
 * \brief Internal ObservationCounter function to provide the Fault Detection Counter to Dem.
 *
 * \rba_service_id 133
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in,out] counter_cp Pointer to counter instance
 * \param[out] RamBlock_cpcu8 NvM Ram block
 *
 * \retval E_OK      Operation finished
 * \retval E_NOT_OK  Observation Counter has no disgnosis entry configured.
 *
 * \par Description:
 * Calculates the Fdc (Fault Detection Counter) from -128 (PASSED) to +127 (FAILED).
 *
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_ObservationCounter_Dem_GetFdc_Cbk(const rba_SyC_ObservationCounter_tst* const counter_cpcst, sint8* const FaultDetectionCounter_cps8)
{
    Std_ReturnType retVal_std = E_NOT_OK;

    if((counter_cpcst == NULL_PTR) || (FaultDetectionCounter_cps8 == NULL_PTR))
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_DEM_GETFDC_CBK_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        // check if instance is configured for diagnosis
        if(counter_cpcst->diagnosis_entry == TRUE)
        {
            // calculate Fdc
            *FaultDetectionCounter_cps8 = Mfx_Sub_u16u16_s8( (((uint16)(counter_cpcst->value))*256) / ((uint16)(counter_cpcst->diagnosis_threshold)+1),128);

             retVal_std = E_OK;
        }
        else
        {
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Diagnosis not configured
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_DEM_GETFDC_CBK_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_DEM_GETFDC_CBK_ERROR_NO_DIAGNOSIS);
            #endif

            retVal_std = E_NOT_OK;
        }
    }

    return retVal_std;
}


/**
 * \brief System control runnable for pre-initializing the ObservationCounter.
 *
 * \rba_service_id 120a
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in,out] counter_cp Pointer to the data of a counter instance.
 * \param[in] initvalues_cpcst Pointer to initialization data.
 *
 * \par Description:
 * Pre-Initialization af an observation counter instance before NvM_ReadAll is performed.
 *
 */
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_PreInit(rba_SyC_ObservationCounter_tst* const counter_cp, const rba_SyC_ObservationCounter_init_tst* const initvalues_cpcst)
{
    if((counter_cp == NULL_PTR) || (initvalues_cpcst == NULL_PTR))
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_PREINIT_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        /* On every reset/case */
        counter_cp->storage_id          = initvalues_cpcst->storage_id;
        counter_cp->diagnosis_id        = initvalues_cpcst->diagnosis_id;
        counter_cp->diagnosis_entry     = initvalues_cpcst->diagnosis_entry;
        counter_cp->diagnosis_threshold = initvalues_cpcst->diagnosis_threshold;
        counter_cp->start_condition     = FALSE;
        counter_cp->storage_state       = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_FINISHED;
        counter_cp->value_mp_pu8        = initvalues_cpcst->value_mp_pu8;

        // update measurement points
        *(counter_cp->value_mp_pu8) = counter_cp->value;
    }
}


/**
 * \brief System control runnable for initializing the ObservationCounter.
 *
 * \rba_service_id 120b
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in,out] counter_cp Pointer to the data of a counter instance.
 *
 * \par Description:
 * Initialization af an observation counter instance. It sets the state of the counter to RBA_SYC_OBSERVATIONCOUNTER_STATE_READ after a power on.
 * If a reset occured after the counter reached RBA_SYC_OBSERVATIONCOUNTER_STATE_DONE, this state will be kept.
 *
 */
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_Init(rba_SyC_ObservationCounter_tst* const counter_cp)
{
    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_INIT_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        /* hint: "counter" has to be in special RAM area which is not cleard on non-power-on resets */

        /* On every reset/case */
        counter_cp->start_condition     = FALSE;
        counter_cp->storage_state       = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_FINISHED;


        /* PowerOn reset or reset but counter was not sucessfully read before */
        if(counter_cp->state < RBA_SYC_OBSERVATIONCOUNTER_STATE_DIAGNOSIS)
        {
            // reasons can be:
            //  1) NvM_RadAll was not performed on PowerOn      (RBA_SYC_OBSERVATIONCOUNTER_STATE_UNKNOWN)
            //  2) reset happened while reading in MainFuntion  (RBA_SYC_OBSERVATIONCOUNTER_STATE_READ)
            counter_cp->internal_value  = 0;
            counter_cp->value           = 0;
            counter_cp->last_error      = RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_READ_REQUEST; // indicate reading request (either ReadAll or Single Block) was not sucessful/interrupted
            counter_cp->state           = RBA_SYC_OBSERVATIONCOUNTER_STATE_READ; // try to read (again) in MainFunction
        }
        /* other resets/cases */
        else
        {
            //proceed with state which was already before reset


            /* data consitency check */
            if(counter_cp->state == RBA_SYC_OBSERVATIONCOUNTER_STATE_COUNT)
            {
                /* In rare cases it can happen state RBA_SYC_OBSERVATIONCOUNTER_STATE_COUNT is executed in MainFunction on one core (of a multicore system)
                 * and a reset is triggered on a other core.
                 * One mesaure could have been to use a critical section inside RBA_SYC_OBSERVATIONCOUNTER_STATE_COUNT but unfortunately
                 * a reset on a other core can also interrupt this critical section.
                 *
                 * If RBA_SYC_OBSERVATIONCOUNTER_STATE_COUNT was interrupted it can happen the state is still RBA_SYC_OBSERVATIONCOUNTER_STATE_COUNT
                 * but the internal_value was already incremented. To avoid the internal_value (and later block storage via NvM) to be incremented again
                 * it is checked here if state and internal_value matched at the point of Init.
                 */
                if(counter_cp->internal_value != counter_cp->value)
                {
                    counter_cp->internal_value = counter_cp->value; // reset internal value to be incremented again correctly in MainFunction

                    #if (RBA_SYC_DEVERRORDETECT == 1)
                    // Error: Inconsitent data
                    (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                    (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                    (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_INIT_SERVICE_ID,
                                    (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_INIT_ERROR_VALUE_INCONSISTENT);
                    #endif
                } // end if
            } // end if

        } // end if-else


        // update measurement points
        *(counter_cp->value_mp_pu8) = counter_cp->value;
    }

} // end rba_SyC_ObservationCounter_Init()


/**
 * Internal function to read from NvM if block was not read during NvM_ReadAll
 */
static rba_SyC_ObservationCounter_State_ten rba_SyC_ObservationCounter_Prv_MainFunction_Read(rba_SyC_ObservationCounter_tst* const counter_cp, rba_SyC_ObservationCounter_State_ten current_counterstate)
{
    /* variables */
    rba_SyC_ObservationCounter_State_ten next_counterstate;

    /* default statements */
    next_counterstate = current_counterstate;

    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_PRV_MAINFUNCTION_READ_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        /* read from NvM */
        if(rba_SyC_ObservationCounter_Storage(counter_cp, RBA_SYC_OBSERVATIONCOUNTER_STORAGEOPERATION_READ) == TRUE)
        {
            /* copy internal counter to external visible counter */
            if(counter_cp->last_error == RBA_SYC_OBSERVATIONCOUNTER_ERROR_NO_ERROR)
            {
                /* storeage read successful, take read value */
                counter_cp->value = counter_cp->internal_value;
            }
            else
            {
                /* storeage read NOT successful, set all counters to zero */
                counter_cp->internal_value = 0;
                counter_cp->value = 0;
            }

            // update measurement points
            *(counter_cp->value_mp_pu8) = counter_cp->value;

            /* check if diagnosis was configured for this counter */
            if(counter_cp->diagnosis_entry == TRUE)
            {
                next_counterstate = RBA_SYC_OBSERVATIONCOUNTER_STATE_DIAGNOSIS;
            }
            else
            {
                next_counterstate = RBA_SYC_OBSERVATIONCOUNTER_STATE_WAIT;
            }
        }
    }

    return next_counterstate;
}


/**
 * Internal function to report to Dem
 */
static rba_SyC_ObservationCounter_State_ten rba_SyC_ObservationCounter_Prv_MainFunction_Diagnosis(const rba_SyC_ObservationCounter_tst* const counter_cpcst, rba_SyC_ObservationCounter_State_ten current_counterstate)
{
    /* variables */
    rba_SyC_ObservationCounter_State_ten next_counterstate;

    /* default statements */
    next_counterstate = current_counterstate;

    if(counter_cpcst == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_PRV_MAINFUNCTION_DIAGNOSIS_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        /* check if a error shall be reported to diagnosis system */
        if((counter_cpcst->value) > (counter_cpcst->diagnosis_threshold))
        {
            /* report an error */

            /* if error is reported proceed to WAIT */
            if(rba_SyC_ObservationCounter_DiagnosisReportError(counter_cpcst) == TRUE)
            {
                next_counterstate = RBA_SYC_OBSERVATIONCOUNTER_STATE_WAIT;
            }
        }
        else
        {
            /* heal an error */

            /* if error is healed proceed to WAIT */
            if(rba_SyC_ObservationCounter_DiagnosisHealError(counter_cpcst) == TRUE)
            {
                next_counterstate = RBA_SYC_OBSERVATIONCOUNTER_STATE_WAIT;
            }
        }
    }

    return next_counterstate;
}


/**
 * Internal function to reset counter in NvM
 */
static rba_SyC_ObservationCounter_State_ten rba_SyC_ObservationCounter_Prv_MainFunction_Reset(rba_SyC_ObservationCounter_tst* const counter_cp, rba_SyC_ObservationCounter_State_ten current_counterstate)
{
    /* variables */
    rba_SyC_ObservationCounter_State_ten next_counterstate;

    /* default statements */
    next_counterstate = current_counterstate;

    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_PRV_MAINFUNCTION_RESET_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        // shutdown was reached but next state was not set there (e.g. a reset was triggered before)
        rba_SyC_ObservationCounter_Prv_TriggerReset(counter_cp,5);
        counter_cp->internal_value = 0;
        rba_SyC_ObservationCounter_Prv_TriggerReset(counter_cp,6);

        /* store to NvM */
        if(rba_SyC_ObservationCounter_Storage(counter_cp, RBA_SYC_OBSERVATIONCOUNTER_STORAGEOPERATION_WRITE) == TRUE)
        {
            counter_cp->value = 0;
            rba_SyC_ObservationCounter_Prv_TriggerReset(counter_cp,7);

            // update measurement points
            *(counter_cp->value_mp_pu8) = counter_cp->value;

            rba_SyC_ObservationCounter_Prv_TriggerReset(counter_cp,8);

            counter_cp->start_condition = FALSE;
            counter_cp->end_condition   = FALSE;

            rba_SyC_ObservationCounter_Prv_TriggerReset(counter_cp,9);

            if(counter_cp->diagnosis_entry == TRUE)
            {
                counter_cp->state = RBA_SYC_OBSERVATIONCOUNTER_STATE_DIAGNOSIS;
            }
            else
            {
                counter_cp->state = RBA_SYC_OBSERVATIONCOUNTER_STATE_WAIT;
            }

            rba_SyC_ObservationCounter_Prv_TriggerReset(counter_cp,10);
        }
    }

    return next_counterstate;
}


/**
 * \brief System control runnable which processes the ObservationCounter.
 *
 * \rba_service_id 121
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in,out] counter_cp Pointer to an counter instance.
 *
 * \par Description:
 * Processes main state machine of the observation counter instance given by pointer.
 * The statemachine takes care of reading the counter from NvM, making DEM entry, increasing it and store it back to NvM.
 *
 */
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_MainFunction(rba_SyC_ObservationCounter_tst* const counter_cp)
{
    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_MAINFUNCTION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        /* variables */
        rba_SyC_ObservationCounter_State_ten current_counterstate;
        rba_SyC_ObservationCounter_State_ten next_counterstate;

        current_counterstate = counter_cp->state;

        /* default statements */
        next_counterstate = current_counterstate;

        /* calculate next state of counter */
        switch (current_counterstate)
        {
            case RBA_SYC_OBSERVATIONCOUNTER_STATE_READ:
            {
                next_counterstate = rba_SyC_ObservationCounter_Prv_MainFunction_Read(counter_cp, current_counterstate);
            }
            break;
            case RBA_SYC_OBSERVATIONCOUNTER_STATE_DIAGNOSIS:
            {
                next_counterstate = rba_SyC_ObservationCounter_Prv_MainFunction_Diagnosis(counter_cp, current_counterstate);
            }
            break;
            case RBA_SYC_OBSERVATIONCOUNTER_STATE_WAIT:
            {
                if(counter_cp->start_condition == TRUE)
                {
                    next_counterstate = RBA_SYC_OBSERVATIONCOUNTER_STATE_COUNT;
                }
            }
            break;
            case RBA_SYC_OBSERVATIONCOUNTER_STATE_COUNT:
            {
                counter_cp->internal_value = Mfx_Add_u8u8_u8(counter_cp->internal_value, 1); //increment by 1; limited to 255
                next_counterstate = RBA_SYC_OBSERVATIONCOUNTER_STATE_STORE;
            }
            break;
            case RBA_SYC_OBSERVATIONCOUNTER_STATE_STORE:
            {
                if(rba_SyC_ObservationCounter_Storage(counter_cp, RBA_SYC_OBSERVATIONCOUNTER_STORAGEOPERATION_WRITE) == TRUE)
                {
                    next_counterstate = RBA_SYC_OBSERVATIONCOUNTER_STATE_DONE;
                }
            }
            break;
            case RBA_SYC_OBSERVATIONCOUNTER_STATE_DONE:
            {
                // do nothing
                // hint: counter will be reseted and stored in Shutdown
            }
            break;
            case RBA_SYC_OBSERVATIONCOUNTER_STATE_RESET:
            {
                next_counterstate = rba_SyC_ObservationCounter_Prv_MainFunction_Reset(counter_cp, current_counterstate);
            }
            break;
            default:
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                // Error: Invalid state
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_MAINFUNCTION_ERROR_INVALID_STATE);
                #endif
            }
            break;
        } // end switch


        /* switch to next state */
        if(next_counterstate != current_counterstate)
        {
            counter_cp->state = next_counterstate;
        }
    }

}


/**
 * Internal function to process single block operation
 */
static rba_SyC_ObservationCounter_StorageState_ten rba_SyC_ObservationCounter_Prv_Storage_Request(rba_SyC_ObservationCounter_tst* const counter_cp,
                                                                                                  rba_SyC_ObservationCounter_StorageState_ten current_storage_state,
                                                                                                  rba_SyC_ObservationCounter_StorageOperation_ten operation_en,
                                                                                                  boolean* retval_pb)
{
    /* variables */
    rba_SyC_ObservationCounter_StorageState_ten next_storage_state;

    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_PRV_STORAGE_REQUEST_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif

        next_storage_state = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_FINISHED;
    }
    else
    {

        /* default statements */
        next_storage_state = current_storage_state;


        if(operation_en == RBA_SYC_OBSERVATIONCOUNTER_STORAGEOPERATION_READ)
        {
            counter_cp->storage_read_request_counter_u8++;

            if(NvM_ReadBlock(counter_cp->storage_id, (void*)&(counter_cp->internal_value)) == E_OK)
            {
                // ok, request was accepted
                next_storage_state = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_WAIT;
            }
            else
            {
                if((counter_cp->storage_read_request_counter_u8) > RBA_SYC_OBSERVATIONCOUNTER_STORAGE_MAX_READ_RETRYS)
                {
                    // error, request was not accepted - maximum retrys exceeded
                    counter_cp->last_error = RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_READ_REQUEST;
                    // storage operation finished with error
                    *retval_pb = TRUE;
                    next_storage_state = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_FINISHED;
                }
                else
                {
                    // request was not accepted - try again in next cycle
                }
            }
        }
        else if(operation_en == RBA_SYC_OBSERVATIONCOUNTER_STORAGEOPERATION_WRITE)
        {
            counter_cp->storage_write_request_counter_u8++;

            if(NvM_WriteBlock(counter_cp->storage_id, (void*)&(counter_cp->internal_value)) == E_OK)
            {
                next_storage_state = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_WAIT;
            }
            else
            {
                if((counter_cp->storage_write_request_counter_u8) > RBA_SYC_OBSERVATIONCOUNTER_STORAGE_MAX_WRITE_RETRYS)
                {
                    // error, request was not accepted - maximum retrys exceeded
                    counter_cp->last_error = RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_WRITE_REQUEST;
                    // storage operation finished with error
                    *retval_pb = TRUE;
                    next_storage_state = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_FINISHED;
                }
                else
                {
                    // request was not accepted - try again in next cycle
                }
            }
        }
        else
        {
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Unkown storage operation
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_ERROR_UNKNOWN_OPERATION);
            #endif
        }
    }

    return next_storage_state;
}


/**
 * Internal function to process single block operation
 */
static void rba_SyC_ObservationCounter_Prv_Storage_Wait_ErrorHandler(rba_SyC_ObservationCounter_tst* const counter_cp,
                                                                     rba_SyC_ObservationCounter_StorageOperation_ten operation_en)
{
    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_PRV_STORAGE_WAIT_ERRORHANDLER_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        // storage operation was _not_ sucessful
        if(operation_en == RBA_SYC_OBSERVATIONCOUNTER_STORAGEOPERATION_READ)
        {
            counter_cp->last_error = RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_READ;
        }
        else if(operation_en == RBA_SYC_OBSERVATIONCOUNTER_STORAGEOPERATION_WRITE)
        {
            counter_cp->last_error = RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_WRITE;
        }
        else
        {
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: Unknown storage operation
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_ERROR_UNKNOWN_OPERATION);
            #endif
        }

        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Could not read or write from/to NvM
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_ERROR_NVM_OPERATION);
        #endif
    }
}


/**
 * Internal function to process single block operation
 */
static rba_SyC_ObservationCounter_StorageState_ten rba_SyC_ObservationCounter_Prv_Storage_Wait(rba_SyC_ObservationCounter_tst* const counter_cp,
                                                                                               rba_SyC_ObservationCounter_StorageState_ten current_storage_state,
                                                                                               rba_SyC_ObservationCounter_StorageOperation_ten operation_en,
                                                                                               boolean* retval_pb)
{
    rba_SyC_ObservationCounter_StorageState_ten     next_storage_state;

    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_PRV_STORAGE_WAIT_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif

        next_storage_state = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_FINISHED;
    }
    else
    {
        /* variables */
        NvM_RequestResultType                           Result;
        Std_ReturnType                                  NvM_ReturnVal;

        /* default statements */
        next_storage_state  = current_storage_state;
        NvM_ReturnVal       = E_NOT_OK;

        // fetch block status
        NvM_ReturnVal = NvM_GetErrorStatus(counter_cp->storage_id, &Result);

        if(NvM_ReturnVal != E_OK)
        {
            #if (RBA_SYC_DEVERRORDETECT == 1)
            // Error: NvM returned value other than E_OK
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
            (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_SERVICE_ID,
            (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_ERROR_NVM_OPERATION_FAILED);
            #endif
        }
        /* opeation has not finished yet */
        else if(Result == NVM_REQ_PENDING)
        {
            // do nothing while operation is not completed
        }
        /* operation finished sucessfully */
        else if (Result == NVM_REQ_OK)
        {
            // storage operation finished sucessfully
            *retval_pb = TRUE;
            next_storage_state = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_FINISHED;
        }
        /* an error has occured */
        else if (    (Result == NVM_REQ_NOT_OK)
                  || (Result == NVM_REQ_INTEGRITY_FAILED)
                  || (Result == NVM_REQ_NV_INVALIDATED)
                 )
        {
            rba_SyC_ObservationCounter_Prv_Storage_Wait_ErrorHandler(counter_cp, operation_en);

            // storage operation finished with error
            *retval_pb = TRUE;
            next_storage_state = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_FINISHED;
        }
        else
        {
            //unknown or unhandled status of NvM
        }
    }

    return next_storage_state;
}


/**
 * \brief Internal ObservationCounter function to store and read values from permanent storage.
 *
 * \rba_service_id 123
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in,out] counter Pointer to counter instance
 * \param[in] operation READ or WRITE operation
 *
 * \retval TRUE Operation finished
 * \retval FALSE Operation not finished
 *
 * \par Description:
 * Handles a state machine for the read or write storage operation to NvM.
 *
 */
static FUNC(boolean, AUTOMATIC) rba_SyC_ObservationCounter_Storage(rba_SyC_ObservationCounter_tst* const counter_cp, rba_SyC_ObservationCounter_StorageOperation_ten operation)
{
    boolean retval = FALSE;

    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif

        retval = TRUE;
    }
    else
    {
        /* variables */
        rba_SyC_ObservationCounter_StorageState_ten current_storage_state;
        rba_SyC_ObservationCounter_StorageState_ten next_storage_state;

        /* get internal data */
        current_storage_state = counter_cp->storage_state;

        /* default statements */
        next_storage_state = current_storage_state;

        /* calculate next storage state */
        switch(current_storage_state)
        {
            case RBA_SYC_OBSERVATIONCOUNTER_STORAGE_REQUEST:
            {
                next_storage_state = rba_SyC_ObservationCounter_Prv_Storage_Request(counter_cp, current_storage_state, operation, &retval);
            }
            break;
            case RBA_SYC_OBSERVATIONCOUNTER_STORAGE_WAIT:
            {
                next_storage_state = rba_SyC_ObservationCounter_Prv_Storage_Wait(counter_cp, current_storage_state, operation, &retval);
            }
            break;
            case RBA_SYC_OBSERVATIONCOUNTER_STORAGE_FINISHED:
            {
                /* job was done previously -> new job */
                next_storage_state = RBA_SYC_OBSERVATIONCOUNTER_STORAGE_REQUEST;
            }
            break;
            default:
            {
                //program flow should never come to here
                #if (RBA_SYC_DEVERRORDETECT == 1)
                // Error: Invalid state
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STORAGE_ERROR_INVALID_STATE);
                #endif
            }
            break;
        } // end switch

        /* update internal state */
        if(next_storage_state != current_storage_state)
        {
            counter_cp->storage_state = next_storage_state;
        }
    }

    return retval;
}


/**
 * \brief ObservationCounter runnable for ShutDown.
 *
 * \rba_service_id 124
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] counter_cp Pointer to counter-instance.
 *
 * \par Description:
 * Function to be entered by the integrator at the end of shutdown. It sets teh counte rto zero and places a
 * write request to NvM. Improtant: The integrator has to ensure that the corresponding NvM block is processed
 * correctly after this function but before the ECU switches really off!
 */
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_Shutdown(rba_SyC_ObservationCounter_tst* const counter_cp)
{
    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_SHUTDOWN_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        // evaluate end-condition
        if(counter_cp->end_condition == TRUE)
        {
            rba_SyC_ObservationCounter_Prv_TriggerReset(counter_cp,1);

            counter_cp->state = RBA_SYC_OBSERVATIONCOUNTER_STATE_RESET;                     // enter resetting procedure

            rba_SyC_ObservationCounter_Prv_TriggerReset(counter_cp,2);

            counter_cp->internal_value = 0;                                                 // reset counter for NvM sorage

            rba_SyC_ObservationCounter_Prv_TriggerReset(counter_cp,3);

            NvM_WriteBlock(counter_cp->storage_id, (void*)&(counter_cp->internal_value));   // stroe to NvM

            rba_SyC_ObservationCounter_Prv_TriggerReset(counter_cp,4);
            rba_SyC_ObservationCounter_Prv_TriggerReset_greater(counter_cp,4);


        }
    }
}





/* APIs */

/**
 * \brief ObservationCounter API to start the counter.
 *
 * \rba_service_id 125
 * \rba_reentrant
 * \rba_sync
 *
 * \param[out] counter_cp Pointer to counter-instance.
 *
 * \par Description:
 * Interface to start the counter. Starting means increasing it by one and store it back to NvM.
 */
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_Start(rba_SyC_ObservationCounter_tst* const counter_cp)
{
    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_START_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        counter_cp->start_condition = TRUE;
    }
}

/**
 * \brief ObservationCounter API to stop the counter.
 *
 * \rba_service_id 130
 * \rba_reentrant
 * \rba_sync
 *
 * \param[out] counter_cp Pointer to counter-instance.
 *
 * \par Description:
 * Interface to stop the counter. Stopping means setting counter to zero back to NvM.
 */
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_Stop(rba_SyC_ObservationCounter_tst* const counter_cp)
{
    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_STOP_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        counter_cp->end_condition = TRUE;
    }
}


/**
 * \brief ObservationCounter API to get the current value of the counter.
 *
 * \rba_service_id 126
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] counter_cpc Pointer to counter-instance.
 *
 * \retval Current value of the counter.
 *
 * \par Description:
 * Interface to get the numerical value of the counter.
 * Do not use this interface if you want to know
 * if the (last) observation was successful or not, use rba_SyC_ObservationCounter_GetLastEvent() instead.
 * Always be sure there was no error by using rba_SyC_ObservationCounter_GetLastError() before!
 */
FUNC(uint16, AUTOMATIC) rba_SyC_ObservationCounter_GetValue(const rba_SyC_ObservationCounter_tst* const counter_cpc)
{
    uint16 value_u16 = 0;

    if(counter_cpc == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_GETVALUE_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        value_u16 = counter_cpc->value;
    }

    return value_u16;
}


/**
 * \brief ObservationCounter API to set the threshold value of diagnosis error reporting.
 *
 * \rba_service_id 127
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] counter_cp Pointer to counter-instance.
 * \param[in] threshold_u8 New value for the threshold.
 *
 * \par Description:
 * Interface to set a new threshold for makeing a DEM entry. A previous set threshold will be overwritten.
 */
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_SetThreshold(rba_SyC_ObservationCounter_tst* const counter_cp, uint8 threshold_u8)
{
    if(counter_cp == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_SETTHRESHOLD_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        counter_cp->diagnosis_threshold = threshold_u8;
    }
}

/**
 * \brief ObservationCounter API to get the last error.
 *
 * \rba_service_id 128
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] counter_cpc Pointer to counter-instance.
 *
 * \return Last occuored error.
 *
 * \par Description:
 * Interface to get the last occured error, e.g. if NvM could not be read or written.
 * Use this API slways prior to other APIs to be sure there was no error.
 */
FUNC(rba_SyC_ObservationCounter_Error_ten, AUTOMATIC) rba_SyC_ObservationCounter_GetLastError(const rba_SyC_ObservationCounter_tst* const counter_cpc)
{
    rba_SyC_ObservationCounter_Error_ten error_en = RBA_SYC_OBSERVATIONCOUNTER_ERROR_UNKNOWN;

    if(counter_cpc == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_GETLASTERROR_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {
        error_en = counter_cpc->last_error;
    }

    return error_en;
}


/**
 * \brief ObservationCounter API to get the last event.
 *
 * \rba_service_id 129
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] counter_cpc Pointer to counter-instance.
 *
 * \retval RBA_SYC_OBSERVATIONCOUNTER_EVENT_UNKNOWN Event could not be determined, e.g. it was not yet read from storage.
 * \retval RBA_SYC_OBSERVATIONCOUNTER_EVENT_OK Observation was completed in prevoius run.
 * \retval RBA_SYC_OBSERVATIONCOUNTER_EVENT_NOT_OK Observation was interrupted in prevoius run..
 *
 * \par Description:
 * Interface to get the last event e.g. if the (last) observation was succesfull or not.
 * Always be sure there was no error by using rba_SyC_ObservationCounter_GetLastError() before!
 */
FUNC(rba_SyC_ObservationCounter_Event_ten, AUTOMATIC) rba_SyC_ObservationCounter_GetLastEvent(const rba_SyC_ObservationCounter_tst* const counter_cpc)
{
    /* until the counter was successfully read, the status is unknown */
    rba_SyC_ObservationCounter_Event_ten event = RBA_SYC_OBSERVATIONCOUNTER_EVENT_UNKNOWN;

    if(counter_cpc == NULL_PTR)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // Error: Inconsitent data
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_GETLASTEVENT_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_OBSERVATIONCOUNTER_ERROR_NULL_POINTER);
        #endif
    }
    else
    {

        /* if counter could be successfully read and the value is zero,
         * the observation was sucessful.
         */
        if(counter_cpc->state > RBA_SYC_OBSERVATIONCOUNTER_STATE_READ)
        {
            if(counter_cpc->last_error != RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_READ)
            {
                if(counter_cpc->value == 0)
                {
                    event = RBA_SYC_OBSERVATIONCOUNTER_EVENT_OK;
                }
                else
                {
                    event = RBA_SYC_OBSERVATIONCOUNTER_EVENT_NOT_OK;
                }
            }
        }
    }

    return event;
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
