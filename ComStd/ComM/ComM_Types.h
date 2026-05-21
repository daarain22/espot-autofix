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
* $Namespace_:\Comp\ComM$
* $Class_____:H$
* $Name______:ComM_Types$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
\defgroup COMM_TYPES_H    COMM - AUTOSAR interfaces Upper Layer
*/
#ifndef COMM_TYPES_H
#define COMM_TYPES_H

#include "ComStack_Types.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/**
 * @ingroup COMM_TYPES_H
 *
 * Macro used to define passive ComMPncGatewayType.
 */
typedef enum
{
	COMM_GATEWAY_TYPE_ACTIVE = 0,
	COMM_GATEWAY_TYPE_PASSIVE
}ComM_PncGatewayType;
/**
 * @ingroup COMM_TYPES_H
 *
 * Macro used to define ComM transmission.
 */
#define COMM_TX   	0
/**
 * @ingroup COMM_TYPES_H
 *
 * Macro used to define ComM reception.
 */
#define COMM_RX		1
/**
 * @ingroup COMM_TYPES_H
 *
 * Macro used to define ComM EIRA
 */
#define COMM_EIRA   0
/**
 * @ingroup COMM_TYPES_H
 *
 * Macro used to define ComM ERA
 */
#define COMM_ERA	1

#define COMM_NO_COMMUNICATION		(0)
#define COMM_SILENT_COMMUNICATION	(1)
#define COMM_FULL_COMMUNICATION		(2)
/*--------------------------------------------------------------*/
/*   Initialization status of ComM                              */
/*--------------------------------------------------------------*/
/**
 * @ingroup COMM_TYPES_H
 *  This enum is used to define the initialization status of ComM           \n
 *  typedef enum                                                            \n
 *  {
 *   COMM_UNINIT = 0,   The COM Manager is not initialized or not usable.   \n
 *   COMM_INIT          The COM Manager is initialized and usable.          \n
 *  }ComM_InitStatusType;
 */
typedef enum
{
  COMM_UNINIT = 0,
  COMM_INIT
}ComM_InitStatusType;

/* ComM_BusType */
/**
 * @ingroup COMM_TYPES_H
 *  This enum is used to define the bus types of ComM   \n
 *  typedef enum                                        \n
 *  {
 *      COMM_BUS_TYPE_CAN,          CAN bus type        \n
 *      COMM_BUS_TYPE_FR,           FlexRay bus type    \n
 *      COMM_BUS_TYPE_INTERNAL,     Internal bus type   \n
 *      COMM_BUS_TYPE_LIN,          LIN bus type        \n
 *      COMM_BUS_TYPE_ETH           Ethernet bus type   \n
 *  } ComM_BusType;
 */
typedef enum
{
    COMM_BUS_TYPE_CAN,
    COMM_BUS_TYPE_ETH,
	COMM_BUS_TYPE_FR,
    COMM_BUS_TYPE_INTERNAL,
	COMM_BUS_TYPE_LIN

} ComM_BusType;

/* ComM_NMVariantType */
   /**
 * @ingroup COMM_TYPES_H
 *  This enum is used to define the variant types of ComM   \n
 *  typedef enum    \n
 *  {
 *     FULL,    NM available (default). \n
 *     LIGHT,   NM not available but functionality to shut down a channel is available. \n
 *     NONE,    No NM available \n
 *     PASSIVE  NM running in passive mode available.   \n
 *   } ComM_NMVariantType;
 */
typedef enum
{
   FULL,
   LIGHT,
   NONE,
   PASSIVE
} ComM_NMVariantType;

   /* Type Definitions */
   /* ComM_StateType */

/**
 * @ingroup COMM_TYPES_H
 *  This enum is used to define the state types of ComM \n
 *  typedef enum                                        \n
 *  {
 *      COMM_NO_COM_NO_PENDING_REQUEST = 0, no pending request in no communication mode \n
 *      COMM_NO_COM_REQUEST_PENDING,        request pending in no communication mode    \n
 *      COMM_FULL_COM_NETWORK_REQUESTED,    network requested in full communication mode    \n
 *      COMM_FULL_COM_READY_SLEEP,          full communication ready sleep state    \n
 *      COMM_SILENT_COM                     silent communication state  \n
 *  } ComM_StateType;
 */
typedef enum
{
   COMM_NO_COM_NO_PENDING_REQUEST = 0,
   COMM_NO_COM_REQUEST_PENDING,
   COMM_FULL_COM_NETWORK_REQUESTED,
   COMM_FULL_COM_READY_SLEEP,
   COMM_SILENT_COM
} ComM_StateType;



/**
 * @ingroup COMM_TYPES_H
 *  This enum is used to define the PNC mode types of ComM  \n
 *  typedef enum    \n
 *  {
 *      PNC_REQUESTED,              PNC is requested by a local ComM user   \n
 *      PNC_READY_SLEEP,            PNC is requested by a remote ComM user  \n
 *      PNC_PREPARE_SLEEP,          PNC is active with no deadline monitoring\n
 *      PNC_NO_COMMUNICATION,       PNC does not communicate    \n
 *      PNC_FULL_COMMUNICATION      PNC is able to communicate  \n
 *  } ComM_PncModeType;
 */
typedef enum
{
       PNC_REQUESTED,
       PNC_READY_SLEEP,
       PNC_PREPARE_SLEEP,
       PNC_NO_COMMUNICATION,
       PNC_FULL_COMMUNICATION
} ComM_PncModeType;

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
#endif /*COMM_TYPES_H*/

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.16.2.0; 0     13.03.2015 BSH4KOR
*   CSCRM00707991	[ComM 4.0] Pnc issue
*   CSCRM00754309	[ComM 4.0] PN Statemachine redesign
*   CSCRM00788987	[ComStd] [ComM] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
*   CSCRM00782942	[COM - COMM 40] serialization after preperae action
* 
* AR40.15.2.0; 1     08.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
* 
* AR40.15.2.0; 0     02.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00668774	[ComM AR40]Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration and measurement data in A2L
*   CSCRM00670185	[ComM AR40] Api ComM_LimitChannelToNoComMode never returns 
*   E_OK
*   CSCRM00682238	[ComStd][ComM] EIRA call back to be made optional
*   CSCRM00687761	[ComM 40]: Static BSWMD file should be provided in tools 
*   folder instead of as template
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
* AR40.7.0.0; 1     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00514078 Fix the defect CSCRM00514007
*   CSCRM00511505 [COMM40] Support multiple EIRA signals for PNC and 
*   Implementation of ComM959
*   CSCRM00502731 [COMM40] Support multiple EIRA signals for PNC and 
*   Implementation of ComM959
*   CSCRM00492395 [ComStd AR40]Update OAW scripts due to discontinuation of 
*   CUBEC compatiblity support
* 
* AR40.7.0.0; 0     30.01.2013 KHS4KOR
*   CSCRM00470167 [CUBAS][ComStd_AR40] service components with and without RTE 
*   link
* 
* AR40.6.0.0; 0     29.12.2012 GUA4KOR
*   
*   CSCRM00459669 : [ComM4.1] ComM Partial Networking support as per AR40 Rev 3 
*   - Step2 - 
*   
*   		1. PNC state machine with ERA support.
*   		2. PNC active gateway
*   		3. PNC passive gateway
*   
*   CSCRM00465157 : [AR40ComM]Addition of Fr,  Eth and LIN test cases for ComM  
*   Improve the RTMG and coverage report 
*   		of ComM - Currently ComM have only test cases for CAN Channel.
*   		The Test cases have to extended for other Protocols like LIN, FR and CAN.
*   
*   CSCRM00476593: Integration of freeCUBAS changes(Hex Neutral) into CUBAS 
*   development line.
* 
* AR40.6_2012-11; 0     04.12.2012 GUA4KOR
*   
*   CSCRM00459669 : [ComM4.1] ComM Partial Networking support as per AR40 Rev 3 
*   - Step2
*   CSCRM00471558 : [ComStd] Update all the modules of ComStd to OAW coding 
*   guideline (Except Ethernet stand)
*   CSCRM00467088 : [ComStd]Optimize BAMF Files to reduce build time with 
*   AWB/BCT
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:ComM_Types$
**********************************************************************************************************************
</BASDKey>*/
