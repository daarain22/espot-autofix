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
 *************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTCJ950_CFG_H
#define RBA_IOEXTCJ950_CFG_H

#define RBA_IOEXTCJ950_MEMMAP_H                   "rba_IoExtCj950_MemMap.h"

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "rba_IoExtCj135_HtrStgDiag.h"


/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOEXTCJ950_CFG_MODULE_ACTIVE    STD_ON
#define RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT STD_ON
#define RBA_IOEXTCJ950_CFG_PVMT_API         STD_ON
#define RBA_IOEXTCJ950_CFG_VERSION_INFO_API STD_ON
#define RBA_IOEXTCJ950_CFG_DIAG_API         STD_ON
#define RBA_IOEXTCJ950_CFG_DIO_API          STD_ON
#define RBA_IOEXTCJ950_CFG_PWM_API          STD_ON


// DIO signal IDs
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_A_S_EKPR                   0x0u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_A_S_LDP                    0x1u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_1A          0x2u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_1B          0x3u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_2A          0x4u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_2B          0x5u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_3A          0x6u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_3B          0x7u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_4A          0x8u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_4B          0x9u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_ColdStartValve_PS    0xAu
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_HFM_PS               0xBu
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_P_WGV                0xCu
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_EMDmp0_O_D                 0xDu
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_EMDmp1_O_D                 0xEu
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_HEGO_adS2B1HtrPs           0xFu
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_OILPCTL_O_D                0x10u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_P_LBK                      0x11u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_P_SUV                      0x12u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_SCtPmp2_O_D                0x13u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_Stm_PwrStg1                0x14u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_Stm_PwrStg2                0x15u


// PWM signal IDs
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_EngSpd_O_P                 0x16u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_Fan0_O_P                   0x17u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_KPE_O_P                    0x18u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_P_TEV                      0x19u
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_PortPhaIntkB1              0x1Au


// CDRV signal IDs
#define rba_IoExtCj950Conf_rba_IoExtCj950_SignalCdrv_rba_IoExtCj135_HtrCtrl0   0x1Bu


// PVMT signal IDs


//Macro Definition to indicate that DIO signals have been pushed to ExtLib
#define RBA_IOEXTCJ950_DIOEXTLIB_PUSHED
                                      
//Maximum signals IDs defined
#define RBA_IOEXTCJ950_MAX_SIGNALS                         0x1Cu

//Maximum Dio signals IDs defined
#define RBA_IOEXTCJ950_MAXDIO_SIGNALS                      0x16u

//Maximum PWM signals IDs defined
#define RBA_IOEXTCJ950_MAXPWM_SIGNALS                      0x5u

//Maximum CDRV signals IDs defined
#define RBA_IOEXTCJ950_MAXCDRV_SIGNALS                     0x1u

//Maximum PVMT signals IDs defined
#define RBA_IOEXTCJ950_MAXPVMT_SIGNALS                     0x0u

//Maximum device configured
#define RBA_IOEXTCJ950_MAX_DEVICES                         0x3u

//Init value for rba_IoExtCj950_Prv_DiagStage_ast structure array
#define RBA_IOEXTCJ950_DIAGSTAGE_GEN_INI_VAL        \
          {                                         \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL ,     \
             RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL       \
          }

#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/* Declare call back functions */
extern void rba_IoExtCJ950_01_Cfg_ReadDiag_SeqCallBack(void);
extern void rba_IoExtCJ950_01_Cfg_WrConreg1516TstPls_SeqCallBack(void);
extern void rba_IoExtCJ950_02_Cfg_ReadDiag_SeqCallBack(void);
extern void rba_IoExtCJ950_02_Cfg_WrConreg1516TstPls_SeqCallBack(void);
extern void rba_IoExtCJ950_03_Cfg_ReadDiag_SeqCallBack(void);
extern void rba_IoExtCJ950_03_Cfg_WrConreg1516TstPls_SeqCallBack(void);
#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H


#endif

