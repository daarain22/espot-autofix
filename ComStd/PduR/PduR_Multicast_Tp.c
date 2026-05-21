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
* $Class_____:C$
* $Name______:PduR_Multicast_Tp$
* $Variant___:AR40.17.2.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* Provide support for multicast transmission via CanTp */


#include "IPduR.h"
#include "PduR_Mc.h"

/* Only enabled if Multicast to Tp support is enabled */
/* This macro has to be generated in PduR_Cfg.h if TP Multicast is required */
#if defined(PDUR_MULTICAST_TO_TP_SUPPORT) && (PDUR_MULTICAST_TO_TP_SUPPORT != 0)

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"
/**
 **************************************************************************************************
 * PduR_MF_McTpTx_CanTp_TxConfirmation_Func
 *      Provide support for multicast transmission via CanTp
 *
 * \param           PduIdType id      :multicast ID to be transmitted.
 *                  NotifResultType result:
 *                           NTFRSLT_OK - after the complete Can TP data have successfully been transmitted
 *                     or    != NTFRSLT_OK if an error (e.g. timeout) has occurred.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( void, PDUR_CODE ) PduR_MF_McTpTx_CanTp_TxConfirmation_Func( VAR(PduIdType, AUTOMATIC) mcId,
                                                                  VAR(NotifResultType, AUTOMATIC) result)
{
    PduR_MF_McTpTx_TxConfirmation( PDUR_LAYER_CANTP, mcId, result );
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"
/**
 **************************************************************************************************
 * PduR_MF_McTpTx_FrTp_TxConfirmation_Func
 *                  Provide support for multicast transmission via FrTp
 *
 *
 * \param           PduIdType mcId     :multicast ID that has been transmitted.
 *                  NotifResultType result:Result of the Tx confirmation.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( void, PDUR_CODE ) PduR_MF_McTpTx_FrTp_TxConfirmation_Func( VAR(PduIdType, AUTOMATIC) mcId,
                                                                 VAR(NotifResultType, AUTOMATIC) result)
{
    PduR_MF_McTpTx_TxConfirmation( PDUR_LAYER_FRTP, mcId, result );
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"
/**
 **************************************************************************************************
 * PduR_MF_McTpTx_J1939Tp_TxConfirmation_Func
 *      Provide support for multicast transmission via J1939Tp
 *
 * \param           PduIdType id      :multicast ID to be transmitted.
 *                  NotifResultType result:
 *                           NTFRSLT_OK - after the complete Can TP data have successfully been transmitted
 *                     or    != NTFRSLT_OK if an error (e.g. timeout) has occurred.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( void, PDUR_CODE ) PduR_MF_McTpTx_J1939Tp_TxConfirmation_Func( VAR(PduIdType, AUTOMATIC) mcId,
                                                                  VAR(NotifResultType, AUTOMATIC) result)
{
    PduR_MF_McTpTx_TxConfirmation( PDUR_LAYER_J1939TP, mcId, result );
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"


/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"
/**
 **************************************************************************************************
 * PduR_MF_McTpTx_LinTp_TxConfirmation_Func
 *                  Provide support for multicast transmission via LinTp
 *
 *
 * \param           PduIdType mcId     :multicast ID that has been transmitted.
 *                  NotifResultType nrt:Result of the Tx confirmation.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( void, PDUR_CODE ) PduR_MF_McTpTx_LinTp_TxConfirmation_Func( VAR(PduIdType, AUTOMATIC) mcId,
                                                                  VAR(NotifResultType, AUTOMATIC) result)
{
    PduR_MF_McTpTx_TxConfirmation( PDUR_LAYER_LINTP, mcId, result );
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#endif


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.17.2.0; 0     16.06.2015 BSH4KOR
*   CSCRM00874884;CSCRM00880573;CSCRM00830296;CSCRM00850495;CSCRM00878616
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM00788969
* 
* AR40.14.0.0; 0     02.07.2014 KHS4KOR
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
*   CSCRM00671005	[PduR Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
*   CSCRM00677277	[ComStd PDUR40] PduR component shall be updated due to the 
*   change of the SoAd API name according to AUTOSAR 4.1.1
*   CSCRM00679947	[ComStd][PduR] Code generation should not generate unnecessary
*    defines
* 
* AR40.10.0.0; 0     29.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00586606	[PduR]Provide function-reference of BSW-diagnostics to support
*    DSM MULTICORE concept (call-context)
*   CSCRM00582070	[PduR AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
*   CSCRM00582026	[PduR] oAW TypeSystem BugFix
*   CSCRM00582246	[PduR] Make shortnames in PduRRoutingPath unique
* 
* AR40.9.0.0; 0     28.08.2013 KHS4KOR
*   CSCRM00555602	[ComStd][PduRouter] Provide DLT interface: PduR_DltTransmit
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00489806 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00503652 [PduR] I-PDU Gateway for CDD layers
*   CSCRM00437581 [PDUR4.0] P11 Mischellaneous_Code_Changes_02
* 
* AR40.5.0.0; 0     25.09.2012 MUS5KOR
*   CSCRM00440940 : [Pdur] Pdur Sources Merging, OAW templates update and RTMG 
*   extensions
* 
* $
*********************************************************************************************************
</BASDKey>*/
