/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanIf$
* $Class_____:H$
* $Name______:CanIf_Priv$
* $Variant___:AR40.18.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/


#ifndef CANIF_PRIV_H
#define CANIF_PRIV_H

/**
 * \defgroup CANIF_PRIV_H    CanIf_Priv - Private Function of CanIf.
 * \n
 */

/**************************************************************************************************
**                                    Include Section                                            **
**************************************************************************************************/

/* CanIf module header file */
#include "CanIf.h"

#if (CANIF_PDUR_ENABLED != STD_OFF)
#include "PduR_CanIf.h"
#if (!defined(PDUR_AR_RELEASE_MAJOR_VERSION) || (PDUR_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(PDUR_AR_RELEASE_MINOR_VERSION) || (PDUR_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

#if (CANIF_CANNM_ENABLED != STD_OFF)
#include "CanNm_Cbk.h"
#if (!defined(CANNM_AR_RELEASE_MAJOR_VERSION) || (CANNM_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANNM_AR_RELEASE_MINOR_VERSION) || (CANNM_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

#if (CANIF_CANTP_ENABLED != STD_OFF)
#include "CanTp.h"
#include "CanTp_Cbk.h"
#if (!defined(CANTP_AR_RELEASE_MAJOR_VERSION) || (CANTP_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANTP_AR_RELEASE_MINOR_VERSION) || (CANTP_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

#if (CANIF_J1939TP_ENABLED != STD_OFF)
#include "J1939Tp.h"
#include "J1939Tp_Cbk.h"
#if (!defined(J1939TP_AR_RELEASE_MAJOR_VERSION) || (J1939TP_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(J1939TP_AR_RELEASE_MINOR_VERSION) || (J1939TP_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

#if (CANIF_XCP_ENABLED != STD_OFF)
#include "Xcp.h"
#include "XcpOnCan_Cbk.h"
#if (!defined(XCP_AR_RELEASE_MAJOR_VERSION) || (XCP_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(XCP_AR_RELEASE_MINOR_VERSION) || (XCP_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

#ifdef CANIF_ECUM_INTEGRATION
#if (CANIF_ECUM_INTEGRATION == STD_ON)
#include "EcuM.h"
#include "EcuM_Cbk.h"
#if (!defined(ECUM_AR_RELEASE_MAJOR_VERSION) || (ECUM_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(ECUM_AR_RELEASE_MINOR_VERSION) || (ECUM_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#elif (CANIF_ECUM_INTEGRATION == STD_OFF)
#include "CanIf_Cfg_SchM.h"
#if (!defined(SCHM_AR_RELEASE_MAJOR_VERSION) || (SCHM_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SCHM_AR_RELEASE_MINOR_VERSION) || (SCHM_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif
#else
#include "EcuM.h"
#include "EcuM_Cbk.h"
#if (!defined(ECUM_AR_RELEASE_MAJOR_VERSION) || (ECUM_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(ECUM_AR_RELEASE_MINOR_VERSION) || (ECUM_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

/* Callback functions from Can Driver */
#include "CanIf_Cbk.h"

/* Errors during development will be reported to DET module */
#if (CANIF_DEV_ERROR_DETECT != STD_OFF)
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif
/* BSW Scheduler for CanIf */
#include "CanIf_Cfg_SchM.h"
#if (!defined(SCHM_AR_RELEASE_MAJOR_VERSION) || (SCHM_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SCHM_AR_RELEASE_MINOR_VERSION) || (SCHM_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* API Service IDs */

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define CANIF_INIT_SID                          0x01

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_InitController
 */
#define CANIF_INIT_CONTROLLER_SID               0x02

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_SetControllerMode
 */
#define CANIF_SET_CONTROLLER_SID                0x03

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_GetControllerMode
 */
#define CANIF_GET_CONTROLLER_SID                0x04

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_Transmit
 */

#define CANIF_TRANSMIT_SID                      0x05

#if (CANIF_READRXPDU_DATA_API != STD_OFF)
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ReadRxPduData
 */
#define CANIF_READ_RX_PDU_DATA_SID              0x06
#endif

#if (CANIF_READTXPDU_NOTIFY_STATUS_API != STD_OFF)
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ReadTxNotifStatus
 */
#define CANIF_READ_TX_NOTIF_STATUS_SID          0x07
#endif

#if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ReadRxNotifStatus
 */
#define CANIF_READ_RX_NOTIF_STATUS_SID          0x08
#endif

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_SetPduMode
 */
#define CANIF_SET_PDU_MODE_SID                  0x09

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_GetPduMode
 */
#define CANIF_GET_PDU_MODE_SID                  0x0A

#if (CANIF_VERSION_INFO_API != STD_OFF)
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_GetVersionInfo
 */
#define CANIF_GET_VERSION_INFO_SID              0x0B
#endif

#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_SetDynamicTxId
 */
#define CANIF_SET_DYNAMIC_TXID_SID              0x0C
#endif

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_SetTrcvMode
 */
#define CANIF_SET_TRCV_MODE_SID                 0x0D

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_GetTrcvMode
 */
#define CANIF_GET_TRCV_MODE_SID                 0x0E

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_GetTrcvWakeupReason
 */
#define CANIF_GET_TRCV_WUMODE_REASON_SID        0x0F

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_SetTrcvWakeupMode
 */
#define CANIF_SET_TRCV_WAKEUPMODE_SID           0x10

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_CheckValidation
 */
#define CANIF_CHECKWAKEUP_SID                   0x11

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_CheckValidation
 */
#define CANIF_CHECKVALIDATION_SID               0x12

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_TxConfirmation
 */
#define CANIF_TX_CONFIRMATION_SID               0x13

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_RxIndication
 */
#define CANIF_RX_INDICATION_SID                 0x14

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_CancelTxConfirmation
 */
#define CANIF_CANCEL_TX_CONFIRMATION_SID        0x15

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ControllerBusOff
 */
#define CANIF_CONTROLLER_BUSOFF_SID             0x16

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ControllerModeIndication
 */
#define CANIF_CONTROLLER_MODE_IND_SID            0x17

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_TrcvModeIndication
 */
#define CANIF_TRCVMODEINDICATION_SID            0x18


#if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_GetTxConfirmationState
 */
#define CANIF_GET_TX_CONFIRMATION_STATE_SID     0x19
#endif

/* FC_VariationPoint_START */
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ControllerErrorPassive
 */
#define CANIF_CONTROLLER_ERRORPASSIVE_SID       0x22
/* FC_VariationPoint_END */

/* FC_VariationPoint_START */
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ResetDynamicTxId
 */
#define CANIF_RESET_DYNAMIC_TXID_SID            0x23
/* FC_VariationPoint_END */

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_CheckBaudrate
 */
#define CANIF_CHECKBAUDRATE_SID                    0x1A

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ChangeBaudrate
 */
#define CANIF_CHANGEBAUDRATE_SID                0x1B
/* FC_VariationPoint_START */
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_SetBaudrate
 */
#define CANIF_SETBAUDRATE_SID                   0x27
/* FC_VariationPoint_END */
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ClearTrcvWufFlag
 */
#define CANIF_CLEARTRCVWUFFLAG_SID                0x1E

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_CheckTrcvWakeFlag
 */
#define CANIF_CHECKTRCVWAKEFLAG_SID                0x1F

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ClearTrcvWufFlagIndication
 */
#define CANIF_CLEARTRCVWAKEFLAGIND_SID            0x20

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CANIF_CHECKTRCVWAKEFLAGIND_SID
 */
#define CANIF_CHECKTRCVWAKEFLAGIND_SID            0x21

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ConfirmPnAvailability
 */
#define CANIF_CONFIRMPNAVAILABILITY_SID            0x24

/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_CancelTransmit
 */
#define CANIF_CANCELTRANSMIT_SID                0x25
/* FC_VariationPoint_START */
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ReturnTxPduId
 */
#define CANIF_RETURN_TX_PDU_ID_SID                0x1C
/**
 * @ingroup CANIF_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanIf_ReturnRxPduId
 */
#define CANIF_RETURN_RX_PDU_ID_SID                0x1D
/* FC_VariationPoint_END */
/* Error IDs */
#if (CANIF_DEV_ERROR_DETECT != STD_OFF)

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_CANID: API service called with invalid parameter
 * */
#define CANIF_E_PARAM_CANID                     10

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_DLC: API service called with invalid parameter
 * */
#define CANIF_E_PARAM_DLC                       11

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_HRH: API service called with invalid parameter
 * */
#define CANIF_E_PARAM_HRH                       12

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_LPDU: API service called with invalid parameter
 * */
#define CANIF_E_PARAM_LPDU                      13

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_CONTROLLER: API service called with invalid parameter
 * */
#define CANIF_E_PARAM_CONTROLLER                14

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_CONTROLLERID: API service called with invalid parameter
 * */
#define CANIF_E_PARAM_CONTROLLERID              15

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_WAKEUPSOURCE: API service called with invalid parameter
 * */
#define CANIF_E_PARAM_WAKEUPSOURCE              16

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_TRCV: API service called with invalid parameter
 * */
#define CANIF_E_PARAM_TRCV                      17

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_TRCVMODE: API service called with invalid parameter
 * */
#define CANIF_E_PARAM_TRCVMODE                  18

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_TRCVWAKEUPMODE: API service called with invalid parameter
 * */
#define CANIF_E_PARAM_TRCVWAKEUPMODE            19

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_PARAM_POINTER: API service called with invalid pointer
 * */
#define CANIF_E_PARAM_POINTER                   20

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_UNINIT: API service used without module initialization
 * */
#define CANIF_E_UNINIT                          30

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_NOK_NOSUPPORT: Requested API operation is not supported
 * */
#define CANIF_E_NOK_NOSUPPORT                   40

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_INVALID_RXPDUID: Receive PDU ID invalid
 * */
#define CANIF_E_INVALID_RXPDUID                 60

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * CANIF_E_INVALID_TXPDUID: Transmit PDU ID invalid
 * */
#define CANIF_E_INVALID_TXPDUID                 50


/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * Not specified in CANIF 4.0, used in CanIf_SetControllerMode()
 * */
#define CANIF_E_PARAM_CONTROLLERMODE            61

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * Not specified in CANIF 4.0, used in CanIf_Transmit(), Invalid Lenght passed by Upper Layer
 * */
#define CANIF_TX_DLC_ERROR                      62

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * If (cfg_dlc != 0 && rx_dlc < cfg_dlc), then report invalid dlc error
 * */
#define CANIF_E_INVALID_DLC                     63

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * If Pdu mode is OFFLINE, then report controller stopped error
 * */
#define CANIF_E_CTRL_STOPPED                    64

/**
 * @ingroup CANIF_PRIV_H
 * CANIF: DET Error ID'd*
 * During wakeup check if device is not in sleep mode then report not sleep error
 * */
#define CANIF_E_CTRL_NOT_SLEEP                  65

#endif


/**
 * @ingroup CANIF_PRIV_H
 *
 * Invokes the SchM_Enter function to enter a module local exclusive area.
 */


/**
 * @ingroup CANIF_PRIV_H
 *
 * Invokes the SchM_Exit function to exit an exclusive area.
 */

/**
 * @ingroup CANIF_PRIV_H
 *
 * Return value in case wakeup event / validation was not available
 */
#define CANIF_WAKEUP_SOURCE_CLEAR               0


/**
 * @ingroup CANIF_PRIV_H
 *
 *  Maximum value a STANDARD CAN ID can have
 */
#define CANIF_CAN_STD_VAL                       0x7FFu


/**
 * @ingroup CANIF_PRIV_H
 *
 *  Maximum value a EXTENDED CAN ID can have
 */
#define CANIF_CAN_XTD_VAL                       0x1FFFFFFFu


/**
 * @ingroup CANIF_PRIV_H
 *
 *  Values used to come out of the function
 */
#define CANIF_RESET                             0
/**
 * @ingroup CANIF_PRIV_H
 *
 * Values used to come out of the function
 */
#define CANIF_SET                               1


/**
 * @ingroup CANIF_PRIV_H
 *
 * Maximum length of DLC
 */
/* FC_VariationPoint_START */
#if(CANIF_FD_SUPPORT == STD_ON)
#define CANIF_MAX_DLC                           64
#else
/* FC_VariationPoint_END */
#define CANIF_MAX_DLC                           8
/* FC_VariationPoint_START */
#endif
/* FC_VariationPoint_END */


/**
 * @ingroup CANIF_PRIV_H
 *
 * Configuration for reading Rx Notification status only
 */
#define CANIF_READ_NOTIFSTATUS                  0x10


/**
 * @ingroup CANIF_PRIV_H
 *
 * Configuration for reading received data only
 */
#define CANIF_READ_DATA                         0x01


/**
 * @ingroup CANIF_PRIV_H
 *
 * Configuration for reading both notification status and data
 */
#define CANIF_READ_NOTIFSTATUS_DATA             0x11


/**
 * @ingroup CANIF_PRIV_H
 *
 *  Configuration for reading neither notification status nor data
 */
#define CANIF_READ_NONE                         0x00


/**
 * @ingroup CANIF_PRIV_H
 *
 * Currently since the PduIdtype is uint8, the value is 255u.
 *  If the PduIdType changes to uint16, the value has to be changed to 65535u
 */
#define CANIF_STATIC                            255u


/**
 * @ingroup CANIF_PRIV_H
 *
 * Buffer offset when buffer is not allocated to the Pdu
 */
#define CANIF_MAX_BUFFER_OFFSET                 0xFFFFu


/**
 * @ingroup CANIF_PRIV_H
 *
 *  Pdu Index for FULL CAN Pdus
 */
#define CANIF_MAX_PDU_INDEX                     0xFFu


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 * @ingroup CANIF_PRIV_H
 *
 *  Flag to check if the CAN Interface is Initialized(TRUE) or Not Initialized (FALSE)
 */
#define CANIF_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"
extern VAR(boolean, CANIF_VAR) CanIf_Init_Flag;
#define CANIF_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"

/**
 * @ingroup CANIF_PRIV_H
 *
 * Callback function Array
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_CallbackFuncType, CANIF_CONST) CanIf_Callback;
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"

/*The below part of the code shall be enabled only for Pre-Compile.
 * For Post-build, the extern declarations are available in CanIf_Cfg.h*/
/*-----------------------------------------------------------------------------*/
#if(CANIF_VARIANT_INFO == 1)
/**
 * @ingroup CANIF_PRIV_H
 *
 *  TX handle configuration array
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_TxPduInfo, CANIF_CONST) CanIf_TxPduConfig_0[CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0];
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"


#if(CANIF_CANNM_TXID_FILTER != STD_OFF)
/**
 * @ingroup CANIF_PRIV_H
 *
 * List of CanNm Tx-Pdus
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_CanIdType, CANIF_CONST) CanIf_CanNmTxId_0[];
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
#endif



/**
 * @ingroup CANIF_PRIV_H
 *
 * RX handle configuration array
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_RxPduConfigType, CANIF_CONST) CanIf_RxPduConfig_0[CANIF_NUM_CANRXPDUIDS_0];
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"

#if (CANIF_BASIC_CAN_SUPPORT_LIST != 0)
/**
 * @ingroup CANIF_PRIV_H
 *
 * CanIds configured to be received as a  'list'
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_CanIdListConfigType, CANIF_CONST) CanIf_CanIdListConfig_0[CANIF_NUM_LIST_CANID_0];
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
#endif

#if (CANIF_RXPDU_CANID_RANGE != STD_OFF)
/**
 * @ingroup CANIF_PRIV_H
 *
 * CanIds configured to be received as a 'range'
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_RxPduCanIdRangeConfigType, CANIF_CONST) CanIf_RxPduCanIdRangeConfig_0[];
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
#endif

/**
 * @ingroup CANIF_PRIV_H
 *
 * List of HRHs configured
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_HrhConfigType, CANIF_CONST) CanIf_HrhConfig_0[CANIF_NUM_HRH_HANDLES_0];
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"


/**
 * @ingroup CANIF_PRIV_H
 *
 * Rx Callback functions with the parameters - PduIdType, const CanIf_PduInfoType*
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_RxCbk_Prototype, CANIF_CONST) CanIf_RxCbk_0[];
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
/**
 * @ingroup CANIF_PRIV_H
 *
 * Rx Callback functions with the parameters - PduIdType, const CanIf_PduInfoType*
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_CddRxCbk_Prototype, CANIF_CONST) CanIf_CddRxCbk_0[];
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
/**
 * @ingroup CANIF_PRIV_H
 *
 * Rx Callback functions with the parameters - Can_HwHandleType, CanId, CanDlc, CanSduPtr*
 */
#if (CANIF_READBUFFERID != STD_OFF)
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_J1939RxCbk_Prototype,CANIF_CONST) CanIf_J1939RxCbk_0;
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
#endif
/**
 * @ingroup CANIF_PRIV_H
 *
 * Tx Callback functions with the parameters - PduIdType
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST(CanIf_TxCbk_Prototype, CANIF_CONST) CanIf_TxCbk_0[];
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"

/* FC_DeviationPoint_START */
#if (CANIF_DYNAMIC_ID != STD_OFF)
/* FC_DeviationPoint_END */

/* FC_CODE_START */
//#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
 /* FC_CODE_END */
/**
 * @ingroup CANIF_PRIV_H
 *
 *  Store the CanId's which was set by the CanIf_SetDynamicTxPduId( )
 */
#define CANIF_START_SEC_VAR_CLEARED_32
#include "CanIf_MemMap.h"
extern VAR(uint32, CANIF_VAR) CanIf_Dynamic_CanTxPdu_CanId_0[CANIF_NUM_DYNAMIC_CANTXPDUIDS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_32
#include "CanIf_MemMap.h"
#endif


/**
 * @ingroup CANIF_PRIV_H
 *
 * Store the Device Mode and Channel Mode of each controller
 */
#define CANIF_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
extern VAR(CanIf_ControllerStateType, CANIF_VAR) CanIf_ControllerState_0[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"

/**
 * @ingroup CANIF_PRIV_H
 *
 * Store the Notification Status of each CanTxPduId
 */
#define CANIF_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
extern VAR(CanIf_NotifStatusType, CANIF_VAR) CanIf_TxNotification_0[CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"

#if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)

/**
 * @ingroup CANIF_PRIV_H
 *
 * Store the Notification Status of each CanRxPduId
 */
#define CANIF_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
extern VAR(CanIf_NotifStatusType, CANIF_VAR) CanIf_RxNotification_0[CANIF_NUM_CANRXPDUIDS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
#endif

 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

/* FC_CODE_START */
//#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
/*  FC_CODE_END */


/**
 * @ingroup CANIF_PRIV_H
 *
 * Array to hold the transmit buffer allocation status
 */
#define CANIF_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"
extern VAR(boolean, CANIF_VAR) CanIf_TxBufferAllocated_0[CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"
/**
 * @ingroup CANIF_PRIV_H
 *
 * BASIC HTH busy status Array
 */
extern VAR(boolean, CANIF_VAR) CanIf_HTHBusyStatusFlag_a_b_0[CANIF_NUM_BASIC_HTH_0];
#define CANIF_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"
/**
 * @ingroup CANIF_PRIV_H
 *
 * TxBuffer Array
 */
#define CANIF_START_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
extern VAR(uint8, CANIF_VAR) CanIf_TxBuffer_0[CANIF_TXBUFFER_SIZE_0];
#define CANIF_STOP_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
#endif
/* FC_DeviationPoint_START */
#if (CANIF_RECEIVE_BUFFER != STD_OFF)
/* FC_DeviationPoint_END */

/* FC_CODE_START */
 //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */
/**
 * @ingroup CANIF_PRIV_H
 *
 *  RxBuffer Array
 */
#define CANIF_START_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
extern VAR(uint8, CANIF_VAR) CanIf_RxBuffer_0[CANIF_RXBUFFER_SIZE_0];
#define CANIF_STOP_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
#endif

#if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)

/**
 * @ingroup CANIF_PRIV_H
 *
 * To store the wakeup events
 */
#define CANIF_START_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
extern VAR(uint8, CANIF_VAR) CanIf_WakeUp_Event[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"

/**
 * @ingroup CANIF_PRIV_H
 *
 *  To store the status of a new Rx message
 */
#define CANIF_START_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
extern VAR(uint8, CANIF_VAR) CanIf_NewMsg_Rx[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
#endif


#if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)

/**
 * @ingroup CANIF_PRIV_H
 *
 * Array to hold the transmit confirmation status
 */
#define CANIF_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
extern VAR(CanIf_NotifStatusType, CANIF_VAR) CanIf_TxConf_State[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
#endif

#if (CANIF_PUBLIC_PN_SUPPORT)
/**
 * @ingroup CANIF_PRIV_H
 *
 *  Controllers with PN-Pdus
 */
#define CANIF_START_SEC_CONST_BOOLEAN
#include "CanIf_MemMap.h"
extern CONST (boolean, CANIF_CONST) CanIf_PNTxPdu_Config_Ctrl_a_0[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_CONST_BOOLEAN
#include "CanIf_MemMap.h"

/**
 * @ingroup CANIF_PRIV_H
 *
 * Flag to indicate whether a PN-Pdu must be transmitted first.
 */
#define CANIF_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"
extern VAR (boolean, CANIF_CONST) CanIf_PNTxPdu_CntrlFlg_a_0[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"
#endif


/*Wakeup LUT*/
#if(CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
/**
 * @ingroup CANIF_PRIV_H
 *
 * WakeupSourceId - Transceiver Id Look up table
 */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
extern CONST (CanIf_WakeupLUT_Type, CANIF_CONST) CanIf_Wakeup_LUT_0[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
#endif

#endif
/*-----------------------------------------------------------------------------*/

#if (CANIF_VARIANT_INFO ==2)
/*This hold the current config set details*/
#define CANIF_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
extern P2CONST(CanIf_ConfigType, AUTOMATIC, AUTOMATIC) CanIf_ConfigSetPtr;
#define CANIF_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_VAR_FAST_CLEARED_8
#include "CanIf_MemMap.h"
extern VAR(uint8, AUTOMATIC) CanIf_ActiveCfgSet;
#define CANIF_STOP_SEC_VAR_FAST_CLEARED_8
#include "CanIf_MemMap.h"
#endif

/* Check whether given condition is satisfied, call Det_ReportError() */
#if CANIF_DEV_ERROR_DETECT != STD_OFF

     /**
       * @ingroup CANIF_PRIV_H
       *
       * Macro For functions with return type as 'void'
       */

    #define CANIF_DET_REPORT_ERROR(CONDITION, API, ERROR)                                                       \
                                   if(CONDITION)                                                                \
                                   {                                                                            \
                                        Det_ReportError((CANIF_MODULE_ID), (CANIF_INSTANCE_ID), (API), (ERROR));\
                                        return;                                                                 \
                                   }


     /**
       * @ingroup CANIF_PRIV_H
       *
       * Macro For functions with return type as  'Std_ReturnType'
       */
    #define CANIF_DET_REPORT_ERROR_NOK(CONDITION, API, ERROR)                                                   \
                                   if(CONDITION)                                                                \
                                   {                                                                            \
                                        Det_ReportError((CANIF_MODULE_ID), (CANIF_INSTANCE_ID), (API), (ERROR));\
                                        return E_NOT_OK;                                                        \
                                   }

     /**
       * @ingroup CANIF_PRIV_H
       *
       * Macro For functions with return type as 'CanIf_NotifStatusType'
       */

    #if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF || CANIF_READTXPDU_NOTIFY_STATUS_API != STD_OFF || CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
        #define CANIF_DET_REPORT_ERROR_NO_NOTIF(CONDITION, API, ERROR)                                          \
                                   if(CONDITION)                                                                \
                                   {                                                                            \
                                        Det_ReportError((CANIF_MODULE_ID), (CANIF_INSTANCE_ID), (API), (ERROR));\
                                        return CANIF_NO_NOTIFICATION;                                           \
                                   }
    #endif

#else
    #define CANIF_DET_REPORT_ERROR(CONDITION, API, ERROR)

    #define CANIF_DET_REPORT_ERROR_NOK(CONDITION, API, ERROR)

    #if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF || CANIF_READTXPDU_NOTIFY_STATUS_API != STD_OFF || CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
        #define CANIF_DET_REPORT_ERROR_NO_NOTIF(CONDITION, API, ERROR)
    #endif

#endif

/*Trcv LUT*/
#if (CANIF_TRCV_DRV_CFG != STD_OFF)
/**
 * @ingroup CANIF_PRIV_H
 *
 * Transceiver Look up table
 */
#define CANIF_START_SEC_CONST_8
#include "CanIf_MemMap.h"
extern CONST (uint8, CANIF_CONST) CanIf_Trcv_LUT[CANIF_NUM_TRANSCEIVERS];
#define CANIF_STOP_SEC_CONST_8
#include "CanIf_MemMap.h"
#endif

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
 /* FC_DeviationPoint_START */
#if ((CANIF_TRANSMIT_BUFFER != STD_OFF) || (CANIF_RECEIVE_BUFFER != STD_OFF))
 /* FC_DeviationPoint_END */

 /* FC_CODE_START */
  //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF) || (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */
/**
 * @ingroup CANIF_PRIV_H
 *
 *  Service called by CanIf to clear the transmit/ receive buffer .       \n
 *
 *  @param       Controller -  controller ID                      \n
 *  @param       BufferType   - Transmit or Receive Buffer   \n
 *
 *  @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_ClearBuffer(
                                                    VAR(uint8, AUTOMATIC) Controller,
                                                    VAR(CanIf_BufferType, AUTOMATIC) BufferType
                                               );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
/**
 * @ingroup CANIF_PRIV_H
 *
 *  Service called by CanIf function - CanIf_Transmit() to write into the transmit buffer .       \n
 *
 *  @param       CanTxPduId -  pdu id  for Tx msg                      \n
 *  @param       PduInfoPtr   -  Tx message   \n
 *
 *  @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_WriteTxBuffer(
                                                    VAR(PduIdType, AUTOMATIC) CanTxPduId,
                                                    P2CONST (PduInfoType, AUTOMATIC, CANIF_APPL_CONST) PduInfoPtr
                                                 );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

/**
 * @ingroup CANIF_PRIV_H
 *
 *  Service called by CanIf function - CanIf_SetChannelMode() to clear the transmit buffer.       \n
 *
 *  @param       Controller -     controller ID                    \n
 *
 *  @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_ClearTxChannelBuffer(VAR(uint8, AUTOMATIC) Controller);
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif
/* FC_DeviationPoint_START */
#if (CANIF_RECEIVE_BUFFER != STD_OFF)
/* FC_DeviationPoint_END */

/* FC_CODE_START */
 //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */
/**
 * @ingroup CANIF_PRIV_H
 *
 *  Service called by CanIf function - CanIf_RxIndication() to write data into the receive buffer.       \n
 *
 *  @param       CanSduPtr -     Rx message                    \n
 *  @param      RxPduCfgPtr   -  Reference to  Canif_RxPduConfig[]\n
 *
 *  @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_WriteRxBuffer(
                                                    P2CONST (uint8, AUTOMATIC, CANIF_APPL_CONST) CanSduPtr,
                                                    P2CONST(CanIf_RxPduConfigType, AUTOMATIC, AUTOMATIC) RxPduCfgPtr
                                                 );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
/**
 * @ingroup CANIF_PRIV_H
 *
 * Service called by CanIf function CanIf_ReadRxPduData() to read data from the receive buffer.       \n
 *
 *  @param       PduInfoPtr -    Rx message           \n
 *  @param       RxPduCfgPtr   -  Reference to  Canif_RxPduConfig[]  \n
 *
 *  @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_ReadRxBuffer(
                                                    P2VAR (PduInfoType, AUTOMATIC, CANIF_APPL_CONST) PduInfoPtr,
                                                    P2CONST(CanIf_RxPduConfigType, AUTOMATIC, AUTOMATIC) RxPduCfgPtr
                                                );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(PduIdType, CANIF_CODE) CanIf_SearchRxPduId(P2CONST(CanIf_RxPduConfigType, AUTOMATIC, CANIF_CONST) CanIf_RxPduConfigPtr,
                                                VAR(uint16, AUTOMATIC) CanIf_Num_Elements,
                                                VAR(PduIdType, AUTOMATIC) CanRxPduId,
                                                P2VAR(uint8, AUTOMATIC, CANIF_APPL_CONST) SearchStatusPtr);
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#endif  /* CANIF_PRIV_H */

/* FC_VariationPoint_START */
/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 1     10.07.2015 BSH4KOR
*   CSCRM00784039;CSCRM00892934;CSCRM00893937;CSCRM00894635;CSCRM00934603;CSCRM0
*   0832240;CSCRM00882025;CSCRM00882331;CSCRM00902183;CSCRM00910861;CSCRM0093820
*   1;CSCRM00947770
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00784039;CSCRM00892934;CSCRM00893937;CSCRM00894635;CSCRM00934603;CSCRM0
*   0832240;CSCRM00882025;CSCRM00882331;CSCRM00902183;CSCRM00910861;CSCRM0093820
*   1;CSCRM00947770
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00893279;CSCRM00835761;CSCRM00878627;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 1     03.06.2015 BSH4KOR
*   CSCRM00594833;CSCRM00850621;CSCRM00874858;CSCRM00797149;CSCRM00878842
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00699825;CSCRM00850625;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00823532;CSCRM00782054;CSCRM00774551;CSCRM00797886;CSCRM00835835
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00763718	[CanIf & Xcp] CanIf_Xcp_Aspects.ext file shall be updated.
*   CSCRM00762010	[ComStd][CanIf]: "null evaluation" error for optional enum 
*   values in AEEE-Pro tool
*   CSCRM00723839	[ComStd][CanIf] change DEM errors to DET according to AR4.0.3
*   CSCRM00766604	[ComStd4.0_CanIf_CanSm]: Fix all the BCT errors & warnings in 
*   Problems Log for ComSrv modules
*   CSCRM00759288	[ComStd][CanIf]: Data output declaration in BAMF
*   CSCRM00752755	[ComStd][CanIf] INPUT_VALIDATION fails for not generated Id's
*   CSCRM00752781	[ComStd][CanIf 4.0] - PDU for XCP shall have no DLC check --> 
*   Validator
*   CSCRM00766092	[CanIf 4.0]Stack overflow of BCT happens during code 
*   generation when the CanId range exceeds the value of 1052
*   CSCRM00637819	[ComStd][CanIf] validation error missing for CanIds
*   CSCRM00763480	[ComStd][CanIf] Update doors specifications for Aspice 
*   compliant
*   CSCRM00766065	[CanIf 4.0] rba_ArxmlGen_validate throws error when 
*   calibration is supported
* 
* AR40.15.1.0; 0     12.11.2014 BSH4KOR
*   CSCRM00723242	[ComStd][CanIf] CAN-FD support 64 Bytes
*   CSCRM00717205	[ComStd][CanIf][CanSm]Remove valid warnings which were 
*   identified in MISRA QAC.
*   CSCRM00712606	[ComStd][Can] Activation of INPUT_VALIDATION1 in the AR4.0 
*   COMP specific BAMF
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00670223	[ComStd][CanIf][AR40]Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration ans measurement data in A2L
*   CSCRM00669664	[CUBAS][CanIf] CDG-SMT identification in BAMF
*   CSCRM00671602	[CanIf AR40]Updating J1939Tp_CanIf_Aspects.ext file
*   CSCRM00686084	[ComStd][CanIf]Ignore the CanFD bit in CanIf
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.10.0.0; 1     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00611680	[CanIf][AR40]Change MemMap tags from __SPRAM to __DEFAULT
*   CSCRM00601711	[CanIf] Multi-Core Support
*   CSCRM00588419	[CanIf4.0] Defect correction [Can] pending Rx indication will 
*   be processed by next Can Rx interrupt
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest 
*   understanding
*   CSCRM00610596	[CanIf AR40]Add J1939Tp in the IF case of 
*   CanIf_CfgC_TxPduCfg.xpt
*   CSCRM00599582	[CanIf]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00605299	[CanIf AR40]To fix code generation issues in CanIf
*   CSCRM00608086	[ComStd]CanIf: Service for CanIfTxPduTargetPduId -> 
*   CanIfTxPduId conversion - Improvement
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:CanIf_Priv$
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
