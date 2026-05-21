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

#ifndef RBA_IOSIGIFADAPT_CFG_DIO_H
#define RBA_IOSIGIFADAPT_CFG_DIO_H

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

#define RBA_IOSIGIFADAPT_CFG_DIO_ACTIVE          STD_ON

// Signal names
#define APP1HWTyp_O_D                            rba_IoSigDioConf_rba_IoSigDio_Signal_APP1HWTyp_O_D
#define APP2HWTyp_O_D                            rba_IoSigDioConf_rba_IoSigDio_Signal_APP2HWTyp_O_D
#define APPKD_I_D                                rba_IoSigDioConf_rba_IoSigDio_Signal_APPKD_I_D
#define A_S_EKPR                                 rba_IoSigDioConf_rba_IoSigDio_Signal_A_S_EKPR
#define A_S_LDP                                  rba_IoSigDioConf_rba_IoSigDio_Signal_A_S_LDP
#define AirCCmprRedTrq_O_D                       rba_IoSigDioConf_rba_IoSigDio_Signal_AirCCmprRedTrq_O_D
#define AirCCmpr_O_D                             rba_IoSigDioConf_rba_IoSigDio_Signal_AirCCmpr_O_D
#define AirCSwt_I_D                              rba_IoSigDioConf_rba_IoSigDio_Signal_AirCSwt_I_D
#define AltIO_O_D                                rba_IoSigDioConf_rba_IoSigDio_Signal_AltIO_O_D
#define CRCMNSWT_I_D                             rba_IoSigDioConf_rba_IoSigDio_Signal_CRCMNSWT_I_D
#define ClthIntrLck_I_D                          rba_IoSigDioConf_rba_IoSigDio_Signal_ClthIntrLck_I_D
#define Clth_I_D                                 rba_IoSigDioConf_rba_IoSigDio_Signal_Clth_I_D
#define DUMMY_A_P_AVSA_1A                        rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_1A
#define DUMMY_A_P_AVSA_1B                        rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_1B
#define DUMMY_A_P_AVSA_2A                        rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_2A
#define DUMMY_A_P_AVSA_2B                        rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_2B
#define DUMMY_A_P_AVSA_3A                        rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_3A
#define DUMMY_A_P_AVSA_3B                        rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_3B
#define DUMMY_A_P_AVSA_4A                        rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_4A
#define DUMMY_A_P_AVSA_4B                        rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_A_P_AVSA_4B
#define DUMMY_ColdStartValve_PS                  rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_ColdStartValve_PS
#define DUMMY_HFM_PS                             rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_HFM_PS
#define DUMMY_P_WGV                              rba_IoSigDioConf_rba_IoSigDio_Signal_DUMMY_P_WGV
#define EMDmp0_O_D                               rba_IoSigDioConf_rba_IoSigDio_Signal_EMDmp0_O_D
#define EMDmp1_O_D                               rba_IoSigDioConf_rba_IoSigDio_Signal_EMDmp1_O_D
#define EMDmp2_O_D                               rba_IoSigDioConf_rba_IoSigDio_Signal_EMDmp2_O_D
#define EMDmp3_O_D                               rba_IoSigDioConf_rba_IoSigDio_Signal_EMDmp3_O_D
#define EpmCaSI1_I_D                             rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSI1_I_D
#define HEGO_adS2B1BiDirRi                       rba_IoSigDioConf_rba_IoSigDio_Signal_HEGO_adS2B1BiDirRi
#define HEGO_adS2B1HtrPs                         rba_IoSigDioConf_rba_IoSigDio_Signal_HEGO_adS2B1HtrPs
#define OILPCTL_O_D                              rba_IoSigDioConf_rba_IoSigDio_Signal_OILPCTL_O_D
#define OilP1_I_D                                rba_IoSigDioConf_rba_IoSigDio_Signal_OilP1_I_D
#define OilP2_I_D                                rba_IoSigDioConf_rba_IoSigDio_Signal_OilP2_I_D
#define P_LBK                                    rba_IoSigDioConf_rba_IoSigDio_Signal_P_LBK
#define P_SUV                                    rba_IoSigDioConf_rba_IoSigDio_Signal_P_SUV
#define SCtPmp2_O_D                              rba_IoSigDioConf_rba_IoSigDio_Signal_SCtPmp2_O_D
#define Stm_LockSignal                           rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_LockSignal
#define Stm_PwrStg1                              rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_PwrStg1
#define Stm_PwrStg2                              rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_PwrStg2
#define T50Rx_I_D                                rba_IoSigDioConf_rba_IoSigDio_Signal_T50Rx_I_D

#endif
