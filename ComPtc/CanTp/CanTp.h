/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanTp$
* $Class_____:H$
* $Name______:CanTp$
* $Variant___:AR40.10.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _CANTP_H
#define _CANTP_H

#include "ComStack_Types.h"
#include "CanTp_Cfg.h"

/*
***************************************************************************************************
*    Autosar Specific Defines
***************************************************************************************************
*/

/**
 * \defgroup CANTP_H    CanTp - AUTOSAR interfaces to PduR (Upper Layer)
 * This interface provides the public export of Component CanTp and is to be included by the upper layer Component PduR\n
 * To use this interface include the header <b>CanTp.h</b>
 */


/**
 * @ingroup CANTP_H
 *
 * Vendor Id refers to a unique ID assigned by Autosar to every Member of Autosar Consortium, used to indicate the vendor during the call of Det_ReportError()\n
 */
#define     CANTP_VENDOR_ID              6

/**
 * @ingroup CANTP_H
 *
 * Module Id refers to a unique ID assigned by Autosar to every Module/Component within the Autosar BSW, used to indicate that module which is reporting the error during the call of Det_ReportError()\n
 */
#define     CANTP_MODULE_ID              35

/**
 * @ingroup CANTP_H
 *
 * Instance Id refers to an ID assigned by Autosar to identify every unique instance of one Module/Component, used to indicate that module instance which is reporting the error during the call of Det_ReportError()\n
 */
#define     CANTP_INSTANCE_ID            0

/* Specifications of CAN Transport Layer R4.0 Rev 2 */

/**
 * @ingroup CANTP_H
 *
 * Used to declare the Major Release Number of Autosar Main Baseline under which this Component CanTp is delivered
 */
#define     CANTP_AR_RELEASE_MAJOR_VERSION			4

/**
 * @ingroup CANTP_H
 *
 * Used to declare the Minor Release Number of Autosar Main Baseline under which this Component CanTp is delivered
 */
#define     CANTP_AR_RELEASE_MINOR_VERSION			0

/**
 * @ingroup CANTP_H
 *
 * Used to declare the Revision Release Number of Autosar Main Baseline under which this Component CanTp is delivered
 */
#define     CANTP_AR_RELEASE_REVISION_VERSION       2

/* AR40.8.0.0 */
/**
 * @ingroup CANTP_H
 *
 * Used to declare Software Major Version number of Component CanTp, used during the call of CanTp_GetVersionInfo()
 */
#define     CANTP_SW_MAJOR_VERSION					10

/**
 * @ingroup CANTP_H
 *
 * Used to declare Software Minor Version number of Component CanTp, used during the call of CanTp_GetVersionInfo()
 */
#define     CANTP_SW_MINOR_VERSION					0

/**
 * @ingroup CANTP_H
 *
 * Used to declare Software Patch Version number of Component CanTp, used during the call of CanTp_GetVersionInfo()
 */
#define     CANTP_SW_PATCH_VERSION					0

/*
***************************************************************************************************
*    Development Error Defines for CanTp
***************************************************************************************************
*/

/* Autosar Defined Development Error Codes */

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_PARAM_CONFIG - indicates that the Development error was due to a wrong parameter value
 */
#define     CANTP_E_PARAM_CONFIG            0x01u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_PARAM_ID - indicates that the Development error was due to a wrong parameter Id
 */
#define     CANTP_E_PARAM_ID                0x02u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_PARAM_ADDRESS - indicates that the Development error was due to a wrong parameter address
 */
#define     CANTP_E_PARAM_ADDRESS           0x04u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_UNINIT - indicates that the Development error was due to reason that Component CanTp is still uninitialised
 */
#define     CANTP_E_UNINIT                  0x20u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_TX_ID - indicates that the Development error was because of a wrong Tx Pdu Id being received
 */
#define     CANTP_E_INVALID_TX_ID           0x30u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_RX_ID - indicates that the Development error was because of a wrong Rx Pdu Id being received
 */
#define     CANTP_E_INVALID_RX_ID           0x40u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_TX_BUFFER - indicates that the Development error was because of a insufficient buffer/no buffer from upper layer during transmission
 */
#define     CANTP_E_INVALID_TX_BUFFER       0x50u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_RX_BUFFER - indicates that the Development error was because of a insufficient buffer/no buffer from upper layer during reception
 */
#define     CANTP_E_INVALID_RX_BUFFER       0x60u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_TX_LENGTH - indicates that the Development error was because of a wrong length info provided from upper layer during transmit request
 */
#define     CANTP_E_INVALID_TX_LENGTH       0x70u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_RX_LENGTH - indicates that the Development error was because of a wrong length info provided from lower layer during reception
 */
#define     CANTP_E_INVALID_RX_LENGTH       0x80u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_TATYPE - indicates that the Development error was because of a request to transfer more than supported data length on a funtional connection
 */
#define     CANTP_E_INVALID_TATYPE          0x90u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_OPER_NOT_SUPPORTED - indicates that the Development error was because the requested operation was not supported
 */
#define     CANTP_E_OPER_NOT_SUPPORTED      0x0Au

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_COM - indicates that the Development error was because a downgraded Production Error which was reported by earlier software versions of Component CanTp
 */
#define     CANTP_E_COM                     0x0Bu

/* Vendor Specific Development Error Codes */

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_CONDITIONSNOTCORRECT - Vendor Specific extension to Development Error Codes - indicates that the Development error was because some of the pre conditions which failed
 */
#define     CANTP_E_CONDITIONSNOTCORRECT    	0x13u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_DLC - Vendor Specific extension to Development Error Codes - indicates that the Development error was because DLC value received during Reception Indication was erroneous
 */
#define     CANTP_E_INVALID_DLC             	0x14u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_PCI - Vendor Specific extension to Development Error Codes - indicates that the Development error was because received frame had PCI information which was out of range (not SF, FF, CF or FC)
 */
#define     CANTP_E_INVALID_PCI             	0x15u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_NPDU_PCI - Vendor Specific extension to Development Error Codes - indicates that the Development error was because received frame had no mapped Rx Connection or Tx Connection
 */
#define     CANTP_E_INVALID_NPDU_PCI        	0x16u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_VALUE - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the received value is out of the range of the expected value
 */
#define 	CANTP_E_INVALID_VALUE				0x17u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_OSTIMER_FAILURE - Vendor Specific extension to Development Error Codes - indicates that the Development error was because OSTimer has failed to give a update when GetCounterValue was called
 */
#define 	CANTP_E_OSTIMER_FAILURE   			0x18u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_FS - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the received FC frame had invalid Flow Status
 */
#define 	CANTP_E_INVALID_FS				    0x19u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_UNEXPECTED_FUNCTIONCALL - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the current function call is unexpected in the current tp state
 */
#define     CANTP_E_UNEXPECTED_FUNCTIONCALL		0x21u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_WFT_OVRN - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the FC(wait) was sent upto the maximum configured value
 */
#define 	CANTP_E_WFT_OVRN				    0x22u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_WRONG_SN - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the received frame had wrong Sequence Number
 */
#define 	CANTP_E_WRONG_SN				    0x23u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_UNEXP_PDU - Vendor Specific extension to Development Error Codes - indicates that the Development error was because an unexpected FC or new request  was received while the current tx or rx connection is process a request
 */
#define 	CANTP_E_UNEXP_PDU				    0x24u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_TIMEOUT_A - Vendor Specific extension to Development Error Codes - indicates that the Development error was because any frame was not transmitted for the current tx or rx connection and the timer As/Ar has timeout indicating this state
 */
#define 	CANTP_E_TIMEOUT_A				    0x25u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_TIMEOUT_CR - Vendor Specific extension to Development Error Codes - indicates that the Development error was because a CF frame was not received for the current rx connection and the timer Cs/Cr has timeout indicating this state
 */
#define 	CANTP_E_TIMEOUT_CR				    0x26u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_TIMEOUT_CS - Vendor Specific extension to Development Error Codes - indicates that the Development error was because CanIf did not accept the transmission of CF frame and the timer Cs/Cr has timeout indicating this state
 */
#define 	CANTP_E_TIMEOUT_CS				    0x27u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_TIMEOUT_BR - Vendor Specific extension to Development Error Codes - indicates that the Development error was because a FC frame was not transmitted for the current rx connection and the timer Bs/Br has timeout indicating this state
 */
#define 	CANTP_E_TIMEOUT_BR				    0x28u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_TIMEOUT_BS - Vendor Specific extension to Development Error Codes - indicates that the Development error was because a FC frame was not received for the current tx connection and the timer Bs/Br has timeout indicating this state
 */
#define 	CANTP_E_TIMEOUT_BS				    0x29u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_FC_OVFLW - Vendor Specific extension to Development Error Codes - indicates that the Development error was because a FC(OVRFLW) frame was received for the current tx/rx connection
 */
#define 	CANTP_E_FC_OVFLW				    0x31u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_CANCEL_NOTSUPPORTED - Vendor Specific extension to Development Error Codes - indicates that the Development error was because txcancel is not supported for the current tx connection
 */
#define 	CANTP_E_CANCEL_NOTSUPPORTED  	    0x42u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_TXBUFFER_COPYFAIL - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the upper layer has not copied data for the committed buffer in a tx connection
 */
#define 	CANTP_E_TXBUFFER_COPYFAIL           0x32u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_RXBUFFER_COPYFAIL - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the upper layer has not copied data for the committed buffer in a tx connection
 */
#define 	CANTP_E_RXBUFFER_COPYFAIL           0x33u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_CANIF_TX_RETRYFAIL - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the canif did not transmit the SF/FF/CF frame even after retries.
 */
#define     CANTP_E_CANIF_TX_RETRYFAIL             0x34u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_CANIF_RX_RETRYFAIL - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the canif did not transmit the FC frame even after retries.
 */
#define     CANTP_E_CANIF_RX_RETRYFAIL             0x38u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_CANIF_TX_FAIL - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the canif has provided with E_NOT_OK for a  transmission
 */

#define     CANTP_E_CANIF_TX_FAIL               0x35u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INSUFFICIENT_RX_BUFFER - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the upper layer has not completely provided buffer for the data
 */
#define     CANTP_E_INSUFFICIENT_RX_BUFFER      0x36u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_PDUR_RX_NOBUFFER - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the upper layer has no buffer for reception
 */
#define     CANTP_E_PDUR_RX_NOBUFFER            0x37u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_PDUR_TX_NOBUFFER - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the upper layer has no buffer for transmission
 */
#define     CANTP_E_PDUR_TX_NOBUFFER            0x39u

/**
 * @ingroup CANTP_H
 *
 * CANTP_E_INVALID_PARAM - Vendor Specific extension to Development Error Codes - indicates that the Development error was because the upper layer has request for an invalid parameter to be changed.
 */
#define     CANTP_E_INVALID_PARAM               0x41u



/* Macros for Function names to be passed as a parameter to DET function */

/**
 * @ingroup CANTP_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanTp_Init
 */
#define     CANTP_INIT                      0x01

/**
 * @ingroup CANTP_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanTp_Shutdown
 */
#define     CANTP_SHUTDOWN                  0x02

/**
 * @ingroup CANTP_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanTp_Transmit
 */
#define     CANTP_TRANSMIT                  0x03

/**
 * @ingroup CANTP_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanTp_RxIndication
 */
#define     CANTP_RXINDICATION              0x04

/**
 * @ingroup CANTP_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanTp_TxConfirmation
 */
#define     CANTP_TXCONFIRMATION            0x05

/**
 * @ingroup CANTP_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanTp_MainFunction
 */
#define     CANTP_MAINFUNCTION              0x06

/**
 * @ingroup CANTP_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanTp_GetVersionInfo
 */
#define     CANTP_GETVERSIONINFO            0x07

/**
 * @ingroup CANTP_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanTp_CancelTransmitRequest
 */
#define     CANTP_CANCELTRANSMITREQUEST     0x08

/**
 * @ingroup CANTP_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanTp_ChangeParameter
 */
#define 	CANTP_CHANGEPARAMETER           0x0A

/**
 * @ingroup CANTP_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanTp_ReadParameter
 */
#define 	CANTP_READPARAMETER			    0x0B

#if ( CANTP_DEV_ERROR_DETECT != STD_OFF )
#define     CANTP_DET_ERROR(CanTp_ApiId, CanTp_ErrorId)                                 \
										(void)Det_ReportError(CANTP_MODULE_ID, CANTP_INSTANCE_ID, CanTp_ApiId, CanTp_ErrorId);
#else
#define     CANTP_DET_ERROR(CanTp_ApiId, CanTp_ErrorId)
#endif

/* Currently CanTp supports the cancel transmit API as per Autosar 4.0.2 but PduR supports it as per  Autosar 4.0.3,
 * so PduR calls FrTp with CanTp_CancelTransmit but the api name in CanTp is CanTp_CancelTransmitRequest. In Order to
 * support this call macro is created*/
#define 	CanTp_CancelTransmit 	CanTp_CancelTransmitRequest




/*
***************************************************************************************************
*    Autosar Specific Type definitions
***************************************************************************************************
*/



/*
***************************************************************************************************
*    Autosar Specific Function prototypes
***************************************************************************************************
*/

/**
 * @ingroup CANTP_H
 *
[CANTP208] initializes or reinitializes this module.To reinitialize the CanTp_Shutdown() should be called before calling CanTp_init\n
@see  CanTp_Shutdown
*/
#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"
extern FUNC( void, CANTP_CODE ) CanTp_Init          ( void );

/**
 * @ingroup CANTP_H
 *
[CANTP202] The function CanTp_Shutdown shall close all pending transport protocol connections, free all resources and set the CanTp module into the CANTP_OFF state.  \n
 */

extern FUNC( void, CANTP_CODE ) CanTp_Shutdown      ( void );

/**
 * @ingroup CANTP_H
 * [CANTP164] processes all internal CanTp functions   \n
 */

extern FUNC( void, CANTP_CODE ) CanTp_MainFunction  ( void );

/**
 * @ingroup CANTP_H
 *
 * [CANTP212] API provided to PduR to register transmission of a Pdu\n
 *\n
 * @param[in]         CanTpTxSduId - Tx N-Sdu Id of Tx Connection associated with that N-Sdu\n
 * @param[in]         CanTpTxInfoPtr - Pointer to Pdu Info Structure which contains the total length for transmission\n
 *\n
 * @return            E_OK: if the request is accepted\n
 *                    E_NOT_OK: if the request is not accepted
 */

extern FUNC(Std_ReturnType, CANTP_CODE) CanTp_Transmit(
														VAR( PduIdType, AUTOMATIC )                       CanTpTxSduId,
														P2CONST( PduInfoType, AUTOMATIC, CANTP_APPL_DATA) CanTpTxInfoPtr
													);

/**
 * @ingroup CANTP_H
 *
 * [CANTP246] API provided to PduR to cancel on-going transmission of a Sdu
 *
 * @param[in]       CanTpTxSduId      - Tx N-Sdu Id of Tx Connection on which the transmission is to be cancelled
 *
 * @return          E_OK: cancel transmit request is accepted\n
 *                  E_NOT_OK: cancel transmit request is accepted
 */

extern FUNC(Std_ReturnType, CANTP_CODE) CanTp_CancelTransmitRequest (
															VAR(PduIdType, AUTOMATIC) CanTpTxSduId
																	);

/**
 * @ingroup CANTP_H
 *
 * [CANTP302] API provided to PduR to change parameters of Rx N-Sdu (eg:STmin)
 *
 * @param[in]       CanTpRxNSduId       - Rx N-Sdu Id of Rx Connection on which the requested parameter is to be changed
 * @param[in]       CanTpParameter      - Describes the requested parameter for which the value is to be changed(eg:STmin)
 * @param[in]       CanTpParameterValue - new value for the requested parameter
 *
 * @return          void
 */

extern FUNC( Std_ReturnType, CANTP_CODE ) CanTp_ChangeParameter (
																	VAR( PduIdType, AUTOMATIC ) CanTpRxNSduId,
																	VAR( TPParameterType, AUTOMATIC )CanTpParameter,
																	VAR( uint16, AUTOMATIC ) CanTpParameterValue
																);

/**
 * @ingroup CANTP_H
 *
 * API provided to PduR to read parameters of Rx N-Sdu (eg:STmin)
 *
 * @param[in]       CanTpRxNSduId       - Rx N-Sdu Id of Rx Connection on which the requested parameter is to be read
 * @param[in]       CanTpParameter      - Describes the requested parameter for which the value is to be read(eg:STmin)
 * @param[in]       CanTpParameterValue - pointer to which the CanTp shall copy the new value of requested parameter
 *
 * @return          E_OK: request is accepted
 *                  E_NOT_OK: request is not accepted
 */

extern FUNC( Std_ReturnType, CANTP_CODE ) CanTp_ReadParameter (
																VAR( PduIdType, AUTOMATIC ) CanTpRxNSduId,
																VAR( TPParameterType, AUTOMATIC ) CanTpParameter,
																P2VAR( uint16, AUTOMATIC, CANTP_APPL_DATA ) CanTpParameterValue
															  );

#define CANTP_STOP_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"
/**
**************************************************************************************************
* CanTp_GetVersionInfo - Macro (function) to get Vendor Id, Module Id and Version Info of CanTp
*
* \param           CanTpVerInfoPtr - pointer to generic version info type structure
*
* \retval          void
* \seealso         CANTP003 in Autosar_SWS_CAN_TP.pdf for decision to implement this fn as a MACRO
* \usedresources
**************************************************************************************************
*/

#if ( CANTP_VERSION_INFO_API != FALSE )

/* Below do-while loop added to skip the warning as MISRA-tool does not allow MACRO to define a braced code statement */
#define CanTp_GetVersionInfo(CanTpVerInfoPtr)						\
do                                                                  \
{                                                                   \
	(CanTpVerInfoPtr)->vendorID = CANTP_VENDOR_ID;                  \
	(CanTpVerInfoPtr)->moduleID = CANTP_MODULE_ID;                  \
	(CanTpVerInfoPtr)->sw_major_version = CANTP_SW_MAJOR_VERSION;   \
	(CanTpVerInfoPtr)->sw_minor_version = CANTP_SW_MINOR_VERSION;   \
	(CanTpVerInfoPtr)->sw_patch_version = CANTP_SW_PATCH_VERSION;   \
} while(0)

#endif

#endif /* _CANTP_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 2     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 1     10.07.2015 CLH2SI
*   CSCRM00938605
* 
* AR40.10.0.0; 0     16.03.2015 SMS8KOR
*   CSCRM00790348
* 
* AR40.9.0.0; 0     12.09.2014 DDO5KOR
*   CSCRM00717760
* 
* AR40.8.0.0; 1     17.03.2014 PMJ3KOR
*   CSCRM00620467
* 
* AR40.8.0.0; 0     17.01.2014 NAL2KOR
*   CSCRM00530599_CanTpCanIfRetry
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     12.11.2013 PMJ3KOR
*   CSCRM00560860
* 
* AR40.7.0.0; 1     19.09.2013 NAL2KOR
*   CSCRM00530613_CanTpIndividualRxTx
* 
* AR40.7.0.0; 0     31.07.2013 NAL2KOR
*   CSCRM00545006_COMASSO_Changes
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

