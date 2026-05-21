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
* $Namespace_:\Comp\Nm$
* $Class_____:H$
* $Name______:Nm_Cbk$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#ifndef NM_CBK_H
#define NM_CBK_H

/**
\defgroup NM_CBK_H    Nm - Autosar Generic Network Management Interface.
*/

/**
 ***************************************************************************************************
 * \moduledescription
 *                      NM Interface header file for declaration of callback notifications
 *
 * \scope               This is included by the <Bus>Nm modules
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* NM Types header for common types */
#include "Nm.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/**
 * @ingroup NM_CBK_H
 *
 *  This is the NM call-back interface notifying Network Mode, this is called by BusNm  \n
 *  when it enters Network mode. This in turn notifies ComM.                            \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                        \n
 *
 *  @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_NetworkMode(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_CBK_H
 *
 *  This is the NM call-back interface notifying Bus Sleep Mode. This is called by BusNm when it    \n
 *  enters Bus Sleep mode. This in turn notifies ComM about Bus Sleep mode.                         \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                                    \n
 *
 *  @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_BusSleepMode(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_CBK_H
 *
 *  This is the NM call-back interface notifying Prepare Bus Sleep Mode, this is not called by  \n
 *  FrNm, this is called by CanNm when it enters Prepare Bus Sleep mode. This in turn notifies  \n
 *  ComM about Prepare Bus Sleep mode.                                                          \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                                \n
 *
 *  @return None \n
 */

#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_PrepareBusSleepMode(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
* @ingroup NM_CBK_H
*
*  This is the NM call-back interface for notification of Network Start,   \n
*  this function in turn notifies ComM.                                    \n
*
*  @param  In: NetworkHandle- Identification of the NM-channel.            \n
*
*  @return None \n
*/
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_NetworkStartIndication(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_CBK_H
 *
 *  This is the NM call-back interface to indicate detection of Remote Sleep status,\n
 *  this is called by either CanNm or FrNm, it in turn notifies user application.   \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                    \n
 *
 *  @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_RemoteSleepIndication(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_CBK_H
 *
 *  This is the NM call-back interface to cancel detection of Remote Sleep status   \n
 *  this is called by either CanNm or FrNm, it in turn notifies user application.   \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                    \n
 *
 *  @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_RemoteSleepCancellation(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/* Start of declarations for OEM Specific Extensions */
/**
 * @ingroup NM_CBK_H
 *
 *  This is the NM call-back interface notifying Transmission timeout. This is called by FrNm   \n
 *  when it detects timeout in getting Tx Confirmation.                                         \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                                \n
 *
 *  @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_TxTimeoutException(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_NetworkTimeoutException(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"


/**
 * @ingroup NM_CBK_H
 *
 *  This is the NM call-back interface to notify that the NM has received a message.            \n
 *  This is called by either CanNm or FrNm. This interface is available depending on the        \n
 *  configuration parameter NM_PDU_RX_INDICATION_ENABLED. It in turn notifies the application.  \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                                \n
 *
 *  @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_PduRxIndication(const NetworkHandleType NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_CBK_H
 *
 *  This is the NM call-back interface to notify state changes. This is called by either CanNm  \n
 *  or FrNm. It in turn notifies the application                                                \n
 *
 *  @param  In: NetworkHandle   - Identification of the NM-channel.                             \n
 *  @param  In: nmPreviousState - previous state of NM.                                         \n
 *  @param  In: nmCurrentState  - current state of NM.                                          \n
 *
 *  @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_StateChangeNotification
(
    CONST(NetworkHandleType, AUTOMATIC) nmNetworkHandle,
    CONST(Nm_StateType, AUTOMATIC) nmPreviousState,
    CONST(Nm_StateType, AUTOMATIC) nmCurrentState
);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_CBK_H
 *
 *  This is an NM call-back interface to notify that an NM msg is received with Repeat Message      \n
 *  Bit set. This is called by either CanNm or FrNm. This interface is available depending on the   \n
 *  configuration parameter NM_REPEAT_MESSAGE_IND_ENABLED. It in turn notifies the application.     \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                                    \n
 *
 *  @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_RepeatMessageIndication(CONST(NetworkHandleType, AUTOMATIC) nmNetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"
/* End of declarations for OEM Specific Extensions */

#endif /* NM_CBK_H */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782245;CSCRM00881943;CSCRM00882000;CSCRM00882018;CSCRM00893792;CSCRM0
*   0893937;CSCRM00902183;CSCRM00938201
* 
* AR40.17.2.0; 0     16.06.2015 BSH4KOR
*   CSCRM00874884;CSCRM00880573;CSCRM00878620
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     04.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329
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
*   CSCRM00629084	[EthStd][Nm] Handle Version check fo UdpNm with AUTOSAR 
*   Version 4.1.1
*   CSCRM00677304	[Nm Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
* 
* AR40.10.0.0; 0     29.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00582043	[Nm AR40] Provide a MemMap header for each COMP (AR4.0.x) with
*    default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
* 
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd package for March baseline.
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00403964	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00404997	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00405010	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00403961	[NMIF4.0] P10 Nm_TxTimeoutException
*   CSCRM00403962	[NMIF4.0] P11 Version Check
*   CSCRM00403965	[NMIF4.0] P5 DET
*   CSCRM00403967	[NMIF4.0] P6 shutdown timer per channel
*   CSCRM00403968	[NMIF4.0] P7 Nm_GetVersionInfo
*   CSCRM00403970	[NMIF4.0] P8 NmStateReportEnabled
*   CSCRM00403971	[NMIF4.0] P9 Nm_RepeatMessageIndication
*   
*   CSCRM00410384	DNC_CUBAS_ComStack_COMMON	[ComStd] Package Delivery AR40.4.0.0
*   CSCRM00417080	DNC_CUBAS_ComStack_COMMON	[ComStd]EcuC-ParamDef change of path
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
*   CSCRM00367637 [NMIF4.0] P4 ChannelID harmonization
*   CSCRM00367645 [NMIF4.0] P11 Version Check
*   CSCRM00367641 [NMIF4.0] P7 Nm_GetVersionInfo
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:Nm_Cbk$
**********************************************************************************************************************
</BASDKey>*/
