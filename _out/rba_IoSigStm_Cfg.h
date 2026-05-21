/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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

#ifndef RBA_IOSIGSTM_CFG_H
#define RBA_IOSIGSTM_CFG_H

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

// Name of the file containing the memory mapping for this module
#define RBA_IOSIGSTM_CFG_MEMMAP_H "rba_IoSigStm_Cfg_MemMap.h"

// Enables/disables the component
#define RBA_IOSIGSTM_CFG_MODULE_ACTIVE                          STD_ON

// Enables/disables the development error detection functionality
#define RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT                       STD_OFF

// Enables/disables the version info API
#define RBA_IOSIGSTM_CFG_VERSION_INFO_API                       STD_ON

// Enables/disables the rba_IoSigDio API interfaces
#define RBA_IOSIGSTM_SIGDIO_CFG_MODULE_ACTIVE                   STD_ON

// Device types
#define RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED                      65535U // Max value to avoid signal Id mismatch issues

// Number of Signals
#define RBA_IOSIGSTM_CFG_NUM_SIGNALS                            9

// Signal IDs
#define rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1           0
#define rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2           1
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Start              2
#define rba_IoSigStmConf_rba_IoSigStm_Signal_tHold              3
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Lock               4
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Wda                5
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Kl15               6
#define rba_IoSigStmConf_rba_IoSigStm_Signal_StartLatch         7
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Hto                8

//Defines for call from the Application
// Customer-specific name: Stm_PwrStg1
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Stm_PwrStg1        rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1
// Customer-specific name: Stm_PwrStg2
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Stm_PwrStg2        rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2
// Customer-specific name: KL50_K42
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Stm_StartSignal    rba_IoSigStmConf_rba_IoSigStm_Signal_Start
// Customer-specific name: Stm_LockSignal
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Stm_LockSignal     rba_IoSigStmConf_rba_IoSigStm_Signal_Lock

#endif
