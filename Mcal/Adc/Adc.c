/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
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
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

//-----------------------------------------------------------------------------
//! \file Adc.c
//! \brief The Implementation of AUTOSAR 4.0.2 ADC driver functionality.
//!
//! \par Module Description
//! This module contains common parts of AUTOSAR ADC driver implementation for
//! different microcontrollers. Controller specific implementations are
//! encapsulated in different submodules.
//-----------------------------------------------------------------------------

//- Includes ------------------------------------------------------------------

#include "Adc.h"
#include "SchM_Adc.h"
#include "Mcu.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_AdcIfx.h"
#include "rba_AdcIfx_ExternalMux.h"
#endif
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include "rba_AdcJdp.h"
#include "rba_AdcJdp_ExternalMux.h"
#endif

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
// ARREF: ADC354 call DET
#include "Det.h"                // error notification functions
#endif

#if ((ADC_CFG_PRIORITY_IMPLEMENTATION != ADC_PRV_PRIORITY_NONE) \
    || ((ADC_CFG_PRIORITY_IMPLEMENTATION == ADC_PRV_PRIORITY_NONE) && (ADC_CFG_ENABLE_QUEUING == STD_ON)))
#include "Adc_Prv_Queue.h"
#endif

//- Macros checks -------------------------------------------------------------

#if (ADC_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
// Check if source file and ADC header file are of the same AR version
#if (ADC_AR_RELEASE_MAJOR_VERSION != 4) || (ADC_AR_RELEASE_MINOR_VERSION != 0) || (ADC_AR_RELEASE_REVISION_VERSION != 2)
#error "Wrong AUTOSAR API revision detected."
#endif
#endif

#if (ADC_CFG_CHECK_SW_VERSION == STD_ON)
// Check if source file and ADC header file are of the same software version
#if (ADC_SW_MAJOR_VERSION != 4) || (ADC_SW_MINOR_VERSION != 22)
#error "Wrong ADC driver API revision detected."
#endif
#endif

#if ((ADC_CFG_CHECK_VENDOR_ID == STD_ON) && (ADC_VENDOR_ID != 6))
// Check if source file and ADC header file are of the same vendor
#error "Wrong vendor ID detected."
#endif

#ifndef ADC_CFG_DEV_ERROR_DETECT
#error "ADC_CFG_DEV_ERROR_DETECT not defined"
#endif

#ifndef ADC_CFG_VERSION_INFO_API
#error "ADC_CFG_VERSION_INFO_API not defined"
#endif

#ifndef ADC_CFG_DEINIT_API
#error "ADC_CFG_DEINIT_API not defined"
#endif

#ifndef ADC_CFG_ENABLE_START_STOP_GROUP_API
#error "ADC_CFG_ENABLE_START_STOP_GROUP_API not defined"
#endif

#ifndef ADC_CFG_READ_GROUP_API
#error "ADC_CFG_READ_GROUP_API not defined"
#endif

#ifndef ADC_CFG_HW_TRIGGER_API
#error "ADC_CFG_HW_TRIGGER_API not defined"
#endif

#ifndef ADC_CFG_PRIORITY_IMPLEMENTATION
#error "ADC_CFG_PRIORITY_IMPLEMENTATION not defined"
#endif

#ifndef ADC_CFG_GRP_NOTIF_CAPABILITY
#error "ADC_CFG_GRP_NOTIF_CAPABILITY not defined"
#endif

#ifndef ADC_CFG_GETSTREAM_LASTPOINTER_API
#error "ADC_CFG_GETSTREAM_LASTPOINTER_API not defined"
#endif

#ifndef ADC_CFG_ENABLE_LIMIT_CHECK
#error "ADC_CFG_ENABLE_LIMIT_CHECK not defined"
#endif

#ifndef ADC_CFG_ENABLE_QUEUING
#error "ADC_CFG_ENABLE_QUEUING not defined"
#endif

#ifndef ADC_CFG_RESULT_ALIGNMENT
#error "ADC_CFG_RESULT_ALIGNMENT not defined"
#endif

// ARREF: ADC332: If the priority mechanism is active, the ADC module shall support a queuing of conversion requests.
#if ((ADC_CFG_PRIORITY_IMPLEMENTATION != ADC_PRV_PRIORITY_NONE) && (ADC_CFG_ENABLE_QUEUING == STD_OFF))
#error "ADC_CFG_PRIORITY_IMPLEMENTATION must not be used without queuing."
#endif

#ifndef ADC_CFG_ENABLE_SAFETY_CHECK
#error "ADC_CFG_ENABLE_SAFETY_CHECK not defined"
#endif

//- Macros --------------------------------------------------------------------


//- Enums, structures and type definitions-------------------------------------


//- Constant tables------------------------------------------------------------


//- Variables -----------------------------------------------------------------

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
//-----------------------------------------------------------------------------
//! \brief Adc HW initialization status.
//! \note This variable is valid if ADC_CFG_DEV_ERROR_DETECT is enabled only!
//!
//! \var Adc_Prv_initStatus_en
//!
//! The variable is pre-initialized to ADC_UNINIT and set to ADC_INIT in
//! Adc_Init(). This status variable shall be used by other functions to check
//! whether Adc module/HW is already initialized.
//-----------------------------------------------------------------------------
#define ADC_START_SECTION_VAR_INIT_UNSPECIFIED
#include "Adc_MemMap.h"
//static Adc_Prv_InitStatusType Adc_Prv_initStatus_en = ADC_UNINIT;
/* MISRA RULE 8.8 VIOLATION: Variable is used for testing, too, and it should not be declared in any header. */
Adc_Prv_InitStatusType Adc_Prv_initStatus_en = ADC_UNINIT;
#define ADC_STOP_SECTION_VAR_INIT_UNSPECIFIED
#include "Adc_MemMap.h"
#endif

//-----------------------------------------------------------------------------
//! \brief Pointer to Adc configuration structure.
//!
//! \var Adc_Prv_actualConfig_pcst
//!
//! This variable contains a pointer that is used to access Adc configuration
//! data. The pointer is updated during Adc initialization(Adc_Init), with
//! location where Adc configuration data is present.
//-----------------------------------------------------------------------------
#define ADC_START_SEC_DEFAULT_PBS_CLEARED_32
#include "Adc_MemMap.h"
const Adc_ConfigType* Adc_Prv_actualConfig_pcst;
#define ADC_STOP_SEC_DEFAULT_PBS_CLEARED_32
#include "Adc_MemMap.h"

//-----------------------------------------------------------------------------
//! \brief Holds Adc group status.
//!
//! \var Adc_GroupInfo
//!
//! Structure array to hold the runtime modifiable adc group information.
//-----------------------------------------------------------------------------
#define ADC_START_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"
volatile Adc_Prv_GroupInfoType Adc_GroupInfo_st[ADC_PRV_MAX_GROUP_ENTRIES];
#define ADC_STOP_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"

//-----------------------------------------------------------------------------
//! \brief Declaration of configuration for pre-compiled variant.
//! Must be done this way to avoid circular includes.
//-----------------------------------------------------------------------------
#if (ADC_CFG_POSTBUILD_SUPPORT == STD_OFF)
#define ADC_START_SECTION_CONST_32
#include "Adc_MemMap.h"
// Dummy initialization. Currently not supported.
static const Adc_ConfigType Adc_Rb_Cfg_ConfigType_cst = { NULL_PTR, NULL_PTR, 0, 0, 0, NULL_PTR, };
#define ADC_STOP_SECTION_CONST_32
#include "Adc_MemMap.h"
#endif


//! \brief The current converted group and (maybe) a suspended group is filled in here.
//! \note This must be available for all HW units. It is used for the ISR to get some
//! important information about the trigger group.
#define ADC_START_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"
Adc_Prv_ConversionInfoType Adc_Prv_conversionInfo_st[ADC_RB_HW_UNIT_ENTRIES];
#define ADC_STOP_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"


//- Function prototype ---------------------------------------------------------

#if (ADC_CFG_DEINIT_API == STD_ON)
LOCAL_INLINE Std_ReturnType Adc_Prv_IsDriverReadyForDeInit(boolean checkIdleOnly_b);
#endif
#if ((ADC_CFG_PRIORITY_IMPLEMENTATION == ADC_PRV_PRIORITY_NONE) && (ADC_CFG_ENABLE_QUEUING == STD_OFF))
LOCAL_INLINE Std_ReturnType Adc_Prv_CheckResourceForAnyGroup(Adc_GroupType Group);
#endif

//- Inline functions -----------------------------------------------------------

//! \name Local functions
//! @{
#if (ADC_CFG_DEINIT_API == STD_ON)
//! \brief Check if state of all used groups is idle. Needed for Adc_DeInit only.
//! \param checkIdleOnly_b - if TRUE check for idle state only.
//! \return E_OK (if all groups are ready for deinitialization) or E_NOT_OK.
LOCAL_INLINE Std_ReturnType Adc_Prv_IsDriverReadyForDeInit(boolean checkIdleOnly_b)
{
    Std_ReturnType retValue_uo = E_OK;

    if (Adc_Prv_actualConfig_pcst != NULL_PTR)
    {
        uint8 groupNumber_u8 = Adc_Prv_actualConfig_pcst->numberOfGroups_u8;
        uint8 groupIndex_u8;

        // Iterate over all configured groups.
        for (groupIndex_u8 = 0; (groupIndex_u8 < groupNumber_u8) && (retValue_uo == E_OK); groupIndex_u8++)
        {
            // load state and compare, ADC_STREAM_COMPLETED is interpreted as idle, too
            Adc_StatusType groupState_en = Adc_GroupInfo_st[groupIndex_u8].status_en;
            if ((groupState_en != ADC_IDLE) && (checkIdleOnly_b || (groupState_en != ADC_STREAM_COMPLETED)))
            {
                // This ends iteration.
                retValue_uo = E_NOT_OK;
            }
        }
    }
    else
    {
        retValue_uo = E_NOT_OK;
    }
    return retValue_uo;
}
#endif

#if ((ADC_CFG_PRIORITY_IMPLEMENTATION == ADC_PRV_PRIORITY_NONE) && (ADC_CFG_ENABLE_QUEUING == STD_OFF))
//! \brief Check if the required resource is available for a conversion of Group.
//! \param Group - the group which requires a hardware unit.
//! \return E_OK if group has free resources to start conversion.
LOCAL_INLINE Std_ReturnType Adc_Prv_CheckResourceForAnyGroup(Adc_GroupType Group)
{
    Std_ReturnType retValue_uo = E_OK;
    Adc_Rb_HwUnitType requiredUnit_en = Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].hwUnit_en;
    uint8 groupNumber_u8 = Adc_Prv_actualConfig_pcst->numberOfGroups_u8;
    uint8 groupIndex_u8;

    // Iterate over all configured groups.
    for (groupIndex_u8 = 0; (groupIndex_u8 < groupNumber_u8) && (retValue_uo == E_OK); groupIndex_u8++)
    {
        // Do not check against itself.
        if (groupIndex_u8 != Group)
        {
            // All groups which uses the same HW unit are of interrest.
            if (requiredUnit_en == Adc_Prv_actualConfig_pcst->groupConfig_pcst[groupIndex_u8].hwUnit_en)
            {
                Adc_StatusType groupState_en = Adc_GroupInfo_st[groupIndex_u8].status_en;
                if ((groupState_en != ADC_IDLE) && (groupState_en != ADC_STREAM_COMPLETED))
                {
                    // This ends iteration.
                    retValue_uo = E_NOT_OK;
                }
            }
        }
    }
    return retValue_uo;
}
#endif

//- Local functions ------------------------------------------------------------

#if ((ADC_CFG_PRIORITY_IMPLEMENTATION != ADC_PRV_PRIORITY_NONE) \
    || ((ADC_CFG_PRIORITY_IMPLEMENTATION == ADC_PRV_PRIORITY_NONE) && (ADC_CFG_ENABLE_QUEUING == STD_ON)))
//! \brief Check if any group may be started.
//! \param Group - the group which requires a check.
//! \return E_OK if group can be added to start conversion.
//! \note The queue calls must be locked to ensure proper operation.
#define ADC_START_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"
static Std_ReturnType Adc_Prv_CheckStartCondition(Adc_GroupType Group)
{
    Std_ReturnType retValue_uo = E_OK;

    //#########################################################################
    // Start of locked code section.
    SchM_Enter_Adc_Driver();

    // 1.) Ensure that the group is not in conversion progress.
    // 2.) Ensure that the group is not in the queue.
    /* MR12 RULE 13.5 VIOLATION: Function call has no side effects. */
    if ((Adc_Prv_Queue_IsConversionActive(&Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group]) == E_OK)
         || (Adc_Prv_Queue_HasEntry(&Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group]) == E_OK))
    {
        retValue_uo = E_NOT_OK;
    }

    // End of locked code section.
    SchM_Exit_Adc_Driver();
    //#########################################################################

    return retValue_uo;
}
#define ADC_STOP_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"
#endif

//- Functions -----------------------------------------------------------------

#define ADC_START_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

///////////////////////////////////////////////////////////////////////////////
// AR40 function implementation
///////////////////////////////////////////////////////////////////////////////

// ARREF: ADC365 Adc_Init
// ARREF: ADC054 Variant post-build
// ARREF: ADC342 Variant pre-compiled
//----------------------------------------------------------------------------
//! \brief Adc hardware initialization function.\n
//! This function initializes the ADC hardware units and driver. It is
//! called once during initialization phase. The function Adc_Init initializes
//! only the configured resources.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param ConfigPtr Pointer to Adc configuration set (variant post-build)
//! or NULL_PTR (variant pre-compiled)
//!
//! \pre None
//!
//! \post Every group state is set to ADC_INIT, notifications are disabled.
//! The hardware is initialized according to configuration settings.
//!
//! \return None
//----------------------------------------------------------------------------
void Adc_Init(const Adc_ConfigType* ConfigPtr)
{
// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_INIT)
    {
        // ARREF: ADC107
        // Adc driver HW has already been initialized.
        (void)Det_ReportError (ADC_MODULE_ID, 0, ADC_APIID_INIT, ADC_E_ALREADY_INITIALIZED);
    }
#if (ADC_CFG_POSTBUILD_SUPPORT == STD_ON)
    else if (ConfigPtr == NULL_PTR)
    {
        // ARREF: ADC343
        // Variant PB: Invalid configuration for missing config pointer.
        (void)Det_ReportError (ADC_MODULE_ID, 0, ADC_APIID_INIT, ADC_E_PARAM_CONFIG);
    }
#else
    else if (ConfigPtr != NULL_PTR)
    {
        // ARREF: ADC344
        // Variant PC: Invalid configuration if config pointer is used.
        (void)Det_ReportError (ADC_MODULE_ID, 0, ADC_APIID_INIT, ADC_E_PARAM_CONFIG);
    }
#endif

    else
    {
#endif

#if (ADC_CFG_POSTBUILD_SUPPORT == STD_ON)
        // ARREF: ADC342
        // Store the location of Adc configuration data.
        Adc_Prv_actualConfig_pcst = ConfigPtr;
#else
        // ARREF: ADC054
        // Store the location of Adc configuration data.
        Adc_Prv_actualConfig_pcst = &Adc_Rb_Cfg_ConfigType_cst;
#endif

        if (Adc_Prv_actualConfig_pcst != NULL_PTR)
        {
            // ARREF: ADC056, ADC077, ADC307
            // Disable all notifications, set group status to ADC_IDLE
            ///////////////////////////////////////////////////////////

            // Init loop index and terminator.
            uint8 index_u8;

            // Init loop: Set all groups to initial states.
            for (index_u8 = 0; index_u8 < ADC_PRV_MAX_GROUP_ENTRIES; index_u8++)
            {
                Adc_GroupInfo_st[index_u8].status_en = ADC_IDLE;
#if (ADC_CFG_GRP_NOTIF_CAPABILITY == STD_ON)
                Adc_GroupInfo_st[index_u8].notificationEnabled_b = FALSE;
#endif

                // Don't forget to initiate the current stream buffer pointer anyway.
                Adc_GroupInfo_st[index_u8].streamBuffer_puo = NULL_PTR;
                Adc_GroupInfo_st[index_u8].streamCount_uo = 0u;
            }

            // Init loop: Set all groups info for all units to initial states.
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
            // DEV2 uses even channels only.
            for (index_u8 = 0; index_u8 < (uint8)ADC_RB_HW_UNIT_ENTRIES; index_u8 += 2)
#else
            for (index_u8 = 0; index_u8 < (uint8)ADC_RB_HW_UNIT_ENTRIES; index_u8++)
#endif
            {
                // Put invalid group to conversion info.
                Adc_Prv_conversionInfo_st[index_u8].runningGroup_uo = ADC_PRV_MAX_GROUP_ENTRIES;
                Adc_Prv_conversionInfo_st[index_u8].hwGroup_uo = ADC_PRV_MAX_GROUP_ENTRIES;
                Adc_Prv_conversionInfo_st[index_u8].hwChannels_u32 = 0uL;
            }

            /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            // Adc_GroupPriorityType and Adc_GroupReplacementType handling
            ///////////////////////////////////////////////////////////////
            // Due to common implementation requirements in JDP (missing HW trigger line for normal conversion in first device,
            // smaller functions in design) and IFX the implementation is nearly fix.
            // - Adc_GroupPriorityType: ADC_PRV_PRIORITY_HIGH for HW triggers, ADC_PRV_PRIORITY_LOW for SW triggers,
            //   ADC_PRV_PRIORITY_BKG for background
            // - Adc_GroupReplacementType is ADC_GROUP_REPL_SUSPEND_RESUME for JDP always.
            // - Adc_GroupReplacementType is ADC_GROUP_REPL_ABORT_RESTART for IFX always.
            /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

            // ARREF: ADC056, ADC246, ADC247, ADC248, ADC249, ADC250
            // Call processor specific implementation.
            /////////////////////////////////////////////////////////
            Adc_Cfg_InitImpl(Adc_Prv_actualConfig_pcst);

#if (ADC_CFG_DEV_ERROR_DETECT != STD_ON)
        }
#else
            // The A/D converter is ready for A/D conversion after the stabilization time...
            Adc_Prv_initStatus_en = ADC_INIT;
        }
    }
#endif
}

// ARREF: ADC419 Adc_SetupResultBuffer
//----------------------------------------------------------------------------
//! \brief Initializes the group specific ADC result buffer pointer.
//!
//! The pointer is initialized as configured to point to the DataBufferPtr address
//! which is passed as parameter. The ADC driver stores all group conversion results
//! to result buffer addressed with the result buffer pointer. Adc_SetupResultBuffer
//! determines the address of the result buffer. After reset, before a group conversion
//! can be started, an initialization of the ADC result buffer pointer is required.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param Group Numeric ID of requested ADC channel group.
//!
//! \param DataBufferPtr Pointer to Adc result buffer.
//!
//! \pre None
//!
//! \post Adc result buffer is initialized with DataBufferPtr if the API returns E_OK.
//! Now Adc group conversion can be triggererd for the group by the application modules.
//!
//! \return E_OK    : result buffer pointer initialized.
//! \return E_NOT_OK: result buffer pointer not initialized.
//----------------------------------------------------------------------------
Std_ReturnType Adc_SetupResultBuffer(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr)
{
    // Assume that the function will be successful.
    Std_ReturnType retValue_uo = E_OK;

// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC434
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_SETUPRESULTBUFFER, ADC_E_UNINIT);
        retValue_uo = E_NOT_OK;
    }
    else if (Group >= Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
    {
        // ARREF: ADC423
        // Invalid Adc group.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_SETUPRESULTBUFFER, ADC_E_PARAM_GROUP);
        retValue_uo = E_NOT_OK;
    }
    else if (Adc_GroupInfo_st[Group].status_en != ADC_IDLE)
    {
        // ARREF: ADC433
        // Group must be in state ADC_IDLE.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_SETUPRESULTBUFFER, ADC_E_BUSY);
        retValue_uo = E_NOT_OK;
    }
    else // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
    {
        if (DataBufferPtr == NULL_PTR)
        {
            // ARREF: ADC457
            // Pointer must be valid.
            (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_SETUPRESULTBUFFER, ADC_E_PARAM_POINTER);
            retValue_uo = E_NOT_OK;
        }
    }

    // HIS metrics: function must have one return only
    if (retValue_uo == E_OK)
#endif
    {
        if (DataBufferPtr != NULL_PTR)
        {
            // ARREF: ADC420
            Adc_GroupInfo_st[Group].resultBuffer_puo = DataBufferPtr;

#if (ADC_CFG_EMUX_WA_ACTIVE == STD_ON)
            // For this workaround the date is written to result buffer by DMA directly.
            if (Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].hwUnit_en == ADC_RB_HW_UNIT_BKG)
            {
                // Calculate base addresses for DMA destination.
                Adc_Cfg_SetMuxBufferAddressesImpl(Group);
            }
#endif

        }
        else
        {
            retValue_uo = E_NOT_OK;
        }
    }

    return retValue_uo;
}

// ARREF: ADC366 Adc_DeInit
// ARREF: ADC228 Pre-compile configurable On/Off
#if (ADC_CFG_DEINIT_API == STD_ON)
//----------------------------------------------------------------------------
//! \brief This function returns all ADC HW Units to a state comparable to
//! their power on reset state.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \pre ADC hardware units are initialised.
//!
//! \post ADC hardware units are uninitialised.
//!
//! \return None
//----------------------------------------------------------------------------
void Adc_DeInit(void)
{
// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC154
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_DEINIT, ADC_E_UNINIT);
    }
    // Check for ADC_IDLE and ADC_STREAM_COMPLETED.
    else if (Adc_Prv_IsDriverReadyForDeInit(FALSE) == E_NOT_OK)
    {
        // ARREF: ADC112
        // At least one group is not in state ADC_IDLE or ADC_STREAM_COMPLETED.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_DEINIT, ADC_E_BUSY);
    }
    else
#endif
    {

        //#########################################################################
        // Start of locked code section.
        SchM_Enter_Adc_Driver();

        // Check for ADC_IDLE only.
        if (Adc_Prv_IsDriverReadyForDeInit(TRUE) == E_OK)
        {
            // init loop index and terminator
            uint8 groupNumber_u8 = Adc_Prv_actualConfig_pcst->numberOfGroups_u8;
            uint8 groupIndex_u8;

            // ARREF: ADC110, ADC111
            // Call processor specific implementation.
            ///////////////////////////////////////////
            Adc_Cfg_DeInitImpl();

            // Init loop: iterate over all configured groups.
            for (groupIndex_u8 = 0; groupIndex_u8 < groupNumber_u8; groupIndex_u8++)
            {
                Adc_GroupInfo_st[groupIndex_u8].status_en = ADC_IDLE;
#if (ADC_CFG_GRP_NOTIF_CAPABILITY == STD_ON)
                // ARREF: ADC111
                // Disable all notifications (interrupts will be disabled in processor specific code).
                Adc_GroupInfo_st[groupIndex_u8].notificationEnabled_b = FALSE;
#endif
            }

            // Invalidate configuration.
            /////////////////////////////
            Adc_Prv_actualConfig_pcst = NULL_PTR;

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
            Adc_Prv_initStatus_en = ADC_UNINIT;
#endif
        }

        // End of locked code section.
        SchM_Exit_Adc_Driver();
        //#########################################################################
    }
}
#endif

// ARREF: ADC367 Adc_StartGroupConversion
// ARREF: ADC259 Pre-compile configurable On/Off
#if (ADC_CFG_ENABLE_START_STOP_GROUP_API == STD_ON)
//----------------------------------------------------------------------------
//! \brief The function will start the AD conversion of all
//! channels of the requested ADC Channel group. Depending on the group
//! configuration, one-shot or continuous conversion is started.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param Group Numeric ID of requested ADC channel group.
//!
//! \pre Adc group status is ADC_IDLE or ADC_STREAM_COMPLETED.
//!
//! \post Adc group status is set to ADC_BUSY, if request is accepted.
//!
//! \return None
//----------------------------------------------------------------------------
void Adc_StartGroupConversion(Adc_GroupType Group)
{
// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC294
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_STARTGROUPCONVERSION, ADC_E_UNINIT);
    }
    else if (Group >= Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
    {
        // ARREF: ADC125
        // Invalid Adc group.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_STARTGROUPCONVERSION, ADC_E_PARAM_GROUP);
    }
    else if ((Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].triggerSource_en != ADC_TRIGG_SRC_SW))
    {
        // ARREF: ADC133
        // Wrong trigger source.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_STARTGROUPCONVERSION, ADC_E_WRONG_TRIGG_SRC);
    }

// ARREF: ADC426/ADC346
// Note: All groups can be implicitly stopped, the HW triggered conversions uses other resources.
#if ((ADC_CFG_PRIORITY_IMPLEMENTATION == ADC_PRV_PRIORITY_NONE) && (ADC_CFG_ENABLE_QUEUING == STD_OFF))
    /* MR12 RULE 13.5 VIOLATION: Function call has no side effects. */
    else if (((Adc_GroupInfo_st[Group].status_en != ADC_IDLE) && (Adc_GroupInfo_st[Group].status_en != ADC_STREAM_COMPLETED))
             || (Adc_Prv_CheckResourceForAnyGroup(Group) != E_OK))
    {
        // May be that other group blocks HW unit.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_STARTGROUPCONVERSION, ADC_E_BUSY);
    }
#endif
// ARREF: ADC427/ADC348, ADC428/ADC351
// Note: All groups can be implicitly stopped, the HW triggered conversions uses other resources.
#if ((ADC_CFG_PRIORITY_IMPLEMENTATION != ADC_PRV_PRIORITY_NONE) \
    || ((ADC_CFG_PRIORITY_IMPLEMENTATION == ADC_PRV_PRIORITY_NONE) && (ADC_CFG_ENABLE_QUEUING == STD_ON)))
    /* MR12 RULE 13.5 VIOLATION: Function call has no side effects. */
    else if (((Adc_GroupInfo_st[Group].status_en != ADC_IDLE) && (Adc_GroupInfo_st[Group].status_en != ADC_STREAM_COMPLETED))
            || (Adc_Prv_CheckStartCondition(Group) != E_OK))
    {
        // Group status has unexpected value.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_STARTGROUPCONVERSION, ADC_E_BUSY);
    }
#endif

    else if (Adc_GroupInfo_st[Group].resultBuffer_puo == NULL_PTR)
    {
        // ARREF: ADC424
        // Result buffer pointer is not yet initialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_STARTGROUPCONVERSION, ADC_E_BUFFER_UNINIT);
    }
    else
    {
#endif

        const Adc_Cfg_GroupConfigType* groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group];

        // ARREF: ADC146
        // Function shall be called from groups with trigger source software only.

        //#########################################################################
        // Start of locked code section.
        SchM_Enter_Adc_Driver();

        // If there is an conversion running a restart of the conversion has no effect.
        // No buffers has to be cleared in this case because the running conversion
        // must not have partly cleared result buffer.
        ////////////////////////////////////////////////////////////////////////////////

        if ((Adc_GroupInfo_st[Group].status_en == ADC_IDLE) || (Adc_GroupInfo_st[Group].status_en == ADC_STREAM_COMPLETED))
        {
            uint32 bufferIndex_u32;

            // Buffer size for normal group.
            uint32 bufferSize_u32 = groupConfig_pcst->portNumber_u16;

            // Expand buffer size for external multiplexers.
            if (groupConfig_pcst->extMuxConfig_pcst != NULL_PTR)
            {
                // Note that 1 channel is already contained in port number.
                bufferSize_u32 += ((uint32)groupConfig_pcst->extMuxConfig_pcst->extChannelNumber_u16 - 1u) * groupConfig_pcst->extMuxConfig_pcst->unitChannelNumber_u16;
            }

            ////////////////////////////////////////////////////////////////////////////////////////////
            // Note: Buffer size depends on streaming mode, too - but this mode is not yet implemented.
            ////////////////////////////////////////////////////////////////////////////////////////////

            // ARREF: ADC431
            // Reset internal result buffers before start of conversion.
            for (bufferIndex_u32 = 0uL; bufferIndex_u32 < bufferSize_u32; bufferIndex_u32++)
            {
                Adc_GroupInfo_st[Group].resultBuffer_puo[bufferIndex_u32] = 0u;
            }

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            // This special handling for IFX virtual background is easier to implement here then in processor
            // specific implementation. It must not be used because virtual background "offset" exceeds structure.
            if (groupConfig_pcst->hwUnit_en != ADC_RB_HW_UNIT_BKG)
#endif
            {
                // Put the group to conversion info for use in ISR.
                Adc_Prv_conversionInfo_st[groupConfig_pcst->hwUnit_en].runningGroup_uo = Group;
            }

            // State diagram implementation. No ARREF available in text.
            /////////////////////////////////////////////////////////////
            if (Adc_GroupInfo_st[Group].status_en == ADC_IDLE)
            {
                Adc_GroupInfo_st[Group].status_en = ADC_BUSY;
            }
            else
            {
                // Status is ADC_STREAM_COMPLETED

                if (    (groupConfig_pcst->groupConvMode_en == ADC_CONV_MODE_CONTINUOUS)
                     && (groupConfig_pcst->groupAccessMode_en == ADC_ACCESS_MODE_STREAMING)
                     && (groupConfig_pcst->streamBufferMode_en == ADC_STREAM_BUFFER_LINEAR))
                {
                    Adc_GroupInfo_st[Group].status_en = ADC_BUSY;
                }
            }

            // ARREF: ADC061
            // Call processor specific implementation.
            ///////////////////////////////////////////
            Adc_Cfg_StartGroupConversionImpl(groupConfig_pcst);

            // ARREF: ADC156
            // Notification is not automatically enabled.
        }
        // End of locked code section.
        SchM_Exit_Adc_Driver();
        //#########################################################################

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif

}
#endif

// ARREF: ADC368 Adc_StopGroupConversion
// ARREF: ADC260 Pre compile configurable On/Off
#if (ADC_CFG_ENABLE_START_STOP_GROUP_API == STD_ON)
//----------------------------------------------------------------------------
//! \brief Stops the conversion of the requested ADC Channel group.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param Group Numeric ID of requested ADC channel group.
//!
//! \pre Trigger source of the group shall be ADC_TRIGG_SRC_SW.
//!
//! \post Conversion is stopped, notifications disabled, group state is ADC_IDLE.
//!
//! \return None
//----------------------------------------------------------------------------
void Adc_StopGroupConversion(Adc_GroupType Group)
{
// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC295
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_STOPGROUPCONVERSION, ADC_E_UNINIT);
    }
    else if (Group >= Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
    {
        // ARREF: ADC126
        // Invalid Adc group.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_STOPGROUPCONVERSION, ADC_E_PARAM_GROUP);
    }
    else if ((Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].triggerSource_en == ADC_TRIGG_SRC_HW))
    {
        // ARREF: ADC164
        // Wrong trigger source.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_STOPGROUPCONVERSION, ADC_E_WRONG_TRIGG_SRC);
    }
    else if (Adc_GroupInfo_st[Group].status_en == ADC_IDLE)
    {
        // ARREF: ADC241
        // Group status is already idle.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_STOPGROUPCONVERSION, ADC_E_IDLE);
    }
    else
    {
#endif

        const Adc_Cfg_GroupConfigType* groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group];

        // ARREF: ADC283
        // Function shall be called from groups with trigger source software only.

        //#########################################################################
        // Start of locked code section.
        SchM_Enter_Adc_Driver();

        // ARREF: ADC385, ADC386
        // Call processor specific implementation.
        ///////////////////////////////////////////
        Adc_Cfg_StopGroupConversionImpl(groupConfig_pcst);

        // Put invalid group to conversion info.
        Adc_Prv_conversionInfo_st[groupConfig_pcst->hwUnit_en].runningGroup_uo = ADC_PRV_MAX_GROUP_ENTRIES;

        // ARREF: ADC360
        Adc_GroupInfo_st[Group].status_en = ADC_IDLE;

        // End of locked code section.
        SchM_Exit_Adc_Driver();
        //#########################################################################

#if (ADC_CFG_GRP_NOTIF_CAPABILITY == STD_ON)
        // ARREF: ADC155
        Adc_GroupInfo_st[Group].notificationEnabled_b = FALSE;
#endif

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif

}
#endif

// ARREF: ADC369 Adc_ReadGroup
// ARREF: ADC359 Pre compile configurable On/Off
#if (ADC_CFG_READ_GROUP_API == STD_ON)
//----------------------------------------------------------------------------
//! \brief Reads the group conversion result of the last completed conversion
//! round of the requested group and stores the channel values starting at the
//! DataBufferPtr address. The group channel values are stored in ascending
//! channel number order(in contrast to the storage layout of the result
//! buffer if streaming access is configured).
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param Group - Requested ADC channel group.
//! \param DataBufferPtr - ADC results of all channels of the requested group are
//! stored in the data buffer addressed with the pointer.
//!
//! \pre Group conversion must be triggered.
//!
//! \post Conversion data copied to DataBufferPtr.
//!
//! \return E_OK    : results are available and written to the data buffer
//! \return E_NOT_OK: no results are available or development error occurred
//----------------------------------------------------------------------------
Std_ReturnType Adc_ReadGroup(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr)
{
    Std_ReturnType retValue_uo = E_OK;

// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC296
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_READGROUP, ADC_E_UNINIT);
        retValue_uo = E_NOT_OK;
    }
    else if (Group >= Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
    {
        // ARREF: ADC152
        // Invalid Adc group.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_READGROUP, ADC_E_PARAM_GROUP);
        retValue_uo = E_NOT_OK;
    }
    else if (Adc_GroupInfo_st[Group].status_en == ADC_IDLE)
    {
        // ARREF: ADC388
        // Group status is idle, conversion not yet started.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_READGROUP, ADC_E_IDLE);
        retValue_uo = E_NOT_OK;
    }
    else
    {
#endif

        //#########################################################################
        // Start of locked code section.
        SchM_Enter_Adc_Driver();

        // ARREF: ADC075, ADC122
        /////////////////////////

        // ARREF: ADC113
        // Note that ADC_RESULT_ALIGNMENT is right alignment always!

        // Readout conversion result (and hope that the buffer is sufficient).
        if (DataBufferPtr != NULL_PTR)
        {
            // Note: The buffer will be copied directly from internal buffer, a data
            // format conversion is done in interrupt service routine.

            Adc_ValueGroupType* resultBuffer_puo = Adc_GroupInfo_st[Group].resultBuffer_puo;
            uint32 bufferIndex_u32;

            for (bufferIndex_u32 = 0uL; bufferIndex_u32 < Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].portNumber_u16; bufferIndex_u32++)
            {
                // Copy internal buffer to application buffer.
                // Removed due to Misra warning 3440: *DataBufferPtr++ = *resultBuffer_puo++;
                DataBufferPtr[bufferIndex_u32] = resultBuffer_puo[bufferIndex_u32];
            }
        }

        switch (Adc_GroupInfo_st[Group].status_en)
        {
            case ADC_COMPLETED:
                // ARREF: ADC331
                Adc_GroupInfo_st[Group].status_en = ADC_BUSY;
                break;

            case ADC_STREAM_COMPLETED:
                {
                    // Short access to group configuration.
                    const Adc_Cfg_GroupConfigType* groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group];

                    // Single access mode or circular streaming buffer mode...
                    if (((groupConfig_pcst->groupAccessMode_en == ADC_ACCESS_MODE_SINGLE) || ((groupConfig_pcst->groupAccessMode_en == ADC_ACCESS_MODE_STREAMING) && (groupConfig_pcst->streamBufferMode_en == ADC_STREAM_BUFFER_CIRCULAR)))
                        // ...for both continuous conversion and hardware triggered groups.
                        && ((groupConfig_pcst->groupConvMode_en == ADC_CONV_MODE_CONTINUOUS) || (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_HW)))
                    {
                        // ARREF: ADC329
                        Adc_GroupInfo_st[Group].status_en = ADC_BUSY;
                    }
                    else  // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
                    {
                        // Streaming buffer with linear access mode (both software and hardware triggeredconversion mode).
                        if (((groupConfig_pcst->groupAccessMode_en == ADC_ACCESS_MODE_STREAMING) && (groupConfig_pcst->streamBufferMode_en == ADC_STREAM_BUFFER_LINEAR))
                            // One-shot conversion mode with single access (software conversion mode only).
                            || ((groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_SW) && (groupConfig_pcst->groupConvMode_en == ADC_CONV_MODE_ONESHOT) && (groupConfig_pcst->groupAccessMode_en == ADC_ACCESS_MODE_SINGLE)))
                        {
                            // ARREF: ADC330
                            Adc_GroupInfo_st[Group].status_en = ADC_IDLE;
                        }
                    }
                }
                break;

            default:
                break;
        }

        // End of locked code section.
        SchM_Exit_Adc_Driver();
        //#########################################################################

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif

    return retValue_uo;
}
#endif

// ARREF: ADC370 Adc_EnableHardwareTrigger
// ARREF: ADC265 Pre-compile configurable On/Off
#if (ADC_CFG_HW_TRIGGER_API == STD_ON)
//----------------------------------------------------------------------------
//! \brief Enables the hardware trigger for the requested ADC Channel group.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param Group - Numeric ID of requested ADC channel group.
//!
//! \pre None
//!
//! \post Hardware trigger is started.
//!
//! \return None
//----------------------------------------------------------------------------
void Adc_EnableHardwareTrigger(Adc_GroupType Group)
{
// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC297
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_ENABLEHARDWARETRIGGER, ADC_E_UNINIT);
    }
    else if (Group >= Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
    {
        // ARREF: ADC128
        // Invalid Adc group.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_ENABLEHARDWARETRIGGER, ADC_E_PARAM_GROUP);
    }
    else if ((Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].triggerSource_en == ADC_TRIGG_SRC_SW))
    {
        // ARREF: ADC136
        // Wrong trigger source.
        // Note: Check has to be done before ADC281!
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_ENABLEHARDWARETRIGGER, ADC_E_WRONG_TRIGG_SRC);
    }
    else if ((Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].groupConvMode_en == ADC_CONV_MODE_CONTINUOUS))
    {
        // ARREF: ADC281
        // Wrong conversion mode.
        // Note: Check has to be done after ADC136!
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_ENABLEHARDWARETRIGGER, ADC_E_WRONG_CONV_MODE);
    }
    else if (Adc_GroupInfo_st[Group].resultBuffer_puo == NULL_PTR)
    {
        // ARREF: ADC425
        // Result buffer not initialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_ENABLEHARDWARETRIGGER, ADC_E_BUFFER_UNINIT);
    }

#if ((ADC_CFG_PRIORITY_IMPLEMENTATION == ADC_PRV_PRIORITY_NONE) && (ADC_CFG_ENABLE_QUEUING == STD_OFF))
    else if ((Adc_GroupInfo_st[Group].status_en != ADC_IDLE) && (Adc_GroupInfo_st[Group].status_en != ADC_STREAM_COMPLETED))
    {
        // ARREF: ADC321
        // Group status has unexpected value.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_ENABLEHARDWARETRIGGER, ADC_E_BUSY);
    }
#endif

    else if (Adc_GroupInfo_st[Group].hwTriggerEnabled_b == TRUE)
    {
        // ARREF: ADC349
        // Trigger is already enabled.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_ENABLEHARDWARETRIGGER, ADC_E_BUSY);
    }
    else
    {
#endif
        // ARREF: ADC120
        // Function shall be called from groups with hardware trigger mode only.

        //#########################################################################
        // Start of locked code section.
        SchM_Enter_Adc_Driver();

        // State diagram implementation. No ARREF available in text.
        /////////////////////////////////////////////////////////////
        switch (Adc_GroupInfo_st[Group].status_en)
        {
            case ADC_IDLE:
                Adc_GroupInfo_st[Group].status_en = ADC_BUSY;
                break;

            case ADC_STREAM_COMPLETED:
                {
                    // Short access to group configuration.
                    const Adc_Cfg_GroupConfigType* groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group];

                    if (    (groupConfig_pcst->groupConvMode_en == ADC_CONV_MODE_ONESHOT)
                         && (groupConfig_pcst->groupAccessMode_en == ADC_ACCESS_MODE_STREAMING)
                         && (groupConfig_pcst->streamBufferMode_en == ADC_STREAM_BUFFER_LINEAR))
                    {
                        Adc_GroupInfo_st[Group].status_en = ADC_BUSY;
                    }
                }
                break;

            default:
                break;
        }

        // ARREF: ADC114, ADC144, ADC432
        // Call processor specific implementation.
        ///////////////////////////////////////////
        Adc_Cfg_EnableHardwareTriggerImpl(&Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group]);

        // End of locked code section.
        SchM_Exit_Adc_Driver();
        //#########################################################################

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
        // see ARREF: ADC349, ADC304
        Adc_GroupInfo_st[Group].hwTriggerEnabled_b = TRUE;
    }
#endif

}
#endif

// ARREF: ADC371 Adc_DisableHardwareTrigger
// ARREF: ADC266 Pre-compile configurable On/Off
#if (ADC_CFG_HW_TRIGGER_API == STD_ON)
//----------------------------------------------------------------------------
//! \brief This function disables the hardware trigger for the requested ADC
//! channel group.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param Group - Numeric ID of requested ADC channel group.
//!
//! \pre None
//!
//! \post Hardware trigger is stopped.
//!
//! \return None
//----------------------------------------------------------------------------
void Adc_DisableHardwareTrigger(Adc_GroupType Group)
{
// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC298
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_DISBALEHARDWARETRIGGER, ADC_E_UNINIT);
    }
    else if (Group >= Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
    {
        // ARREF: ADC129
        // Invalid Adc group.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_DISBALEHARDWARETRIGGER, ADC_E_PARAM_GROUP);
    }
    else if ((Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].triggerSource_en == ADC_TRIGG_SRC_SW))
    {
        // ARREF: ADC137
        // Wrong trigger source.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_DISBALEHARDWARETRIGGER, ADC_E_WRONG_TRIGG_SRC);
    }
    else if ((Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].groupConvMode_en == ADC_CONV_MODE_CONTINUOUS))
    {
        // ARREF: ADC282
        // Wrong conversion mode.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_DISBALEHARDWARETRIGGER, ADC_E_WRONG_CONV_MODE);
    }

    else if (Adc_GroupInfo_st[Group].hwTriggerEnabled_b == FALSE)
    {
        // ARREF: ADC304
        // Trigger is already disabled.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_DISBALEHARDWARETRIGGER, ADC_E_IDLE);
    }
    else
    {
#endif

        // ARREF: ADC121
        // Function shall be called from groups with hardware trigger mode only.

        //#########################################################################
        // Start of locked code section.
        SchM_Enter_Adc_Driver();

        // ARREF: ADC116, ADC145
        // Call processor specific implementation.
        ///////////////////////////////////////////
        Adc_Cfg_DisableHardwareTriggerImpl(&Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group]);

        // ARREF: ADC361
        Adc_GroupInfo_st[Group].status_en = ADC_IDLE;

        // End of locked code section.
        SchM_Exit_Adc_Driver();
        //#########################################################################

#if (ADC_CFG_GRP_NOTIF_CAPABILITY == STD_ON)
        // ARREF: ADC157
        Adc_GroupInfo_st[Group].notificationEnabled_b = FALSE;
#endif

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
        // see ARREF: ADC304, ADC349
        Adc_GroupInfo_st[Group].hwTriggerEnabled_b = FALSE;
    }
#endif

}
#endif

// ARREF: ADC372 Adc_EnableGroupNotification
// ARREF: ADC100 Pre-compile configurable On/Off
#if (ADC_CFG_GRP_NOTIF_CAPABILITY == STD_ON)
//----------------------------------------------------------------------------
//! \brief  Enables the notification mechanism for the requested ADC channel
//! group.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param Group - Numeric ID of requested ADC channel group.
//!
//! \pre Valid callback function shall be configured.
//!
//! \post Callback notification after end of conversion is enabled.
//!
//! \return None
//----------------------------------------------------------------------------
void Adc_EnableGroupNotification(Adc_GroupType Group)
{
// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC299
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_ENABLEGROUPNOTIFICATION, ADC_E_UNINIT);
    }
    else if (Group >= Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
    {
        // ARREF: ADC130
        // Invalid Adc group.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_ENABLEGROUPNOTIFICATION, ADC_E_PARAM_GROUP);
    }
    else if (Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].groupNotification_pfct == NULL_PTR)
    {
        // ARREF: ADC165
        // Invalid callback function pointer.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_ENABLEGROUPNOTIFICATION, ADC_E_NOTIF_CAPABILITY);
    }
    else
    {
#endif

        // ARREF: ADC057
        // Enable notification for valid pointers only!
        if (Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].groupNotification_pfct != NULL_PTR)
        {
            Adc_GroupInfo_st[Group].notificationEnabled_b = TRUE;
        }

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif

}
#endif

// ARREF: ADC373 Adc_DisableGroupNotification
// ARREF: ADC101 Pre-compile configurable On/Off
#if (ADC_CFG_GRP_NOTIF_CAPABILITY == STD_ON)
//----------------------------------------------------------------------------
//! \brief  Disables the notification mechanism for the requested ADC Channel
//! group.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param Group - Numeric ID of requested ADC channel group.
//!
//! \pre None
//!
//! \post Callback notification after end of conversion is disabled.
//!
//! \return None
//----------------------------------------------------------------------------
void Adc_DisableGroupNotification(Adc_GroupType Group)
{
// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC300
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_DISABLEGROUPNOTIFICATION, ADC_E_UNINIT);
    }
    else if (Group >= Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
    {
        // ARREF: ADC131
        // Invalid Adc group.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_DISABLEGROUPNOTIFICATION, ADC_E_PARAM_GROUP);
    }
    else if (Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group].groupNotification_pfct == NULL_PTR)
    {
        // ARREF: ADC166
        // Invalid callback function pointer.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_DISABLEGROUPNOTIFICATION, ADC_E_NOTIF_CAPABILITY);
    }
    else
    {
#endif

        // ARREF: ADC058
        // Disable notification mechanism.
        Adc_GroupInfo_st[Group].notificationEnabled_b = FALSE;

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif

}
#endif

// ARREF: ADC374 Adc_GetGroupStatus
//----------------------------------------------------------------------------
//! \brief  Returns the conversion status of the requested ADC Channel group.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param Group - Numeric ID of requested ADC channel group.
//!
//! \pre None
//!
//! \post None
//!
//! \return Adc_StatusType - Conversion status of the requested group.
//----------------------------------------------------------------------------
Adc_StatusType Adc_GetGroupStatus(Adc_GroupType Group)
{
    Adc_StatusType retValue_uo = ADC_IDLE;

// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC301
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_GETGROUPSTATUS, ADC_E_UNINIT);
    }
    else if (Group >= Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
    {
        // ARREF: ADC225
        // Invalid Adc group.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_GETGROUPSTATUS, ADC_E_PARAM_GROUP);
    }
    else
    {
#endif
        // ARREF: ADC305
        // It is assumed that group conversion is always started successfully.

        // ARREF: ADC436
        // Nothing to do for aborted/suspended groups.

        // ARREF: ADC221 Return ADC_IDLE under certain conditions.
        // ARREF: ADC222 Return ADC_BUSY under certain conditions.
        // ARREF: ADC224 Return ADC_COMPLETED if group conversion is finished.
        // ARREF: ADC325 Return ADC_STREAM_COMPLETED under certain conditions.
        // ARREF: ADC226
        retValue_uo = Adc_GroupInfo_st[Group].status_en;

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif

    // ARREF: ADC220
    return retValue_uo;
}

// ARREF: ADC375 Adc_GetStreamLastPointer
#if (ADC_CFG_GETSTREAM_LASTPOINTER_API == STD_ON)
//----------------------------------------------------------------------------
//! \brief  Returns the number of valid samples per channel, stored in the result
//! buffer. Reads a pointer, pointing to a position in the group result buffer. With
//! the pointer position, the results of all group channels of the last completed
//! conversion round can be accessed With the pointer and the return value, all
//! valid group conversion results can be accessed (the user has to take the
//! layout of the result buffer into account).
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param Group Numeric - ID of requested ADC channel group.
//! \param PtrToSamplePtr - Pointer to result buffer pointer.
//!
//! \pre None
//!
//! \post None
//!
//! \return Adc_StreamNumSampleType - Number of valid samples per channel.
//----------------------------------------------------------------------------
Adc_StreamNumSampleType Adc_GetStreamLastPointer(Adc_GroupType Group, Adc_ValueGroupType** PtrToSamplePtr)
{
    // see ARREF: ADC215, ADC216, ADC218, ADC302
    Adc_StreamNumSampleType retValue_uo = 0u;
    *PtrToSamplePtr = NULL_PTR;

// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Adc_Prv_initStatus_en == ADC_UNINIT)
    {
        // ARREF: ADC302
        // Adc driver HW is still uninitialized.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_GETSTREAMLASTPOINTER, ADC_E_UNINIT);
    }
    else if (Group >= Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
    {
        // ARREF: ADC218
        // Invalid Adc group.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_GETSTREAMLASTPOINTER, ADC_E_PARAM_GROUP);
    }
    else if (Adc_GroupInfo_st[Group].status_en == ADC_IDLE)
    {
        // ARREF: ADC215
        // Group status has unexpected value.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_GETSTREAMLASTPOINTER, ADC_E_IDLE);
    }
    else
    {
#endif

        //#########################################################################
        // Start of locked code section.
        SchM_Enter_Adc_Driver();

        // ARREF: ADC216
        if (Adc_GroupInfo_st[Group].status_en != ADC_BUSY)
        {
            // ARREF: ADC214, ADC387, (ADC418 is realized internal)
            ////////////////////////////////////////////////////////
            retValue_uo = Adc_GroupInfo_st[Group].streamCount_uo;
            *PtrToSamplePtr = Adc_GroupInfo_st[Group].streamBuffer_puo;

            switch (Adc_GroupInfo_st[Group].status_en)
            {
                case ADC_COMPLETED:
                    // ARREF: ADC328
                    Adc_GroupInfo_st[Group].status_en = ADC_BUSY;
                    break;

                case ADC_STREAM_COMPLETED:
                    {
                        // Short access to group configuration.
                        const Adc_Cfg_GroupConfigType* groupConfig_pcst = &Adc_Prv_actualConfig_pcst->groupConfig_pcst[Group];

                        // Single access mode or circular streaming buffer mode...
                        if (((groupConfig_pcst->groupAccessMode_en == ADC_ACCESS_MODE_SINGLE) || ((groupConfig_pcst->groupAccessMode_en == ADC_ACCESS_MODE_STREAMING) && (groupConfig_pcst->streamBufferMode_en == ADC_STREAM_BUFFER_CIRCULAR)))
                                // ...for both continuous conversion and hardware triggered groups.
                                && ((groupConfig_pcst->groupConvMode_en == ADC_CONV_MODE_CONTINUOUS) || (groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_HW)))
                        {
                            // ARREF: ADC326
                            Adc_GroupInfo_st[Group].status_en = ADC_BUSY;
                        }
                        else  // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
                        {
                            // Streaming buffer with linear access mode (both software and hardware triggeredconversion mode).
                            if (((groupConfig_pcst->groupAccessMode_en == ADC_ACCESS_MODE_STREAMING) && (groupConfig_pcst->streamBufferMode_en == ADC_STREAM_BUFFER_LINEAR))
                                // One-shot conversion mode with single access (software conversion mode only).
                                || ((groupConfig_pcst->triggerSource_en == ADC_TRIGG_SRC_SW) && (groupConfig_pcst->groupConvMode_en == ADC_CONV_MODE_ONESHOT) && (groupConfig_pcst->groupAccessMode_en == ADC_ACCESS_MODE_SINGLE)))
                            {
                                // ARREF: ADC327
                                Adc_GroupInfo_st[Group].status_en = ADC_IDLE;
                            }
                        }
                    }
                    break;

                default:
                    break;
            }
        }

        // End of locked code section.
        SchM_Exit_Adc_Driver();
        //#########################################################################

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif

    return retValue_uo;
}
#endif

// ARREF: ADC376 Adc_GetVersionInfo
// ARREF: ADC237 Pre compile configurable On/Off
#if (ADC_CFG_VERSION_INFO_API == STD_ON)
//----------------------------------------------------------------------------
//! \brief Functions returns the version information of this module.
//! The version information includes:
//! - Module Id.
//! - Vendor Id.
//! - Vendor specific version numbers.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param versioninfo [out]: Pointer to where to store the version information
//! of this module.
//!
//! \pre None
//!
//! \post versioninfo contains requested data.
//!
//! \return None
//----------------------------------------------------------------------------
void Adc_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
// ARREF: ADC269
#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    if (versioninfo == NULL_PTR)
    {
        // ARREF: ADC458
        // Invalid pointer to result structure.
        (void)Det_ReportError(ADC_MODULE_ID, 0, ADC_APIID_GETVERSIONINFO, ADC_E_PARAM_POINTER);
    }
    else
    {
#endif

        // For parameter error during runtime: fall through without any action.
        if (versioninfo != NULL_PTR)
        {
            // ARREF: ADC236
            versioninfo->vendorID = ADC_VENDOR_ID;
            versioninfo->moduleID = ADC_MODULE_ID;
            versioninfo->sw_major_version = ADC_SW_MAJOR_VERSION;
            versioninfo->sw_minor_version = ADC_SW_MINOR_VERSION;
            versioninfo->sw_patch_version = ADC_SW_PATCH_VERSION;
        }

#if (ADC_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif
}
#endif

///////////////////////////////////////////////////////////////////////////////
// Non AR40 function implementation.
// Here follows the implementation of the helper functions to provide DGS
// legacy interfaces in upper layers.
///////////////////////////////////////////////////////////////////////////////

#if (ADC_CFG_ENABLE_MEDC17_LEGACY == STD_ON)

//----------------------------------------------------------------------------
//! \brief Safety function. All inputs with the force low capability
//!  connected with this group will be pulled down.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param signalNumber_en - the enumerated signal name
//!
//! \pre None
//!
//! \post Inputs with dedicated capability pulled down.
//!
//! \return E_OK    : input pulled down.
//! \return E_NOT_OK: signal has not the required capability.
//----------------------------------------------------------------------------
Std_ReturnType Adc_Rb_StartForceLow(Adc_Cfg_SignalNumber_ten signalNumber_en)
{
    // Assume that the function will be not successful.
    Std_ReturnType retValue_uo = E_NOT_OK;

    if (signalNumber_en < ADC_CFG_LAST_SIGNAL_NUMBER)
    {
        retValue_uo = Adc_Cfg_StartForceLowImpl(signalNumber_en);
    }
    return retValue_uo;
}

//----------------------------------------------------------------------------
//! \brief Safety function. All pulled down inputs will be set to normal
//! operation.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param None
//!
//! \pre None
//!
//! \post All inputs in normal operation mode.
//!
//! \return None
//----------------------------------------------------------------------------
void Adc_Rb_StopForceLow(void)
{
    Adc_Cfg_StopForceLowImpl();
}

#endif // ADC_CFG_ENABLE_MEDC17_LEGACY

//----------------------------------------------------------------------------
//! \brief Function for detection of the signals hardware alignment.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param signalNumber_en - the enumerated signal name
//! \param hwUnit_cpen - result pointer where unit is copied to
//! \param channel_cpu8 - result pointer where channel is copied to
//!
//! \pre None
//!
//! \post None
//!
//! \return E_OK if results are valid, else E_NOT_OK
//----------------------------------------------------------------------------
Std_ReturnType Adc_Rb_GetUnitAndChannel(Adc_Cfg_SignalNumber_ten signalNumber_en, Adc_Rb_HwUnitType* const hwUnit_cpen, uint8* const channel_cpu8)
{
    // Assume that the function will be not successful.
    Std_ReturnType retValue_uo = E_NOT_OK;

    if ((signalNumber_en < ADC_CFG_LAST_SIGNAL_NUMBER)
         && (hwUnit_cpen != NULL_PTR)
         && (channel_cpu8 != NULL_PTR)
         && (Adc_Prv_actualConfig_pcst->signalReference_pcst != NULL_PTR))
    {
        *hwUnit_cpen = Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].hwUnit_en;
        if (*hwUnit_cpen != ADC_RB_HW_INVALID_UNIT)
        {
            *channel_cpu8 = Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].channel_u8;
            retValue_uo = E_OK;
        }
    }
    return retValue_uo;
}

//----------------------------------------------------------------------------
//! \brief Function delivers the signals result register address.
//!
//! <b>Sync/Async:</b> Synchronous
//! <b>Reentrancy:</b> Reentrant
//!
//! \param signalNumber_en - the enumerated signal name
//!
//! \pre None
//!
//! \post None
//!
//! \return Pointer to result address or NULL_PTR
//----------------------------------------------------------------------------
Adc_ValueGroupType* Adc_Rb_GetResultPointer(Adc_Cfg_SignalNumber_ten signalNumber_en)
{
    Adc_ValueGroupType* result_puo = NULL_PTR;

    if ((signalNumber_en < ADC_CFG_LAST_SIGNAL_NUMBER)
         && (Adc_Prv_actualConfig_pcst->signalReference_pcst != NULL_PTR))
    {
        result_puo = Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].result_puo;
    }

    return result_puo;
}

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
//----------------------------------------------------------------------------
//! \brief Get safety check result.
//! \param None
//! \pre None
//! \post None
//! \return E_OK if check was successful, otherwise E_NOT_OK
//----------------------------------------------------------------------------
Std_ReturnType Adc_Rb_GetSafetyCheckResult(void)
{
    return Adc_Cfg_GetSafetyCheckResultImpl();
}
#endif

//----------------------------------------------------------------------------
//! \brief Enable conversion of a single hardware triggered channel.
//! Only one channel of one hardware unit is allowed to be enabled.
//! Background and software triggered channels are not affected. In this
//! case the function will return E_NOT_OK.
//! \param signalNumber_en - the signal from signal list
//! \pre None
//! \post None
//! \return E_OK if channel has been enabled, otherwise E_NOT_OK
//----------------------------------------------------------------------------
Std_ReturnType Adc_Rb_EnableChannelConversion(Adc_Cfg_SignalNumber_ten signalNumber_en)
{
    // Assume that the function will be not successful.
    Std_ReturnType retValue_uo = E_NOT_OK;

    if (   (signalNumber_en < ADC_CFG_LAST_SIGNAL_NUMBER)
        && (Adc_Prv_actualConfig_pcst->signalReference_pcst != NULL_PTR))
    {
        Adc_GroupType groupId_uo = Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].groupId_uo;

        if (groupId_uo < Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
        {
            Adc_Rb_HwUnitType hwUnit_en = Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].hwUnit_en;
            Adc_TriggerSourceType trigger_en = Adc_Prv_actualConfig_pcst->groupConfig_pcst[groupId_uo].triggerSource_en;

            // Only for normal units.
            if (   (hwUnit_en != ADC_RB_HW_INVALID_UNIT)
                && (hwUnit_en != ADC_RB_HW_UNIT_BKG)
                && (trigger_en != ADC_TRIGG_SRC_SW))
            {
                retValue_uo = Adc_Cfg_SetChannelConversionImpl(&Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en], STD_ON);
            }
        }
    }

    return retValue_uo;
}

//----------------------------------------------------------------------------
//! \brief Disable conversion of all channels connected to the same HW unit.
//! A call of this function will disable conversion requests to all channels
//! of the whole unit where the specified signal is connected to.
//! Background and software triggered channels are not affected. In this
//! case the function will return E_NOT_OK.
//! \param signalNumber_en - the signal from signal list
//! \pre None
//! \post None
//! \return E_OK if all channels have been disabled, otherwise E_NOT_OK
//----------------------------------------------------------------------------
Std_ReturnType Adc_Rb_DisableAllChannelsFromUnit(Adc_Cfg_SignalNumber_ten signalNumber_en)
{
    // Assume that the function will be not successful.
    Std_ReturnType retValue_uo = E_NOT_OK;

    if (   (signalNumber_en < ADC_CFG_LAST_SIGNAL_NUMBER)
        && (Adc_Prv_actualConfig_pcst->signalReference_pcst != NULL_PTR))
    {
        Adc_GroupType groupId_uo = Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].groupId_uo;

        if (groupId_uo < Adc_Prv_actualConfig_pcst->numberOfGroups_u8)
        {
            Adc_Rb_HwUnitType hwUnit_en = Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en].hwUnit_en;
            Adc_TriggerSourceType trigger_en = Adc_Prv_actualConfig_pcst->groupConfig_pcst[groupId_uo].triggerSource_en;

            // Only for normal units.
            if (   (hwUnit_en != ADC_RB_HW_INVALID_UNIT)
                && (hwUnit_en != ADC_RB_HW_UNIT_BKG)
                && (trigger_en != ADC_TRIGG_SRC_SW))
            {
                retValue_uo = Adc_Cfg_SetChannelConversionImpl(&Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en], STD_OFF);
            }
        }
    }

    return retValue_uo;
}

//----------------------------------------------------------------------------
//! \brief Enable DMA transfer for a configured signal
//! \param signalNumber_en - the signal from signal list
//! \pre None
//! \post None
//! \return E_OK if DMA channel has been enabled, otherwise E_NOT_OK
//----------------------------------------------------------------------------
Std_ReturnType Adc_Rb_EnableDmaChannel(Adc_Cfg_SignalNumber_ten signalNumber_en)
{
    // Assume that the function will be not successful.
    Std_ReturnType retValue_uo = E_NOT_OK;

    // Check if signal identifier is in range and pointer is valid.
    if (   (signalNumber_en < ADC_CFG_LAST_SIGNAL_NUMBER)
        && (Adc_Prv_actualConfig_pcst->signalReference_pcst != NULL_PTR))
    {
        retValue_uo = Adc_Cfg_SetupDmaChannelImpl(&Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en], STD_ON);
    }

    return retValue_uo;
}

//----------------------------------------------------------------------------
//! \brief Disable DMA transfer for a configured signal
//! \param signalNumber_en - the signal from signal list
//! \pre None
//! \post None
//! \return E_OK if DMA channel has been disabled, otherwise E_NOT_OK
//----------------------------------------------------------------------------
Std_ReturnType Adc_Rb_DisableDmaChannel(Adc_Cfg_SignalNumber_ten signalNumber_en)
{
    // Assume that the function will be not successful.
    Std_ReturnType retValue_uo = E_NOT_OK;

    // Check if signal identifier is in range and pointer is valid.
    if (   (signalNumber_en < ADC_CFG_LAST_SIGNAL_NUMBER)
        && (Adc_Prv_actualConfig_pcst->signalReference_pcst != NULL_PTR))
    {
        retValue_uo = Adc_Cfg_SetupDmaChannelImpl(&Adc_Prv_actualConfig_pcst->signalReference_pcst[signalNumber_en], STD_OFF);
    }

    return retValue_uo;
}

//----------------------------------------------------------------------------
//! \brief Check the pointer given to the initialization of the module against
//!        the pointer given as parameter to this function.
//! \param ConfigPtr - Pointer to Adc configuration set (variant post-build)
//! \pre None
//! \post None
//! \return E_OK if pointer matches used configuration, otherwise E_NOT_OK
//----------------------------------------------------------------------------
Std_ReturnType Adc_Rb_MoInitCheck(const Adc_ConfigType* ConfigPtr)
{
    // Note that IFX and JDP specific implementations uses Adc_Prv_actualConfig_pcst, too.
    return (Std_ReturnType)((ConfigPtr == Adc_Prv_actualConfig_pcst) ? E_OK : E_NOT_OK);
}

#define ADC_STOP_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

//- End of Code ---------------------------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
