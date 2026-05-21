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

#ifndef ADC_PRV_QUEUE_H
#define ADC_PRV_QUEUE_H

//- Includes ------------------------------------------------------------------

#include "Adc_Prv_Types.h"
#include "Adc_Cfg.h"

#if (ADC_CFG_ENABLE_QUEUING == STD_ON)

//- Macros --------------------------------------------------------------------

// Definition for the job queue
#define ADC_PRV_QUEUE_UNIT_JOB_QUEUE_LENGTH    4u

//- Typedefs ------------------------------------------------------------------

typedef enum
{
    ADC_PRV_QUEUE_UNIT_JOB_IDLE,                            // Queue is empty, no job is running.
    ADC_PRV_QUEUE_UNIT_JOB_RUNNING,
    ADC_PRV_QUEUE_UNIT_JOB_ABORTED
} Adc_Prv_Queue_JobState_t;

typedef enum
{
    ADC_PRV_QUEUE_ACTION_NOTHING,
    ADC_PRV_QUEUE_ACTION_START,                             // Requires conversion start.
    ADC_PRV_QUEUE_ACTION_STOP                               // Requires conversion stop.
} Adc_Prv_Queue_NextAction_t;

//! \brief The job queue for software triggered conversions. Every HW unit has
//! this queue to ensure that multiple conversions can be kicked off by application.
typedef struct
{
    uint8                           queueCount;             // The number of queued conversion jobs.
    Adc_Prv_Queue_JobState_t        jobState;               // The state of the active group.

    const Adc_Cfg_GroupConfigType*  activeGroupConfig_pcst; // The active SW conversion group.

    // The queue of waiting conversion groups.
    const Adc_Cfg_GroupConfigType*  queuedGroupConfig_pst[ADC_PRV_QUEUE_UNIT_JOB_QUEUE_LENGTH];

} Adc_Prv_Queue_unitJobQueue_t;

//- Variables -----------------------------------------------------------------

//- Functions -----------------------------------------------------------------

#define ADC_START_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

extern void Adc_Prv_Queue_Init(void);
extern uint8 Adc_Prv_Queue_GetCount(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern Adc_Prv_Queue_JobState_t Adc_Prv_Queue_GetState(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern Std_ReturnType Adc_Prv_Queue_HasEntry(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern Std_ReturnType Adc_Prv_Queue_IsConversionActive(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern Adc_Prv_Queue_NextAction_t Adc_Prv_Queue_AddEntry(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern Adc_Prv_Queue_NextAction_t Adc_Prv_Queue_RemoveEntry(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern const Adc_Cfg_GroupConfigType* Adc_Prv_Queue_Next(Adc_Rb_HwUnitType hwUnit_uo);

#define ADC_STOP_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"


#endif // ADC_CFG_ENABLE_QUEUING
#endif // ADC_PRV_QUEUE_H

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
