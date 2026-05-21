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

#ifndef RBA_IOMCUADC_PBCFG_H
#define RBA_IOMCUADC_PBCFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOMCUADC_MEMMAP_H               "rba_IoMcuAdc_MemMap.h"



// Enables/disables the version info API
#define RBA_IOMCUADC_CFG_VERSION_INFO_API                            STD_ON

// Enables/disables the development error detection functionality
#define RBA_IOMCUADC_CFG_DEV_ERROR_DETECT                            STD_ON

// Status of Request Compatibility Tag
// Default value is RBA_IOMCUADC_OLD - It means that the IoSrv package used is lesser than BC : IoSrv / 5.5.0; 0
#define RBA_IOMCUADC_CFG_REQUEST_COMPATIBILITY                       RBA_IOMCUADC_NEW


#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_APP1_I_A             0u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_APP2_I_A             1u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_BattURaw_I_A         2u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_BrkMn_I_A            3u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_E_A_DSBKV            4u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_E_A_KND              5u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_E_A_LBK              6u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_E_A_LDF              7u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_E_A_WG               8u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_HEGO_adS2B1ADCSens   9u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_I_A_CTS              10u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_I_A_IATS1            11u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_I_A_IP1              12u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_I_A_IP2              13u
#define rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_I_A_RAILPS           14u


// Definition for total number of possible Trigger Types
#define RBA_IOMCUADC_NUM_TRIGGER_TYPES                               6u

// Definition for total number of signal entries.
#define RBA_IOMCUADC_NUM_MAX_SIGNAL_ENTRIES                          15u



#define  RBA_IOMCUADC_START_SECTION_VAR_CLEARED_16
#include RBA_IOMCUADC_MEMMAP_H

extern rba_IoMcuAdc_ValueGroupType_tu16 rba_IoMcuAdc_rambuffer[RBA_IOMCUADC_NUM_MAX_SIGNAL_ENTRIES];

#define  RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_16
#include RBA_IOMCUADC_MEMMAP_H


#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H

extern rba_IoMcuAdc_ValueGroupType_tu16* GroupRamIndex_4Cyl[1u]; 

#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED
#include RBA_IOMCUADC_MEMMAP_H



#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_8
#include RBA_IOMCUADC_MEMMAP_H

extern rba_IoMcuAdc_GroupType_tu8 rba_IoMcuAdc_Background_4Cyl[1u];

#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_8
#include RBA_IOMCUADC_MEMMAP_H



// Create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
#define rba_IoMcuAdc_Config                                          rba_IoMcuAdc_ConfigSet_4Cyl



#define  RBA_IOMCUADC_START_SECTION_CONST_32
#include RBA_IOMCUADC_MEMMAP_H

// Prototype declaration of rba_IoMcuAdc_ConfigType for post build variant "rba_IoMcuAdc_ConfigSet_4Cyl"
extern const rba_IoMcuAdc_ConfigType rba_IoMcuAdc_ConfigSet_4Cyl;

#define  RBA_IOMCUADC_STOP_SECTION_CONST_32
#include RBA_IOMCUADC_MEMMAP_H



#define  RBA_IOMCUADC_START_SECTION_CODE_NORMAL
#include RBA_IOMCUADC_MEMMAP_H

// Prototype declaration of callback function and GroupNotification in "rba_IoMcuAdc_ConfigSet_4Cyl"
void rba_IoMcuCB_AdcGroup_Id00_4Cyl(void);

#define  RBA_IOMCUADC_STOP_SECTION_CODE_NORMAL
#include RBA_IOMCUADC_MEMMAP_H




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
