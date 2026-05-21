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
* $Name______:NmStack_Types$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#ifndef NMSTACK_TYPES_H
#define NMSTACK_TYPES_H

/**
\defgroup NM_STACK_TYPES_H    Nm - Autosar Generic Network Management Interface.
*/

/**
 ***************************************************************************************************
 * \moduledescription
 *                      Header file for common types for all NMs
 *
 * \scope               This is included by Nm, FrNm and CanNm
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/* Nm_ReturnType */
/**
 * @ingroup NM_STACK_TYPES_H
 *  This enum is used to define the return types of Nm apis \n
 *  typedef enum                                            \n
 *  {
 *      NM_E_OK = 0,        No error                        \n
 *      NM_E_NOT_OK,        Failed                          \n
 *      NM_E_NOT_EXECUTED   service is rejected             \n
 *  } Nm_ReturnType;
 */

typedef enum
{
    NM_E_OK = 0,
    NM_E_NOT_OK,
    NM_E_NOT_EXECUTED
} Nm_ReturnType;

/* Nm_ModeType */
/**
 * @ingroup NM_STACK_TYPES_H
 *  This enum is used to define the Operational modes of the network management.    \n
 *  typedef enum                                                                    \n
 *  {
 *      NM_MODE_BUS_SLEEP = 0,          bus sleep mode                              \n
 *      NM_MODE_PREPARE_BUS_SLEEP,      prepare bus sleep mode                      \n
 *      NM_MODE_SYNCHRONIZE,            synchronize mode                            \n
 *      NM_MODE_NETWORK                 network mode                                \n
 *  } Nm_ModeType;
 */
typedef enum
{
    NM_MODE_BUS_SLEEP = 0,
    NM_MODE_PREPARE_BUS_SLEEP,
    NM_MODE_SYNCHRONIZE,
    NM_MODE_NETWORK
} Nm_ModeType;

/* Nm_StateType */
/**
 * @ingroup NM_STACK_TYPES_H
 *  This enum is used to define States of the network management state machine. \n
 *  typedef enum
 *  {
 *      NM_STATE_UNINIT = 0,        Uninitialized State     \n
 *      NM_STATE_BUS_SLEEP,         Bus-Sleep State         \n
 *      NM_STATE_PREPARE_BUS_SLEEP, Prepare-Bus State       \n
 *      NM_STATE_READY_SLEEP,       Ready Sleep State       \n
 *      NM_STATE_NORMAL_OPERATION,  Normal Operation State  \n
 *      NM_STATE_REPEAT_MESSAGE,    Repeat Message State    \n
 *      NM_STATE_SYNCHRONIZE        Synchronize State       \n
 *  } Nm_StateType;
 */
typedef enum
{
    NM_STATE_UNINIT = 0,
    NM_STATE_BUS_SLEEP,
    NM_STATE_PREPARE_BUS_SLEEP,
    NM_STATE_READY_SLEEP,
    NM_STATE_NORMAL_OPERATION,
    NM_STATE_REPEAT_MESSAGE,
    NM_STATE_SYNCHRONIZE
} Nm_StateType;

/* Nm_BusNmType */
/**
 * @ingroup NM_STACK_TYPES_H
 *  This enum is used to define BusNm Type  \n
 *  typedef enum                                        \n
 *  {
 *      NM_BUSNM_CANNM = 0,         CAN NM type         \n
 *      NM_BUSNM_FRNM  = 1,         FR NM type          \n
 *      NM_BUSNM_LINNM = 2,         LIN NM type         \n
 *      NM_BUSNM_UDPNM = 3,         UDP NM type         \n
 *      NM_BUSNM_GENERICNM = 4,     Generic NM type     \n
 *      NM_BUSNM_UNDEF = 0xFFu      NM type undefined   \n
 *  } Nm_BusNmType;
 */
typedef enum
{
    NM_BUSNM_CANNM = 0,
    NM_BUSNM_FRNM  = 1,
    NM_BUSNM_LINNM = 2,
    NM_BUSNM_UDPNM = 3,
    NM_BUSNM_GENERICNM = 4,
    NM_BUSNM_UNDEF = 0xFFu
} Nm_BusNmType;

/* Nm_CoordStateType */
/**
 * @ingroup NM_STACK_TYPES_H
 *  This enum is used to define the states of Nm co-ordinator state machine \n
 *  typedef enum                                                            \n
 *  {
 *      NM_COORD_STATE_UNINIT = 0,          uninitialized state             \n
 *      NM_COORD_STATE_INIT,                initialization state            \n
 *      NM_COORD_STATE_BUS_SLEEP,           bus sleep state                 \n
 *      NM_COORD_STATE_WAIT_SLEEP,          wait sleep state                \n
 *      NM_COORD_STATE_PREPARE_WAIT_SLEEP,  prepare wait sleep state        \n
 *      NM_COORD_STATE_READY_SLEEP,         ready sleep state               \n
 *      NM_COORD_STATE_NORMAL,              normal operation state          \n
 *      NM_COORD_STATE_BUS_SLEEP_TEMP       internal state of BusSleep State, useful in waking up the cluster. \n
 *  } Nm_CoordStateType;
 */
typedef enum
{
    NM_COORD_STATE_UNINIT = 0,
    NM_COORD_STATE_INIT,
    NM_COORD_STATE_BUS_SLEEP,
    NM_COORD_STATE_WAIT_SLEEP,
    NM_COORD_STATE_PREPARE_WAIT_SLEEP,
    NM_COORD_STATE_READY_SLEEP,
    NM_COORD_STATE_NORMAL,
    NM_COORD_STATE_BUS_SLEEP_TEMP
} Nm_CoordStateType;

#endif /* NMSTACK_TYPES_H */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782245;CSCRM00881943;CSCRM00882000;CSCRM00882018;CSCRM00893792;CSCRM0
*   0893937;CSCRM00902183;CSCRM00938201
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
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd package for March baseline.
* 
* AR40.6.0.0; 0     26.12.2012 KNA1COB
*   Variant name changed to 
*   AR40.6.0.0.
*   for AWB 1.6.0 templates are updated.
*   CSCRM00476593 : Integration of freeCUBAS changes(Hex Neutral) into CUBAS 
*   development line.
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
* AR40.3.0.0; 1     21.03.2012 KNA1COB
*   Req:CSCRM00396524:[ComStd]Add registration of output artifacts to BAMF 
*   files.
*   Req:CSCRM00388880:[COMSTD]Introduce CamecCase typing for OAWscripts.
*   Req:CSCRM00389300:[ComStd] The Communication components shall support the 
*   BAMF (Build action manifest file) concept of the CDG.
*   Req:CSCRM00367629:[NMIF4.0] P1 Misc - 1
*   Req:CSCRM00367631:[NMIF4.0] P2 newAttribute
* 
* AR40.3.0.0; 0     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:NmStack_Types$
**********************************************************************************************************************
</BASDKey>*/
