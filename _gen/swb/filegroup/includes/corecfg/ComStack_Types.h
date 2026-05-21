/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
</BASDKey>*/

#ifndef COMSTACK_TYPES_H
#define COMSTACK_TYPES_H

/*
 **********************************************************************************************************************
 * Based on AUTOSAR_SWS_CommunicationStackTypes.pdf; Document Version 3.1.0; AR4.0; Rev 2
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

/* COMTYPE001 */
#include "Std_Types.h"                  /* Standard AUTOSAR types */
#include "ComStack_Cfg.h"               /* ECU dependent part of ComStack Types */

/*
 **********************************************************************************************************************
 * Types and Defines
 **********************************************************************************************************************
 */

/* No special module ID is defined for ComStack_Types header. COMTYPE is chosen. */
#define COMTYPE_VENDOR_ID 6
#define COMTYPE_MODULE_ID 196
#define COMTYPE_SW_MAJOR_VERSION 4
#define COMTYPE_SW_MINOR_VERSION 0
#define COMTYPE_SW_PATCH_VERSION 0
#define COMTYPE_AR_RELEASE_MAJOR_VERSION 4
#define COMTYPE_AR_RELEASE_MINOR_VERSION 0
#define COMTYPE_AR_RELEASE_REVISION_VERSION 2


/* COMTYPE018 - General codes for NotifResultType */
#define NTFRSLT_OK                     0x00u
#define NTFRSLT_E_NOT_OK               0x01u
#define NTFRSLT_E_TIMEOUT_A            0x02u
#define NTFRSLT_E_TIMEOUT_BS           0x03u
#define NTFRSLT_E_TIMEOUT_CR           0x04u
#define NTFRSLT_E_WRONG_SN             0x05u
#define NTFRSLT_E_INVALID_FS           0x06u
#define NTFRSLT_E_UNEXP_PDU            0x07u
#define NTFRSLT_E_WFT_OVRN             0x08u
#define NTFRSLT_E_ABORT                0x09u
#define NTFRSLT_E_NO_BUFFER            0x0Au
#define NTFRSLT_E_CANCELATION_OK       0x0Bu
#define NTFRSLT_E_CANCELATION_NOT_OK   0x0Cu
#define NTFRSLT_PARAMETER_OK           0x0Du
#define NTFRSLT_E_PARAMETER_NOT_OK     0x0Eu
#define NTFRSLT_E_RX_ON                0x0Fu
#define NTFRSLT_E_VALUE_NOT_OK         0x10u

/* COMTYPE021 - General codes for BusTrcvErrorType */
#define BUSTRCV_OK                     0x00u
#define BUSTRCV_E_ERROR                0x01u

/* Chapter 8.1.3: Basic information about a PDU of any type */
typedef struct
{
    P2VAR(uint8,AUTOMATIC,AUTOSAR_COMSTACKDATA) SduDataPtr;
    PduLengthType SduLength;
} PduInfoType;

/* Chapter 8.1.4 */
typedef enum
{
    STMIN,
    BS
} TPParameterType;

/* Chapter 8.1.5: Result of a buffer request */
typedef enum
{
    BUFREQ_OK,
    BUFREQ_E_NOT_OK,
    BUFREQ_E_BUSY,
    BUFREQ_E_OVFL
} BufReq_ReturnType;

/* Chapter 8.1.6: Result status of a notification */
typedef uint8   NotifResultType;

/* Chapter 8.1.7: Bus status evaluated by a transceiver */
typedef uint8   BusTrcvErrorType;

/* Chapter 8.1.8: State of TP buffer */
typedef enum
{
    TP_DATACONF,
    TP_DATARETRY,
    TP_CONFPENDING,
    TP_NORETRY
} TpDataStateType;

/* Chapter 8.1.9: Information about Tp buffer handling */
typedef struct
{
    TpDataStateType TpDataState;
    PduLengthType TxTpDataCnt;
} RetryInfoType;

/* Chapter 8.1.10: Identifier of a communication channel */
typedef uint8   NetworkHandleType;

/* Addon, could be triggered to a later version of comstack_types */
/* Chapter x.y.z:  Used to store the identifier of a partial network cluster. */
typedef uint8   PNCHandleType;

/* COMSTACK_TYPES_H */
#endif

