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


#ifndef RBA_IOMCUADC_TYPES_H
#define RBA_IOMCUADC_TYPES_H

#include "Adc.h"

typedef uint8  rba_IoMcuAdc_GroupType_tu8;                         // Type for group selection
typedef sint16 rba_IoMcuAdc_stSignal_ts16;                         // Type for Returning Normalisation Values
typedef uint16 rba_IoMcuAdc_idSignal_tu16;                         // Type for Signal ID
typedef uint16 rba_IoMcuAdc_stSignal_tu16;                         // Type for Adc return value on input signals
typedef uint32 rba_IoMcuAdc_stSignal_tu32;                         // Type for return value on internal function call
typedef uint16 rba_IoMcuAdc_ValueGroupType_tu16;                   // Type for the Rambuffer or Databuffer pointers
typedef uint8  rba_IoMcuAdc_StreamNumSample_tu8;                   // Type for No. of ADC values to be acquired per channel

// Type for current status of conversion of the requested ADC Channel group.
typedef enum
{
  rba_IoMcuAdc_stConversionIdle_e            = 0,
  rba_IoMcuAdc_stConversionBusy_e            = 1,
  rba_IoMcuAdc_stConversionCompleted_e       = 2,
  rba_IoMcuAdc_stConversionStreamCompleted_e = 3
} rba_IoMcuAdc_StatusType_ten;

// Type for defining the access mode of the requested Signal
typedef enum
{
  rba_IoMcuAdc_Notdefined            = 0,
  rba_IoMcuAdc_Normal_mode           = 1,
  rba_IoMcuAdc_Directregister_mode   = 2,
  rba_IoMcuAdc_Dma_Transfer_mode     = 3
} rba_IoMcuAdc_Accessmode_ten;

// Type for defining the trigger type of the requested Signal
typedef enum
{
    ADC_Timer_Trigger1              = 0,
    ADC_Timer_Trigger2              = 1,
    ADC_Event_Trigger1              = 2,
    ADC_Event_Trigger2              = 3,
    Background                      = 4,
    Software                        = 5,
    ADC_NotUsed                     = 6
}rba_IoMcuAdc_TriggerType_ten;

// Definition of datatype that is used in rba_IoMcuAdc layer
// Type for describing the signal configuration (only the parts which are relevant to rba_IoMcuAdc layer)
typedef struct
{
  uint8                               groupid;                     // Group ID to which the signal belongs to
  uint8                               xResolution_u8;              // Resolution
  uint16*                             signalrambuffer_pu16;        // Pointer to each signal RAM buffer location
  Adc_Cfg_SignalNumber_ten            idSignal_ten;                // Index of the Signal in the Adc driver
  rba_IoMcuAdc_Accessmode_ten         accessmode;                  // Accessmode
  rba_IoMcuAdc_TriggerType_ten        triggerType;                 // Trigger Type
 }rba_IoMcuAdc_SigGrpConfig_tst;

// Type for Trigger Info
typedef struct
{
  uint8                             totalno_u8;          // Total number of groups present for a particular Trigger Type
  rba_IoMcuAdc_GroupType_tu8*       groupindex_u8;       // Group index for each trigger type
  rba_IoMcuAdc_TriggerType_ten      groupTriggerType_en; // Trigger Type
}rba_IoMcuAdc_Trigger_tst;

// Consolidated Type for rba_IoMcuAdc Configuration - To be used in PBcfg header file
typedef struct
{
  uint8                               totalno_groups_u8;           // Total number of groups
  rba_IoMcuAdc_Trigger_tst*           rba_IoMcu_trigger_ptst;      // Pointer to the Trigger Info
  rba_IoMcuAdc_ValueGroupType_tu16**  groupRamindex_u16;           // Rambuffer or Databuffer pointer
  rba_IoMcuAdc_SigGrpConfig_tst*      rba_IoMcu_SigGrp_ptst;       // Pointer to the signal configuration
}rba_IoMcuAdc_ConfigType;


#endif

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
