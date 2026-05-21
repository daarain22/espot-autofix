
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


/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: AR40_COMMON.18.0.1;0		Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1	Tool Version
 * $Model______: 2.0.2.1					ECU Parameter Definition Version
 *
 </VersionHead>*/



/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* CanDriver Header */
#include "rba_Can.h"
/* This header file is included for Canif HRH handle reference values*/
#include "CanIf_Cfg.h"
/* Import CanIf Callback functions */
#include "CanIf_Cbk.h"






/* TC27xx CPU registers */
#include "rba_Can_Reg.h"

#include "rba_Can_Prv.h"
#include "Can_Cfg.h"
/* SchM file included. Needed incase of Calibration */
#include "rba_Can_Cfg_SchM.h"

#define RBA_CAN_START_SEC_DEFAULT_CONST_32
#include "rba_Can_MemMap.h"

/* CAN Driver Controller Base Address */

const uint32 rba_Can_NodeBA[6] = {0xF0018200UL, 0xF0018300UL, 0xF0018400UL, 0xF0018500UL, 0xF0028200UL, 0xF0028300UL };

#define RBA_CAN_STOP_SEC_DEFAULT_CONST_32
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CONST_8
#include "rba_Can_MemMap.h"

const uint8 rba_Can_Length2Dlc_au8[65] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 9, 9, 9, 10, 10, 10, 10, 11, 11, 11, 11, 12, 12, 12, 12,
                                           13, 13, 13, 13, 13, 13, 13, 13, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14,
                                           14, 14, 14, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15 };

const uint8 rba_Can_Dlc2Length_au8[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 20, 24, 32, 48, 64 };

const uint8 rba_Can_Dlc2LengthInWords_au8[16] = { 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 4, 5, 6, 8, 12, 16 };

#define RBA_CAN_STOP_SEC_DEFAULT_CONST_8
#include "rba_Can_MemMap.h"




#define RBA_CAN_START_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"


static Can_IdType SchM_CData_Can_Can_NMH_Motor_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_NMH_Motor_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_NMH_Motor_CanId();
}


static Can_IdType SchM_CData_Can_Can_NMH_Rx_frames_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_NMH_Rx_frames_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_NMH_Rx_frames_CanId();
}


static Can_IdType SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7DF_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7DF_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7DF_CanId();
}


static Can_IdType SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7E0_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7E0_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7E0_CanId();
}


static Can_IdType SchM_CData_Can_Can_OBD_ON_CAN_Tx_0x7E8_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_OBD_ON_CAN_Tx_0x7E8_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_OBD_ON_CAN_Tx_0x7E8_CanId();
}


static Can_IdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F1_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F1_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F1_CanId();
}


static Can_IdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F4_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F4_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F4_CanId();
}


static Can_IdType SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_CanId();
}


static Can_IdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x441_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x441_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x441_CanId();
}


static Can_IdType SchM_CData_Can_Can_XcpRx_Cmd_APPL_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_XcpRx_Cmd_APPL_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_XcpRx_Cmd_APPL_CanId();
}


static Can_IdType SchM_CData_Can_Can_XcpTx_Var_APPL_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_XcpTx_Var_APPL_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_XcpTx_Var_APPL_CanId();
}


static Can_IdType SchM_CData_Can_Can_XcpRx_Cmd_PT_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_XcpRx_Cmd_PT_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_XcpRx_Cmd_PT_CanId();
}


static Can_IdType SchM_CData_Can_Can_XcpTx_Var_PT_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_XcpTx_Var_PT_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_XcpTx_Var_PT_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_ESP_05_RX_0_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_ESP_05_RX_0_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_ESP_05_RX_0_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_LWI_01_RX_1_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_LWI_01_RX_1_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_LWI_01_RX_1_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_EPB_01_RX_2_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_EPB_01_RX_2_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_EPB_01_RX_2_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_SCU_01_RX_3_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_SCU_01_RX_3_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_SCU_01_RX_3_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_STH_01_RX_4_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_STH_01_RX_4_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_STH_01_RX_4_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Airbag_02_RX_5_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Airbag_02_RX_5_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Airbag_02_RX_5_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Klemmen_Status_01_RX_6_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Klemmen_Status_01_RX_6_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Klemmen_Status_01_RX_6_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Gateway_05_RX_7_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Gateway_05_RX_7_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Gateway_05_RX_7_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Einheiten_01_RX_8_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Einheiten_01_RX_8_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Einheiten_01_RX_8_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Gateway_11_RX_9_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Gateway_11_RX_9_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Gateway_11_RX_9_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Getriebe_04_RX_10_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Getriebe_04_RX_10_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Getriebe_04_RX_10_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Airbag_01_RX_11_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Airbag_01_RX_11_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Airbag_01_RX_11_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Getriebe_02_RX_12_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Getriebe_02_RX_12_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Getriebe_02_RX_12_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_LS_01_RX_13_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_LS_01_RX_13_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_LS_01_RX_13_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Getriebe_01_RX_14_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Getriebe_01_RX_14_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Getriebe_01_RX_14_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_ACC_01_RX_15_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_ACC_01_RX_15_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_ACC_01_RX_15_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Klima_01_RX_16_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Klima_01_RX_16_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Klima_01_RX_16_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Licht_hinten_01_RX_17_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Licht_hinten_01_RX_17_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Licht_hinten_01_RX_17_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Kessy_02_RX_18_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Kessy_02_RX_18_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Kessy_02_RX_18_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_BEM_01_RX_19_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_BEM_01_RX_19_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_BEM_01_RX_19_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Kombi_01_RX_20_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Kombi_01_RX_20_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Kombi_01_RX_20_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Kombi_02_RX_21_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Kombi_02_RX_21_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Kombi_02_RX_21_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Diagnose_01_RX_22_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Diagnose_01_RX_22_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Diagnose_01_RX_22_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Getriebe_03_RX_23_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Getriebe_03_RX_23_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Getriebe_03_RX_23_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_ESP_02_RX_24_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_ESP_02_RX_24_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_ESP_02_RX_24_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Anhaenger_01_RX_25_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Anhaenger_01_RX_25_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Anhaenger_01_RX_25_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_ESP_03_RX_26_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_ESP_03_RX_26_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_ESP_03_RX_26_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_OBD_Tankgeber_01_RX_27_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_OBD_Tankgeber_01_RX_27_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_OBD_Tankgeber_01_RX_27_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_ESP_01_RX_28_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_ESP_01_RX_28_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_ESP_01_RX_28_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Charisma_01_RX_29_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Charisma_01_RX_29_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Charisma_01_RX_29_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_Code_01_TX_0_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_Code_01_TX_0_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Motor_Code_01_TX_0_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_08_TX_1_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_08_TX_1_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Motor_08_TX_1_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_04_TX_2_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_04_TX_2_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Motor_04_TX_2_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_05_TX_3_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_05_TX_3_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Motor_05_TX_3_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_WIV_01_TX_4_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_WIV_01_TX_4_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_WIV_01_TX_4_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_01_TX_5_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_01_TX_5_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Motor_01_TX_5_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_07_TX_6_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_07_TX_6_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Motor_07_TX_6_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_03_TX_7_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_03_TX_7_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Motor_03_TX_7_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_TSK_03_TX_8_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_TSK_03_TX_8_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_TSK_03_TX_8_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_TSK_04_TX_9_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_TSK_04_TX_9_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_TSK_04_TX_9_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_09_TX_10_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_09_TX_10_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Motor_09_TX_10_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_06_TX_11_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_06_TX_11_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Motor_06_TX_11_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_02_TX_12_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_Motor_02_TX_12_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_Motor_02_TX_12_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_WBA_01_TX_13_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_WBA_01_TX_13_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_WBA_01_TX_13_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_OBD_01_TX_14_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_OBD_01_TX_14_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_OBD_01_TX_14_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_TSK_02_TX_15_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_TSK_02_TX_15_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_TSK_02_TX_15_CanId();
}


static Can_IdType SchM_CData_Can_Can_CanHwObject_TSK_01_TX_16_CanId_Func(void);
static Can_IdType SchM_CData_Can_Can_CanHwObject_TSK_01_TX_16_CanId_Func(void)
{
    return (Can_IdType)SchM_CData_Can_Can_CanHwObject_TSK_01_TX_16_CanId();
}


static Can_AcceptanceMask SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func(void);
static Can_AcceptanceMask SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func(void)
{
    return (Can_AcceptanceMask)SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask();
}


static Can_AcceptanceMask Can_Filtermask_default_Standard_CanFiltermask_Func(void);
static Can_AcceptanceMask Can_Filtermask_default_Standard_CanFiltermask_Func(void)
{
    return (Can_AcceptanceMask)RBA_CAN_STD_ID_MASK;
}

#define RBA_CAN_STOP_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include "rba_Can_MemMap.h"


/* Hardware handle configuration for CAN */
static const Can_HardwareHandleType_tst  Can_HrdHndlTable_acst_0[] =
{
 /*      CanId   	FilterMask     Handle       BufferID          Node        Direction       CanIdType       CanIfHrh       Mcan_Support\McanR_Support      Interrupt   
 */

	{	&SchM_CData_Can_Can_NMH_Motor_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)NMH_Motor,        0,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			18,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Motor_Code_01_TX_0_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Motor_Code_01_TX_0,        5,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			15,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Motor_08_TX_1_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Motor_08_TX_1,        6,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			2,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Motor_04_TX_2_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Motor_04_TX_2,        7,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			4,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Motor_05_TX_3_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Motor_05_TX_3,        8,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			8,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_WIV_01_TX_4_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_WIV_01_TX_4,        9,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			16,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Motor_01_TX_5_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Motor_01_TX_5,        10,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			0,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Motor_07_TX_6_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Motor_07_TX_6,        11,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			14,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Motor_03_TX_7_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Motor_03_TX_7,        12,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			3,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_TSK_03_TX_8_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_TSK_03_TX_8,        13,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			9,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_TSK_04_TX_9_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_TSK_04_TX_9,        14,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			7,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Motor_09_TX_10_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Motor_09_TX_10,        15,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			17,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Motor_06_TX_11_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Motor_06_TX_11,        16,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			12,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Motor_02_TX_12_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Motor_02_TX_12,        17,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			1,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_WBA_01_TX_13_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_WBA_01_TX_13,        18,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			10,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_OBD_01_TX_14_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_OBD_01_TX_14,        19,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			11,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_TSK_02_TX_15_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_TSK_02_TX_15,        20,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			6,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_TSK_01_TX_16_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_TSK_01_TX_16,        21,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			5,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_OBD_ON_CAN_Tx_0x7E8_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)OBD_ON_CAN_Tx_0x7E8,        1,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			19,       RBA_CAN_MCAN_SUPPORT,  		TRUE  },
	{	&SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)UDS_ON_CAN_Tx_0x612,        2,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			13,       RBA_CAN_MCAN_SUPPORT,  		TRUE  },
	{	&SchM_CData_Can_Can_XcpTx_Var_APPL_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)XcpTx_Var_APPL,        3,        (uint8) Can_APPL_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			21,       RBA_CAN_MCAN_SUPPORT,  		TRUE  },
	{	&SchM_CData_Can_Can_XcpTx_Var_PT_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)XcpTx_Var_PT,        4,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_TX,   	 CAN_STD,			21,       RBA_CAN_MCAN_SUPPORT,  		TRUE  },
	{	&SchM_CData_Can_Can_NMH_Rx_frames_CanId_Func,         &Can_Filtermask_default_Standard_CanFiltermask_Func,	     (Can_HwHandleType)NMH_Rx_frames,        22,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_NMH_Rx_frames,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_ESP_05_RX_0_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_ESP_05_RX_0,        30,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_ESP_05_RX_0,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_LWI_01_RX_1_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_LWI_01_RX_1,        31,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_LWI_01_RX_1,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_EPB_01_RX_2_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_EPB_01_RX_2,        32,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_EPB_01_RX_2,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_SCU_01_RX_3_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_SCU_01_RX_3,        33,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_SCU_01_RX_3,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_STH_01_RX_4_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_STH_01_RX_4,        34,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_STH_01_RX_4,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Airbag_02_RX_5_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Airbag_02_RX_5,        35,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Airbag_02_RX_5,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Klemmen_Status_01_RX_6_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Klemmen_Status_01_RX_6,        36,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Klemmen_Status_01_RX_6,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Gateway_05_RX_7_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Gateway_05_RX_7,        37,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Gateway_05_RX_7,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Einheiten_01_RX_8_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Einheiten_01_RX_8,        38,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Einheiten_01_RX_8,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Gateway_11_RX_9_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Gateway_11_RX_9,        39,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Gateway_11_RX_9,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Getriebe_04_RX_10_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Getriebe_04_RX_10,        40,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Getriebe_04_RX_10,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Airbag_01_RX_11_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Airbag_01_RX_11,        41,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Airbag_01_RX_11,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Getriebe_02_RX_12_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Getriebe_02_RX_12,        42,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Getriebe_02_RX_12,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_LS_01_RX_13_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_LS_01_RX_13,        43,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_LS_01_RX_13,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Getriebe_01_RX_14_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Getriebe_01_RX_14,        44,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Getriebe_01_RX_14,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_ACC_01_RX_15_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_ACC_01_RX_15,        45,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_ACC_01_RX_15,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Klima_01_RX_16_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Klima_01_RX_16,        46,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Klima_01_RX_16,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Licht_hinten_01_RX_17_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Licht_hinten_01_RX_17,        47,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Licht_hinten_01_RX_17,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Kessy_02_RX_18_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Kessy_02_RX_18,        48,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Kessy_02_RX_18,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_BEM_01_RX_19_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_BEM_01_RX_19,        49,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_BEM_01_RX_19,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Kombi_01_RX_20_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Kombi_01_RX_20,        50,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Kombi_01_RX_20,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Kombi_02_RX_21_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Kombi_02_RX_21,        51,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Kombi_02_RX_21,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Diagnose_01_RX_22_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Diagnose_01_RX_22,        52,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Diagnose_01_RX_22,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Getriebe_03_RX_23_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Getriebe_03_RX_23,        53,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Getriebe_03_RX_23,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_ESP_02_RX_24_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_ESP_02_RX_24,        54,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_ESP_02_RX_24,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Anhaenger_01_RX_25_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Anhaenger_01_RX_25,        55,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Anhaenger_01_RX_25,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_ESP_03_RX_26_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_ESP_03_RX_26,        56,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_ESP_03_RX_26,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_OBD_Tankgeber_01_RX_27_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_OBD_Tankgeber_01_RX_27,        57,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_OBD_Tankgeber_01_RX_27,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_ESP_01_RX_28_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_ESP_01_RX_28,        58,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_ESP_01_RX_28,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_CanHwObject_Charisma_01_RX_29_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)CanHwObject_Charisma_01_RX_29,        59,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_CanHwObject_Charisma_01_RX_29,       RBA_CAN_MCAN_SUPPORT,  		FALSE  },
	{	&SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7DF_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)OBD_ON_CAN_Rx_0x7DF,        23,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_OBD_ON_CAN_Rx_0x7DF,       RBA_CAN_MCAN_SUPPORT,  		TRUE  },
	{	&SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7E0_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)OBD_ON_CAN_Rx_0x7E0,        24,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_OBD_ON_CAN_Rx_0x7E0,       RBA_CAN_MCAN_SUPPORT,  		TRUE  },
	{	&SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F1_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)UDS_ON_CAN_Rx_0x6F1,        25,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_UDS_ON_CAN_Rx_0x6F1,       RBA_CAN_MCAN_SUPPORT,  		TRUE  },
	{	&SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F4_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)UDS_ON_CAN_Rx_0x6F4,        26,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_UDS_ON_CAN_Rx_0x6F4,       RBA_CAN_MCAN_SUPPORT,  		TRUE  },
	{	&SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x441_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)UDS_ON_CAN_Rx_0x441,        27,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_UDS_ON_CAN_Rx_0x441,       RBA_CAN_MCAN_SUPPORT,  		TRUE  },
	{	&SchM_CData_Can_Can_XcpRx_Cmd_APPL_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)XcpRx_Cmd_APPL,        28,        (uint8) Can_APPL_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_XcpRx_Cmd_APPL,       RBA_CAN_MCAN_SUPPORT,  		TRUE  },
	{	&SchM_CData_Can_Can_XcpRx_Cmd_PT_CanId_Func,        &SchM_CData_Can_Can_CanFilterMask_0_CanFiltermask_Func,	     (Can_HwHandleType)XcpRx_Cmd_PT,        29,        (uint8) Can_PT_CAN_0,   	 (uint8)CAN_RX,   	 CAN_STD,			CanIfConf_CanIfHrhCfg_XcpRx_Cmd_PT,       RBA_CAN_MCAN_SUPPORT,  		TRUE  }
};
#define RBA_CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include "rba_Can_MemMap.h"



#define RBA_CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include "rba_Can_MemMap.h"
static uint16 SchM_CData_Can_Can_Can_PT_CAN_CanBaudrateConfigID_Func(void);
static uint16 SchM_CData_Can_Can_Can_PT_CAN_CanBaudrateConfigID_Func(void)
{
    return SchM_CData_Can_Can_Can_PT_CAN_CanBaudrateConfigID();
}

static uint16 SchM_CData_Can_Can_Can_APPL_CAN_CanBaudrateConfigID_Func(void);
static uint16 SchM_CData_Can_Can_Can_APPL_CAN_CanBaudrateConfigID_Func(void)
{
    return SchM_CData_Can_Can_Can_APPL_CAN_CanBaudrateConfigID();
}

/* Node configuration table */
static CONST (Can_NodeConfigType_tst, CAN_CONST) Can_NodeTable_acst_0[]=
{
	/*HwNodeId_u8,  pCanBaudrateFunc_pfct */
	

	 { 1,            &SchM_CData_Can_Can_Can_PT_CAN_CanBaudrateConfigID_Func},

	 { 2,            &SchM_CData_Can_Can_Can_APPL_CAN_CanBaudrateConfigID_Func}
};




/*Multiple BaudRate Configuration Table  */
static CONST (rba_Can_BaudRateConfigType_tst, CAN_CONST) rba_Can_BaudRateConfig_acst_0[CAN_NUMBAUDRATE_CONFIG_0]=
{
    /* Bdrate_u32(bps)   FdBdrate_u32(bps)   Nominal_BaudRateRegValue_u32   Fd_BaudrateRegValue_u32   Fd_Delay_Comp_Offset_u32  BaudRateConfigID_u16  NodeId_u8   HwNodeId_u8   FdSupport_b  FdCanControllerTxBitRateSwitch_b   */
    
    {   500000  ,  500000  ,  0x2507  ,  0x2507  ,  0  ,  0 ,  0  ,  1  ,  FALSE  ,  FALSE   },
    {   1000000  ,  1000000  ,  0x2503  ,  0x2503  ,  0  ,  0 ,  1  ,  2  ,  FALSE  ,  FALSE   }
};


#define RBA_CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"
/* Port Initialization */
void rba_Can_InitPort(uint8 Config_Number_u8)
{
	
	if(Config_Number_u8 == 0)
	{
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
                                  specific register structure type */
	((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[1]))->NPCR = 0x4;
	 ((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[2]))->NPCR = 0x1;
	}
}
#define RBA_CAN_STOP_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include "rba_Can_MemMap.h"

/* Configuration parameters table */
static CONST (rba_Can_PB_Parameters_tst, CAN_CONST) rba_Can_PB_Configuration_cst_0=
{
 /* Number_TxHandles,  Number_RxHandles,  Number_TxPollHandles,  Number_RxPollHandles,  Number_TxHandles_MCAN,  Number_TxHandles_MCANR,  Number_Baudrate_Config,  Number_Nodes,  Number_Configuration */

	22,                 38,                 18,                     31,                    22,                 0,                 2,                    2,                    0
};


#define RBA_CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include "rba_Can_MemMap.h"

#define CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include "Can_MemMap.h"
/* Can Controller Configuration */
const Can_ControllerBaudrateConfigType Can_Controller_acst[] =
{
   {
	Can_NodeTable_acst_0,
	Can_HrdHndlTable_acst_0
   }
};
#define CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include "Can_MemMap.h"


#define CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include "Can_MemMap.h"
/* Can Driver Configuration */
const Can_ConfigType Can_DriverConfiguration_acst[] =
{
	{
	NULL_PTR,
	NULL_PTR,
	&Can_Controller_acst[0],
	rba_Can_BaudRateConfig_acst_0,
	&rba_Can_PB_Configuration_cst_0
	}
};
#define CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include "Can_MemMap.h"







