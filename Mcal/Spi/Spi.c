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

/*!
 * \rba_comp Spi
 * @{
*/

/*!
 ***********************************************************************************************************************
 * \file Spi.c
 * \brief Implementation of AUTOSAR SPI driver functionality.
 *
 * \par SPI Description
 * The SPI handler/driver handles the abstract parts of an AUTOSAR driver for a hardware with several SPI interfaces.
 * The driver requires HW dependent component implementing the basic hardware access functionality.
 * This allows to reuse the HW independent parts of the driver for different controllers with similar SPI hardware.
 ***********************************************************************************************************************
 */


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "Spi.h"

// code is only present if SPI is configured
#ifdef SPI_CFG_RB_SPI_IS_CONFIGURED

#include "SchM_Spi.h"

#include "Spi_Prv.h"

// AUTOSAR revision check
#if (   (SPI_AR_RELEASE_MAJOR_VERSION    != 4) \
     || (SPI_AR_RELEASE_MINOR_VERSION    != 0) \
     || (SPI_AR_RELEASE_REVISION_VERSION != 2))
#error "Wrong AUTOSAR API revision detected"
#endif


/*
 ***********************************************************************************************************************
 * Prototypes
 ***********************************************************************************************************************
*/

#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"

static boolean Spi_PrvIsDpdtSeqPnd(Spi_SequenceType idxSeq_uo);

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
static uint8 Spi_PrvGetEfcJobPrio(Spi_JobType idxJob_uo, Spi_SequenceType idxSeq_uo);
static void Spi_PrvApndSeq(Spi_HWUnitType idxHwUnit_u8, uint8 idxPrio_u8, Spi_SequenceType idxSeq_uo);
static void Spi_PrvRmvSeq(Spi_HWUnitType idxHwUnit_u8, uint8 idxPrio_u8, Spi_SequenceType idxSeq_uo);
static Spi_SequenceType Spi_PrvGetNxtSeq(Spi_HWUnitType idxHwUnit_u8);
#endif

#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"


/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
*/

#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Maintain a pointer to the SPI channel configuration.
 *
 * \var Spi_Prv_xChCfg_pcou
 *
 * This variable is initialized by Spi_Init(). It is valid as long as the SPI driver is in initialized state.
 * It is derived from the main SPI configuration structure.
 ***********************************************************************************************************************
 */
const Spi_NumberOfDataType * Spi_Prv_xChCfg_pcou;
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Maintain a pointer to the SPI job configuration.
 *
 * \var Spi_Prv_xJobCfg_pcst
 *
 * This variable is initialized by Spi_Init(). It is valid as long as the SPI driver is in initialized state.
 * It is derived from the main SPI configuration structure.
 ***********************************************************************************************************************
 */
const Spi_Prv_xJobCfg_tst * Spi_Prv_xJobCfg_pcst;
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Maintain a pointer to the SPI sequence configuration.
 *
 * \var Spi_Prv_xSeqCfg_pcst
 *
 * This variable is initialized by Spi_Init(). It is valid as long as the SPI driver is in initialized state.
 * It is derived from the main SPI configuration structure.
 ***********************************************************************************************************************
 */
const Spi_Prv_xSeqCfg_tst * Spi_Prv_xSeqCfg_pcst;
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Maintain a pointer to the SPI HW unit configuration.
 *
 * \var Spi_Prv_xHwUnitCfg_pcst
 *
 * This variable is initialized by Spi_Init(). It is valid as long as the SPI driver is in initialized state.
 * It is derived from the main SPI configuration structure.
 ***********************************************************************************************************************
 */
const Spi_Prv_xHwUnitCfg_tst * Spi_Prv_xHwUnitCfg_pcst;
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Store the sequence state.
 *
 * \var Spi_Prv_xSeqSt_ast
 *
 * This variable is initialized in Spi_Init(). It is updated by the driver functions whenever a sequence state is
 * changed. Modifications and accesses for a certain array index have to be atomic.
 * The only exception is a read of the Spi_Prv_xSeqSt_tst#xSeqRes_u8 element which is expected to be always atomic.
 *
 * The element Spi_Prv_xSeqSt_tst#xSeqRes_u8 element indicates if a sequence is in use.
 * Element values of ::SPI_SEQ_PENDING and ::SPI_SEQ_CANCEL_PENDING indicate that the sequence is in use.
 ***********************************************************************************************************************
 */
Spi_Prv_xSeqSt_tst Spi_Prv_xSeqSt_ast[SPI_ABS_MAX_SEQUENCE];
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Store the hardware unit state.
 *
 * \var Spi_Prv_xHwUnit_ast
 *
 * This variable is initialized in Spi_Init(). It is updated by other functions whenever a hardware unit state is
 * changed. Additional information is stored to allow the mapping from a HW unit to the current job and sequence.
 * Modifications and accesses for a certain array index have to be atomic.
 * The only exception is a read of the Spi_Prv_xHwUnit_tst#stHwUnit_vu8 element which is expected to be atomic.
 *
 * The element Spi_Prv_xHwUnit_tst#idxSeq_uo is used to reserve the hardware unit for a certain sequence.
 * If this element has a value that is larger than or equal to ::SPI_ABS_MAX_SEQUENCE the hardware unit is unused.
 ***********************************************************************************************************************
 */
Spi_Prv_xHwUnit_tst Spi_Prv_xHwUnit_ast[SPI_ABS_MAX_HWUNIT];
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Store the channel state.
 *
 * \var Spi_Prv_xExtBuf_ast
 *
 * This variable is initialized in Spi_Init(). It is updated by other functions whenever the channel state is changed.
 * It stores the reference to the external buffers. Modifications and accesses for a certain array index have to be
 * atomic.
 ***********************************************************************************************************************
 */
Spi_Prv_xExtBuf_tst Spi_Prv_xExtBuf_ast[SPI_ABS_MAX_CHANNEL];
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_8
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Store the job result.
 *
 * \var Spi_Prv_xJobRes_au8
 *
 * This variable is initialized in Spi_Init(). It is updated by other functions whenever the job result is changed.
 ***********************************************************************************************************************
 */
uint8 Spi_Prv_xJobRes_au8[SPI_ABS_MAX_JOB];
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_8
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_8
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Store the state of SPI initialization.
 *
 * \var Spi_Prv_stInitialized_b
 *
 * This variable is pre-initialized to ::FALSE (by allocation in cleared RAM) and set to ::TRUE in Spi_Init().
 * In other functions it is checked if this module is already initialized.
 ***********************************************************************************************************************
 */
boolean Spi_Prv_stInitialized_b;
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_8
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_8
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Store the current asynchronous mechanism.
 *
 * \var Spi_Prv_stIntrptMode_b
 *
 * This variable is pre-initialized to ::FALSE (by allocation in cleared RAM). To enable interrupt mode an application
 * has to call Spi_SetAsyncMode() with a value of ::SPI_INTERRUPT_MODE.
 ***********************************************************************************************************************
 */
boolean Spi_Prv_stIntrptMode_b;
#endif
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_8
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Reference to the start and end of a linked list of sequences.
 *
 * \var Spi_Prv_xSeqStrtAnchr_aast
 *
 * There is a forward linked list for each priority on each hardware unit. A value of SPI_ABS_MAX_SEQUENCE means that
 * the entry is invalid and there is no list for the given priority on the selected hardware unit. It is important
 * that the start anchor and the end anchor have the invalid entry while no element is in the list.
 ***********************************************************************************************************************
 */
Spi_Prv_xSeqAnchr_tst Spi_Prv_xSeqAnchr_aast[SPI_ABS_MAX_HWUNIT][SPI_CFG_NR_PRIO];
#endif
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
/*!
 ***********************************************************************************************************************
 * \brief Measurement of end notification runtime.
 ***********************************************************************************************************************
 */
Spi_Prv_xEndNotifRunTime_tst Spi_Prv_xEndNotifRunTime_ast[SPI_ABS_MAX_HWUNIT];
#endif
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
#ifdef SPI_CFG_TRACE
/*!
 ***********************************************************************************************************************
 * \brief Trace of SPI bus and sequences
 ***********************************************************************************************************************
 */
Spi_Prv_xTraceBus_tst Spi_Prv_xTraceBus_ast[SPI_ABS_MAX_HWUNIT];
Spi_Prv_xTraceSeq_tst Spi_Prv_xTraceSeq_st;
#endif
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
#ifdef SPI_CFG_MON_MAX_SEQ_LTCY
/*!
 ***********************************************************************************************************************
 * \brief Monitoring of maximum sequence latency per queue.
 ***********************************************************************************************************************
 */

Spi_Prv_xMonSeqLtcy_tst Spi_Prv_xMonSeqLtcy_aast[SPI_ABS_MAX_HWUNIT][SPI_CFG_NR_PRIO];
#endif
#define  SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


/*
 ***********************************************************************************************************************
 * Functions
 ***********************************************************************************************************************
*/

#define  SPI_START_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Initialize the SPI driver.
 *
 * Spi_Init() must be called in order to use any driver functionality. This function is not reentrant.
 *
 * \param[in]   xCfg_pcen   Pointer to the configuration to be used for initializing the SPI driver.
 ***********************************************************************************************************************
 */
void Spi_Init(const Spi_ConfigType * xCfg_pcen)
{
    Spi_SequenceType  idxSeq_uo;
    Spi_JobType       idxJob_uo;
    Spi_HWUnitType    idxHwUnit_u8;
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
    uint8             idxPrio_u8;
#endif

    // make sure that the SPI handler/driver is not already initialized
    if (Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_INIT, SPI_E_ALREADY_INITIALIZED);
#endif
        return;
    }

    // make sure that the pointer to PB variant is not a NULL pointer
    if (xCfg_pcen == NULL_PTR)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_INIT, SPI_E_RB_PARAM_IS_NULL);
#endif
        return;
    }

    // make sure that the PB variant is in range
    if (*xCfg_pcen >= Spi_Cfg_nrPbCfg_e)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_INIT, SPI_E_RB_PARAM_PB_CFG_IDX);
#endif
        return;
    }

    // initialize pointers to job, sequence and HW unit configuration
    Spi_Prv_xChCfg_pcou     = Spi_Prv_xChCfg_aacou[*xCfg_pcen];
    Spi_Prv_xJobCfg_pcst    = Spi_Prv_xJobCfg_aacst[*xCfg_pcen];
    Spi_Prv_xSeqCfg_pcst    = Spi_Prv_xSeqCfg_aacst[*xCfg_pcen];
    Spi_Prv_xHwUnitCfg_pcst = Spi_Prv_xHwUnitCfg_aacst[*xCfg_pcen];

    // there is no need to initialize Spi_Prv_xExtBuf_ast
    // -> all elements shall be initialized to NULL_PTR or 0 which is ensured by allocation to cleared RAM

    // initialize job result table
    for (idxJob_uo = 0u; idxJob_uo < SPI_ABS_MAX_JOB; idxJob_uo++)
    {
        // check if job ID is used
        // -> an unused job ID is indicated by number of channels = 0
        if (Spi_Prv_xJobCfg_pcst[idxJob_uo].nrChs_u8 != 0u)
        {
            // initialize job result
            Spi_Prv_xJobRes_au8[idxJob_uo] = (uint8)SPI_JOB_OK;
        }
    }

    // initialize sequence status table
    for (idxSeq_uo = 0u; idxSeq_uo < SPI_ABS_MAX_SEQUENCE; idxSeq_uo++)
    {
        // check if sequence ID is used
        // -> an unused sequence ID is indicated by number of jobs = 0
        if (Spi_Prv_xSeqCfg_pcst[idxSeq_uo].nrJobs_u8 != 0u)
        {
            // initialize sequence state structure
            Spi_Prv_xSeqSt_ast[idxSeq_uo].idxJobList_u8 = 0u;
            Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8    = (uint8)SPI_SEQ_OK;
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
            Spi_Prv_xSeqSt_ast[idxSeq_uo].idxNextSeq_uo = SPI_ABS_MAX_SEQUENCE;
#endif
        }
    }

    // initialize HW unit status structure
    // -> this is also done for HW units not used in the current PB variant
    // -> state of the SPI handler/driver is set to SPI_PRV_ST_UNINIT, it will be set to SPI_PRV_ST_IDLE in
    //    the HW dependent code in case the HW unit is actually used in the current PB variant
    for (idxHwUnit_u8 = 0u; idxHwUnit_u8 < SPI_ABS_MAX_HWUNIT; idxHwUnit_u8++)
    {
        Spi_Prv_xHwUnit_ast[idxHwUnit_u8].idxSeq_uo    = SPI_ABS_MAX_SEQUENCE;
        Spi_Prv_xHwUnit_ast[idxHwUnit_u8].idxJob_uo    = SPI_ABS_MAX_JOB;
        Spi_Prv_xHwUnit_ast[idxHwUnit_u8].idxChList_u8 = 0u;
        Spi_Prv_xHwUnit_ast[idxHwUnit_u8].stHwUnit_vu8 = SPI_PRV_ST_UNINIT;

#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
        // for asynchronous handler initialize the queue anchors to get empty queues
        for (idxPrio_u8 = 0u; idxPrio_u8 < SPI_CFG_NR_PRIO; idxPrio_u8++)
        {
            Spi_Prv_xSeqAnchr_aast[idxHwUnit_u8][idxPrio_u8].idxStrt_uo = SPI_ABS_MAX_SEQUENCE;
            Spi_Prv_xSeqAnchr_aast[idxHwUnit_u8][idxPrio_u8].idxEnd_uo  = SPI_ABS_MAX_SEQUENCE;
        }
#endif
    }

    // call initialization of HW dependent part of the SPI driver
    // -> if HW dependent part finished successfully switch state to initialized
    if (Spi_PrvHwDpdtInit() == E_OK)
    {
        Spi_Prv_stInitialized_b = TRUE;
    }
}
#define  SPI_STOP_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Put the SPI driver into uninitialized state.
 *
 * Before the driver is used again Spi_Init() must be called. This function is not reentrant.
 *
 * \retval  E_OK        De-initialization completed successfully.
 * \retval  E_NOT_OK    SPI driver is not initialized (only if DET is enabled).
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_DeInit(void)
{
    Std_ReturnType stRet;

    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_DE_INIT, SPI_E_UNINIT);
#endif
        stRet = E_NOT_OK;
    }
    else
    {
        // enter lock
        // -> ensure consistency between HW unit state and initialization state
        SchM_Enter_Spi_Driver();

        // check if the SPI is not busy
        if (Spi_GetStatus() != SPI_BUSY)
        {
            // un-initialize the SPI handler/driver
            Spi_Prv_stInitialized_b = FALSE;
            stRet = E_OK;
        }
        else
        {
            // not possible to un-initialize
            stRet = E_NOT_OK;
        }

        // exit lock
        SchM_Exit_Spi_Driver();
    }

    return (stRet);
}
#define  SPI_STOP_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Transmit a sequence asynchronously.
 *
 * This function appends the given sequence to the corresponding queue and starts the queue handler related to the
 * corresponding queue if it is not already running.
 * Use Spi_GetSequenceResult() to check the state of the sequence. Make sure that all channels which are used by jobs
 * of the sequence are set-up using Spi_SetupEB() before the sequence is transmitted.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param[in]   idxSeq_uo   Index of the sequence which shall be transmitted.
 *
 * \retval  E_OK        The sequence is added to the queue successfully.
 * \retval  E_NOT_OK    The sequence could not be added to the queue because the SPI driver is not initialized or the
 *                      sequence index idxSeq_uo is not valid or the sequence is already pending for transmission.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_AsyncTransmit(Spi_SequenceType idxSeq_uo)
{
    Spi_JobType       idxJob_uo;
    Spi_HWUnitType    idxHwUnit_u8;
    Spi_SeqResultType xSeqRes_en;
    uint8             idxPrio_u8;

    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_ASYNC_TRANSMIT, SPI_E_UNINIT);
#endif
        return (E_NOT_OK);
    }

    // make sure that sequence index is valid and that the sequence is configured in current PB variant
    if (   (idxSeq_uo >= SPI_ABS_MAX_SEQUENCE)
        || (Spi_Prv_xSeqCfg_pcst[idxSeq_uo].nrJobs_u8 == 0u))
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_ASYNC_TRANSMIT, SPI_E_PARAM_SEQ);
#endif
        return (E_NOT_OK);
    }

    // enter lock
    // -> ensure consistency between sequence state and queue
    SchM_Enter_Spi_Driver();

    // get current sequence state
    /* MR12 RULE 10.5 VIOLATION:
       Enum is stored internally as uint8 to save resources, cast is necessary */
    xSeqRes_en = (Spi_SeqResultType)(Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8);

    // make sure that the sequence is not pending already
    if ((xSeqRes_en == SPI_SEQ_PENDING) ||
        (xSeqRes_en == SPI_SEQ_CANCEL_PENDING))
    {
        SchM_Exit_Spi_Driver();
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_ASYNC_TRANSMIT, SPI_E_SEQ_PENDING);
#endif
        return (E_NOT_OK);
    }

    // make sure that a dependent sequence is not pending already
    // -> a dependent sequence uses jobs which are also used by the current sequence
    if (Spi_PrvIsDpdtSeqPnd(idxSeq_uo))
    {
        SchM_Exit_Spi_Driver();
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_ASYNC_TRANSMIT, SPI_E_SEQ_PENDING);
#endif
        return (E_NOT_OK);
    }

    // indicate that the sequence transfer is in progress
    Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8 = (uint8)SPI_SEQ_PENDING;

    // reset job list index
    Spi_Prv_xSeqSt_ast[idxSeq_uo].idxJobList_u8 = 0u;

    // append sequence to the queue
    // -> which queue to use depends on the 1st jobs priority and HW unit
    idxJob_uo    = Spi_Prv_xJobList_acuo[Spi_Prv_xSeqCfg_pcst[idxSeq_uo].idxJobList_u16];
    idxHwUnit_u8 = Spi_Prv_xJobCfg_pcst[idxJob_uo].idxHwUnit_u8;
    idxPrio_u8   = Spi_Prv_xJobCfg_pcst[idxJob_uo].idxPrio_u8;
    Spi_PrvApndSeq(idxHwUnit_u8, idxPrio_u8, idxSeq_uo);

#ifdef SPI_CFG_TRACE
    // mark start of sequence for sequence trace
    Spi_Prv_xTraceSeq_st.idxSeqPnd_uo = idxSeq_uo;
    Spi_Prv_xTraceSeq_st.tiSeqPnd_u32 = Mcu_Rb_GetSysTicks();
#endif

    // trigger handler if the HW unit is idle
    if (Spi_Prv_xHwUnit_ast[idxHwUnit_u8].stHwUnit_vu8 == SPI_PRV_ST_IDLE)
    {
        // set next state to check the queue
        Spi_Prv_xHwUnit_ast[idxHwUnit_u8].stHwUnit_vu8 = SPI_PRV_ST_ASYNC_CHK_QUE;

        // if async mode is interrupt, trigger the handler
        // -> if async mode is polling Spi_MainFunction_Handling() must be called by the user
        //    to process the async transmission
        if (Spi_Prv_stIntrptMode_b)
        {
            // trigger the handler to process the async transmission in interrupt mode
            Spi_PrvHwDpdtTrigHndlr(idxHwUnit_u8);
        }
    }

    // exit lock
    SchM_Exit_Spi_Driver();

    return (E_OK);
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if ((SPI_CHANNEL_BUFFERS_ALLOWED == 0u) || (SPI_CHANNEL_BUFFERS_ALLOWED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Write an internal buffer - this function is currently not implemented.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_WriteIB(Spi_ChannelType idxCh_uo, const Spi_DataType * dataBuffer_pcuo)
{
#if (SPI_DEV_ERROR_DETECT == STD_ON)
    if (!Spi_Prv_stInitialized_b)
    {
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_WRITE_IB, SPI_E_UNINIT);
        return (E_NOT_OK);
    }
    if (idxCh_uo >= SPI_ABS_MAX_CHANNEL)
    {
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_WRITE_IB, SPI_E_PARAM_CHANNEL);
        return (E_NOT_OK);
    }
#endif

#error "Spi_WriteIB() not implemented"

    return (E_NOT_OK);
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if ((SPI_CHANNEL_BUFFERS_ALLOWED == 0u) || (SPI_CHANNEL_BUFFERS_ALLOWED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Read an internal buffer - this function is currently not implemented.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_ReadIB(Spi_ChannelType idxCh_uo, Spi_DataType * dataBuffer_pcuo)
{
#if (SPI_DEV_ERROR_DETECT == STD_ON)
   if (!Spi_Prv_stInitialized_b)
   {
      (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_READ_IB, SPI_E_UNINIT);
      return (E_NOT_OK);
   }
   if (idxCh_uo >= SPI_ABS_MAX_CHANNEL)
   {
      (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_READ_IB, SPI_E_PARAM_CHANNEL);
      return (E_NOT_OK);
   }
#endif

#error "Spi_ReadIB() not implemented"

   return (E_NOT_OK);
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if ((SPI_CHANNEL_BUFFERS_ALLOWED == 1u) || (SPI_CHANNEL_BUFFERS_ALLOWED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Setup the external buffer.
 *
 * If the send buffer pointer is ::NULL_PTR a default pattern is sent.
 * If the receive buffer pointer is ::NULL_PTR the received data is ignored.
 * \e nrData_u16 must be between 1 and the configured maximum channel buffer length.
 *
 * \param[in]   idxCh_uo     This selects the channel to configure.
 * \param[in]   dataTx_pcuo  This is the pointer to a buffer containing the data to send.
 * \param[out]  dataRx_puo   This is the pointer to a buffer where the receive data is written to.
 * \param[in]   nrData_u16   This specifies the size of the send and receive buffer.
 *
 * \retval  E_OK        The external buffer is set-up successfully.
 * \retval  E_NOT_OK    The external buffer could not be set-up because the SPI driver is not initialized or the
 *                      channel index idxCh_uo is not valid or the specified size is out of range.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_SetupEB(Spi_ChannelType idxCh_uo,
                           const Spi_DataType * dataTx_pcuo,
                           Spi_DataType * dataRx_puo,
                           Spi_NumberOfDataType nrData_u16)
{
    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_SETUP_EB, SPI_E_UNINIT);
#endif
        return (E_NOT_OK);
    }

    // make sure that the given channel index is in a valid range
    if (idxCh_uo >= SPI_ABS_MAX_CHANNEL)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_SETUP_EB, SPI_E_PARAM_CHANNEL);
#endif
        return (E_NOT_OK);
    }

    // make sure that the given number of data (channel buffer length) is valid
    if ((nrData_u16 < 1u) || (nrData_u16 > Spi_Prv_xChCfg_pcou[idxCh_uo]))
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_SETUP_EB, SPI_E_PARAM_LENGTH);
#endif
        return (E_NOT_OK);
    }

    // write the external buffer information under lock to ensure the re-entrant requirement (SPI316)
    SchM_Enter_Spi_Driver();

    Spi_Prv_xExtBuf_ast[idxCh_uo].dataRx_pv  = (void *)dataRx_puo;
    Spi_Prv_xExtBuf_ast[idxCh_uo].dataTx_pcv = (const void *)dataTx_pcuo;
    Spi_Prv_xExtBuf_ast[idxCh_uo].nrData_u16 = nrData_u16;

    SchM_Exit_Spi_Driver();

    return (E_OK);
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if (((SPI_CHANNEL_BUFFERS_ALLOWED == 1u) || (SPI_CHANNEL_BUFFERS_ALLOWED == 2u)) && (SPI_CFG_AR41_BUF_TYP == STD_ON))
/*!
 ***********************************************************************************************************************
 * \brief Setup the external buffer using AR4.1 data buffer type Spi_DataBufferType.
 *
 * If the send buffer pointer is ::NULL_PTR a default pattern is sent.
 * If the receive buffer pointer is ::NULL_PTR the received data is ignored.
 * \e nrData_u16 must be between 1 and the configured maximum channel buffer length.
 *
 * This API is only present, if at least one channel is configured to use AR4.1 data buffer type.
 *
 * \param[in]   idxCh_uo     This selects the channel to configure.
 * \param[in]   dataTx_pcuo  This is the pointer to a buffer containing the data to send.
 * \param[out]  dataRx_puo   This is the pointer to a buffer where the receive data is written to.
 * \param[in]   nrData_u16   This specifies the size of the send and receive buffer.
 *
 * \retval  E_OK        The external buffer is set-up successfully.
 * \retval  E_NOT_OK    The external buffer could not be set-up because the SPI driver is not initialized or the
 *                      channel index idxCh_uo is not valid or the specified size is out of range.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_RbSetupEB(Spi_ChannelType idxCh_uo,
                             const Spi_DataBufferType * dataTx_pcuo,
                             Spi_DataBufferType * dataRx_puo,
                             Spi_NumberOfDataType nrData_u16)
{
    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_RB_SETUP_EB, SPI_E_UNINIT);
#endif
        return (E_NOT_OK);
    }

    // make sure that the given channel index is in a valid range
    if (idxCh_uo >= SPI_ABS_MAX_CHANNEL)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_RB_SETUP_EB, SPI_E_PARAM_CHANNEL);
#endif
        return (E_NOT_OK);
    }

    // make sure that the given number of data (channel buffer length) is valid
    if ((nrData_u16 < 1u) || (nrData_u16 > Spi_Prv_xChCfg_pcou[idxCh_uo]))
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_RB_SETUP_EB, SPI_E_PARAM_LENGTH);
#endif
        return (E_NOT_OK);
    }

    // write the external buffer information under lock to ensure the re-entrant requirement (SPI316)
    SchM_Enter_Spi_Driver();

    Spi_Prv_xExtBuf_ast[idxCh_uo].dataRx_pv  = (void *)dataRx_puo;
    Spi_Prv_xExtBuf_ast[idxCh_uo].dataTx_pcv = (const void *)dataTx_pcuo;
    Spi_Prv_xExtBuf_ast[idxCh_uo].nrData_u16 = nrData_u16;

    SchM_Exit_Spi_Driver();

    return (E_OK);
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Return the status of the SPI driver.
 *
 * When all supported hardware units are idle the return value is ::SPI_IDLE.
 *
 * \retval  SPI_UNINIT  The SPI driver is not initialized (only checked if DET is enabled).
 * \retval  SPI_IDLE    There is no ongoing transfer, all used HW units are idle.
 * \retval  SPI_BUSY    At least one transfer is in progress on any HW unit.
 ***********************************************************************************************************************
 */
Spi_StatusType Spi_GetStatus(void)
{
    Spi_HWUnitType    idxHwUnit_u8;

    // if the handler/driver is not initialized return SPI_UNINIT
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_GET_STATUS, SPI_E_UNINIT);
#endif
        return (SPI_UNINIT);
    }

    for (idxHwUnit_u8 = 0u; idxHwUnit_u8 < SPI_ABS_MAX_HWUNIT; idxHwUnit_u8++)
    {
        uint32 stHwUnit_u32;

        // get current HW unit state
        // -> reload of the volatile state is not necessary therefore use a local variable
        stHwUnit_u32 = Spi_Prv_xHwUnit_ast[idxHwUnit_u8].stHwUnit_vu8;

        // if the HW unit is used and not idle, return SPI_BUSY
        if ((stHwUnit_u32 != SPI_PRV_ST_UNINIT) && (stHwUnit_u32 != SPI_PRV_ST_IDLE))
        {
            return (SPI_BUSY);
        }
    }

    return (SPI_IDLE);
}
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Return the last result of a job.
 *
 * \param[in]   idxJob_uo   Index of the job for which the last result is returned.
 *
 * \retval  SPI_JOB_OK          Job transfer complete.
 * \retval  SPI_JOB_PENDING     Job transfer is pending.
 * \retval  SPI_JOB_FAILED      Job transfer has failed.
 ***********************************************************************************************************************
 */
Spi_JobResultType Spi_GetJobResult(Spi_JobType idxJob_uo)
{
    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_GET_JOB_RESULT, SPI_E_UNINIT);
#endif
        return (SPI_JOB_FAILED);
    }

    // make sure that the given job index is in a valid range
    if (idxJob_uo >= SPI_ABS_MAX_JOB)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_GET_JOB_RESULT, SPI_E_PARAM_JOB);
#endif
        return (SPI_JOB_FAILED);
    }

    /* MR12 RULE 10.5 VIOLATION:
       Enum is stored internally as uint8 to save resources, therefore cast to enum type return value is necessary */
    return (Spi_JobResultType)(Spi_Prv_xJobRes_au8[idxJob_uo]);
}
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Return the last result of a sequence.
 *
 * \param[in]   idxSeq_uo   Index of the sequence for which the last result is returned.
 *
 * \retval  SPI_SEQ_OK              Sequence transfer complete.
 * \retval  SPI_SEQ_PENDING         Sequence transfer pending.
 * \retval  SPI_SEQ_FAILED          Sequence transfer has failed.
 * \retval  SPI_SEQ_CANCELED        Sequence was canceled.
 * \retval  SPI_SEQ_CANCEL_PENDING  Cancel was requested but not yet executed.
 ***********************************************************************************************************************
 */
Spi_SeqResultType Spi_GetSequenceResult(Spi_SequenceType idxSeq_uo)
{
    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_GET_SEQUENCE_RESULT, SPI_E_UNINIT);
#endif
        return (SPI_SEQ_FAILED);
    }

    // make sure that the given sequence index is in a valid range
    if (idxSeq_uo >= SPI_ABS_MAX_SEQUENCE)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_GET_SEQUENCE_RESULT, SPI_E_PARAM_SEQ);
#endif
        return (SPI_SEQ_FAILED);
    }

    /* MR12 RULE 10.5 VIOLATION:
       Enum is stored internally as uint8 to save resources, therefore cast to enum type return value is necessary */
    return (Spi_SeqResultType)(Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8);
}
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if (SPI_VERSION_INFO_API == STD_ON)
/*!
 ***********************************************************************************************************************
 * \brief Return the SPI version.
 *
 * \param[out]  xInfo_pst   This parameter points to the version info structure that is filled in by this function.
 ***********************************************************************************************************************
 */
void Spi_GetVersionInfo(Std_VersionInfoType * xInfo_pst)
{
    // make sure that the given pointer is not a NULL pointer
    if (xInfo_pst == NULL_PTR)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_GET_VERSION_INFO, SPI_E_RB_PARAM_IS_NULL);
#endif
        return;
    }

    xInfo_pst->vendorID = SPI_VENDOR_ID;
    xInfo_pst->moduleID = SPI_MODULE_ID;
    xInfo_pst->sw_major_version = SPI_SW_MAJOR_VERSION;
    xInfo_pst->sw_minor_version = SPI_SW_MINOR_VERSION;
    xInfo_pst->sw_patch_version = SPI_SW_PATCH_VERSION;
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 0u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Transmit a sequence synchronously.
 *
 * This function will block until the complete sequence has been transmitted. If the sequence is already started an
 * error will be returned.
 * Make sure that all channels which are used by jobs of the sequence are set-up using Spi_SetupEB() before the
 * sequence is transmitted.
 *
 * This API is only present if SpiLevelDelivered is configured to level 0 or level 2.
 *
 * \param[in]   idxSeq_uo   Index of the sequence which shall be transmitted.
 *
 * \retval  E_OK        The sequence is transmitted successfully.
 * \retval  E_NOT_OK    The sequence could not be transmitted because the SPI driver is not initialized or the
 *                      sequence index idxSeq_uo is not valid or the sequence is already pending for transmission.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_SyncTransmit(Spi_SequenceType idxSeq_uo)
{
    Std_ReturnType      xRetVal_u8;
    Spi_HWUnitType      idxHwUnit_u8;
    uint32              idxJobList_u32;
    uint32              nrJobs_u32;
    Spi_SeqResultType   xSeqRes_en;

    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_SYNC_TRANSMIT, SPI_E_UNINIT);
#endif
        return (E_NOT_OK);
    }

    // make sure that the given sequence index is valid and that the sequence is configured in current PB variant
    if (   (idxSeq_uo >= SPI_ABS_MAX_SEQUENCE)
        || (Spi_Prv_xSeqCfg_pcst[idxSeq_uo].nrJobs_u8 == 0u))
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_SYNC_TRANSMIT, SPI_E_PARAM_SEQ);
#endif
        return (E_NOT_OK);
    }

#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
    // initialize HW unit index to 0 to overcome a compiler warning if end notification runtime measurement is active
    // -> the sequence end notification runtime will be stored to the HW unit used by the last job
    idxHwUnit_u8 = 0u;
#endif

    // use lock to achieve correct SPI transmissions in case async and sync transmit is used at the same time
    // -> sync transmit is typically only used during init where a long lock is not a problem
    SchM_Enter_Spi_Driver();

    // get current sequence result
    /* MR12 RULE 10.5 VIOLATION:
       Enum is stored internally as uint8 to save resources, cast is necessary */
    xSeqRes_en = (Spi_SeqResultType)(Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8);

    // make sure that the sequence is not pending already
    if ((xSeqRes_en == SPI_SEQ_PENDING) ||
        (xSeqRes_en == SPI_SEQ_CANCEL_PENDING))
    {
        SchM_Exit_Spi_Driver();
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_SYNC_TRANSMIT, SPI_E_SEQ_IN_PROCESS);
#endif
        return (E_NOT_OK);
    }

    // make sure that a dependent sequence is not pending already
    // -> a dependent sequence uses jobs which are also used by the current sequence
    if (Spi_PrvIsDpdtSeqPnd(idxSeq_uo))
    {
        SchM_Exit_Spi_Driver();
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_SYNC_TRANSMIT, SPI_E_SEQ_IN_PROCESS);
#endif
        return (E_NOT_OK);
    }

    // indicate that the sequence transfer is in progress
    Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8 = (uint8)SPI_SEQ_PENDING;
    xSeqRes_en = SPI_SEQ_OK;

#ifdef SPI_CFG_TRACE
    // mark start of sequence for sequence trace
    Spi_Prv_xTraceSeq_st.idxSeqPnd_uo = idxSeq_uo;
    Spi_Prv_xTraceSeq_st.tiSeqPnd_u32 = Mcu_Rb_GetSysTicks();
#endif

    // get number of jobs to be processed
    nrJobs_u32 = Spi_Prv_xSeqCfg_pcst[idxSeq_uo].nrJobs_u8;

    // process all jobs
    for (idxJobList_u32 = 0uL; ((idxJobList_u32 < nrJobs_u32) && (xSeqRes_en != SPI_SEQ_FAILED)); idxJobList_u32++)
    {
        Spi_Prv_xHwUnit_tst *   xHwUnit_pst;
        Spi_JobType             idxJob_uo;
        Spi_JobResultType       xJobRes_en;

        // get current job identifier for this loop execution
        idxJob_uo = Spi_Prv_xJobList_acuo[(Spi_Prv_xSeqCfg_pcst[idxSeq_uo].idxJobList_u16 + idxJobList_u32)];

        // get logical HW unit index
        idxHwUnit_u8 = Spi_Prv_xJobCfg_pcst[idxJob_uo].idxHwUnit_u8;

        // get pointer to HW unit data structure
        xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

        // check if HW unit is idle
        if (xHwUnit_pst->stHwUnit_vu8 == SPI_PRV_ST_IDLE)
        {
            const Spi_ChannelType * xChList_pcuo;
            uint32                  idxChList_u32;
            uint32                  nrChs_u32;
            Spi_DftDataType         xDftData_uo;

            xHwUnit_pst->stHwUnit_vu8 = SPI_PRV_ST_SYNC_BUSY;

            // for debug purposes store current sequence and job in HW unit status
            xHwUnit_pst->idxSeq_uo = idxSeq_uo;
            xHwUnit_pst->idxJob_uo = idxJob_uo;

#ifdef SPI_CFG_TRACE
            // mark start of job for bus trace
            Spi_Prv_xTraceBus_ast[idxHwUnit_u8].idxJobStrt_uo = idxJob_uo;
            Spi_Prv_xTraceBus_ast[idxHwUnit_u8].tiJobStrt_u32 = Mcu_Rb_GetSysTicks();
#endif

            // indicate that the job transfer is in progress
            Spi_Prv_xJobRes_au8[idxJob_uo] = (uint8)SPI_JOB_PENDING;
            xJobRes_en = SPI_JOB_OK;

            Spi_PrvHwDpdtPrepJob(idxHwUnit_u8, idxJob_uo, TRUE);

            xChList_pcuo = &Spi_Prv_xChList_acuo[Spi_Prv_xJobCfg_pcst[idxJob_uo].idxChList_u16];
            nrChs_u32    = Spi_Prv_xJobCfg_pcst[idxJob_uo].nrChs_u8;
            xDftData_uo  = Spi_Prv_xJobCfg_pcst[idxJob_uo].xDftData_uo;

            // process all channels
            for (idxChList_u32 = 0uL; ((idxChList_u32 < nrChs_u32) && (xJobRes_en != SPI_JOB_FAILED)); idxChList_u32++)
            {
                const void *            dataTx_pcv;
                void *                  dataRx_pv;
                Spi_NumberOfDataType    nrData_u16;
                Spi_ChannelType         idxCh_uo;

                idxCh_uo = xChList_pcuo[idxChList_u32];

                // read the external buffer information
                dataTx_pcv = Spi_Prv_xExtBuf_ast[idxCh_uo].dataTx_pcv;
                dataRx_pv  = Spi_Prv_xExtBuf_ast[idxCh_uo].dataRx_pv;
                nrData_u16 = Spi_Prv_xExtBuf_ast[idxCh_uo].nrData_u16;

                // buffer size must not be 0
                if (nrData_u16 < 1u)
                {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID,
                                          SPI_APIID_SYNC_TRANSMIT, SPI_E_RB_CH_BUF_SIZE);
#endif
                    xRetVal_u8 = E_NOT_OK;
                }
                else
                {
#ifdef SPI_CFG_TRACE
                    // mark start of channel for bus trace, also store number of data send by channel
                    Spi_Prv_xTraceBus_ast[idxHwUnit_u8].idxChStrt_uo = idxCh_uo;
                    Spi_Prv_xTraceBus_ast[idxHwUnit_u8].tiChStrt_u32 = Mcu_Rb_GetSysTicks();
                    Spi_Prv_xTraceBus_ast[idxHwUnit_u8].nrData_u16   = nrData_u16;
#endif
                    // start HW dependent synchronous channel transmission
                    xRetVal_u8 = Spi_PrvHwDpdtTransmitChSync(idxHwUnit_u8,
                                                             dataTx_pcv,
                                                             dataRx_pv,
                                                             nrData_u16,
                                                             xDftData_uo,
                                                             (boolean)(idxChList_u32 >= (nrChs_u32 - 1uL)));

#ifdef SPI_CFG_TRACE
                    // mark end of channel for bus trace
                    Spi_Prv_xTraceBus_ast[idxHwUnit_u8].idxChStop_uo = idxCh_uo;
                    Spi_Prv_xTraceBus_ast[idxHwUnit_u8].tiChStop_u32 = Mcu_Rb_GetSysTicks();
#endif
                }

                if (xRetVal_u8 != E_OK)
                {
                    // set job and sequence result to failed and terminate channel and job loop
                    xJobRes_en = SPI_JOB_FAILED;
                    xSeqRes_en = SPI_SEQ_FAILED;
                }
            }

            // set HW unit state to idle
            // -> necessary between jobs as jobs may be attached to different HW units
            xHwUnit_pst->stHwUnit_vu8 = SPI_PRV_ST_IDLE;

            // reset current sequence
            xHwUnit_pst->idxSeq_uo = SPI_ABS_MAX_SEQUENCE;
            xHwUnit_pst->idxJob_uo = SPI_ABS_MAX_JOB;

#ifdef SPI_CFG_TRACE
            // mark end of job for bus trace
            Spi_Prv_xTraceBus_ast[idxHwUnit_u8].idxJobStop_uo = idxJob_uo;
            Spi_Prv_xTraceBus_ast[idxHwUnit_u8].tiJobStop_u32 = Mcu_Rb_GetSysTicks();
#endif
        }
        else
        {
            // HW unit was busy
            // -> set job and sequence result to failed and terminate job loop
            xJobRes_en = SPI_JOB_FAILED;
            xSeqRes_en = SPI_SEQ_FAILED;
        }

        // job finished, set job result
        Spi_Prv_xJobRes_au8[idxJob_uo] = (uint8)xJobRes_en;

        // call end notification if present
        if (Spi_Prv_xJobCfg_pcst[idxJob_uo].xJobEndNotif_pfct != NULL_PTR)
        {
#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
            uint32 tiStartEndNotif_u32 = Mcu_Rb_GetSysTicks();
#endif

            (*Spi_Prv_xJobCfg_pcst[idxJob_uo].xJobEndNotif_pfct)();

#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
            Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].idxJob_uo         = idxJob_uo;
            Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].tiJobEndNotif_u32 = (Mcu_Rb_GetSysTicks() - tiStartEndNotif_u32);
#endif
        }
    }

    // sequence finished
    Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8 = (uint8)xSeqRes_en;

#ifdef SPI_CFG_TRACE
    // mark end of sequence for bus trace
    Spi_Prv_xTraceSeq_st.idxSeqFin_uo = idxSeq_uo;
    Spi_Prv_xTraceSeq_st.tiSeqFin_u32 = Mcu_Rb_GetSysTicks();
#endif

    // call end notification if present
    if (Spi_Prv_xSeqCfg_pcst[idxSeq_uo].xSeqEndNotif_pfct != NULL_PTR)
    {
#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
        uint32 tiStartEndNotif_u32 = Mcu_Rb_GetSysTicks();
#endif

        (*Spi_Prv_xSeqCfg_pcst[idxSeq_uo].xSeqEndNotif_pfct)();

#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
        Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].idxSeq_uo         = idxSeq_uo;
        Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].tiSeqEndNotif_u32 = (Mcu_Rb_GetSysTicks() - tiStartEndNotif_u32);
#endif
    }

    // ToDo Check if blocking time can be reduced
    SchM_Exit_Spi_Driver();

    return (E_OK);
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if (SPI_HW_STATUS_API == STD_ON)
/*!
 ***********************************************************************************************************************
 * \brief Return the hardware unit status.
 *
 * \param[in]   idxHwUnit_u8    This parameter selects the hardware unit.
 *
 * \retval  SPI_UNINIT  The SPI driver is not initialized (only checked if DET is enabled) or
 *                      the HW unit index is not valid.
 * \retval  SPI_IDLE    There is no ongoing transfer.
 * \retval  SPI_BUSY    At least one transfer is in progress.
 ***********************************************************************************************************************
 */
Spi_StatusType Spi_GetHWUnitStatus(Spi_HWUnitType idxHwUnit_u8)
{
    Spi_StatusType stHwUnit_en;

    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
        // SPI handler/driver is not initialized
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_GET_HW_UNIT_STATUS, SPI_E_UNINIT);
#endif
        stHwUnit_en = SPI_UNINIT;
    }

    // make sure that the given HW unit index is in a valid range
    else if (idxHwUnit_u8 >= SPI_ABS_MAX_HWUNIT)
    {
        // HW unit index is out of range
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_GET_HW_UNIT_STATUS, SPI_E_PARAM_UNIT);
#endif
        stHwUnit_en = SPI_UNINIT;
    }

    // normal operation
    else
    {
        // get current internal handler/driver state
        uint32 stHwUnit_u32 = Spi_Prv_xHwUnit_ast[idxHwUnit_u8].stHwUnit_vu8;

        if (stHwUnit_u32 == SPI_PRV_ST_UNINIT)
        {
            // internal handler/driver state is SPI_PRV_ST_UNINIT
            stHwUnit_en = SPI_UNINIT;
        }
        else if (stHwUnit_u32 == SPI_PRV_ST_IDLE)
        {
            // internal handler/driver state is SPI_PRV_ST_IDLE
            stHwUnit_en = SPI_IDLE;
        }
        else
        {
            // all other internal states indicate that the handler/driver is busy
            stHwUnit_en = SPI_BUSY;
        }
    }

    return (stHwUnit_en);
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if ((SPI_CANCEL_API == STD_ON) && ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u)))
/*!
 ***********************************************************************************************************************
 * \brief Cancel the requested sequence.
 *
 * If the given sequence is not pending, the API returns with no action.
 * If the given sequence is already scheduled on a HW unit the sequence result is set to ::SPI_SEQ_CANCEL_PENDING. In
 * that case the current job is completed. When the current job has finished the sequence stops.
 * In case the sequence is not jet scheduled on a HW unit, the sequence result is set to ::SPI_SEQ_CANCELED and removed
 * from the corresponding queue immediately. A configured sequence end notification is called.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param[in]   idxSeq_uo   This parameter selects the sequence to be canceled.
 ***********************************************************************************************************************
 */
void Spi_Cancel(Spi_SequenceType idxSeq_uo)
{
    Spi_HWUnitType    idxHwUnit_u8;
    Spi_JobType       idxJob_uo;
    uint32            idxJobList_u32;

    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_CANCEL, SPI_E_UNINIT);
#endif
        return;
    }

    // make sure that the given sequence index is in a valid range
    if (idxSeq_uo >= SPI_ABS_MAX_SEQUENCE)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_CANCEL, SPI_E_PARAM_SEQ);
#endif
        return;
    }

    // enter lock
    // -> change of sequence status and removal from queue must be done under lock
    SchM_Enter_Spi_Driver();

    // nothing to do if the sequence is not pending
    if (Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8 != (uint8)SPI_SEQ_PENDING)
    {
        SchM_Exit_Spi_Driver();
        return;
    }

    // get the HW unit of the next job of the sequence
    // -> this determines the queue in which the sequence is pending
    idxJobList_u32 = Spi_Prv_xSeqSt_ast[idxSeq_uo].idxJobList_u8;
    idxJob_uo      = Spi_Prv_xJobList_acuo[(Spi_Prv_xSeqCfg_pcst[idxSeq_uo].idxJobList_u16 + idxJobList_u32)];
    idxHwUnit_u8   = Spi_Prv_xJobCfg_pcst[idxJob_uo].idxHwUnit_u8;

    // set cancel pending if sequence is already scheduled on a hardware unit
    // -> in this case the current job of the sequence must be completed
    // -> with cancel pending the sequence is canceled at the next job boundary
    //    where also the end notification is called
    if (Spi_Prv_xHwUnit_ast[idxHwUnit_u8].idxSeq_uo == idxSeq_uo)
    {
        Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8 = (uint8)SPI_SEQ_CANCEL_PENDING;
        SchM_Exit_Spi_Driver();
        return;
    }

    // immediately cancel the sequence
    // -> remove from queue and set sequence result to canceled
    Spi_PrvRmvSeq(idxHwUnit_u8, Spi_PrvGetEfcJobPrio(idxJob_uo, idxSeq_uo), idxSeq_uo);
    Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8 = (uint8)SPI_SEQ_CANCELED;

    // exit lock
    // -> end notification must not be called with active lock
    SchM_Exit_Spi_Driver();

    // in case the sequence has an end notification call it now
    if (Spi_Prv_xSeqCfg_pcst[idxSeq_uo].xSeqEndNotif_pfct != NULL_PTR)
    {
#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
        uint32 tiStartEndNotif_u32 = Mcu_Rb_GetSysTicks();
#endif

        (*Spi_Prv_xSeqCfg_pcst[idxSeq_uo].xSeqEndNotif_pfct)();

#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
        Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].idxSeq_uo         = idxSeq_uo;
        Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].tiSeqEndNotif_u32 = (Mcu_Rb_GetSysTicks() - tiStartEndNotif_u32);
#endif
    }
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Set asynchronous mode.
 *
 * The driver can be set to polling mode or to interrupt mode. In polling mode Spi_MainFunction_Handling() has to be
 * called in regular intervals. The initial state of the driver is polling mode.
 * This function is not reentrant. It must only be called when no transfer is in progress.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param[in]   xMode_en    New asynchronous mode to be set.
 *
 * \retval  E_OK        The asynchronous mode is set successfully.
 * \retval  E_NOT_OK    The asynchronous mode could not be set because the SPI driver is not initialized or not
 *                      all used HW units are in state ::SPI_IDLE.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_SetAsyncMode(Spi_AsyncModeType xMode_en)
{
    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_SET_ASYNC_MODE, SPI_E_UNINIT);
#endif
        return (E_NOT_OK);
    }

    // enter lock to ensure consistency between current handler state and mode change
    SchM_Enter_Spi_Driver();

    // is the SPI handler/driver is not idle, it is not possible to change the asynchronous mode
    if (Spi_GetStatus() != SPI_IDLE)
    {
        SchM_Exit_Spi_Driver();
        return (E_NOT_OK);
    }

    // change asynchronous mode according to given parameter
    if (xMode_en == SPI_INTERRUPT_MODE)
    {
        Spi_Prv_stIntrptMode_b = TRUE;
    }
    else
    {
        Spi_Prv_stIntrptMode_b = FALSE;
    }

    SchM_Exit_Spi_Driver();

    return (E_OK);
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief SPI main function to support asynchronous polling mode.
 *
 * If interrupts are not available in the system this function should be called in fixed intervals to handle
 * the SPI communication.
 * This is not necessary in interrupt mode. This function is not reentrant.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 ***********************************************************************************************************************
 */
void Spi_MainFunction_Handling(void)
{
    Spi_HWUnitType idxHwUnit_u8;

    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_MAIN_FUNCTION_HANDLING, SPI_E_UNINIT);
#endif
        return;
    }

    // only in case async mode is polling it is necessary to check the HW unit state manually
    if (!Spi_Prv_stIntrptMode_b)
    {
        for (idxHwUnit_u8 = 0u; idxHwUnit_u8 < SPI_ABS_MAX_HWUNIT; idxHwUnit_u8++)
        {
            // get current HW unit status
            uint32 stHwUnit_u32 = Spi_Prv_xHwUnit_ast[idxHwUnit_u8].stHwUnit_vu8;

            // in case HW unit is initialized (present in current PB variant) and not idle check the HW unit state
            if ((stHwUnit_u32 != SPI_PRV_ST_UNINIT) && (stHwUnit_u32 != SPI_PRV_ST_IDLE))
            {
                Spi_PrvHwDpdtChkHwUnitSt(idxHwUnit_u8);
            }
        }
    }
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Switch asynchronous mode to interrupt mode
 *
 * This function/process is expected to be called at the earliest point where interrupts are available. It will
 * complete all ongoing SPI transmissions in asynchronous mode SPI_POLLING_MODE and then switch to SPI_INTERRUPT_MODE.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 ***********************************************************************************************************************
 */
void Spi_RbSwtToIntrpt_Proc(void)
{
    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_RB_SWT_TO_INTRPT, SPI_E_UNINIT);
#endif
        return;
    }

    // check if interrupts are not active
    if (!Spi_Prv_stIntrptMode_b)
    {
        // poll until switch was possible
        while (Spi_SetAsyncMode(SPI_INTERRUPT_MODE) == E_NOT_OK)
        {
            // poll HW unit status to complete ongoing transmissions in SPI_POLLING_MODE
            Spi_MainFunction_Handling();
        }
    }
}
#endif
#define  SPI_STOP_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Switch asynchronous mode to polling mode
 *
 * Switch the SPI driver/handler from interrupt mode to polling mode when interrupts are already disabled. This API
 * will be able to complete an ongoing transmission regardless of the current state of the SPI driver/handler.
 * Also all pending transmissions will be completed before the API returns to the caller.
 *
 * This function must be called under lock or with disabled interrupts. To ensure that no ISR of the SPI driver/handler
 * is active it must be called only at lowest CPU priority.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 ***********************************************************************************************************************
 */
void Spi_RbSwtToPolling(void)
{
    Spi_HWUnitType idxHwUnit_u8;

    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_RB_SWT_TO_POLLING, SPI_E_UNINIT);
#endif
        return;
    }

    // poll until switch to async mode was possible
    // -> this is only possible if all HW units are idle
    while (Spi_SetAsyncMode(SPI_POLLING_MODE) == E_NOT_OK)
    {
        for (idxHwUnit_u8 = 0u; idxHwUnit_u8 < SPI_ABS_MAX_HWUNIT; idxHwUnit_u8++)
        {
            // get current HW unit status
            uint32 stHwUnit_u32 = Spi_Prv_xHwUnit_ast[idxHwUnit_u8].stHwUnit_vu8;

            // in case HW unit is initialized (present in current PB variant) and not idle check the HW unit state
            if ((stHwUnit_u32 != SPI_PRV_ST_UNINIT) && (stHwUnit_u32 != SPI_PRV_ST_IDLE))
            {
                Spi_PrvHwDpdtChkHwUnitSt(idxHwUnit_u8);
            }
        }
    }
}
#endif
#define  SPI_STOP_SEC_CODE_SLOW
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \brief Transmit SPI sequence synchronously or asynchronously depending on asynchronous mode.
 *
 * This Bosch specific interface transmits a SPI sequence either synchronously using ::Spi_SyncTransmit() or
 * asynchronously using ::Spi_AsyncTransmit() depending on the asynchronous mode.
 * In case the asynchronous mode is set to ::SPI_POLLING_MODE the SPI transmission is done by ::Spi_SyncTransmit().
 * In case the asynchronous mode is set to ::SPI_INTERRUPT_MODE the SPI transmission is done by ::Spi_AsyncTransmit().
 *
 * The purpose of this interface is to provide a single interface to the user without the need to call
 * Spi_MainFunction_Handling() from time to time. The user may call this interface during initialization while
 * asynchronous mode is set to ::SPI_POLLING_MODE and also after initialization when asynchronous mode is set to
 * ::SPI_INTERRUPT_MODE. There is no need for the integrator to schedule Spi_MainFunction_Handling() from time to time
 * during initialization.
 *
 * Further this allows to put the synchronous transmission under lock which is required during shut down.
 *
 * The above description is valid in case SpiLevelDelivered is configured to level 2.
 * In case SpiLevelDelivered is configured to level 0 Spi_RbTransmit() routes directly to Spi_SyncTransmit().
 * In case SpiLevelDelivered is configured to level 1 Spi_RbTransmit() routes directly to Spi_AsyncTransmit().
 *
 * \param[in]   idxSeq_uo   Index of the sequence to be transmitted.
 *
 * \retval  E_OK        The sequence is transmitted or added to the queue successfully.
 * \retval  E_NOT_OK    The sequence could not be transmitted or added to the queue because the SPI driver is not
 *                      initialized or the sequence index idxSeq_uo is not valid or the sequence is already pending
 *                      for transmission.
 ***********************************************************************************************************************
 */
Std_ReturnType Spi_RbTransmit(Spi_SequenceType idxSeq_uo)
{
    Std_ReturnType stRet;

#if (SPI_LEVEL_DELIVERED == 0u)
    // only synchronous transmission is available
    stRet = Spi_SyncTransmit(idxSeq_uo);
#elif (SPI_LEVEL_DELIVERED == 1u)
    // only asynchronous transmission is available
    stRet = Spi_AsyncTransmit(idxSeq_uo);
#else
    // synchronous and asynchronous transmission is available

    // check if interrupt mode is set
    if (Spi_Prv_stIntrptMode_b)
    {
        // in interrupt mode use asynchronous transmission
        stRet = Spi_AsyncTransmit(idxSeq_uo);
    }
    else
    {
        // in polling mode use synchronous transmission
        // -> this is a blocking call and will return after SPI transmission is complete

        // lock is required to be able to call this API on different priority levels and different cores
        // -> this branch is typically only reached during initialization or shut down where long locks are OK
        SchM_Enter_Spi_Driver();

        // make sure that there are no asynch transmissions pending
        while (Spi_GetStatus() != SPI_IDLE)
        {
            // poll HW unit status to complete ongoing asynchronous transmissions in polling mode
            Spi_MainFunction_Handling();
        }

        // use synchronous transmission
        stRet = Spi_SyncTransmit(idxSeq_uo);

        SchM_Exit_Spi_Driver();
    }
#endif

    return (stRet);
}
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \brief Shut down the SPI queue handling.
 *
 * To be able to use SPI during shut down the queues shall be cleared as during shut down only synchronous transmissions
 * are possible (there are no SPI interrupts available).
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 ***********************************************************************************************************************
 */
void Spi_RbShDwn(void)
{
    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_RB_SH_DWN, SPI_E_UNINIT);
#endif
        return;
    }

    // check if interrupt mode is set
    if (Spi_Prv_stIntrptMode_b)
    {
        // poll until switch to polling mode was possible
        while (Spi_SetAsyncMode(SPI_POLLING_MODE) == E_NOT_OK)
        {
            // nothing to do here, switch must be possible at some time
            // -> otherwise it is fine that the SW watchdog will reset the system
        }
    }
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE
#include "Spi_Cfg_MemMap.h"
#ifdef SPI_CFG_RB_SHDWN_TRANSMIT_API
/*!
 ***********************************************************************************************************************
 * \brief Transmit function for usage during shut down. Does not use RAM and does not require interrupts.
 *
 * This function is dedicated to a single device. It is activated by the configuration parameter SpiRbShDwnTransmit
 * which may be set to true for a single device only. The function does not use RAM and does not require interrupts.

 * \param[in]   dataTx_uo   Data to be transmitted to the device for which the transmit function is dedicated to.
 *
 * \retval  Spi_DataType    Received data.
 ***********************************************************************************************************************
 */
Spi_DataType Spi_RbShDwnTransmit(Spi_DataType dataTx_uo)
{
    Spi_DataType dataRx_uo;

    SchM_Enter_Spi_Driver();

    dataRx_uo = Spi_PrvHwDpdtShDwnTransmit(dataTx_uo);

    SchM_Exit_Spi_Driver();

    return (dataRx_uo);
}
#endif
#define  SPI_STOP_SEC_CODE
#include "Spi_Cfg_MemMap.h"



/*
 ***********************************************************************************************************************
 * Local functions
 ***********************************************************************************************************************
*/

#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Handler for asynchronous transmission.
 *
 * The handler takes care of the state machine processing each asynchronous transmission.
 *
 * In asynchronous polling mode this internal function is called by the Spi_MainFunction_Handling() API.
 * In asynchronous interrupt mode this internal function is mapped to the various HW interrupts.
 *
 * This internal function is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param[in]   idxHwUnit_u8    Index of the HW unit for which the handler shall be processed.
 ***********************************************************************************************************************
 */
void Spi_PrvHndlr(Spi_HWUnitType idxHwUnit_u8)
{
    void (*xJobEndNotif_pfct)(void) = NULL_PTR;
    void (*xSeqEndNotif_pfct)(void) = NULL_PTR;

#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
    Spi_SequenceType      idxEndNotifSeq_uo = 0u;
    Spi_JobType           idxEndNotifJob_uo = 0u;
#endif

    Spi_Prv_xHwUnit_tst * xHwUnit_pst;
    Spi_SequenceType      idxSeq_uo;
    Spi_JobType           idxJob_uo;
    boolean               stDirectTran_b;

    // make sure that the SPI handler/driver is initialized
    if (!Spi_Prv_stInitialized_b)
    {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_PRV_HNDLR, SPI_E_UNINIT);
#endif
        return;
    }

    // get pointer to HW unit data structure
    xHwUnit_pst = &Spi_Prv_xHwUnit_ast[idxHwUnit_u8];

    // acknowledge interrupts
    Spi_PrvHwDpdtAckIntrpts(idxHwUnit_u8);

    // get current job and sequence indices
    idxSeq_uo = xHwUnit_pst->idxSeq_uo;
    idxJob_uo = xHwUnit_pst->idxJob_uo;

    // loop for state machine
    // -> exit by setting stDirectTran_b = FALSE
    do
    {
        // reset direct transition condition
        stDirectTran_b = FALSE;

        switch (xHwUnit_pst->stHwUnit_vu8)
        {
            // ---------------------------------------------------------------------------------------------------------
            case SPI_PRV_ST_UNINIT:
            {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
                // report DET error as the SPI queue handler shall never be called when in state uninit
                (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_PRV_HNDLR, SPI_E_RB_HNDLR_ST_UNINIT);
#endif
                break;
            }

            // ---------------------------------------------------------------------------------------------------------
            case SPI_PRV_ST_IDLE:
            {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
                // report DET error as the SPI queue handler shall never be called when in state idle
                (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_PRV_HNDLR, SPI_E_RB_HNDLR_ST_IDLE);
#endif
                break;
            }

            // ---------------------------------------------------------------------------------------------------------
            case SPI_PRV_ST_SYNC_BUSY:
            {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
                // report DET error as the SPI queue handler shall never be called when in state busy sync
                (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_PRV_HNDLR, SPI_E_RB_HNDLR_ST_SYNC_BUSY);
#endif
                break;
            }

            // ---------------------------------------------------------------------------------------------------------
            case SPI_PRV_ST_ASYNC_CHK_QUE:
            {
                // enter lock
                // -> consistency between queue check and handler state SPI_PRV_ST_IDLE is crucial
                SchM_Enter_Spi_Driver();

                // get next sequence to be processed
                idxSeq_uo = Spi_PrvGetNxtSeq(idxHwUnit_u8);

                // check if a sequence was found in the queues
                if (idxSeq_uo < SPI_ABS_MAX_SEQUENCE)
                {
                    // yes, a sequence was found
                    // -> set next state to start the transmission with direct transition
                    xHwUnit_pst->stHwUnit_vu8 = SPI_PRV_ST_ASYNC_STRT_JOB;
                    stDirectTran_b = TRUE;
                }
                else
                {
                    // no, there are no entries in the queues
                    // -> set state of handler to idle which will stop the interrupt chain of the SPI handler
                    // -> state transition to SPI_PRV_ST_IDLE must be done under lock to ensure consistency
                    //    between handler operation and start of the handler
                    xHwUnit_pst->stHwUnit_vu8 = SPI_PRV_ST_IDLE;
                }

                // schedule the sequence on the hardware unit (or set it to SPI_ABS_MAX_SEQUENCE if queues are empty)
                xHwUnit_pst->idxSeq_uo = idxSeq_uo;

                // exit lock
                SchM_Exit_Spi_Driver();

                break;
            }

            // ---------------------------------------------------------------------------------------------------------
            case SPI_PRV_ST_ASYNC_STRT_JOB:
            {
                uint32  idxJobList_u32;

                // get job to be started
                idxJobList_u32 = Spi_Prv_xSeqSt_ast[idxSeq_uo].idxJobList_u8;
                idxJob_uo      = Spi_Prv_xJobList_acuo[(Spi_Prv_xSeqCfg_pcst[idxSeq_uo].idxJobList_u16 +
                                                        idxJobList_u32)];

                // set job result to pending
                Spi_Prv_xJobRes_au8[idxJob_uo] = (uint8)SPI_JOB_PENDING;

                // set current job in HW unit status
                xHwUnit_pst->idxJob_uo = idxJob_uo;

#ifdef SPI_CFG_TRACE
                // mark start of job for bus trace
                Spi_Prv_xTraceBus_ast[idxHwUnit_u8].idxJobStrt_uo = idxJob_uo;
                Spi_Prv_xTraceBus_ast[idxHwUnit_u8].tiJobStrt_u32 = Mcu_Rb_GetSysTicks();
#endif

                // reset channel list index
                xHwUnit_pst->idxChList_u8 = 0u;

                // prepare HW dependent job parameters
                Spi_PrvHwDpdtPrepJob(idxHwUnit_u8, idxJob_uo, FALSE);

                // set next state to start the 1st channel of the job with direct transition
                xHwUnit_pst->stHwUnit_vu8 = SPI_PRV_ST_ASYNC_STRT_CH;
                stDirectTran_b = TRUE;

                break;
            }

            // ---------------------------------------------------------------------------------------------------------
            case SPI_PRV_ST_ASYNC_STRT_CH:
            {
                uint32                  nrChs_u32;
                uint32                  idxChList_u32;
                Spi_DftDataType         xDftData_uo;
                const void *            dataTx_pcv;
                void *                  dataRx_pv;
                Spi_NumberOfDataType    nrData_u16;
                Spi_ChannelType         idxCh_uo;

                nrChs_u32     = Spi_Prv_xJobCfg_pcst[idxJob_uo].nrChs_u8;
                xDftData_uo   = Spi_Prv_xJobCfg_pcst[idxJob_uo].xDftData_uo;
                idxChList_u32 = xHwUnit_pst->idxChList_u8;

                // process next channel of current job
                idxCh_uo = Spi_Prv_xChList_acuo[(Spi_Prv_xJobCfg_pcst[idxJob_uo].idxChList_u16 + idxChList_u32)];

                // read the external buffer information for the channel
                dataTx_pcv = Spi_Prv_xExtBuf_ast[idxCh_uo].dataTx_pcv;
                dataRx_pv  = Spi_Prv_xExtBuf_ast[idxCh_uo].dataRx_pv;
                nrData_u16 = Spi_Prv_xExtBuf_ast[idxCh_uo].nrData_u16;

                // buffer size must be larger than zero
                if (nrData_u16 < 1u)
                {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_PRV_HNDLR, SPI_E_RB_CH_BUF_SIZE);
#endif

                    // mark job as failed
                    Spi_Prv_xJobRes_au8[idxJob_uo] = (uint8)SPI_JOB_FAILED;

                    // set next state to finish job with direct transition
                    xHwUnit_pst->stHwUnit_vu8 = SPI_PRV_ST_ASYNC_FIN_JOB_SEQ;
                    stDirectTran_b = TRUE;
                }
                else
                {
#ifdef SPI_CFG_TRACE
                    // mark start of channel for bus trace, also store number of data send by channel
                    Spi_Prv_xTraceBus_ast[idxHwUnit_u8].idxChStrt_uo = idxCh_uo;
                    Spi_Prv_xTraceBus_ast[idxHwUnit_u8].tiChStrt_u32 = Mcu_Rb_GetSysTicks();
                    Spi_Prv_xTraceBus_ast[idxHwUnit_u8].nrData_u16   = nrData_u16;
#endif

                    // set last channel flag
                    // -> used to determine if there are more channels to transmit or if the job has finished
                    xHwUnit_pst->stLstCh_b = (boolean)(idxChList_u32 >= (nrChs_u32 - 1uL));

                    // store back updated channel list index
                    xHwUnit_pst->idxChList_u8 = (uint8)(idxChList_u32 + 1uL);

                    // set next state to finish the channel
                    // -> use sequence point to ensure that all previous variables are written at this point
                    // -> use sync write to ensure that the state (and all other variables) are written
                    //    before the interrupt is triggered below
                    RBA_BSWSRV_SET_SEQUENCE_POINT();
                    rba_BswSrv_SyncWrite8(&(xHwUnit_pst->stHwUnit_vu8), SPI_PRV_ST_ASYNC_FIN_CH);

                    // transmit channel in asynchronous mode
                    // -> this is HW dependent
                    // -> as a conclusion of the transmission an interrupt will be triggered
                    // -> writes to all global variables must be done before this call
                    // -> in case CS emulation is used the next state of stHwUnit_vu8 may be changed to
                    //    SPI_PRV_ST_ASYNC_PROC_CS_EMU within the HW dependent function
                    // ToDo Improve interface to HW dependent layer to have state changes only in the state machine
                    Spi_PrvHwDpdtTransmitChAsync(idxHwUnit_u8,
                                                 dataTx_pcv,
                                                 dataRx_pv,
                                                 nrData_u16,
                                                 xDftData_uo);

                    // next state will be reached via interrupt
                }

                break;
            }

            // ---------------------------------------------------------------------------------------------------------
            case SPI_PRV_ST_ASYNC_FIN_CH:
            {
#ifdef SPI_CFG_ENA_CS_EMULN
                if (xHwUnit_pst->stCsEmuln_b)
                {
                    // take care of CS in case CS emulation is used
                    Spi_PrvHwDpdtCsEmulnEndCh(idxHwUnit_u8);
                }
#endif

#ifdef SPI_CFG_TRACE
                // mark end of channel for bus trace
                Spi_Prv_xTraceBus_ast[idxHwUnit_u8].idxChStop_uo = Spi_Prv_xTraceBus_ast[idxHwUnit_u8].idxChStrt_uo;
                Spi_Prv_xTraceBus_ast[idxHwUnit_u8].tiChStop_u32 = Mcu_Rb_GetSysTicks();
#endif

                // check if this is the last channel of the job
                if (xHwUnit_pst->stLstCh_b)
                {
                    // yes, it is the last transfer
                    // -> set state to finish the job (and sequence if there are no more jobs)
                    xHwUnit_pst->stHwUnit_vu8 = SPI_PRV_ST_ASYNC_FIN_JOB_SEQ;
                }
                else
                {
                    // no, there are more channels to come
                    // -> set state to continue with next channel
                    xHwUnit_pst->stHwUnit_vu8 = SPI_PRV_ST_ASYNC_STRT_CH;
                }

                // use direct transition in any case
                stDirectTran_b = TRUE;

                break;
            }

            // ---------------------------------------------------------------------------------------------------------
            case SPI_PRV_ST_ASYNC_FIN_JOB_SEQ:
            {
                Spi_HWUnitType      idxNewHwUnit_u8;
                Spi_SeqResultType   xSeqRes_en;
                uint8               idxPrio_u8;
                uint8               stHwUnitNxt_u8;

#ifdef SPI_CFG_MON_MAX_SEQ_LTCY
                uint32              tiLtcy_u32;
                uint32              tiEntry_u32;
#endif

                // initialize new HW unit index to current HW unit index
                idxNewHwUnit_u8 = idxHwUnit_u8;

                // initialize next HW unit state to check the queues
                stHwUnitNxt_u8 = SPI_PRV_ST_ASYNC_CHK_QUE;

#ifdef SPI_CFG_MON_MAX_SEQ_LTCY
                // get entry timestamp of current sequence
                // -> done before everything else because a re-scheduling of the sequence will capture a new timestamp
                tiEntry_u32 = Spi_Prv_xSeqSt_ast[idxSeq_uo].tiEntry_u32;
#endif

#ifdef SPI_CFG_TRACE
                // mark end of job for bus trace
                Spi_Prv_xTraceBus_ast[idxHwUnit_u8].idxJobStop_uo = idxJob_uo;
                Spi_Prv_xTraceBus_ast[idxHwUnit_u8].tiJobStop_u32 = Mcu_Rb_GetSysTicks();
#endif

                // job is complete
                // -> mark accordingly in HW unit structure and get job end notification
                xHwUnit_pst->idxJob_uo = SPI_ABS_MAX_JOB;
                xJobEndNotif_pfct = Spi_Prv_xJobCfg_pcst[idxJob_uo].xJobEndNotif_pfct;

#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
                // store job and sequence index for end notification measurement
                idxEndNotifJob_uo = idxJob_uo;
                idxEndNotifSeq_uo = idxSeq_uo;
#endif
                // get priority used for current job and sequence
                idxPrio_u8 = Spi_PrvGetEfcJobPrio(idxJob_uo, idxSeq_uo);

                // enter lock to ensure consistent sequence result and queue management
                SchM_Enter_Spi_Driver();

                // get current sequence result
                /* MR12 RULE 10.5 VIOLATION:
                   Enum is stored internally as uint8 to save resources, cast is necessary */
                xSeqRes_en = (Spi_SeqResultType)(Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8);

                // check if HW errors occurred or if job failed before
                if (   (Spi_PrvHwDpdtChkAsyncErr(idxHwUnit_u8) != E_OK)
                    || (Spi_Prv_xJobRes_au8[idxJob_uo] == (uint8)SPI_JOB_FAILED))
                {
                    // an error occurred -> job failed
                    Spi_Prv_xJobRes_au8[idxJob_uo] = (uint8)SPI_JOB_FAILED;

                    // stop sequence on job error
                    xSeqRes_en = SPI_SEQ_FAILED;
                    xSeqEndNotif_pfct = Spi_Prv_xSeqCfg_pcst[idxSeq_uo].xSeqEndNotif_pfct;
                    Spi_PrvRmvSeq(idxHwUnit_u8, idxPrio_u8, idxSeq_uo);
                }
                else
                {
                    uint32  idxJobList_u32;

                    // job finished successfully -> set job result accordingly
                    Spi_Prv_xJobRes_au8[idxJob_uo] = (uint8)SPI_JOB_OK;

                    // calculate next job index
                    idxJobList_u32 = Spi_Prv_xSeqSt_ast[idxSeq_uo].idxJobList_u8;
                    idxJobList_u32++;
                    Spi_Prv_xSeqSt_ast[idxSeq_uo].idxJobList_u8 = (uint8)idxJobList_u32;

                    // check if there are more jobs to come for the current sequence
                    if (idxJobList_u32 >= Spi_Prv_xSeqCfg_pcst[idxSeq_uo].nrJobs_u8)
                    {
                        // no more jobs in current sequence -> sequence finished
                        xSeqRes_en = SPI_SEQ_OK;
                        xSeqEndNotif_pfct = Spi_Prv_xSeqCfg_pcst[idxSeq_uo].xSeqEndNotif_pfct;
                        Spi_PrvRmvSeq(idxHwUnit_u8, idxPrio_u8, idxSeq_uo);
                    }
#if (SPI_CANCEL_API == STD_ON)
                    else if (xSeqRes_en == SPI_SEQ_CANCEL_PENDING)
                    {
                        // more jobs, but sequence is being canceled
                        xSeqRes_en = SPI_SEQ_CANCELED;
                        xSeqEndNotif_pfct = Spi_Prv_xSeqCfg_pcst[idxSeq_uo].xSeqEndNotif_pfct;
                        Spi_PrvRmvSeq(idxHwUnit_u8, idxPrio_u8, idxSeq_uo);
                    }
#endif
                    else
                    {
                        Spi_JobType idxNewJob_uo;
                        uint8       idxNewPrio_u8;

                        // more jobs available
                        // -> calculate new job parameters
                        // -> note that Spi_PrvGetEfcJobPrio() already considers non-interruptible sequences
                        idxNewJob_uo    = Spi_Prv_xJobList_acuo[(Spi_Prv_xSeqCfg_pcst[idxSeq_uo].idxJobList_u16 +
                                                                 idxJobList_u32)];
                        idxNewHwUnit_u8 = Spi_Prv_xJobCfg_pcst[idxNewJob_uo].idxHwUnit_u8;
                        idxNewPrio_u8   = Spi_PrvGetEfcJobPrio(idxNewJob_uo, idxSeq_uo);

                        // check if HW unit or priority has changed
                        if ((idxNewHwUnit_u8 != idxHwUnit_u8) || (idxNewPrio_u8 != idxPrio_u8))
                        {
                            // move sequence to different queue
                            Spi_PrvRmvSeq(idxHwUnit_u8, idxPrio_u8, idxSeq_uo);
                            Spi_PrvApndSeq(idxNewHwUnit_u8, idxNewPrio_u8, idxSeq_uo);

                            // a sequence which is moved to a different queue is always interruptible
                            // -> set next state to check the queues
                            stHwUnitNxt_u8 = SPI_PRV_ST_ASYNC_CHK_QUE;
                        }
                        else
                        {
#if (SPI_INTERRUPTIBLE_SEQ_ALLOWED == STD_ON)
                            // check if the sequence is not interruptible
                            if (!(Spi_Prv_xSeqCfg_pcst[idxSeq_uo].stIntrptSeq_b))
#endif
                            {
                                // sequence is not interruptible
                                // -> set next state to process the next job without checking the queue first
                                stHwUnitNxt_u8 = SPI_PRV_ST_ASYNC_STRT_JOB;
                            }
                        }
                    }
                }

                // update sequence result
                Spi_Prv_xSeqSt_ast[idxSeq_uo].xSeqRes_u8 = (uint8)xSeqRes_en;

                // sequence result and queues are updated
                // -> time to exit lock
                SchM_Exit_Spi_Driver();

#ifdef SPI_CFG_MON_MAX_SEQ_LTCY
                // calculate latency for current sequence
                tiLtcy_u32 = Mcu_Rb_GetSysTicks() - tiEntry_u32;

                // find maximum latency
                if (Spi_Prv_xMonSeqLtcy_aast[idxHwUnit_u8][idxPrio_u8].tiMaxLtcy_u32 < tiLtcy_u32)
                {
                    // store new maximum latency along with the sequence index causing it
                    Spi_Prv_xMonSeqLtcy_aast[idxHwUnit_u8][idxPrio_u8].tiMaxLtcy_u32 = tiLtcy_u32;
                    Spi_Prv_xMonSeqLtcy_aast[idxHwUnit_u8][idxPrio_u8].idxSeq_uo     = idxSeq_uo;

                    // calculate new maximum latency in microseconds
                    Spi_Prv_xMonSeqLtcy_aast[idxHwUnit_u8][idxPrio_u8].tiMaxLtcyUs_u16
                        = (uint16)MCU_RB_TICKS_TO_US(tiLtcy_u32);
                }
#endif

#ifdef SPI_CFG_TRACE
                // mark end of sequence for bus trace, if sequence is no longer pending
                if (xSeqRes_en != SPI_SEQ_PENDING)
                {
                    Spi_Prv_xTraceSeq_st.idxSeqFin_uo = idxSeq_uo;
                    Spi_Prv_xTraceSeq_st.tiSeqFin_u32 = Mcu_Rb_GetSysTicks();
                }
#endif

#if (SPI_CFG_ENA_ERLY_NOTIF == STD_ON)
                // early notification is enabled

                // call end notifications if configured
                if (xJobEndNotif_pfct != NULL_PTR)
                {
#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
                    uint32 tiStartEndNotif_u32 = Mcu_Rb_GetSysTicks();
#endif
                    (*xJobEndNotif_pfct)();

#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
                    Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].idxJob_uo         = idxJob_uo;
                    Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].tiJobEndNotif_u32 = (Mcu_Rb_GetSysTicks() -
                                                                                    tiStartEndNotif_u32);
#endif
                }

                if (xSeqEndNotif_pfct != NULL_PTR)
                {
#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
                    uint32 tiStartEndNotif_u32 = Mcu_Rb_GetSysTicks();
#endif
                    (*xSeqEndNotif_pfct)();

#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
                    Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].idxSeq_uo         = idxSeq_uo;
                    Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].tiSeqEndNotif_u32 = (Mcu_Rb_GetSysTicks() -
                                                                                    tiStartEndNotif_u32);
#endif
                }
#endif

                // in case sequence was moved to a new HW unit trigger the handler of the new HW unit if necessary
                if (idxNewHwUnit_u8 != idxHwUnit_u8)
                {
                    // enter lock
                    // -> needed to ensure that the handler of the new HW unit is really idle
                    SchM_Enter_Spi_Driver();

                    // check if the new HW unit is idle
                    if (Spi_Prv_xHwUnit_ast[idxNewHwUnit_u8].stHwUnit_vu8 == SPI_PRV_ST_IDLE)
                    {
                        // set next state to check the queue
                        Spi_Prv_xHwUnit_ast[idxNewHwUnit_u8].stHwUnit_vu8 = SPI_PRV_ST_ASYNC_CHK_QUE;

                        // if async mode is interrupt, trigger the handler
                        // -> if async mode is polling Spi_MainFunction_Handling() must be called by the user
                        //    to process the async transmission
                        if (Spi_Prv_stIntrptMode_b)
                        {
                            // trigger the handler to process the async transmission in interrupt mode
                            Spi_PrvHwDpdtTrigHndlr(idxNewHwUnit_u8);
                        }
                    }

                    // exit lock
                    SchM_Exit_Spi_Driver();
                }

                // set next HW unit state with direct transition
                xHwUnit_pst->stHwUnit_vu8 = stHwUnitNxt_u8;
                stDirectTran_b = TRUE;

                break;
            }

#ifdef SPI_CFG_ENA_CS_EMULN
            // ---------------------------------------------------------------------------------------------------------
            case SPI_PRV_ST_ASYNC_PROC_CS_EMU:
            {
                // emulate CS and send the next SPI word
                // -> for efficiency the complete code is HW dependent
                // -> this state is only reached in case of single transfer mode and if the channel has > 1 SPI words
                // -> the HW dependent code will change the state stHwUnit_vu8 to SPI_PRV_ST_ASYNC_FIN_CH before
                //    the last SPI word is sent
                // ToDo Improve interface to HW dependent layer to have state changes only in the state machine
                Spi_PrvHwDpdtCsEmulnProcCh(idxHwUnit_u8);

                break;
            }
#endif

            // ---------------------------------------------------------------------------------------------------------
            default:
            {
#if (SPI_DEV_ERROR_DETECT == STD_ON)
                // report DET error as the default state is not a valid state for the SPI queue handler
                (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_PRV_HNDLR, SPI_E_RB_HNDLR_ST_INVALID);
#endif
                break;
            }
        }
    }
    while (stDirectTran_b != FALSE);

#if (SPI_CFG_ENA_ERLY_NOTIF == STD_OFF)
    // early end notification is disabled
    // -> end notification is done according to AUTOSAR after the next job is scheduled

    // call end notifications if present
    if (xJobEndNotif_pfct != NULL_PTR)
    {
#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
        uint32 tiStartEndNotif_u32 = Mcu_Rb_GetSysTicks();
#endif

        (*xJobEndNotif_pfct)();

#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
        Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].idxJob_uo         = idxEndNotifJob_uo;
        Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].tiJobEndNotif_u32 = (Mcu_Rb_GetSysTicks() - tiStartEndNotif_u32);
#endif
    }
    if (xSeqEndNotif_pfct != NULL_PTR)
    {
#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
        uint32 tiStartEndNotif_u32 = Mcu_Rb_GetSysTicks();
#endif

        (*xSeqEndNotif_pfct)();

#ifdef SPI_CFG_MEASURE_END_NOTIF_RUNTIME
        Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].idxSeq_uo         = idxEndNotifSeq_uo;
        Spi_Prv_xEndNotifRunTime_ast[idxHwUnit_u8].tiSeqEndNotif_u32 = (Mcu_Rb_GetSysTicks() - tiStartEndNotif_u32);
#endif
    }
#endif

}
#endif
#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"


#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Check if one of the dependencies of the specified sequence is in use.
 *
 * The sequence depend on jobs, HW units and channels. If one of those components is used by another sequence
 * that is currently in state ::SPI_SEQ_PENDING or ::SPI_SEQ_CANCEL_PENDING this function returns ::TRUE.
 *
 * This function must be called within a SchM_Enter_Spi_Driver() / SchM_Exit_Spi_Driver() section.
 *
 * \param[in]   idxSeq_uo   This selects the sequence to check.
 *
 * \retval  FALSE   No dependent sequence is pending.
 * \retval  TRUE    A dependent sequence is pending.
 ***********************************************************************************************************************
 */
static boolean Spi_PrvIsDpdtSeqPnd(Spi_SequenceType idxSeq_uo)
{
    Spi_SequenceType  idxTestSeq_uo;
    uint32            idxSeqList_u32;
    Spi_SeqResultType xSeqRes_en;

    if (Spi_Prv_xSeqCfg_pcst[idxSeq_uo].idxDpdtSeqList_u16 != 0u)
    {
        idxSeqList_u32 = Spi_Prv_xSeqCfg_pcst[idxSeq_uo].idxDpdtSeqList_u16;

        while (Spi_Prv_xDpdtSeqList_acuo[idxSeqList_u32] < SPI_ABS_MAX_SEQUENCE)
        {
            idxTestSeq_uo = Spi_Prv_xDpdtSeqList_acuo[idxSeqList_u32];

            /* MR12 RULE 10.5 VIOLATION:
               Enum is stored internally as uint8 to save resources, cast is necessary */
            xSeqRes_en = (Spi_SeqResultType)(Spi_Prv_xSeqSt_ast[idxTestSeq_uo].xSeqRes_u8);

            if ((xSeqRes_en == SPI_SEQ_PENDING) ||
                (xSeqRes_en == SPI_SEQ_CANCEL_PENDING))
            {
                return (TRUE);
            }

            idxSeqList_u32++;
        }
    }

    return (FALSE);
}
#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Return the effective job priority.
 *
 * The effective job priority is the priority of the current job in case of interruptible sequences or
 * the priority of the 1st job in case of non-interruptible sequences.
 *
 * This function must be called within a SchM_Enter_Spi_Driver() / SchM_Exit_Spi_Driver() section.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param[in]   idxJob_uo   Current job for which the prio shall be determined.
 * \param[in]   idxSeq_uo   Sequence where the current job is used.
 *
 * \retval uint8    Effective priority for the current job of the specified sequence.
 ***********************************************************************************************************************
 */
static uint8 Spi_PrvGetEfcJobPrio(Spi_JobType idxJob_uo, Spi_SequenceType idxSeq_uo)
{
    uint8   idxPrio_u8;

#if (SPI_INTERRUPTIBLE_SEQ_ALLOWED == STD_ON)
    if (!(Spi_Prv_xSeqCfg_pcst[idxSeq_uo].stIntrptSeq_b))
#endif
    {
        // non-interruptible sequence
        // -> effective job priority is the priority of the 1st job of the sequence
        idxJob_uo = Spi_Prv_xJobList_acuo[Spi_Prv_xSeqCfg_pcst[idxSeq_uo].idxJobList_u16];
    }

    // get job priority
    idxPrio_u8 = Spi_Prv_xJobCfg_pcst[idxJob_uo].idxPrio_u8;

    return (idxPrio_u8);
}
#endif
#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Append a sequence to the hardware/priority queue.
 *
 * This function must be called within a SchM_Enter_Spi_Driver() / SchM_Exit_Spi_Driver() section to ensure
 * consistency of the queue parameters (start/end anchor, linked list).
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param[in]   idxHwUnit_u8    Selected hardware unit queue.
 * \param[in]   idxPrio_u8      Selected priority queue.
 * \param[in]   idxSeq_uo       Sequence that should be appended to the queue.
 ***********************************************************************************************************************
 */
static void Spi_PrvApndSeq(Spi_HWUnitType   idxHwUnit_u8,
                           uint8            idxPrio_u8,
                           Spi_SequenceType idxSeq_uo)
{
    Spi_SequenceType    idxLstSeq_uo;

#ifdef SPI_CFG_MON_MAX_SEQ_LTCY
    // store timestamp of entry of sequence into queue to be able to measure the latency
    // -> in case a sequence is re-scheduled because of HW unit or priority change the latency calculation will
    //    be re-started with the entry into the new queue
    Spi_Prv_xSeqSt_ast[idxSeq_uo].tiEntry_u32 = Mcu_Rb_GetSysTicks();
#endif

    if (Spi_Prv_xSeqAnchr_aast[idxHwUnit_u8][idxPrio_u8].idxEnd_uo >= SPI_ABS_MAX_SEQUENCE)
    {
        // in case the end anchor is not set, the queue is empty
        // -> set new sequence in start anchor
        Spi_Prv_xSeqAnchr_aast[idxHwUnit_u8][idxPrio_u8].idxStrt_uo = idxSeq_uo;
    }
    else
    {
        // get last sequence in queue which is stored in the end anchor
        idxLstSeq_uo = Spi_Prv_xSeqAnchr_aast[idxHwUnit_u8][idxPrio_u8].idxEnd_uo;
        // set link new sequence to the last sequence
        Spi_Prv_xSeqSt_ast[idxLstSeq_uo].idxNextSeq_uo = idxSeq_uo;
    }

    // update end anchor to the newly appended sequence
    Spi_Prv_xSeqAnchr_aast[idxHwUnit_u8][idxPrio_u8].idxEnd_uo = idxSeq_uo;
}
#endif
#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Get the next sequence from the queues while checking highest priority first.
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param[in]   idxHwUnit_u8    Index of the hardware unit for which the queues shall be checked.
 *
 * \return      Returns the sequence index of the next sequence to be processed.
 *              In case no sequence is pending SPI_ABS_MAX_SEQUENCE is returned.
 ***********************************************************************************************************************
*/
static Spi_SequenceType Spi_PrvGetNxtSeq(Spi_HWUnitType idxHwUnit_u8)
{
    Spi_SequenceType  idxSeq_uo;
    uint32            idxPrio_qu32;

    // find next sequence in queue, start with the highest priority
    idxPrio_qu32 = (SPI_CFG_NR_PRIO - 1uL);
    do
    {
        idxSeq_uo = Spi_Prv_xSeqAnchr_aast[idxHwUnit_u8][idxPrio_qu32].idxStrt_uo;

        // decrement priority
        // -> in the last loop this produces an underflow
        // -> the result is a large unsigned integer >> SPI_CFG_NR_PRIO
        idxPrio_qu32--;

    } while ((idxSeq_uo >= SPI_ABS_MAX_SEQUENCE) && (idxPrio_qu32 < SPI_CFG_NR_PRIO));

    return(idxSeq_uo);
}
#endif
#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"



#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"
#if ((SPI_LEVEL_DELIVERED == 1u) || (SPI_LEVEL_DELIVERED == 2u))
/*!
 ***********************************************************************************************************************
 * \rba_internal
 * \brief Remove a sequence from the hardware/priority queue.
 *
 * If the sequence is currently attached to the hardware unit, it is remove from this hardware unit as well.
 *
 * This function must be called within a SchM_Enter_Spi_Driver() / SchM_Exit_Spi_Driver() section to ensure
 * consistency of the queue parameters (start/end anchor, linked list).
 *
 * This API is only present if SpiLevelDelivered is configured to level 1 or level 2.
 *
 * \param[in]   idxHwUnit_u8    Selected hardware unit queue.
 * \param[in]   idxPrio_u8      Selected priority queue.
 * \param[in]   idxSeq_uo       Sequence that should be removed from the queue.
 ***********************************************************************************************************************
 */
static void Spi_PrvRmvSeq(Spi_HWUnitType   idxHwUnit_u8,
                          uint8            idxPrio_u8,
                          Spi_SequenceType idxSeq_uo)
{
    volatile Spi_SequenceType * xPrevSeqRef_puo;
    Spi_SequenceType            idxPrevSeq_uo;
    Spi_SequenceType            idxCurrSeq_uo;
    Spi_SequenceType            idxNextSeq_uo;

    // initialize the previous sequence identifier, the previous sequence reference and the current sequence identifier
    idxPrevSeq_uo   = SPI_ABS_MAX_SEQUENCE;
    xPrevSeqRef_puo = &(Spi_Prv_xSeqAnchr_aast[idxHwUnit_u8][idxPrio_u8].idxStrt_uo);
    idxCurrSeq_uo   = *xPrevSeqRef_puo;

    // search for matching sequence and update the previous sequence reference and identifier accordingly
    // -> this loop is not entered in case the sequence to be removed is the 1st sequence (idxCurrSeq_uo == idxSeq_uo)
    while ((*xPrevSeqRef_puo < SPI_ABS_MAX_SEQUENCE) && (idxCurrSeq_uo != idxSeq_uo))
    {
        idxPrevSeq_uo   = *xPrevSeqRef_puo;
        xPrevSeqRef_puo = &(Spi_Prv_xSeqSt_ast[idxCurrSeq_uo].idxNextSeq_uo);
        idxCurrSeq_uo   = *xPrevSeqRef_puo;
    }

    // check if a sequence was found
    if (idxCurrSeq_uo == idxSeq_uo)
    {
        // remove link to next sequence
        idxNextSeq_uo = Spi_Prv_xSeqSt_ast[idxSeq_uo].idxNextSeq_uo;
        Spi_Prv_xSeqSt_ast[idxSeq_uo].idxNextSeq_uo = SPI_ABS_MAX_SEQUENCE;

        // link previous sequence to next sequence to remove current sequence
        // -> the previous sequence may also be the start anchor
        *xPrevSeqRef_puo = idxNextSeq_uo;

        // check if the last sequence of the list was removed
        if (idxNextSeq_uo >= SPI_ABS_MAX_SEQUENCE)
        {
            // adapt the end anchor
            Spi_Prv_xSeqAnchr_aast[idxHwUnit_u8][idxPrio_u8].idxEnd_uo = idxPrevSeq_uo;
        }
    }
#if (SPI_DEV_ERROR_DETECT == STD_ON)
    else
    {
        // sequence not found
        // -> this should never happen, therefore enter DET
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_APIID_PRV_RMV_SEQ, SPI_E_RB_NO_SEQ_SDLD);
    }
#endif

    // remove sequence from hardware unit if it is currently attached
    if (Spi_Prv_xHwUnit_ast[idxHwUnit_u8].idxSeq_uo == idxSeq_uo)
    {
        Spi_Prv_xHwUnit_ast[idxHwUnit_u8].idxSeq_uo = SPI_ABS_MAX_SEQUENCE;
    }
}
#endif
#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"


// #ifdef SPI_CFG_RB_SPI_IS_CONFIGURED
#endif

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
