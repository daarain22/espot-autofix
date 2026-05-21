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
* $Name______:CanIf_Cbk$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
\defgroup CANIF_CBK_H    CANIF - AUTOSAR interfaces CANIF callback functions
*/
#ifndef CANIF_CBK_H
#define CANIF_CBK_H

/***************************************************************************************************
**                      Include Section                                                           **
***************************************************************************************************/
/*File included here to avoid this being included by CanDrv in Can.c and Can_Cfg.c*/
#include "CanIf_Cfg.h"


/***************************************************************************************************
**                                   Global Callback Function Prototypes                          **
***************************************************************************************************/

/**
 * @ingroup CANIF_CBK_H
 *
 * This service is called by the CAN driver after the CAN L-PDU has been transmitted on the CAN network.\n                                                                          \n
 *
 * @param  In:  CanTxPduId      -   L-PDU handle of CAN L-PDU successfully transmitted. \n
 *
 * @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_TxConfirmation(
                                                    VAR(PduIdType,AUTOMATIC) CanTxPduId
                                                   );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
/**
 * @ingroup CANIF_CBK_H
 *
 * This service is called by the CAN driver after a CAN L-PDU has been received. Within this
 *                     service, the CAN Interface translates the CanId into the configured target PDU ID and routes
 *                     this indication to the configured upper layer target \n
 *
 * @param  In:  Hrh         -   ID of the corresponding Hardware Object Range: 0..(total number of HRH -1). \n
 * @param  In:  CanId       -   Standard/Extended CAN ID of CAN L-PDU that has been successfully received \n
 * @param  In:  CanDlc      -   Data Length Code (length of CAN L-PDU payload).
 * @param  In:  CanSduPtr   -   Pointer to received L-SDU (payload).
 *
 * @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_RxIndication(
                                                 VAR(Can_HwHandleType, AUTOMATIC) Hrh,
                                                 VAR(Can_IdType, AUTOMATIC) CanId,
                                                 VAR(uint8, AUTOMATIC) CanDlc,
                                                 P2CONST (uint8, AUTOMATIC, CANIF_APPL_DATA) CanSduPtr
                                                );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
/**
 * @ingroup CANIF_CBK_H
 *
 * This service indicates a Controller BusOff event referring to the corresponding CAN Controller. \n
 * This service is called by the CAN driver.\n
 * @param  In:  Controller      -   CAN controller, where a BusOff occured. \n
 *
 * @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_ControllerBusOff(
                                                        VAR(uint8,AUTOMATIC) Controller
                                                    );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
/**
 * @ingroup CANIF_CBK_H
 *
 *  Service indicates a mode change is successful for the particular CAN controller. This service is called by the CAN driver. \n
 *
 * @param  In:  Controller      -   CAN controller, which state has been transitioned. \n
 * @param  In:  ControllerMode  -   Mode to which the CAN controller transitioned. \n
 *
 * @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_ControllerModeIndication(
                                                        VAR(uint8,AUTOMATIC) Controller,
                                                        VAR(CanIf_ControllerModeType, AUTOMATIC) ControllerMode
                                                    );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#if CANIF_TRCV_DRV_CFG!=STD_OFF
/**
 * @ingroup CANIF_CBK_H
 *
 * This service indicates a transceiver state transition referring to the corresponding CAN transceiver.\n
 *
 * @param  In:  Transceiver     -   CAN controller, which state has been transitioned. \n
 * @param  In:  TransceiverMode -   Mode to which the CAN transceiver transitioned. \n
 *
 * @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_TrcvModeIndication( VAR(uint8,AUTOMATIC) Transceiver, VAR(CanTrcv_TrcvModeType,AUTOMATIC) TransceiverMode);
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif
/* FC_VariationPoint_START */
/**
 * @ingroup CANIF_CBK_H
 *
 * This service indicates a CAN controller Error Passive event referring to the corresponding CAN controller. This service is called by the CAN driver. \n
 *
 * @param  In:  Controller      -   Id of the CAN controller. \n
 *
 * @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_ControllerErrorPassive(
                                                            VAR(uint8, AUTOMATIC) Controller
                                                           );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
/* FC_VariationPoint_END */
#if (CANIF_TRANSMIT_CANCELLATION != STD_OFF)
/**
 * @ingroup CANIF_CBK_H
 *
 * This service confirms a previously successfully performed cancellation of a pending Tx L-PDU transmit request.\n
 *
 * @param  In:  PduInfoPtr      -   Pointer to a structure with CAN L-PDU related data. \n
 *
 * @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
extern FUNC(void, CANIF_CODE) CanIf_CancelTxConfirmation(
                                                         P2CONST(Can_PduType,AUTOMATIC,CANIF_APPL_CONST) PduInfoPtr
                                                        );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

#if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
/**
 * @ingroup CANIF_CBK_H
 *
 * This service indicates that the transceiver has cleared the WufFlag.\n
 *
 * @param  In:  TransceiverId       -   CAN transceiver ID. \n
 *
 * @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_ClearTrcvWufFlagIndication(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
/**
 * @ingroup CANIF_CBK_H
 *
 * This service indicates the reason for the wake up that CAN Tranceiver has detected.\n
 *
 * @param  In:  TransceiverId       -   CAN transceiver ID. \n
 *
 * @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_CheckTrcvWakeFlagIndication(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
/**
 * @ingroup CANIF_CBK_H
 *
 * This service indicates that tranceiver is running in PN communication mode.\n
 *
 * @param  In:  TransceiverId       -   CAN transceiver ID. \n
 *
 * @return None \n
 */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_ConfirmPnAvailability(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        );
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

#endif   /* CANIF_CBK_H */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00784039;CSCRM00892934;CSCRM00893937;CSCRM00894635;CSCRM00934603;CSCRM0
*   0832240;CSCRM00882025;CSCRM00882331;CSCRM00902183;CSCRM00910861;CSCRM0093820
*   1;CSCRM00947770
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00699825;CSCRM00850625;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00823532;CSCRM00782054;CSCRM00774551;CSCRM00797886;CSCRM00835835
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
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00581166	[CanIf AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582101	[CanIf AR40]Correction in CanIf header file structure.
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.9.0.0; 0     27.09.2013 KHS4KOR
*   CSCRM00515861	[CanIf4.0]Support of OFFLINE_ACTIVE modes
*   CSCRM00540043	[ComStd_CanIf] move function switch from function declaration 
*   into function definition
*   CSCRM00570851	[CanIf4.0] remove compiler warnings in CanIf COMP
* 
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00525201	[CanTp][CanIf] ComStd should use symbolic name references for 
*   Diagnosis path
*   CSCRM00541941	[CanTp][CanIf AR40]Introduction of null checks for optional 
*   parametres in CanTp_CanIf_Aspects.ext
*   CSCRM00505883	[ComStd][CANIF] Introduction of PostBuildSelectable for 
*   Master/Slave use-case
*   CSCRM00533002	[CanIf] provide getRxHandleNumber(PduName) function in oAW
*   CSCRM00542753	[J1939Tp][CanIf] ComStd should use symbolic name references 
*   for Diagnosis path
*   CSCRM00537048	[CanIf_AR4.0]Bugfix for CanIf_Transmit()
*   CSCRM00515866	[ComStd-CAN-Ar40]CanIf, CanSm, CanNm shall support 
*   Postbuild-Selectable
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS modules
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00492400 [CanIf AR40]Update OAW scripts due to discontinuation of CUBEC
*    compatiblity support.
*   CSCRM00409784 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
* 
* AR40.5.0.0; 0     24.09.2012 KNA1COB
*   CSCRM00443989 : [CanIfAr40]Partial Networking Support for CanIf as per AR40 
*   Rev 3
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:CanIf_Cbk$
**********************************************************************************************************************
</BASDKey>*/
