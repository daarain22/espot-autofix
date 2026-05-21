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
* $Namespace_:\Comp\PduR$
* $Class_____:H$
* $Name______:PduR$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef PDUR_H
#define PDUR_H
/**
 * \defgroup PDUR_H    PduR - AUTOSAR interfaces to Upper Layer and Lower Layer.
 * This interface provides the public export of Component PduR and is to be included by the upper layer Component and Lower Layer Component\n
 * To use this interface include the header <b>PduR.h</b>
 */

/* Identification information */
/**
 * @ingroup PDUR_H
 *
 * Module Id refers to a unique ID assigned by Autosar to every Module/Component within the Autosar BSW, used to indicate that module which is reporting the error during the call of Det_ReportError()\n
 */
#define PDUR_MODULE_ID            51u      /* PDUR_CUBAS 217 */


/**
 * @ingroup PDUR_H
 *
 * Used to declare the Major Release Number of Autosar Main Baseline under which this Component PduR is delivered
 */
#define PDUR_AR_RELEASE_MAJOR_VERSION     4u
/**
 * @ingroup PDUR_H
 *
 * Used to declare the Minor Release Number of Autosar Main Baseline under which this Component PduR is delivered
 */
#define PDUR_AR_RELEASE_MINOR_VERSION     0u
/**
 * @ingroup PDUR_H
 *
 * Used to declare the Revision Release Number of Autosar Main Baseline under which this Component PduR is delivered
 */
#define PDUR_AR_RELEASE_REVISION_VERSION     2u
/**
 * @ingroup PDUR_H
 *
 * Used to declare the Major Release Number of Autosar Main Baseline for Ethernet stack, especially for SoAd under which this Component PduR is delivered
 */
#define PDUR_ETHSTD_AR_RELEASE_MAJOR_VERSION     4u
/**
 * @ingroup PDUR_H
 *
 * Used to declare the Minor Release Number of Autosar Main Baseline for Ethernet stack, especially for SoAd under which this Component PduR is delivered
 */
#define PDUR_ETHSTD_AR_RELEASE_MINOR_VERSION     1u
/**
 * @ingroup PDUR_H
 *
 * Used to declare the Revision Release Number of Autosar Main Baseline for Ethernet stack, especially for SoAd under which this Component PduR is delivered
 */
#define PDUR_ETHSTD_AR_RELEASE_REVISION_VERSION     1u
/**
 * @ingroup PDUR_H
 *
 * Used to declare Software Major Version number of Component PduR, used during the call of PduR_GetVersionInfo()
 */
#define PDUR_SW_MAJOR_VERSION     18u
/**
 * @ingroup PDUR_H
 *
 * Used to declare Software Minor Version number of Component PduR, used during the call of PduR_GetVersionInfo()
 */
#define PDUR_SW_MINOR_VERSION     0u
/**
 * @ingroup PDUR_H
 *
 * Used to declare Software Patch Version number of Component PduR, used during the call of PduR_GetVersionInfo()
 */
#define PDUR_SW_PATCH_VERSION     1u
/* PDUR_CUBAS_end 236 */
/**
 * @ingroup PDUR_H
 *
 * Vendor Id refers to a unique ID assigned by Autosar to every Member of Autosar Consortium, used to indicate the vendor during the call of Det_ReportError()\n
 */
#define PDUR_VENDOR_ID            6u       /* PDUR_CUBAS 236 */
/**
 * @ingroup PDUR_H
 *
 * Instance Id refers to an ID assigned by Autosar to identify every unique instance of one Module/Component, used to indicate that module instance which is reporting the error during the call of Det_ReportError()\n
 */
#define PDUR_INSTANCE_ID          0u
/**
 * @ingroup PDUR_H
 *
 * magic number - Required only for configuration\n
 */
#define PDUR_CONFIGTYPE_MAGIC      (0x025fe8a7uL)
/* ------------------------------------------------------------------------ */

/* Do not change below 2 files inclusion order. */
#include "PduR_Cfg.h"                              /* PDUR_CUBAS 132 */
#include "PduR_Types.h"                            /* PDUR_CUBAS 132 */


/* ------------------------------------------------------------------------ */
/* Error IDs */


/**
 * @ingroup PDUR_H
 * PDUR: DET Error ID'd*
 * PDUR_E_CONFIG_PTR_INVALID: API service called with Invalid configuration pointer
 * */
#define PDUR_E_CONFIG_PTR_INVALID      ((uint8)0x00)
/**
 * @ingroup PDUR_H
 * PDUR: DET Error ID'd*
 * PDUR_E_INVALID_REQUEST: API service used without module initialization or PduR_Init called in any state other than PDUR_UNINIT
 * */
#define PDUR_E_INVALID_REQUEST         ((uint8)0x01)
/**
 * @ingroup PDUR_H
 * PDUR: DET Error ID'd*
 * PDUR_E_PDU_ID_INVALID: API service called Invalid PDU identifier
 * */
#define PDUR_E_PDU_ID_INVALID          ((uint8)0x02)
/**
 * @ingroup PDUR_H
 * PDUR: DET Error ID'd*
 * PDUR_E_TP_TX_REQ_REJECTED: TP module rejects a transmit request for a valid PDU identifier
 * */
#define PDUR_E_TP_TX_REQ_REJECTED      ((uint8)0x03)

/**
 * @ingroup PDUR_H
 * PDUR: DET Error ID'd*
 * PDUR_E_PARAM_INVALID: If any of the parameter passed is out of respective ranges
 * */
#define PDUR_E_DUPLICATE_IPDU_ID ((uint8)0x06)
/**
 * @ingroup PDUR_H
 * PDUR: DET Error ID'd*
 * PDUR_E_ROUTING_TABLE_ID_INVALID: If the routing table is invalid that is given to the PduR_EnableRouting or PduR_DisableRouting functions
 * */
#define PDUR_E_ROUTING_TABLE_ID_INVALID ((uint8)0x08)
/**
 * @ingroup PDUR_H
 * PDUR: DET Error ID'd*
 * PDUR_E_ROUTING_TABLE_ID_INVALID: If the routing table is invalid that is given to the PduR_EnableRouting or PduR_DisableRouting functions
 * */
#define PDUR_E_NULL_POINTER ((uint8)0x09)




/* ------------------------------------------------------------------------ */
/* Service IDs */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_Init
 */
#define PDUR_SID_INIT                   (0)    /* PduR_Init */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_GetVersionInfo
 */
#define PDUR_SID_GETVERINFO             (1)   /* PduR_GetVersionInfo */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_GetConfigurationId
 */
#define PDUR_SID_GETCFGID               (2)   /* PduR_GetConfigurationId */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_ComTransmit
 */
#define PDUR_SID_COMTX                  (3)   /* PduR_ComTransmit */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_IpduMTransmit
 */
#define PDUR_SID_IPDUMTX                (6)   /* PduR_IpduMTransmit */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_ComCancelReceive
 */
#define PDUR_SID_COMCNCLRX              (4)   /* PduR_ComCancelReceive */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_ComCancelTransmit
 */
#define PDUR_SID_COMCNCLTX              (5)   /* PduR_ComCancelTransmit */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_IpduMRxIndication
 */
#define PDUR_SID_IPDUMRXIND   (11)    /* PduR_IpduMRxIndication */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_IpduMTxConfirmation
 */
#define PDUR_SID_IPDUMTXCONF  (12)    /* PduR_IpduMTxConfirmation */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_IpduMTriggerTransmit
 */
#define PDUR_SID_IPDUMTRIGTX  (13)    /* PduR_IpduMTriggerTransmit */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_DisableRouting
 */
#define PDUR_SID_DISABLEROUTING         (7)   /* PduR_DisableRouting */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_EnableRouting
 */
#define PDUR_SID_ENABLEROUTING          (8)   /* PduR_EnableRouting */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_DcmChangeParameter
 */
#define PDUR_SID_DCMCHANGEPARAMETER     (9)   /* PduR_DcmChangeParameter */
/**
 * @ingroup PDUR_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see PduR_ReadParameter
 */
#define PDUR_SID_READPARAMETER          (10)  /* PduR_ReadParameter */



/* ------------------------------------------------------------------------ */


/* PduR_LayerType */
/* Allocate each layer a separate bit, so that a PduR_LayerType
 * can be treated as a collection of flags. */
/**
 * @ingroup PDUR_H
 *
 * Allocate CanTp layer a separate bit, so that a PduR_LayerType_CanTp can be treated as flag.
 */
#define PDUR_LAYER_CANTP           ((uint8)0x01)
/**
 * @ingroup PDUR_H
 *
 * Allocate FrTp layer a separate bit, so that a PduR_LayerType_FrTp can be treated as flag.
 */
#define PDUR_LAYER_FRTP            ((uint8)0x02)
/**
 * @ingroup PDUR_H
 *
 * Allocate LinTp layer a separate bit, so that a PduR_LayerType_LinTp can be treated as flag.
 */
#define PDUR_LAYER_LINTP           ((uint8)0x04)
/**
 * @ingroup PDUR_H
 *
 * Allocate CanIf layer a separate bit, so that a PduR_LayerType_CanIf can be treated as flag.
 */
#define PDUR_LAYER_CANIF           ((uint8)0x10)
/**
 * @ingroup PDUR_H
 *
 * Allocate FrIf layer a separate bit, so that a PduR_LayerType_FrIf can be treated as flag.
 */
#define PDUR_LAYER_FRIF            ((uint8)0x20)
/**
 * @ingroup PDUR_H
 *
 * Allocate LinIf layer a separate bit, so that a PduR_LayerType_LinIf can be treated as flag.
 */
#define PDUR_LAYER_LINIF           ((uint8)0x40)
/**
 * @ingroup PDUR_H
 *
 * Allocate a separate bit, so that a PduR_Multicast can be treated as flag.Only used for TP/FIFO routes
 */
#define PDUR_MULTICAST             ((uint8)0x80)    /* Only used for TP/FIFO routes */
/**
 * @ingroup PDUR_H
 *
 * Allocate IpduM Lo layer a separate bit, so that a PduR_LayerType_IpduMLo can be treated as flag.
 */
#define PDUR_LAYER_IPDUMLO         ((uint8)0x08)
/**
 * @ingroup PDUR_H
 *
 * Allocate J1939Tp layer a separate bit, so that a PduR_LayerType_J1939Tp can be treated as flag.
 */
#define PDUR_LAYER_J1939TP         ((uint8)0x08)

/* ------------------------------------------------------------------------ */
/* PDUR_CUBAS 020 begin */
/**
 * @ingroup PDUR_H
 *
 * Event IDs
 * typedef enum {
 *    PDUR_EVENT_RXINDICATION = 0x01,
 *   PDUR_EVENT_TRANSMITCONFIRMATION ,
 *   PDUR_EVENT_COPYTXDATA,
 *   PDUR_EVENT_COPYRXDATA ,
 *   PDUR_EVENT_TRANSMIT,
 *   PDUR_EVENT_CANCELTRANSMIT,
 *   PDUR_EVENT_TRIGGERTRANSMIT
 *    } PduR_EventType;
 */
typedef enum {
    PDUR_EVENT_RXINDICATION = 0x01,
    PDUR_EVENT_TRANSMITCONFIRMATION ,
    PDUR_EVENT_COPYTXDATA,
    PDUR_EVENT_COPYRXDATA ,
    PDUR_EVENT_TRANSMIT,
    PDUR_EVENT_CANCELTRANSMIT,
    PDUR_EVENT_TRIGGERTRANSMIT
} PduR_EventType;
/* PDUR_CUBAS 020 end */

/* ------------------------------------------------------------------------ */
/* Begin a set of variable definitions */

/**
 * @ingroup PDUR_H
 *
 * Section code start
 */
#define PDUR_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */

/**
 * @ingroup PDUR_H
 *
 * PduR_Base: Access to configuration  \n
 *
 */
extern P2CONST( PduR_PBConfigType, PDUR_VAR, PDUR_APPL_CONST ) PduR_Base;

/* Section code stop
*/
#define PDUR_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "PduR_MemMap.h"

/**
 * @ingroup PDUR_H
 *
 * This Macro is used to point to that particular structure which is generated in PduR_PBConfigType structure
 */
/* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */
#define PDUR_BASE(s)          (PduR_Base->s)
/**
 * @ingroup PDUR_H
 *
 *
 * This Macro is used to point to that any Lower Transport protocol structure which is generated in PduR_PBConfigType structure
 */
/* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */
#define PDUR_BASE_LOTP(n,s)       (PduR_Base->LoTpConf[n].s)
/**
 * @ingroup PDUR_H
 *
 * This Macro is used to point to that any Lower Communication Interface which is direct as data provision
 *  structure which is generated in PduR_PBConfigType structure
 */
/* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */
#define PDUR_BASE_LOIFD(n,s)      (PduR_Base->LoIfDConf[n].s)
/**
 * @ingroup PDUR_H
 *
 * This Macro is used to point to that any Lower Communication Interface which is trigger transmit as data provision
 *  structure which is generated in PduR_PBConfigType structure
 */
/* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */
#define PDUR_BASE_LOIFTT(n,s)     (PduR_Base->LoIfTTConf[n].s)
/**
 * @ingroup PDUR_H
 *
 * PduR_DcmTransmit: Access to dcmToLo configuration  \n
 */
/* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */
#define PDUR_BASE_UPTP(n,s)        (PduR_Base->UpTpConf[n].s)       /* PduR_DcmTransmit */
/**
 * @ingroup PDUR_H
 *
 * PduR_<UpTp>CancelReceive: Access to <UpTp>ToLoRx configuration  \n
 */
#define PDUR_BASE_UPTPCANCELRX(n,s)        (PduR_Base->PduR_UpTpToLoTpRxCfg[n].s)       /* PduR_<UpTp>CancelReceive */
/**
 * @ingroup PDUR_H
 *
 * PduR_ComTransmit: Access to comtolo configuration  \n
 */
#define PDUR_COM_TX_BASE        PDUR_BASE(comToLo)       /* PduR_ComTransmit */
/**
 * @ingroup PDUR_H
 *
 * PduR_IPduMTransmit: Access to ipdumToLo configuration  \n
 */
#define PDUR_IPDUM_TX_BASE      PDUR_BASE(ipdumToLo)     /* PduR_IPduMTransmit */
/**
 * @ingroup PDUR_H
 *
 * PduR_ComTransmit: Access to comToLoMc configuration  \n
 */
#define PDUR_COM_MC_TX_BASE     PDUR_BASE(comToLoMc)     /* PduR_ComTransmit: multicast */
/**
 * @ingroup PDUR_H
 *
 * PduR_GF_IFTx: Access to gwToLoMc configuration  \n
 */
#define PDUR_GW_MC_TX_BASE      PDUR_BASE(gwToLoMc)      /* Gateway multicast (If) */
/**
 * @ingroup PDUR_H
 *
 * PduR_MC_IpdumTransmit: Access to ipdumToLoMc configuration  \n
 */
#define PDUR_IPDUM_MC_TX_BASE     PDUR_BASE(ipdumToLoMc) /* PduR_IpdumTransmit: multicast */

/**
 * @ingroup PDUR_H
 *
 * Gateway multicast If: Access to Gateway multicast If(loIfTxToUpMc) configuration  \n
 */
#define PDUR_LOIF_TX_MC_BASE    PDUR_BASE(loIfTxToUpMc)  /* Gateway multicast If */
/**
 * @ingroup PDUR_H
 *
 * PduR_<Lo>TpCopyTxData, PduR_<Lo>TpTxConfirmation: multicast table \n
 */
#define PDUR_LOTP_TX_MC_BASE    PDUR_BASE(loTpTxToUpMc)  /* PduR_<Lo>TpCopyTxData, PduR_<Lo>TpTxConfirmation: multicast table */
/**
 * @ingroup PDUR_H
 *
 * PduR_<Lo>TpCopyTxData, PduR_<Lo>TpTxConfirmation: multicast state\n
 */
#define PDUR_LOTP_TX_STATE_BASE PDUR_BASE(loTpTxToUpMs)  /* PduR_<Lo>TpCopyTxData, PduR_<Lo>TpTxConfirmation: multicast state */
/**
 * @ingroup PDUR_H
 *
 * PduR_GF_If_RxIndication: Access to Gateway Interface Rx Indication configuration  \n
 */
#define PDUR_GW_IF_TX_BASE      PDUR_BASE(gwIfTx)        /* PduR_GF_If_RxIndication */
/**
 * @ingroup PDUR_H
 *
 * IF Gateway transmission support\n
 */
#define PDUR_GW_IF_BASE         PDUR_BASE(gwIf)          /* IF Gateway transmission support */
/**
 * @ingroup PDUR_H
 *
 * TP Gateway transmission support\n
 */
#define PDUR_GW_TP_BASE         PDUR_BASE(gwTp)          /* TP Gateway transmission support */
/**
 * @ingroup PDUR_H
 *
 * Routing Path Group support\n
 */
#define PDUR_RPG_CONFIG_INFO    PDUR_BASE(rpg_ConfigInfo)       /* RPG Support */
/**
 * @ingroup PDUR_H
 *
 * Enable\Disable Routing Path depending on RPG config\n
 */
#define PDUR_RPG_ENROUTING_INFO PDUR_BASE(rpg_EnRoutingInfo)    /* RPG Support */
/**
 * @ingroup PDUR_H
 *
 * Change Parameter Support\n
 */
#define PDUR_CHANGEPARAM_SUPPORT PDUR_BASE(DcmRxToLoTp)    /* Change Parameter Support */
/**
 * @ingroup PDUR_H
 *
 * Valid No. Of Entries\n
 */
#define PDUR_NR_VALID_IDS(rt)   PDUR_BASE(rt##_NrEntries)

/* Section code start
*/
#define PDUR_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "PduR_MemMap.h"
/* ------------------------------------------------------------------------ */
/**
 * @ingroup PDUR_H
 *
 * State information \n
 */
extern VAR( PduR_StateType, PDUR_VAR ) PduR_State;

/* ------------------------------------------------------------------------ */
/* End the set of variable definitions */

 /**
  * @ingroup PDUR_H
  *
  * Section code stop
  */
#define PDUR_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Error detection functions */


#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)    /* PDUR_CUBAS 101 */
 /**
  * @ingroup PDUR_H
  *
  * If any developemnt error is reported, and DevErrorDetect switch is set to off, the below macro points to NULL_PTR
  */
 #define PDUR_DET_API(name)                      (NULL_PTR)
#else
 /**
  * @ingroup PDUR_H
  *
  *  If any developemnt error is reported, and DevErrorDetect switch is set to off, the below macro points to actual API
  */
 #define PDUR_DET_API(name)                      (name)
#endif /* PDUR_DEV_ERROR_DETECT */
 /* PDUR_CUBAS_end 100 */

/* ------------------------------------------------------------------------ */
/* Begin a set of function declarations */
 /**
  * @ingroup PDUR_H
  *
  * Section code start
  */
#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* PduR_Init */

 /**
  * @ingroup PDUR_H
  * This API initializes the PDU Router.\n
  *
  * @param in         ConfigPtr :    Pointer to post build configuration.\n
  *
  * @return None \n
  */
extern FUNC( void, PDUR_CODE ) PduR_iInit( P2CONST( PduR_PBConfigType, AUTOMATIC, PDUR_APPL_CONST ) ConfigPtr );

/**
 * @ingroup PDUR_H
 * This API initializes the PDU Router.\n
 *
 * @param in       ConfigPtr :   Pointer to post build configuration.\n
 *
 * @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_dInit( P2CONST( PduR_PBConfigType, AUTOMATIC, PDUR_APPL_CONST ) ConfigPtr );

#if defined(PDUR_ZERO_COST_OPERATION) && (PDUR_ZERO_COST_OPERATION!=0)  /* PDUR_CUBAS 234 */
/**
 * @ingroup PDUR_H
 *
 * Empty macro
 */
 #define PduR_Init( ConfigPtr )
#elif defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)    /* PDUR_CUBAS 101 *//* PDUR_CUBAS 227 */
/**
 * @ingroup PDUR_H
 *
 * Internal PduR_Init Api if DET switch is set to true
 */
 #define PduR_Init PduR_dInit
#else
/**
 * @ingroup PDUR_H
 *
 *
 * Internal PduR_Init Api
 */
 #define PduR_Init PduR_iInit
#endif

/* ------------------------------------------------------------------------ */
/* PduR_DisableRouting */
/**
 * @ingroup PDUR_H
 * This API is the Control function to disable routing of PDUs from one src to one or more than one dest layers.\n
 *
 * @param in             id :   RoutingPathGroupId.\n
 *
 * @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_DisableRouting(VAR(PduR_RoutingPathGroupIdType, AUTOMATIC) id);

/* PduR_EnableRouting */
/**
 * @ingroup PDUR_H
 * This API is the Control function to enable routing of PDUs from one src to one or more than one dest layers.\n
 *
 * @param in             id :   RoutingPathGroupId.\n
 *
 * @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_EnableRouting(VAR(PduR_RoutingPathGroupIdType, AUTOMATIC) id);


/* ------------------------------------------------------------------------ */
/* PduR_GetVersionInfo */

/**
 * @ingroup PDUR_H
 *    This service returns the version information of this module. The version information includes.\n
 *      - Module Id.\n
 *      - Vendor Id.\n
 *      - Vendor specific version numbers.\n
 *
 * @param in        versionInfo - Pointer to where to store the version information of this module.\n
 *
 * @return None \n
 */

extern FUNC( void, PDUR_CODE ) PduR_GetVersionInfo( P2VAR( Std_VersionInfoType, AUTOMATIC, AUTOMATIC ) versionInfo);


/* ------------------------------------------------------------------------ */
/**
 * @ingroup PDUR_H
 *
 * PduR_GetConfigurationId
 * */
extern FUNC( uint32, PDUR_CODE ) PduR_dGetConfigurationId( void );
extern FUNC( uint32, PDUR_CODE ) PduR_iGetConfigurationId( void );

#if defined(PDUR_ZERO_COST_OPERATION) && (PDUR_ZERO_COST_OPERATION!=0)  /* PDUR_CUBAS 280 */
 #define PduR_GetConfigurationId() (uint32)0
#elif defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)    /* PDUR_CUBAS 101 *//* PDUR_CUBAS 227 */
 #define PduR_GetConfigurationId PduR_dGetConfigurationId
#else
 #define PduR_GetConfigurationId PduR_iGetConfigurationId
#endif /* PDUR_ZERO_COST_OPERATION */

/* ------------------------------------------------------------------------ */
/**
 * @ingroup PDUR_H
 *      Null function to handle unwanted PduR_xxxIfTriggerTransmit
 *
 * @param in           Id      : ID of N-PDU that shall be received
 * @param in           data    : Data pointer for transmit buffer
 *
 * @return None \n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_NF_TriggerTransmit_Func( VAR(PduIdType, AUTOMATIC ) id, P2VAR( PduInfoType, AUTOMATIC, PDUR_APPL_DATA ) data);

/* Invalid PDU id handlers ------------------------------------------ */

/**
 * @ingroup PDUR_H
 *     This functions to be invoked when an invalid ID is encountered.\n
 *
 * @param in        Id              :     ID of L-PDU that has been received.\n
 * @param in        bufferSizePtr   :     length identifies the overall number of bytes to be received.\n
 * @param out       ptr             :     Pointer to pointer to PduInfoStructure containing SDU data pointer and SDU length of a receive buffer.\n
 */
extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_invId_TpCopyRxData( VAR(PduIdType, AUTOMATIC) id,
                                                                    PduR_TpTxPduInfoPtr ptr,
                                                                    P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr);
/**
 * @ingroup PDUR_H
 *     This functions to be invoked when an invalid ID is encountered.\n
 *
 * @param in        Id              :   ID of L-PDU that has been received.\n
 * @param in        TpSduLength     :   length identifies the overall number of bytes to be received.\n
 * @param in        bufferSizePtr   :   Pointer to pointer to PduInfoStructure containing SDU data pointer and SDU length of a receive buffer.\n
 */
extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_invId_TpStartOfReception(VAR(PduIdType, AUTOMATIC) id,
                                                                    VAR(PduLengthType, AUTOMATIC) TpSduLength,
                                                                    P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr);
/**
 * @ingroup PDUR_H
 *           This functions to be invoked when an invalid ID is encountered.\n
 *
 * @param in       Id      :    ID of L-PDU that has been received.\n
 * @param in       result  :     Result of the TP reception.\n
 *
 * @return None \n
 */
extern FUNC( void, PDUR_CODE )              PduR_invId_TpRxIndication( VAR(PduIdType, AUTOMATIC ) id,   \
                                                                       VAR(NotifResultType, AUTOMATIC) result);
/**
 * @ingroup PDUR_H
 *      This functions to be invoked when an invalid ID is encountered.\n
 *
 * @param in        id          :ID of CAN N-PDU to be transmitted.\n
 *                  ptr         :Pointer to PduInfoStructure containing SDU data pointer and SDU length of a transmit buffer.\n
 *                  retry       :This parameter is used to retransmit data because problems occurred in transmitting it the last time.\n
 * @param out       availableDataPtr    :Indicates the remaining number of bytes that are available in the PduR Tx buffer.\n
 *
 */
extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_invId_TpCopyTxData( VAR(PduIdType, AUTOMATIC) id, \
                                                                    PduR_TpTxPduInfoPtr ptr, \
                                                                    P2VAR(RetryInfoType, TYPEDEF, PDUR_APPL_DATA) retry, \
                                                                    P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) availableDataPtr );
/**
 * @ingroup PDUR_H
 *      This functions to be invoked when an invalid ID is encountered.\n
 *
 * @param in        id            : ID of I-PDU to be transmitted.\n
 * @param in        result        : Result of the TP reception.\n
 *
 * @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_invId_TpTxConfirmation( VAR(PduIdType, AUTOMATIC ) id,      \
                                                            VAR(NotifResultType, AUTOMATIC) result);
/**
 * @ingroup PDUR_H
 *       This functions to be invoked when an invalid ID is encountered.\n
 *
 * @param in         Id   : ID of L-PDU that has been received.\n
 *                   ptr  : Pointer to L-SDU (buffer of received payload).\n
 *
 * @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_invId_IfRxIndication( VAR(PduIdType, AUTOMATIC ) id,  \
                                                          PduR_IfRxSduPtr ptr );
/**
 * @ingroup PDUR_H
 *        This functions to be invoked when an invalid ID is encountered.\n
 *
 * @param in          id -  ID of FlexRay L-PDU that has been transmitted.
 *
 * @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_invId_IfTxConfirmation( VAR(PduIdType, AUTOMATIC ) id );

/**
 * @ingroup PDUR_H
 *    This functions to be invoked when an invalid ID is encountered.\n
 *
 *
 * @param in        id      :   ID of L-PDU that is requested to be transmitted.\n
 *                  data    :   Pointer to place inside the transmit buffer of the L-PDU where data shall be copied to.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_invId_IfTriggerTransmit( VAR(PduIdType, AUTOMATIC ) id,  \
                                                             PduR_IfTrigTxSduPtr data );
/**
 * @ingroup PDUR_H
 *      This functions to be invoked when an invalid ID is encountered.\n
 *
 * @param in         id     :   ID of I-PDU to be transmitted.\n
 *                   ptr    :   Pointer to pointer to PduInfoStructure containing SDU data pointer and SDU length of a transmit buffer.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE )   PduR_invId_UpTransmit( VAR(PduIdType, AUTOMATIC ) id, \
                                                                  PduR_TxPduInfoPtr ptr);
/**
 * @ingroup PDUR_H
 *     This functions to be invoked when an invalid ID is encountered.\n
 *
 * @param in           id: ID of DCM I-PDU to be cancelled the transmission.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_invId_UpCancelTransmit( VAR(PduIdType, AUTOMATIC ) id);

/**
 * @ingroup PDUR_H
 *     This functions to be invoked when an invalid ID is encountered.\n
 *
 * @param in           id: ID of UpTp I-PDU to be cancelled the reception.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_invId_UpCancelReceive( VAR(PduIdType, AUTOMATIC ) id);


/**
 * @ingroup PDUR_H
 *  RCMS00327235
 *   The following extern declarations irrespective of whether the tables exist in the PduR_Cfg.c file.
 */

/**
 * @ingroup PDUR_H
 * extern declaration of PduR_loTransmitTable[]
 * */
extern CONST(PduR_loTransmitFuncType, PDUR_CONST) PduR_loTransmitTable[];
/**
 * @ingroup PDUR_H
 * extern declaration of PduR_loCancelTransmitTable[]
 * */
extern CONST(PduR_loCancelTransmitFuncType, PDUR_CONST) PduR_loCancelTransmitTable[];

/**
 * @ingroup PDUR_H
 * extern declaration of PduR_loCancelRxTable[]
 * */
extern CONST(PduR_loCancelReceiveFuncType, PDUR_CONST) PduR_loCancelRxTable[];

/**
 * @ingroup PDUR_H
 * extern declaration of PduR_upIfRxIndicationTable[]
 * */
extern CONST(PduR_upIfRxIndicationFuncType, PDUR_CONST) PduR_upIfRxIndicationTable[];
/**
 * @ingroup PDUR_H
 * extern declaration of PduR_upIfTxConfirmationTable[]
 * */
extern CONST(PduR_upIfTxConfirmationFuncType, PDUR_CONST) PduR_upIfTxConfirmationTable[];
/**
 * @ingroup PDUR_H
 * extern declaration of PduR_upTpCopyRxDataTable[]
 * */
extern CONST(PduR_upTpCopyRxDataFuncType, PDUR_CONST) PduR_upTpCopyRxDataTable[];
/**
 * @ingroup PDUR_H
 * extern declaration of PduR_upTpStartOfReceptionTable[]
 * */
extern CONST(PduR_upTpStartOfReceptionFuncType, PDUR_CONST) PduR_upTpStartOfReceptionTable[];
/**
 * @ingroup PDUR_H
 * extern declaration of PduR_upTpRxIndicationTable[]
 * */
extern CONST(PduR_upTpRxIndicationFuncType, PDUR_CONST) PduR_upTpRxIndicationTable[];
/**
 * @ingroup PDUR_H
 * extern declaration of PduR_upTpCopyTxDataTable[]
 * */
extern CONST(PduR_upTpCopyTxDataFuncType, PDUR_CONST) PduR_upTpCopyTxDataTable[];
/**
 * @ingroup PDUR_H
 * extern declaration of PduR_upTpTxConfirmationTable[]
 * */
extern CONST(PduR_upTpTxConfirmationFuncType, PDUR_CONST) PduR_upTpTxConfirmationTable[];
/**
 * @ingroup PDUR_H
 * extern declaration of PduR_upIfTriggerTxTable[]
 * */
extern CONST(PduR_upIfTriggerTxFuncType, PDUR_CONST) PduR_upIfTriggerTxTable[];

/* ------------------------------------------------------------------------ */
/* End the set of function declarations */

/**
 * @ingroup PDUR_H
 *
 * Stop section code
 */
#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ----------------------------------------------------------------------
 * Minimal routing support */ /* PDUR_CUBAS 285 PDUR_CUBAS 286 PDUR_CUBAS 215 */

/**
 * @ingroup PDUR_H
 * Macro for Minimum Routing for CanIf
 */
#define PDUR_MIN_ROUTING_CANIF_ENABLED (0x01)
/**
 * @ingroup PDUR_H
 * Macro for Minimum Routing for CanTp
 */
#define PDUR_MIN_ROUTING_CANTP_ENABLED (0x02)
/**
 * @ingroup PDUR_H
 * Macro for Minimum Routing for CanIf
 */
#define PDUR_MIN_ROUTING_FRIF_ENABLED  (0x04)
/**
 * @ingroup PDUR_H
 * Macro for Minimum Routing for FrTp
 */
#define PDUR_MIN_ROUTING_FRTP_ENABLED  (0x08)
/**
 * @ingroup PDUR_H
 * Macro for Minimum Routing for LinIf
 */
#define PDUR_MIN_ROUTING_LINIF_ENABLED (0x10)
/**
 * @ingroup PDUR_H
 * Macro for Minimum Routing for LinTp
 */
#define PDUR_MIN_ROUTING_LINTP_ENABLED (0x20)
/**
 * @ingroup PDUR_H
 * Macro for Minimum Routing for Com
 */
#define PDUR_MIN_ROUTING_COM_ENABLED   (0x40)
/**
 * @ingroup PDUR_H
 * Macro for Minimum Routing for Dcm
 */
#define PDUR_MIN_ROUTING_DCM_ENABLED   (0x80)



/*
 * These macros will be used to implement each PDU router routing API (e.g. PduR_CanIfRxIndication())
 * if support for minimum routing is required.
 *
 * The marcos accept these arguments:
 *    srcLayer    The name of the source layer for this route, in the form CANIF, COM, FRTP, etc.
 *    fromUpOrLo  Either UP or LO, depending on whether the route begins at an upper layer or a lower layer.
 *    toUpOrLo    Either UP or LO, depending on whether the route ends at an upper layer or a lower layer.
 *    txOrRx      Either TX or RX, depending on whether the PDU is being transmitted or received.
 *    operation   The API operation being performed expressed as one of:
 *                      TRANSMIT
 *                      PROVIDE_RX_BUFFER
 *                      PROVIDE_TX_BUFFER
 *                      TRIGGER_TRANSMIT
 *                      TP_RX_INDICATION
 *                      TP_TX_CONFIRMATION
 *                      IF_RX_INDICATION
 *                      IF_TX_CONFIRMATION
 *    fullRouteFn The name of the function which will perform the full routing, if minimum routing is not
 *                appropriate for the PDU.
 *    srcId       The source ID of the PDU.
 *
 * Once expanded, the macros will make use of these further macros, which will be defined in code generated
 * by the config tool. The values of these generated macros vary depending on whether minimum routing is
 * being configured at link-time or pre-build time:
 *
 *    #define PDUR_MIN_ROUTING_LINKTIME_CANIF   ( PduR_LConfig.minRoutingConfig.enabledLayers &
 *     PDUR_MIN_ROUTING_CANIF_ENABLED ) (link-time) or
 *    the literal value 1 or 0 depending on whether CanIf minimum routing is configured (pre-build)
 *    #define PDUR_MIN_ROUTING_LINKTIME_CANTP   similar to above
 *    #define PDUR_MIN_ROUTING_LINKTIME_FRIF    similar to above
 *    #define PDUR_MIN_ROUTING_LINKTIME_FRTP    similar to above
 *    #define PDUR_MIN_ROUTING_LINKTIME_LINIF   similar to above
 *    #define PDUR_MIN_ROUTING_LINKTIME_LINTP   similar to above
 *    #define PDUR_MIN_ROUTING_LINKTIME_COM     similar to above
 *    #define PDUR_MIN_ROUTING_LINKTIME_DCM     similar to above
 *
 *    #define PDUR_MIN_ROUTING_UP_RXPDUID       PduR_LConfig.minRoutingConfig.upRxPduId (link-time) or
 *                                              numeric value (pre-build)
 *    #define PDUR_MIN_ROUTING_LO_RXPDUID       similar to above
 *    #define PDUR_MIN_ROUTING_UP_TXPDUID       similar to above
 *    #define PDUR_MIN_ROUTING_LO_TXPDUID       similar to above
 *
 *    #define PDUR_MIN_ROUTING_LO_TRANSMIT            PduR_LConfig.minRoutingConfig.ptrLo_Transmit (link-time) or (e.g.)
 *                                                    CanIf_Transmit (pre-build)
 *    The following macro is fixed by its context: there is no variation
 *    #define PDUR_MIN_ROUTING_UP_PROVIDE_RX_BUFFER   Dcm_ProvideRxBuffer
 *    #define PDUR_MIN_ROUTING_UP_PROVIDE_TX_BUFFER   Dcm_CopyTxData     // This macro is fixed by its context:
 *    #define PDUR_MIN_ROUTING_UP_TRIGGER_TRANSMIT    Com_TriggerTransmit     // This macro is fixed by its context:
 *    #define PDUR_MIN_ROUTING_UP_TP_RX_INDICATION    Dcm_RxIndication        // This macro is fixed by its context:
 *    #define PDUR_MIN_ROUTING_UP_TP_TX_CONFIRMATION  Dcm_TxConfirmation      // This macro is fixed by its context:
 *    #define PDUR_MIN_ROUTING_UP_IF_RX_INDICATION    Com_RxIndication        // This macro is fixed by its context:
 *    #define PDUR_MIN_ROUTING_UP_IF_TX_CONFIRMATION  Com_TxConfirmation      // This macro is fixed by its context:
 */
/* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */
#define PDUR_ROUTINGFN_0ARG( srcLayer, fromUpOrLo, toUpOrLo, txOrRx, operation, fullRouteFn, srcId )  \
   /* Is srcId to be routed via minimum routing? */                                 \
   ( ( ( PDUR_MIN_ROUTING_LINKTIME_ ## srcLayer ) &&                         \
   ( (srcId) == PDUR_MIN_ROUTING_ ## fromUpOrLo ## _ ## txOrRx ## PDUID ) ) ?   \
      /* Route the PDU via minimum routing. */                                                        \
      ( PDUR_MIN_ROUTING_ ## toUpOrLo ## _ ## operation ( PDUR_MIN_ROUTING_ ## toUpOrLo ## _ ## txOrRx ## PDUID ) ) :  \
      /* Route the PDU via full routing. */                                                          \
      /* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */                                                          \
     ( fullRouteFn( (srcId) ) )                                                                         \
   )

/* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */
#define PDUR_ROUTINGFN_1ARG( srcLayer, fromUpOrLo, toUpOrLo, txOrRx, operation, fullRouteFn, srcId, arg1 )  \
   /* Is srcId to be routed via minimum routing? */                                       \
  ( ( ( PDUR_MIN_ROUTING_LINKTIME_ ## srcLayer ) &&                         \
  ( (srcId) == PDUR_MIN_ROUTING_ ## fromUpOrLo ## _ ## txOrRx ## PDUID ) ) ?   \
      /* Route the PDU via minimum routing. */                                                              \
  ( PDUR_MIN_ROUTING_ ## toUpOrLo ## _ ## operation ( PDUR_MIN_ROUTING_ ## toUpOrLo ## _ ## txOrRx ## PDUID, arg1 ) ): \
      /* Route the PDU via full routing. */                                                           \
      /* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */                                                                \
     ( fullRouteFn( (srcId), (arg1) ) )                                                                         \
   )

/* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */
#define PDUR_ROUTINGFN_2ARG( srcLayer, fromUpOrLo, toUpOrLo, txOrRx, operation, fullRouteFn, srcId, arg1, arg2 )  \
   /* Is srcId to be routed via minimum routing? */                                           \
   ( ( ( PDUR_MIN_ROUTING_LINKTIME_ ## srcLayer ) && ( (srcId) == PDUR_MIN_ROUTING_##fromUpOrLo## _ ##txOrRx## PDUID)) ? \
      /* Route the PDU via minimum routing. */                                                                    \
  (PDUR_MIN_ROUTING_ ##toUpOrLo##_##operation( PDUR_MIN_ROUTING_ ##toUpOrLo ## _ ## txOrRx ## PDUID, arg1, arg2 ) ) : \
      /* Route the PDU via full routing. */                                                          \
      /* MISRA RULE 19.10 VIOLATION: The Type Conversion is Required */                                                                      \
     ( fullRouteFn( (srcId), (arg1), (arg2) ) )                                                                          \
   )


/* MISRA RULE 97 VIOLATION: Below check is required. */
#ifdef PDUR_LCONFIG_TYPE
    #if (PDUR_LCONFIG_TYPE == (1))

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"
/**
 * @ingroup PDUR_H
 *
 *  PduR config type
 */
    extern CONST( PduR_LConfigType, PDUR_CONST )  PduR_LConfig;

 /**
  * @ingroup PDUR_H
  *
  *  End section code
  */
#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"

    #endif
#endif

#ifdef PDUR_PBCONFIG_TYPE
    #if (PDUR_PBCONFIG_TYPE == (1))

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"
/**
 * @ingroup PDUR_H
 *
 *  PduR PB config type
 */
    extern CONST( PduR_PBConfigType, PDUR_CONST )  PduR_Config;

    /**
     * @ingroup PDUR_H
     *
     *  End section code
     */
#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"

    #endif
#endif

#endif /* PDUR_H */

/*<BASDKey>
*********************************************************************************************************
*End of header file:$Name_____:$
*********************************************************************************************************
</BASDKey>*/
