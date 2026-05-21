/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/


/**
 * \rba_comp rba_SyC_ObservationCounters
 * \ingroup rba_SyC
 * \brief Instances of system control's ObservationCounter
 *  @{
 */

#include "Std_Types.h"

#include "rba_SyC.h"
#include "rba_SyC_ObservationCounters.h"
#include "rba_SyC_Prv_ObservationCounter.h"

#include "rba_SyC_Cbk.h"

#include "rba_SyC_Cfg.h"
#include "SchM_rba_SyC.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#include "NvM.h"
#include "Dem.h"

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// error ids
#define RBA_SYC_OBSERVATIONCOUNTERS_MAINFUNCTION_ERROR_NOT_INITIALIZED        (0)           /// Sub-Module is not initialized

#endif


/* Oberservation Counter Instances */
#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_ObservationCounter_tst, AUTOMATIC) rba_SyC_ObservationCounters_Prv_IrrSwOff_ct;
static VAR(rba_SyC_ObservationCounter_tst, AUTOMATIC) rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct;
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"


/* NvM RAM blocks */
#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
       VAR(uint8,                          AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOff_NvM_RAM_Blk;
       VAR(uint8,                          AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_NvM_RAM_Blk;
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"


/* measurement points */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
VAR(uint8,AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOff_Value_MP;
VAR(uint8,AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_Value_MP;
#define RBA_SYC_STOP_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* NvM single block callbacks */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOff_NvM_SB_Cbk(uint8 ServiceId, NvM_RequestResultType JobResult)
{
    return rba_SyC_ObservationCounter_NvM_SB_Cbk(&rba_SyC_ObservationCounters_Prv_IrrSwOff_ct, &rba_SyC_ObservationCounters_IrrSwOff_NvM_RAM_Blk, ServiceId, JobResult);
}
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_NvM_SB_Cbk(uint8 ServiceId, NvM_RequestResultType JobResult)
{
    return rba_SyC_ObservationCounter_NvM_SB_Cbk(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct, &rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_NvM_RAM_Blk, ServiceId, JobResult);
}

/* Dem Fault Detection Counter callbacks (for Debounce Algorithm Class "MonitorInternal") */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_ObservationCounters_DemGetFaultDetectionCounter_IrrSwOffTrigEngRun(sint8* FaultDetectionCounter_ps8)
{
    return rba_SyC_ObservationCounter_Dem_GetFdc_Cbk(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct, FaultDetectionCounter_ps8);
}

/**
 * \brief System control runnable for pre-initializing instances of the ObservationCounter.
 *
 * \rba_service_id 140
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * Initialization of the observation counte rinstances shipped with rba_SyC.
 * Must be called once in the very early initialization.
 */
void rba_SyC_ObservationCounters_PreInit(void)
{

    /*
     * IrrSwOff
     *
     * Irregular SwitchOff Counter
     */
    {
        rba_SyC_ObservationCounter_init_tst initvalues_st = {
                NvMConf_NvMBlockDescriptor_rba_SyC_IrrSwOff_Blk,
                0,
	            FALSE,
	            0,
	            &rba_SyC_ObservationCounters_IrrSwOff_Value_MP   };
	    initvalues_st.diagnosis_threshold = 0;

        rba_SyC_ObservationCounter_PreInit(&rba_SyC_ObservationCounters_Prv_IrrSwOff_ct, &initvalues_st);
    }

    /*
     * IrrSwOffTrigEngRun
     *
     * Irregular Switch Off Counter Triggered by Engine Running
     */
    {
        rba_SyC_ObservationCounter_init_tst initvalues_st = {
                NvMConf_NvMBlockDescriptor_rba_SyC_IrrSwOffTrigEngRun_Blk,
                DemConf_DemEventParameter_rba_SyC_IrrSwOffTrigEngRun_Event,
	            TRUE,
	            0,
	            &rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_Value_MP   };
	    initvalues_st.diagnosis_threshold = 3;

        rba_SyC_ObservationCounter_PreInit(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct, &initvalues_st);
    }
}


/**
 * \brief System control runnable for initializing instances of the ObservationCounter.
 *
 * \rba_service_id 141
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * Initialization of the observation counte rinstances shipped with rba_SyC.
 * Must be called once in the very early initialization.
 */
void rba_SyC_ObservationCounters_Init(void)
{

    rba_SyC_ObservationCounter_Init(&rba_SyC_ObservationCounters_Prv_IrrSwOff_ct);

    rba_SyC_ObservationCounter_Init(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct);

    rba_SyC_ObservationCounters_Prv_isInitialized_b = TRUE;
}


/**
 * \brief System control runnable which processes instances of the ObservationCounter.
 *
 * \rba_service_id 142
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * Main process of all instances. Start conditions are evaluated and counters are started and processed.
 * Must be scheduled every cyclically, e.g. every 10 miliseconds.
 */
void rba_SyC_ObservationCounters_MainFunction(void)
{
    /* check if sub-component is initialized */
    if(rba_SyC_ObservationCounters_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        // An Det error is not reported because it can regularily happen to call this MainFunction before the
        // Init function was called in state STARTUP2
        #endif
        return;
    }
    /* check conditions */

    rba_SyC_ObservationCounter_Start(&rba_SyC_ObservationCounters_Prv_IrrSwOff_ct);


    if(rba_SyC_ObservationCounter_Start_IrrSwOffTrigEngRun() == TRUE)
    {
        rba_SyC_ObservationCounter_Start(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct);
    }

    /* process counters */
    rba_SyC_ObservationCounter_MainFunction(&rba_SyC_ObservationCounters_Prv_IrrSwOff_ct);
    rba_SyC_ObservationCounter_MainFunction(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct);
}


/**
 * \brief Shutdown runnable of the instances of ObservationCounter.
 *
 * \rba_service_id 143
 * \rba_reentrant
 * \rba_sync
 *
 * \par Description:
 * Shutdown process of all instances.
 * The integrator have to call this function at the end of Shutdown.
 */
void rba_SyC_ObservationCounters_Shutdown(void)
{

    rba_SyC_ObservationCounter_Stop(&rba_SyC_ObservationCounters_Prv_IrrSwOff_ct);


    rba_SyC_ObservationCounter_Stop(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct);


    rba_SyC_ObservationCounter_Shutdown(&rba_SyC_ObservationCounters_Prv_IrrSwOff_ct);
    rba_SyC_ObservationCounter_Shutdown(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct);
}

/* --------- APIs --------- */

/* --- IrrSwOff --- */

/**
 * \brief API of Irregular SwitchOff Counter to get the counter value.
 *
 * \rba_service_id 144
 * \rba_reentrant
 * \rba_sync
 *
 * \retval Counter value.
 *
 * \par Description:
 * Do not use this interface if you want to know
 * if the (last) observation was successful or not, use rba_SyC_ObservationCounter_IrrSwOff_GetLastEvent() instead.
 * Always be sure there was no error by using rba_SyC_ObservationCounter_IrrSwOff_GetLastError() before!
 */

FUNC(uint16, AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOff_GetValue(void)
{
    return rba_SyC_ObservationCounter_GetValue(&rba_SyC_ObservationCounters_Prv_IrrSwOff_ct);
}

/**
 * \brief API of Irregular SwitchOff Counter to get the last error.
 *
 * \rba_service_id 145
 * \rba_reentrant
 * \rba_sync
 *
 * \retval RBA_SYC_OBSERVATIONCOUNTER_ERROR_NO_ERROR
 * \retval RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_READ
 * \retval RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_WRITE
 *
 * \par Description:
 * Interface to get the last occured error,
 * e.g. if the counter could not be read from NvM there will be a read error displayed.
 */

FUNC(rba_SyC_ObservationCounter_Error_ten, AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOff_GetLastError(void)
{
    return rba_SyC_ObservationCounter_GetLastError(&rba_SyC_ObservationCounters_Prv_IrrSwOff_ct);
}

/**
 * \brief API of Irregular SwitchOff Counter to get the last event.
 *
 * \rba_service_id 146
 * \rba_reentrant
 * \rba_sync
 *
 * \retval RBA_SYC_OBSERVATIONCOUNTER_EVENT_UNKNOWN
 * \retval RBA_SYC_OBSERVATIONCOUNTER_EVENT_OK
 * \retval RBA_SYC_OBSERVATIONCOUNTER_EVENT_NOT_OK
 *
 * \par Description:
 * Interface to get the last occured event,
 * e.g. if the counter value could be read and is zero the previous observation was sucessfully done.
 * Always be sure there was no error by using rba_SyC_ObservationCounter_IrrSwOff_GetLastError() before!
 */
FUNC(rba_SyC_ObservationCounter_Event_ten, AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOff_GetLastEvent(void)
{
    return rba_SyC_ObservationCounter_GetLastEvent(&rba_SyC_ObservationCounters_Prv_IrrSwOff_ct);
}

/* --- IrrSwOffTrigEngRun --- */

/**
 * \brief API of Irregular Switch Off Counter Triggered by Engine Running to get the counter value.
 *
 * \rba_service_id 147
 * \rba_reentrant
 * \rba_sync
 *
 * \retval Counter value.
 *
 * \par Description:
 * Do not use this interface if you want to know
 * if the (last) observation was successful or not, use rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetLastEvent() instead.
 * Always be sure there was no error by using rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetLastError() before!
 */

FUNC(uint16, AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetValue(void)
{
    return rba_SyC_ObservationCounter_GetValue(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct);
}

/**
 * \brief API of Irregular Switch Off Counter Triggered by Engine Running to get the last error.
 *
 * \rba_service_id 148
 * \rba_reentrant
 * \rba_sync
 *
 * \retval RBA_SYC_OBSERVATIONCOUNTER_ERROR_NO_ERROR
 * \retval RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_READ
 * \retval RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_WRITE
 *
 * \par Description:
 * Interface to get the last occured error,
 * e.g. if the counter could not be read from NvM there will be a read error displayed.
 */

FUNC(rba_SyC_ObservationCounter_Error_ten, AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetLastError(void)
{
    return rba_SyC_ObservationCounter_GetLastError(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct);
}

/**
 * \brief API of Irregular Switch Off Counter Triggered by Engine Running to get the last event.
 *
 * \rba_service_id 149
 * \rba_reentrant
 * \rba_sync
 *
 * \retval RBA_SYC_OBSERVATIONCOUNTER_EVENT_UNKNOWN
 * \retval RBA_SYC_OBSERVATIONCOUNTER_EVENT_OK
 * \retval RBA_SYC_OBSERVATIONCOUNTER_EVENT_NOT_OK
 *
 * \par Description:
 * Interface to get the last occured event,
 * e.g. if the counter value could be read and is zero the previous observation was sucessfully done.
 * Always be sure there was no error by using rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetLastError() before!
 */
FUNC(rba_SyC_ObservationCounter_Event_ten, AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetLastEvent(void)
{
    return rba_SyC_ObservationCounter_GetLastEvent(&rba_SyC_ObservationCounters_Prv_IrrSwOffTrigEngRun_ct);
}

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

