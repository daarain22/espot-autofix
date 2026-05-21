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

#ifndef RBA_IOEXTNULL_CFG_H
#define RBA_IOEXTNULL_CFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOEXTNULL_MEMMAP_H                   "rba_IoExtNull_MemMap.h"

#define RBA_IOEXTNULL_CFG_MODULE_ACTIVE                                        STD_ON
#define RBA_IOEXTNULL_CFG_VERSION_INFO_API                                     STD_ON
#define RBA_IOEXTNULL_CFG_ADC_API                                              STD_ON
#define RBA_IOEXTNULL_CFG_ADC_API_VERSION                                      RBA_IOEXTNULL_ADC_API_NEW
#define RBA_IOEXTNULL_CFG_DIO_API                                              STD_ON
#define RBA_IOEXTNULL_CFG_HBR_API                                              STD_ON
#define RBA_IOEXTNULL_CFG_HLFBR_API                                            STD_OFF
#define RBA_IOEXTNULL_CFG_ICU_API                                              STD_ON
#define RBA_IOEXTNULL_CFG_IODIAGPS_API                                         STD_ON
#define RBA_IOEXTNULL_CFG_IODIAGHBR_API                                        STD_ON
#define RBA_IOEXTNULL_CFG_IODIAGHLFBR_API                                      STD_OFF
#define RBA_IOEXTNULL_CFG_OBS_API                                              STD_ON
#define RBA_IOEXTNULL_CFG_PWM_API                                              STD_ON
#define RBA_IOEXTNULL_CFG_RTC_API                                              STD_ON

// ADC signal IDs
#define rba_IoExtNullConf_rba_IoExtNull_SignalAdc_PIntkVUs_I_A                 0 // Customer-specific name: DUMMY_SIGNAL

// DIO signal IDs
#define rba_IoExtNullConf_rba_IoExtNull_SignalDio_APP1HWTyp_O_D                0 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalDio_APP2HWTyp_O_D                1 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalDio_APPKD_I_D                    2 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalDio_AirCCmprRedTrq_O_D           3 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalDio_AirCCmpr_O_D                 4 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalDio_AirCSwt_I_D                  5 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalDio_AltIO_O_D                    6 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalDio_EMDmp2_O_D                   7 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalDio_EMDmp3_O_D                   8 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalDio_OilP1_I_D                    9 // Customer-specific name: DUMMY_SIGNAL

// HBR signal IDs

// HLFBR signal IDs

// ICU signal IDs
#define rba_IoExtNullConf_rba_IoExtNull_SignalIcu_AirCClnt_I_P                 0 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalIcu_AltIO_I_P                    1 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoExtNullConf_rba_IoExtNull_SignalIcu_E_T_TAB1                     2 // Customer-specific name: DUMMY_SIGNAL

// OBS signal IDs

// PWM signal IDs
#define rba_IoExtNullConf_rba_IoExtNull_SignalPwm_PortPhaOutlB1                0 // Customer-specific name: DUMMY

// RTC signal IDs


#endif
