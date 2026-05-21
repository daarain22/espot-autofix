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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoMcuAdc.h"
#include "Det.h"
//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUADC_START_SECTION_VAR_CLEARED_16
#include RBA_IOMCUADC_MEMMAP_H

rba_IoMcuAdc_ValueGroupType_tu16 rba_IoMcuAdc_rambuffer[RBA_IOMCUADC_NUM_MAX_SIGNAL_ENTRIES];

#define  RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_16
#include RBA_IOMCUADC_MEMMAP_H



#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H

// Array definition to hold the information of RAM initial address location in dataset "rba_IoMcuAdc_ConfigSet_4Cyl"
rba_IoMcuAdc_ValueGroupType_tu16* GroupRamIndex_4Cyl[1u] = 
{
  &rba_IoMcuAdc_rambuffer[0u],
};

#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H



#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H

// Array of descriptors of all signals used in data set "rba_IoMcuAdc_ConfigSet_4Cyl"
static rba_IoMcuAdc_SigGrpConfig_tst rba_IoMcuAdc_ConfigSet_4CylSigGrpDescs_ast[15u] =
{
    {
        // Signal "APP1_I_A"
        0u,                                       // Group ID of the Signal
        10u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[2u],              // RAM Buffer Location
        Adc_APP1_I_A,                             // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "APP2_I_A"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[3u],              // RAM Buffer Location
        Adc_APP2_I_A,                             // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "BattURaw_I_A"
        0u,                                       // Group ID of the Signal
        10u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[1u],              // RAM Buffer Location
        Adc_BattURaw_I_A,                         // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "BrkMn_I_A"
        0u,                                       // Group ID of the Signal
        10u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[12u],             // RAM Buffer Location
        Adc_BrkMn_I_A,                            // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "E_A_DSBKV"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[14u],             // RAM Buffer Location
        Adc_E_A_DSBKV,                            // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "E_A_KND"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[7u],              // RAM Buffer Location
        Adc_E_A_KND,                              // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "E_A_LBK"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[10u],             // RAM Buffer Location
        Adc_E_A_LBK,                              // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "E_A_LDF"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[8u],              // RAM Buffer Location
        Adc_E_A_LDF,                              // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "E_A_WG"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[13u],             // RAM Buffer Location
        Adc_E_A_WG,                               // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "HEGO_adS2B1ADCSens"
        0u,                                       // Group ID of the Signal
        10u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[11u],             // RAM Buffer Location
        Adc_HEGO_adS2B1ADCSens,                   // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "I_A_CTS"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[0u],              // RAM Buffer Location
        Adc_I_A_CTS,                              // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "I_A_IATS1"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[4u],              // RAM Buffer Location
        Adc_I_A_IATS1,                            // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "I_A_IP1"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[9u],              // RAM Buffer Location
        Adc_I_A_IP1,                              // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "I_A_IP2"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[6u],              // RAM Buffer Location
        Adc_I_A_IP2,                              // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    },
    {
        // Signal "I_A_RAILPS"
        0u,                                       // Group ID of the Signal
        12u,                                      // Resolution
        &rba_IoMcuAdc_rambuffer[5u],              // RAM Buffer Location
        Adc_I_A_RAILPS,                           // Index of the signal in the Adc driver
        rba_IoMcuAdc_Normal_mode,                 // Accessmode
        Background,                               // Trigger Type
    }
};
#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H



#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_8 
#include RBA_IOMCUADC_MEMMAP_H 

//Array definition to hold the information of indices that is assigned to each trigger type in "rba_IoMcuAdc_ConfigSet_4Cyl"
rba_IoSigAdc_GroupType_tu8 rba_IoMcuAdc_Background_4Cyl[1u] = {0u};

#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_8
#include RBA_IOMCUADC_MEMMAP_H



#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED 
#include RBA_IOMCUADC_MEMMAP_H
// Array to hold the Trigger type info in "rba_IoMcuAdc_ConfigSet_4Cyl"
static rba_IoMcuAdc_Trigger_tst rba_IoMcuAdc_ConfigSet_4CylTrigger_acst[RBA_IOMCUADC_NUM_TRIGGER_TYPES]=
{
  {
    1u,
    rba_IoMcuAdc_Background_4Cyl,
    Background
  },
  {
    0u,
    NULL_PTR,
    ADC_Timer_Trigger1
  },
  {
    0u,
    NULL_PTR,
    ADC_Timer_Trigger2
  },
  {
    0u,
    NULL_PTR,
    ADC_Event_Trigger1
  },
  {
    0u,
    NULL_PTR,
    ADC_Event_Trigger2
  },
  {
    0u,
    NULL_PTR,
    Software
  }
};

#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED 
#include RBA_IOMCUADC_MEMMAP_H



#define  RBA_IOMCUADC_START_SECTION_CONST_32 
#include RBA_IOMCUADC_MEMMAP_H

// Group info that is relevant for the initialization function of rba_IoMcuAdc in "rba_IoMcuAdc_ConfigSet_4Cyl"
const rba_IoMcuAdc_ConfigType rba_IoMcuAdc_ConfigSet_4Cyl =
{
    1u,
    rba_IoMcuAdc_ConfigSet_4CylTrigger_acst,
    GroupRamIndex_4Cyl,
    rba_IoMcuAdc_ConfigSet_4CylSigGrpDescs_ast
};

#define  RBA_IOMCUADC_STOP_SECTION_CONST_32 
#include RBA_IOMCUADC_MEMMAP_H




#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H

const rba_IoMcuAdc_ConfigType * rba_IoMcuAdc_GrpInfoConfigSetList_acpcst[1]=
{
    &rba_IoMcuAdc_ConfigSet_4Cyl
};

#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H



#define  RBA_IOMCUADC_START_SECTION_CODE_NORMAL
#include RBA_IOMCUADC_MEMMAP_H
// Function definition of Group Notification function in "rba_IoMcuAdc_ConfigSet_4Cyl"

void rba_IoMcuCB_AdcGroup_Id00_4Cyl(void)
{
 // AdcGroup_Id00 : No Callback Configured for this group 
}


#define  RBA_IOMCUADC_STOP_SECTION_CODE_NORMAL
#include RBA_IOMCUADC_MEMMAP_H


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
