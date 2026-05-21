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

#ifndef PORT_CFG_H
#define PORT_CFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

/*
 * General configuration *
 */

/* Define for PORT_VERSION_INFO_API */
#define PORT_VERSION_INFO_API STD_ON 

/* Define for PORT_SET_PIN_DIRECTION_API */
#define PORT_SET_PIN_DIRECTION_API STD_ON 

/* Define for PORT_SET_PIN_MODE_API */
#define PORT_SET_PIN_MODE_API STD_ON 

/* Define for PORT_REFRESH_PORT_DIRECTION_API */
#define PORT_REFRESH_PORT_DIRECTION_API STD_ON 

/* Define for PORT_DEV_ERROR_DETECT */
#define PORT_DEV_ERROR_DETECT STD_ON 


/*
 * Mapping of PortPin ShortName to PortPinId *
 */

/* Define for Index  0 (0x0)   OilP2_I_D */
#define PortConf_PortPin_OilP2_I_D 0 

/* Define for Index  1 (0x1)   ThrVlv_O_T_B1_P00_1 */
#define PortConf_PortPin_ThrVlv_O_T_B1_P00_1 1 

/* Define for Index  2 (0x2)   DIR_ThrVlv_O_T_B1 */
#define PortConf_PortPin_DIR_ThrVlv_O_T_B1 2 

/* Define for Index  3 (0x3)   DIS_ThrVlv_O_T_B1 */
#define PortConf_PortPin_DIS_ThrVlv_O_T_B1 3 

/* Define for Index  4 (0x4)   CRCMNSWT_I_D */
#define PortConf_PortPin_CRCMNSWT_I_D 4 

/* Define for Index  5 (0x5)   KnDet_MeasWinCtl_Chl0_P00_4 */
#define PortConf_PortPin_KnDet_MeasWinCtl_Chl0_P00_4 5 

/* Define for Index  6 (0x6)   ClthIntrLck_I_D */
#define PortConf_PortPin_ClthIntrLck_I_D 6 

/* Define for Index  7 (0x7)   Stm_LockSignal */
#define PortConf_PortPin_Stm_LockSignal 7 

/* Define for Index  8 (0x8)   HEGO_adS2B1BiDirRi */
#define PortConf_PortPin_HEGO_adS2B1BiDirRi 8 

/* Define for Index  9 (0x9)   T50Rx_I_D */
#define PortConf_PortPin_T50Rx_I_D 9 

/* Define for Index 10 (0xA)   rba_IoExtCj135_Clock_P00_15 */
#define PortConf_PortPin_rba_IoExtCj135_Clock_P00_15 10 

/* Define for Index 11 (0xB)   SPI3_MRST3 */
#define PortConf_PortPin_SPI3_MRST3 11 

/* Define for Index 12 (0xC)   SPI3_MTSR3 */
#define PortConf_PortPin_SPI3_MTSR3 12 

/* Define for Index 13 (0xD)   SPI3_SCLK3 */
#define PortConf_PortPin_SPI3_SCLK3 13 

/* Define for Index 14 (0xE)   SPI3_SLSO2 */
#define PortConf_PortPin_SPI3_SLSO2 14 

/* Define for Index 15 (0xF)   CAN2_Tx */
#define PortConf_PortPin_CAN2_Tx 15 

/* Define for Index 16 (0x10)  CAN2_Rx */
#define PortConf_PortPin_CAN2_Rx 16 

/* Define for Index 17 (0x11)  SPI3_SLSO0 */
#define PortConf_PortPin_SPI3_SLSO0 17 

/* Define for Index 18 (0x12)  E_F_HFM1 */
#define PortConf_PortPin_E_F_HFM1 18 

/* Define for Index 19 (0x13)  CAN1_Tx */
#define PortConf_PortPin_CAN1_Tx 19 

/* Define for Index 20 (0x14)  CAN1_Rx */
#define PortConf_PortPin_CAN1_Rx 20 

/* Define for Index 21 (0x15)  SPI3_SLSO5 */
#define PortConf_PortPin_SPI3_SLSO5 21 

/* Define for Index 22 (0x16)  SPI3_SLSO7 */
#define PortConf_PortPin_SPI3_SLSO7 22 

/* Define for Index 23 (0x17)  SPI3_SLSO6 */
#define PortConf_PortPin_SPI3_SLSO6 23 

/* Define for Index 24 (0x18)  IgnH_Chl01_P10_7 */
#define PortConf_PortPin_IgnH_Chl01_P10_7 24 

/* Define for Index 25 (0x19)  RST5_IN_DIO */
#define PortConf_PortPin_RST5_IN_DIO 25 

/* Define for Index 26 (0x1A)  RST5_IN_GTM */
#define PortConf_PortPin_RST5_IN_GTM 26 

/* Define for Index 27 (0x1B)  E_P_NWGE */
#define PortConf_PortPin_E_P_NWGE 27 

/* Define for Index 28 (0x1C)  EpmCaSI1_I_D */
#define PortConf_PortPin_EpmCaSI1_I_D 28 

/* Define for Index 29 (0x1D)  IgnH_Chl00_P10_14 */
#define PortConf_PortPin_IgnH_Chl00_P10_14 29 

/* Define for Index 30 (0x1E)  TrbCh_O_T_B1_P11_0 */
#define PortConf_PortPin_TrbCh_O_T_B1_P11_0 30 

/* Define for Index 31 (0x1F)  Clth_I_D */
#define PortConf_PortPin_Clth_I_D 31 

/* Define for Index 32 (0x20)  Gpta_GetTog */
#define PortConf_PortPin_Gpta_GetTog 32 

/* Define for Index 33 (0x21)  DIS_TrbCh_O_T_B1 */
#define PortConf_PortPin_DIS_TrbCh_O_T_B1 33 

/* Define for Index 34 (0x22)  MSC0_CLK_N */
#define PortConf_PortPin_MSC0_CLK_N 34 

/* Define for Index 35 (0x23)  MSC0_CLK_P */
#define PortConf_PortPin_MSC0_CLK_P 35 

/* Define for Index 36 (0x24)  MSC0_DATA_N */
#define PortConf_PortPin_MSC0_DATA_N 36 

/* Define for Index 37 (0x25)  MSC0_DATA_P */
#define PortConf_PortPin_MSC0_DATA_P 37 

/* Define for Index 38 (0x26)  MSC2_CLK_N */
#define PortConf_PortPin_MSC2_CLK_N 38 

/* Define for Index 39 (0x27)  MSC2_CLK_P */
#define PortConf_PortPin_MSC2_CLK_P 39 

/* Define for Index 40 (0x28)  MSC2_DATA_N */
#define PortConf_PortPin_MSC2_DATA_N 40 

/* Define for Index 41 (0x29)  MSC2_DATA_P */
#define PortConf_PortPin_MSC2_DATA_P 41 

/* Define for Index 42 (0x2A)  E_P_KWDG1 */
#define PortConf_PortPin_E_P_KWDG1 42 

/* Define for Index 43 (0x2B)  MSC0_SDI */
#define PortConf_PortPin_MSC0_SDI 43 

/* Define for Index 44 (0x2C)  IgnH_Chl02_P14_6 */
#define PortConf_PortPin_IgnH_Chl02_P14_6 44 

/* Define for Index 45 (0x2D)  DIR_TrbCh_O_T_B1 */
#define PortConf_PortPin_DIR_TrbCh_O_T_B1 45 

/* Define for Index 46 (0x2E)  MSC0_EN11 */
#define PortConf_PortPin_MSC0_EN11 46 

/* Define for Index 47 (0x2F)  MSC0_EN00 */
#define PortConf_PortPin_MSC0_EN00 47 

/* Define for Index 48 (0x30)  MSC2_SDI */
#define PortConf_PortPin_MSC2_SDI 48 

/* Define for Index 49 (0x31)  MSC2_EN11 */
#define PortConf_PortPin_MSC2_EN11 49 

/* Define for Index 50 (0x32)  MSC2_EN00 */
#define PortConf_PortPin_MSC2_EN00 50 

/* Define for Index 51 (0x33)  IgnH_Chl03_P14_15 */
#define PortConf_PortPin_IgnH_Chl03_P14_15 51 

/* Define for Index 52 (0x34)  GTM_ECLK0 */
#define PortConf_PortPin_GTM_ECLK0 52 

/* Define for Index 53 (0x35)  MfH_Msv0Chl1_P32_2 */
#define PortConf_PortPin_MfH_Msv0Chl1_P32_2 53 

/* Define for Index 54 (0x36)  E_F_FETH */
#define PortConf_PortPin_E_F_FETH 54 

/* Define for Index 55 (0x37)  MfH_Msv0Chl0_P32_4 */
#define PortConf_PortPin_MfH_Msv0Chl0_P32_4 55 

/* Define for Index 56 (0x38)  InjHGdi_Chl03_P32_5 */
#define PortConf_PortPin_InjHGdi_Chl03_P32_5 56 

/* Define for Index 57 (0x39)  KnDet_MeasWinCtl_Chl1_P33_1 */
#define PortConf_PortPin_KnDet_MeasWinCtl_Chl1_P33_1 57 

/* Define for Index 58 (0x3A)  rba_IoExtCj135_HtrCtrl */
#define PortConf_PortPin_rba_IoExtCj135_HtrCtrl 58 

/* Define for Index 59 (0x3B)  rba_IoExtCj135_Isr_Toggle_Pin */
#define PortConf_PortPin_rba_IoExtCj135_Isr_Toggle_Pin 59 

/* Define for Index 60 (0x3C)  InjHGdi_Chl01_P33_3 */
#define PortConf_PortPin_InjHGdi_Chl01_P33_3 60 

/* Define for Index 61 (0x3D)  InjHGdi_Chl00_P33_5 */
#define PortConf_PortPin_InjHGdi_Chl00_P33_5 61 

/* Define for Index 62 (0x3E)  InjHGdi_Chl02_P33_6 */
#define PortConf_PortPin_InjHGdi_Chl02_P33_6 62 

/* Define for Index 63 (0x3F)  SMU_ErrorPin */
#define PortConf_PortPin_SMU_ErrorPin 63 

/* Define for Index 64 (0x40)  SPI4_SLSO0 */
#define PortConf_PortPin_SPI4_SLSO0 64 

/* Define for Index 65 (0x41)  SPI4_SCLK4 */
#define PortConf_PortPin_SPI4_SCLK4 65 

/* Define for Index 66 (0x42)  SPI4_MTSR4 */
#define PortConf_PortPin_SPI4_MTSR4 66 

/* Define for Index 67 (0x43)  SPI4_MRST4 */
#define PortConf_PortPin_SPI4_MRST4 67 

/* Define for Index 68 (0x44)  Stm_StartSignal */
#define PortConf_PortPin_Stm_StartSignal 68 

/* Define for Index 69 (0x45)  GbxNPos_I_P */
#define PortConf_PortPin_GbxNPos_I_P 69 

/* Define for Index 70 (0x46)  Fsc0_PinInt */
#define PortConf_PortPin_Fsc0_PinInt 70 

/* Define for Index 71 (0x47)  I_A_RAILPS_P40_1 */
#define PortConf_PortPin_I_A_RAILPS_P40_1 71 

/* Define for Index 72 (0x48)  I_A_IP2_P40_2 */
#define PortConf_PortPin_I_A_IP2_P40_2 72 

/* Define for Index 73 (0x49)  E_A_KND_P40_3 */
#define PortConf_PortPin_E_A_KND_P40_3 73 

/* Define for Index 74 (0x4A)  E_A_LDF_P40_4 */
#define PortConf_PortPin_E_A_LDF_P40_4 74 

/* Define for Index 75 (0x4B)  I_A_IP1_P40_5 */
#define PortConf_PortPin_I_A_IP1_P40_5 75 

/* Define for Index 76 (0x4C)  E_A_WG_P40_12 */
#define PortConf_PortPin_E_A_WG_P40_12 76 

/* Define for Index 77 (0x4D)  E_A_DSBKV_P40_14 */
#define PortConf_PortPin_E_A_DSBKV_P40_14 77 

/* Define for maximum PortPin ID */
#define PORT_PIN_MAX_ID 77 


/*
 * PostBuild Port ConfigSet Container Extern Declaration *
 */

typedef enum
{
    Port_Cfg_PortConfigSet_4Cyl_e,
    Port_Cfg_NrPbCfg_e
} Port_ConfigType;

#define Port_Config                                         PortConfigSet_4Cyl

#define  PORT_START_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

extern const Port_ConfigType PortConfigSet_4Cyl;

#define  PORT_STOP_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"


/*
 * Port Extra feature Extern Declaration *
 */

/* Direction Changeable Signals Workaround External Declaration and #defines */
#define PORT_NUM_DIR_CHG_SIG 2u

#define  PORT_START_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

extern const uint8 Port_Prv_DirChgInit[1][2];

#define  PORT_STOP_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

#define PORT_START_SEC_NORMAL_RAM_CLEARED_8
#include "Port_Cfg_MemMap.h"

extern uint8 Port_Prv_DirChg[2];

#define  PORT_STOP_SEC_NORMAL_RAM_CLEARED_8
#include "Port_Cfg_MemMap.h"


#define  PORT_START_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

extern const Port_PinType Port_Prv_DirChgShortnameLookup_auo[2];

#define  PORT_STOP_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"



/* Define for PORT_NUM_PES_PINS */
#define PORT_NUM_PES_PINS 0u 


#define  PORT_START_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"

/* EIRQ wrapper function Extern Declaration */
extern void Port_Prv_EIRQ_Isr(void);

#define  PORT_STOP_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"


/*
 * ITF Test pattern
 * (In array: Hash at index 0 - signal for positive test
 *            Hash at Index 1 - signal for negative test)
 * ---------------------
  %Port_TestPattern_h = ();

 * ---------------------
 * Compressed pattern:
 */

#define PORT_TESTCD_PERL_TEST_PATTERN \
    0x78, 0xDA, 0x53, 0x50, 0x50, 0x0D, 0xC8, 0x2F,     0x2A, 0x89, 0x0F, 0x49, 0x2D, 0x2E, 0x09, 0x48, \
    0x2C, 0x29, 0x49, 0x2D, 0xCA, 0x8B, 0xCF, 0x50,     0xB0, 0x55, 0xD0, 0xD0, 0xB4, 0xE6, 0x02, 0x00, \
    0x86, 0xC9, 0x08, 0xC2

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
