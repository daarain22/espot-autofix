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


#ifndef RBA_SYC_OBERVATIONCOUNTER_H
#define RBA_SYC_OBERVATIONCOUNTER_H


/**
 * \file rba_SyC_Prv_ObservationCounter.h
 * \addtogroup rba_SyC_ObservationCounter
 * \brief Internal header of system control.
 *
 * @{
 */


#include "Std_Types.h"

#include "rba_SyC_ObservationCounter_Types.h"

#include "NvM.h"
#include "Dem.h"


/**
 * \brief Enumeration for storage state.
 *
 * Enumeration for storage state used by an internal state-machine.
 */
typedef enum
{
    RBA_SYC_OBSERVATIONCOUNTER_STORAGE_REQUEST  = 0,//!< read or write operation is requested
    RBA_SYC_OBSERVATIONCOUNTER_STORAGE_WAIT     = 1,//!< wait until the operation has finished
    RBA_SYC_OBSERVATIONCOUNTER_STORAGE_FINISHED = 2 //!< the operation is finished
} rba_SyC_ObservationCounter_StorageState_ten;


/**
 * \brief Enumeration for the state of the counter.
 *
 * Enumeration for counter state used by an internal state-machine.
 */
typedef enum {
    RBA_SYC_OBSERVATIONCOUNTER_STATE_UNKNOWN   = 0, //!< after PowerOn reset
    RBA_SYC_OBSERVATIONCOUNTER_STATE_READ      = 1, //!< read the counter from previous run
    RBA_SYC_OBSERVATIONCOUNTER_STATE_DIAGNOSIS = 2, //!< optional: trigger a diagnosis entry
    RBA_SYC_OBSERVATIONCOUNTER_STATE_WAIT      = 3, //!< wait until start-condition is fulfilled
    RBA_SYC_OBSERVATIONCOUNTER_STATE_COUNT     = 4, //!< increment the counter
    RBA_SYC_OBSERVATIONCOUNTER_STATE_STORE     = 5, //!< trigger the storage the counter
    RBA_SYC_OBSERVATIONCOUNTER_STATE_DONE      = 6, //!< counter is stored
    RBA_SYC_OBSERVATIONCOUNTER_STATE_RESET     = 7  //!< decrement the counter
} rba_SyC_ObservationCounter_State_ten;


/**
 * \brief Datatype for internal data of an observation counter instance.
 *
 * Datatype for internal data of an observation counter instance.
 */
typedef struct
{
    uint8                                       internal_value;     //!<  Current value of the counter internally
    uint8                                       value;              //!<  Value of the counter externally visible
    rba_SyC_ObservationCounter_State_ten        state;              //!<  State of counter
    boolean                                     start_condition;    //!<  Counter starts in cyclic execution when: TRUE
    boolean                                     end_condition;      //!<  Counter ends at end of shutdown when: TRUE
    rba_SyC_ObservationCounter_Error_ten        last_error;         //!<  Last occuored error of counter
    NvM_BlockIdType                             storage_id;         //!<  NvM Block Id
    rba_SyC_ObservationCounter_StorageState_ten storage_state;      //!<  NvM handling state
    uint8                                       storage_read_request_counter_u8;        //!< Count how many times a read request was placed to NvM
    uint8                                       storage_write_request_counter_u8;       //!< Count how many times a write request was placed to NvM
    Dem_EventIdType                             diagnosis_id;       //!<  DEM Id
    boolean                                     diagnosis_entry;    //!<  TRUE = if threshold reached make DEM entry
    uint8                                       diagnosis_threshold;//!<  Threshold for DEM entry
    uint8*                                      value_mp_pu8;       //!<  Pointer to measurement point of value
} rba_SyC_ObservationCounter_tst;


/**
 * \brief Datatype to initilize internal data of an observation counter instance.
 *
 * Datatype to initilize internal data of an observation counter instance.
 */
typedef struct
{
    NvM_BlockIdType                             storage_id;         //!<  NvM Block Id
    Dem_EventIdType                             diagnosis_id;       //!<  DEM Id
    boolean                                     diagnosis_entry;    //!<  TRUE = if threshold reached make DEM entry
    uint8                                       diagnosis_threshold;//!<  Threshold for DEM entry
    uint8*                                      value_mp_pu8;       //!<  Pointer to measurement point of value
} rba_SyC_ObservationCounter_init_tst;

/* service ids */
#define RBA_SYC_OBSERVATIONCOUNTER_PREINIT_SERVICE_ID           (120)
#define RBA_SYC_OBSERVATIONCOUNTER_INIT_SERVICE_ID              (120)
#define RBA_SYC_OBSERVATIONCOUNTER_MAINFUNCTION_SERVICE_ID      (121)
#define RBA_SYC_OBSERVATIONCOUNTER_NVM_SB_CBK_SERVICE_ID        (122)
#define RBA_SYC_OBSERVATIONCOUNTER_DEM_GETFDC_CBK_SERVICE_ID    (133)

#define RBA_SYC_OBSERVATIONCOUNTER_SHUTDOWN_SERVICE_ID          (124)
#define RBA_SYC_OBSERVATIONCOUNTER_START_SERVICE_ID             (125)
#define RBA_SYC_OBSERVATIONCOUNTER_GETVALUE_SERVICE_ID          (126)
#define RBA_SYC_OBSERVATIONCOUNTER_SETTHRESHOLD_SERVICE_ID      (127)
#define RBA_SYC_OBSERVATIONCOUNTER_GETLASTERROR_SERVICE_ID      (128)
#define RBA_SYC_OBSERVATIONCOUNTER_GETLASTEVENT_SERVICE_ID      (129)
#define RBA_SYC_OBSERVATIONCOUNTER_STOP_SERVICE_ID              (130)


/* Variables */
extern VAR(boolean, AUTOMATIC) rba_SyC_ObservationCounters_Prv_isInitialized_b;


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_ObservationCounter_NvM_SB_Cbk(rba_SyC_ObservationCounter_tst* const counter_cp, const uint8* const RamBlock_cpcu8, uint8 ServiceId, NvM_RequestResultType JobResult );
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_ObservationCounter_Dem_GetFdc_Cbk(const rba_SyC_ObservationCounter_tst* const counter_cpcst, sint8* const FaultDetectionCounter_cps8);
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_PreInit(     rba_SyC_ObservationCounter_tst* const counter_cp, const rba_SyC_ObservationCounter_init_tst* const initvalues_cpcst);
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_Init(        rba_SyC_ObservationCounter_tst* const counter_cp);
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_MainFunction(rba_SyC_ObservationCounter_tst* const counter_cp);
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounter_Shutdown(    rba_SyC_ObservationCounter_tst* const counter_cp);
#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/* API */
FUNC(void,                                 AUTOMATIC) rba_SyC_ObservationCounter_Start(             rba_SyC_ObservationCounter_tst* const counter_cp);
FUNC(void,                                 AUTOMATIC) rba_SyC_ObservationCounter_Stop(              rba_SyC_ObservationCounter_tst* const counter_cp);
FUNC(uint16,                               AUTOMATIC) rba_SyC_ObservationCounter_GetValue(    const rba_SyC_ObservationCounter_tst* const counter_cpc);
FUNC(void,                                 AUTOMATIC) rba_SyC_ObservationCounter_SetThreshold(      rba_SyC_ObservationCounter_tst* const counter_cp, uint8 threshold_u8);
FUNC(rba_SyC_ObservationCounter_Error_ten, AUTOMATIC) rba_SyC_ObservationCounter_GetLastError(const rba_SyC_ObservationCounter_tst* const counter_cpc);
FUNC(rba_SyC_ObservationCounter_Event_ten, AUTOMATIC) rba_SyC_ObservationCounter_GetLastEvent(const rba_SyC_ObservationCounter_tst* const counter_cpc);

/** @} */

/* RBA_SYC_OBERVATIONCOUNTER_H */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
