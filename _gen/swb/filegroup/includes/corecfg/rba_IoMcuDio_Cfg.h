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

#ifndef RBA_IOMCUDIO_CFG_H
#define RBA_IOMCUDIO_CFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "Port.h"
#if (!defined(PORT_AR_RELEASE_MAJOR_VERSION) ||                                                                       \
             (PORT_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(PORT_AR_RELEASE_MINOR_VERSION) ||                                                                       \
             (PORT_AR_RELEASE_MINOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Dio.h"
#if (!defined(DIO_AR_RELEASE_MAJOR_VERSION) ||                                                                        \
             (DIO_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DIO_AR_RELEASE_MINOR_VERSION) ||                                                                        \
             (DIO_AR_RELEASE_MINOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOMCUDIO_CFG_VERSION_INFO_API                            STD_ON
#define RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT                            STD_ON

#define RBA_IOMCUDIO_PORT_PIN_ID_UNKNOWN                             0xFFFFu
#define RBA_IOMCUDIO_NR_OF_DIO_CHANNELS                              17

/* MR12 RULE 1.3, 5.2 VIOLATION: Due to naming conventions, the name of the defines could not have less than 63 characters */
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_CRCMNSWT_I_D         DioConf_DioChannel_CRCMNSWT_I_D
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_ClthIntrLck_I_D      DioConf_DioChannel_ClthIntrLck_I_D
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_Clth_I_D             DioConf_DioChannel_Clth_I_D
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_DIR_ThrVlv_O_T_B1    DioConf_DioChannel_DIR_ThrVlv_O_T_B1
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_DIR_TrbCh_O_T_B1     DioConf_DioChannel_DIR_TrbCh_O_T_B1
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_DIS_ThrVlv_O_T_B1    DioConf_DioChannel_DIS_ThrVlv_O_T_B1
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_DIS_TrbCh_O_T_B1     DioConf_DioChannel_DIS_TrbCh_O_T_B1
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_EpmCaSI1_I_D         DioConf_DioChannel_EpmCaSI1_I_D
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_HEGO_adS2B1BiDirRi   DioConf_DioChannel_HEGO_adS2B1BiDirRi
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_OilP2_I_D            DioConf_DioChannel_OilP2_I_D
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_RST5_IN_DIO          DioConf_DioChannel_RST5_IN_DIO
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_SMU_ErrorPin         DioConf_DioChannel_SMU_ErrorPin
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_Stm_LockSignal       DioConf_DioChannel_Stm_LockSignal
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_Stm_StartSignal      DioConf_DioChannel_Stm_StartSignal
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_T50Rx_I_D            DioConf_DioChannel_T50Rx_I_D
#define rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtCj135_Isr_Toggle_Pin DioConf_DioChannel_rba_IoExtCj135_Isr_Toggle_Pin

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUDIO_START_SEC_NORMAL_CONST_16
#include "rba_IoMcuDio_Cfg_MemMap.h"

// Array for conversion of DioChannelId values to PortPinId values
extern const Port_PinType rba_IoMcuDio_PortPinId_ca[RBA_IOMCUDIO_NR_OF_DIO_CHANNELS];

#define  RBA_IOMCUDIO_STOP_SEC_NORMAL_CONST_16
#include "rba_IoMcuDio_Cfg_MemMap.h"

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
