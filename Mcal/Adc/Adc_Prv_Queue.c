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


//- Includes ------------------------------------------------------------------

#include "Adc_Prv_Queue.h"

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)

//- Macros --------------------------------------------------------------------

//- Typedefs ------------------------------------------------------------------

//- Variables -----------------------------------------------------------------

//! \brief The job queue for software queuing.
#define ADC_START_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"
static Adc_Prv_Queue_unitJobQueue_t Adc_Prv_Queue_unitJobQueue_st[ADC_RB_HW_UNIT_ENTRIES];
#define ADC_STOP_SECTION_VAR_INIT_32
#include "Adc_MemMap.h"

//- Local functions -----------------------------------------------------------

#define ADC_START_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

static void Adc_Prv_Queue_InsertOnTop(Adc_Prv_Queue_unitJobQueue_t* unitJobQueue_pst, const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    // Move all groups one position up.
    const Adc_Cfg_GroupConfigType** readGroupConfig_ppst = &unitJobQueue_pst->queuedGroupConfig_pst[ADC_PRV_QUEUE_UNIT_JOB_QUEUE_LENGTH - 2u];
    const Adc_Cfg_GroupConfigType** writeGroupConfig_ppst = &unitJobQueue_pst->queuedGroupConfig_pst[ADC_PRV_QUEUE_UNIT_JOB_QUEUE_LENGTH - 1u];
    while (readGroupConfig_ppst >= &unitJobQueue_pst->queuedGroupConfig_pst[0])
    {
        *writeGroupConfig_ppst = *readGroupConfig_ppst;
        writeGroupConfig_ppst--;
        readGroupConfig_ppst--;
    }
    // Queue index is 0 now, add group as next processed group here.
    unitJobQueue_pst->queuedGroupConfig_pst[0] = groupConfig_pcst;
    unitJobQueue_pst->queueCount++;
}

//- Functions -----------------------------------------------------------------

//----------------------------------------------------------------------------
//! \brief Initialization of all queues.
//! \param None
//! \pre None
//! \post Queues of all hardware units filled with default values.
//! \return Number of conversions in queue.
//----------------------------------------------------------------------------
void Adc_Prv_Queue_Init(void)
{
    Adc_Rb_HwUnitType hwUnit_uo;

    /* MR12 RULE 10.1 VIOLATION: Enum is used as operand, consecutive handling of units is guaranteed. */
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
    // DEV2 uses even channels only.
    for (hwUnit_uo = ADC_RB_HW_UNIT0; hwUnit_uo < ADC_RB_HW_UNIT_ENTRIES; hwUnit_uo += 2u)
#else
    for (hwUnit_uo = ADC_RB_HW_UNIT0; hwUnit_uo < ADC_RB_HW_UNIT_ENTRIES; hwUnit_uo++)
#endif
    {
        uint8 jobQueueIndex_u8;
        Adc_Prv_Queue_unitJobQueue_t* unitJobQueue_pst = &Adc_Prv_Queue_unitJobQueue_st[hwUnit_uo];
        unitJobQueue_pst->queueCount = 0;
        unitJobQueue_pst->jobState = ADC_PRV_QUEUE_UNIT_JOB_IDLE;
        unitJobQueue_pst->activeGroupConfig_pcst = NULL_PTR;
        for (jobQueueIndex_u8 = 0; jobQueueIndex_u8 < ADC_PRV_QUEUE_UNIT_JOB_QUEUE_LENGTH; jobQueueIndex_u8++)
        {
            unitJobQueue_pst->queuedGroupConfig_pst[jobQueueIndex_u8] = NULL_PTR;
        }
    }
}

//----------------------------------------------------------------------------
//! \brief Simple access to queue entries.
//! \param groupConfig_pcst - Pointer to the related group.
//! \pre None
//! \post None
//! \return Number of conversions in queue.
//----------------------------------------------------------------------------
uint8 Adc_Prv_Queue_GetCount(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    return Adc_Prv_Queue_unitJobQueue_st[groupConfig_pcst->hwUnit_en].queueCount;
}

//----------------------------------------------------------------------------
//! \brief Simple access to queue state.
//! \param groupConfig_pcst - Pointer to the related group.
//! \pre None
//! \post None
//! \return Queue state.
//----------------------------------------------------------------------------
Adc_Prv_Queue_JobState_t Adc_Prv_Queue_GetState(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    return Adc_Prv_Queue_unitJobQueue_st[groupConfig_pcst->hwUnit_en].jobState;
}

//----------------------------------------------------------------------------
//! \brief Check queue for group entry.
//! \param groupConfig_pcst - Pointer to the related group.
//! \pre None
//! \post None
//! \return E_OK if group is inside queue.
//!
//! \note This function has to be called inside locked code section only.
//----------------------------------------------------------------------------
Std_ReturnType Adc_Prv_Queue_HasEntry(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    Std_ReturnType retValue_uo = E_NOT_OK;
    Adc_Rb_HwUnitType hwUnit_uo = groupConfig_pcst->hwUnit_en;
    Adc_Prv_Queue_unitJobQueue_t* unitJobQueue_pst = &Adc_Prv_Queue_unitJobQueue_st[hwUnit_uo];

    if (unitJobQueue_pst->queueCount > 0u)
    {
        // Remove group and fill the gaps with following entries.
        uint8 readIndex_u8 = 0;
        for (readIndex_u8 = 0; readIndex_u8 < ADC_PRV_QUEUE_UNIT_JOB_QUEUE_LENGTH; readIndex_u8++)
        {
            if (unitJobQueue_pst->queuedGroupConfig_pst[readIndex_u8] == groupConfig_pcst)
            {
                retValue_uo = E_OK;
                break;
            }
        }
    }
    return retValue_uo;
}

//----------------------------------------------------------------------------
//! \brief Check if group is used in current conversion.
//! \param groupConfig_pcst - Pointer to the related group.
//! \pre None
//! \post None
//! \return E_OK if group is in conversion.
//!
//! \note This function has to be called inside locked code section only.
//----------------------------------------------------------------------------
Std_ReturnType Adc_Prv_Queue_IsConversionActive(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    Std_ReturnType retValue_uo = E_NOT_OK;
    Adc_Rb_HwUnitType hwUnit_uo = groupConfig_pcst->hwUnit_en;
    Adc_Prv_Queue_unitJobQueue_t* unitJobQueue_pst = &Adc_Prv_Queue_unitJobQueue_st[hwUnit_uo];

    // Simple compare is ok, job queue entry is NULL if there is no conversion running.
    if (unitJobQueue_pst->activeGroupConfig_pcst == groupConfig_pcst)
    {
        retValue_uo = E_OK;
    }
    return retValue_uo;
}

//----------------------------------------------------------------------------
//! \brief Queue processing after start conversion.
//! \param groupConfig_pcst - Pointer to the related group.
//! \pre None
//! \post None
//! \return Action which has to be done by calling function.
//!
//! \note This function has to be called inside locked code section only.
//----------------------------------------------------------------------------
Adc_Prv_Queue_NextAction_t Adc_Prv_Queue_AddEntry(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    Adc_Prv_Queue_NextAction_t retNextAction_en = ADC_PRV_QUEUE_ACTION_NOTHING;
    Adc_Rb_HwUnitType hwUnit_uo = groupConfig_pcst->hwUnit_en;
    Adc_Prv_Queue_unitJobQueue_t* unitJobQueue_pst = &Adc_Prv_Queue_unitJobQueue_st[hwUnit_uo];

    // Continuous mode is forbidden for use in queue.
    if (groupConfig_pcst->groupConvMode_en != ADC_CONV_MODE_CONTINUOUS)
    {
        // If the queue is empty the job may start immediately.
        if ((unitJobQueue_pst->jobState == ADC_PRV_QUEUE_UNIT_JOB_IDLE) || (unitJobQueue_pst->jobState == ADC_PRV_QUEUE_UNIT_JOB_ABORTED))
        {
            unitJobQueue_pst->activeGroupConfig_pcst = groupConfig_pcst;
            unitJobQueue_pst->jobState = ADC_PRV_QUEUE_UNIT_JOB_RUNNING;
            retNextAction_en = ADC_PRV_QUEUE_ACTION_START;
        }
        else
        {
            // Queue must not overflow.
            if (unitJobQueue_pst->queueCount < (ADC_PRV_QUEUE_UNIT_JOB_QUEUE_LENGTH - 1u))
            {
                if (groupConfig_pcst->priority_en == ADC_PRV_PRIORITY_HIGH)
                {
                    Adc_Prv_Queue_InsertOnTop(unitJobQueue_pst, groupConfig_pcst);
                }
                else
                {
                    // Insert on bottom.
                    unitJobQueue_pst->queuedGroupConfig_pst[unitJobQueue_pst->queueCount] = groupConfig_pcst;
                    unitJobQueue_pst->queueCount++;
                }
            }
        }
    }
    return retNextAction_en;
}

//----------------------------------------------------------------------------
//! \brief Queue processing after stop conversion.
//! \param groupConfig_pcst - Pointer to the related group.
//! \pre None
//! \post None
//! \return Action which has to be done by calling function.
//!
//! \note This function has to be called inside locked code section only.
//----------------------------------------------------------------------------
Adc_Prv_Queue_NextAction_t Adc_Prv_Queue_RemoveEntry(const Adc_Cfg_GroupConfigType* groupConfig_pcst)
{
    Adc_Prv_Queue_NextAction_t retNextAction_en = ADC_PRV_QUEUE_ACTION_NOTHING;
    Adc_Rb_HwUnitType hwUnit_uo = groupConfig_pcst->hwUnit_en;
    Adc_Prv_Queue_unitJobQueue_t* unitJobQueue_pst = &Adc_Prv_Queue_unitJobQueue_st[hwUnit_uo];

    // If queue has entries remove it.
    if (unitJobQueue_pst->queueCount > 0)
    {
        // Remove group and fill the gaps with following entries.
        uint8 readIndex_u8 = 0;
        uint8 writeIndex_u8 = 0;
        boolean doCopy_b = FALSE;
        for (readIndex_u8 = 0; readIndex_u8 < ADC_PRV_QUEUE_UNIT_JOB_QUEUE_LENGTH; readIndex_u8++, writeIndex_u8++)
        {
            if (unitJobQueue_pst->queuedGroupConfig_pst[readIndex_u8] == groupConfig_pcst)
            {
                /* MR12 RULE 14.2 VIOLATION: Loop control variable incremented, must not copy own content. */
                readIndex_u8++;
                doCopy_b = TRUE;
            }
            if (doCopy_b && (readIndex_u8 < (ADC_PRV_QUEUE_UNIT_JOB_QUEUE_LENGTH - 1u)))
            {
                unitJobQueue_pst->queuedGroupConfig_pst[writeIndex_u8] = unitJobQueue_pst->queuedGroupConfig_pst[readIndex_u8];
            }
        }
        // Remove final entry. This ensures the clearing from the bottom.
        unitJobQueue_pst->queuedGroupConfig_pst[writeIndex_u8] = NULL_PTR;

        unitJobQueue_pst->queueCount--;
    }

    // If job is just running it has to be stopped.
    if (unitJobQueue_pst->activeGroupConfig_pcst == groupConfig_pcst)
    {
        if (unitJobQueue_pst->jobState == ADC_PRV_QUEUE_UNIT_JOB_RUNNING)
        {
            // The active group has to be substituted.
            unitJobQueue_pst->jobState = ADC_PRV_QUEUE_UNIT_JOB_ABORTED;
            retNextAction_en = ADC_PRV_QUEUE_ACTION_STOP;
        }
    }

    return retNextAction_en;
}

//----------------------------------------------------------------------------
//! \brief Queue processing after finished conversion (interrupt).
//! \param hwUnit_uo - The related hardware unit.
//! \pre None
//! \post None
//! \return NULL_PTR if there is no further conversion to be done.
//! \return Pointer to group which has to be converted next.
//!
//! \note This function has to be called inside locked code section only.
//----------------------------------------------------------------------------
const Adc_Cfg_GroupConfigType* Adc_Prv_Queue_Next(Adc_Rb_HwUnitType hwUnit_uo)
{
    const Adc_Cfg_GroupConfigType* retGroupConfigType_pcst = NULL_PTR;
    Adc_Prv_Queue_unitJobQueue_t* unitJobQueue_pst = &Adc_Prv_Queue_unitJobQueue_st[hwUnit_uo];

    // If queue has more entries enter next conversion entry.
    if (unitJobQueue_pst->queueCount > 0u)
    {
        uint8 copyIndex_u8;

        // Fill next entry to active state.
        retGroupConfigType_pcst = unitJobQueue_pst->queuedGroupConfig_pst[0];
        unitJobQueue_pst->activeGroupConfig_pcst = unitJobQueue_pst->queuedGroupConfig_pst[0];

        // Shift list and clear last entry.
        for (copyIndex_u8 = 0; copyIndex_u8 < (ADC_PRV_QUEUE_UNIT_JOB_QUEUE_LENGTH - 1u); copyIndex_u8++)
        {
            unitJobQueue_pst->queuedGroupConfig_pst[copyIndex_u8] = unitJobQueue_pst->queuedGroupConfig_pst[copyIndex_u8 + 1u];
        }
        unitJobQueue_pst->queuedGroupConfig_pst[copyIndex_u8] = NULL_PTR;

        unitJobQueue_pst->queueCount--;
    }
    else
    {
        // Conversion finished.
        unitJobQueue_pst->jobState = ADC_PRV_QUEUE_UNIT_JOB_IDLE;
        unitJobQueue_pst->activeGroupConfig_pcst = NULL_PTR;             // (Not required.)
    }
    return retGroupConfigType_pcst;
}

#define ADC_STOP_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

#endif // ADC_CFG_ENABLE_QUEUING

//- End of Code ---------------------------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
