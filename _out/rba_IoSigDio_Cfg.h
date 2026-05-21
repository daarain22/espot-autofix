/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOSIGDIO_CFG_H
#define RBA_IOSIGDIO_CFG_H

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

// Software versions
#define RBA_IOSIGDIO_SW_MAJOR_VERSION                           6
#define RBA_IOSIGDIO_SW_MINOR_VERSION                           15
#define RBA_IOSIGDIO_SW_PATCH_VERSION                           0

// Name of the file containing the memory mapping for this module
#define RBA_IOSIGDIO_CFG_MEMMAP_H "rba_IoSigDio_Cfg_MemMap.h"

// Enables/disables the component
#define RBA_IOSIGDIO_CFG_MODULE_ACTIVE                          STD_ON

// Enables/disables the development error detection functionality
#define RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT                       STD_ON

// Enables/disables the version info API
#define RBA_IOSIGDIO_CFG_VERSION_INFO_API                       STD_OFF

// Enables/disables the support of calibration variables
#define RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT                    STD_OFF

// Device types
#define RBA_IOSIGDIO_CFG_DEVICE_TYPE_ADC                        0 // Device driver name: rba_IoSigDio_DioOverAdc
#define RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950                      1 // Device driver name: rba_IoExtCj950
#define RBA_IOSIGDIO_CFG_DEVICE_TYPE_DIO                        2 // Device driver name: rba_IoMcuDio
#define RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL                       3 // Device driver name: rba_IoExtNull

// Number of Signals
#define RBA_IOSIGDIO_CFG_NUM_SIGNALS                            41

// Signal IDs
#define rba_IoSigDioConf_rba_IoSigDio_Signal_APP1HWTyp_O_D      0 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigDioConf_rba_IoSigDio_Signal_APP2HWTyp_O_D      1 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigDioConf_rba_IoSigDio_Signal_APPKD_I_D          2 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigDioConf_rba_IoSigDio_Signal_A_S_EKPR           3 // Customer-specific name: Pin_K69
#define rba_IoSigDioConf_rba_IoSigDio_Signal_A_S_LDP            4 // Customer-specific name: Pin_A104
#define rba_IoSigDioConf_rba_IoSigDio_Signal_AirCCmprRedTrq_O_D 5 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigDioConf_rba_IoSigDio_Signal_AirCCmpr_O_D       6 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigDioConf_rba_IoSigDio_Signal_AirCSwt_I_D        7 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigDioConf_rba_IoSigDio_Signal_AltIO_O_D          8 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigDioConf_rba_IoSigDio_Signal_CRCMNSWT_I_D       9 // Customer-specific name: Pin_K41
#define rba_IoSigDioConf_rba_IoSigDio_Signal_ClthIntrLck_I_D    10 // Customer-specific name: K58
#define rba_IoSigDioConf_rba_IoSigDio_Signal_Clth_I_D           11 // Customer-specific name: Pin_K75
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_1A  12 // Customer-specific name: Pin_A18
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_1B  13 // Customer-specific name: Pin_A19
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_2A  14 // Customer-specific name: Pin_A60
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_2B  15 // Customer-specific name: Pin_A61
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_3A  16 // Customer-specific name: Pin_A39
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_3B  17 // Customer-specific name: Pin_A40
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_4A  18 // Customer-specific name: Pin_A103
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_4B  19 // Customer-specific name: Pin_A62
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_ColdStartValve_PS 20 // Customer-specific name: Pin_K38
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_HFM_PS       21 // Customer-specific name: intern HFM
#define rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_P_WGV        22 // Customer-specific name: Pin_K36
#define rba_IoSigDioConf_rba_IoSigDio_Signal_EMDmp0_O_D         23 // Customer-specific name: Pin_K39
#define rba_IoSigDioConf_rba_IoSigDio_Signal_EMDmp1_O_D         24 // Customer-specific name: Pin_K40
#define rba_IoSigDioConf_rba_IoSigDio_Signal_EMDmp2_O_D         25 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigDioConf_rba_IoSigDio_Signal_EMDmp3_O_D         26 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSI1_I_D       27 // Customer-specific name: CaSI1_ID
#define rba_IoSigDioConf_rba_IoSigDio_Signal_HEGO_adS2B1BiDirRi 28 // Customer-specific name: LSF1_P
#define rba_IoSigDioConf_rba_IoSigDio_Signal_HEGO_adS2B1HtrPs   29 // Customer-specific name: Pin_K57
#define rba_IoSigDioConf_rba_IoSigDio_Signal_OILPCTL_O_D        30 // Customer-specific name: Pin_A88
#define rba_IoSigDioConf_rba_IoSigDio_Signal_OilP1_I_D          31 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigDioConf_rba_IoSigDio_Signal_OilP2_I_D          32 // Customer-specific name: Pin_A50
#define rba_IoSigDioConf_rba_IoSigDio_Signal_P_LBK              33 // Customer-specific name: Pin_A83
#define rba_IoSigDioConf_rba_IoSigDio_Signal_P_SUV              34 // Customer-specific name: Pin_A27
#define rba_IoSigDioConf_rba_IoSigDio_Signal_SCtPmp2_O_D        35 // Customer-specific name: Pin_K55
#define rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_LockSignal     36
#define rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_PwrStg1        37
#define rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_PwrStg2        38
#define rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_StartSignal    39 // Customer-specific name: KL50_K42
#define rba_IoSigDioConf_rba_IoSigDio_Signal_T50Rx_I_D          40 // Customer-specific name: Pin_K08

// Hysteresis thresholds of DioOverAdc Signals
#define RBA_IOSIGDIO_DIOOVERADC_THRESHOLD_ACTIVE                24576
#define RBA_IOSIGDIO_DIOOVERADC_THRESHOLD_IDLE                  8192

// Number of DioOverAdc Signals
#define RBA_IOSIGDIO_DIOOVERADC_CFG_NUM_SIGNALS                 0

// DioOverAdc Signal IDs
// There is no DioOverAdc signal configured

#endif
