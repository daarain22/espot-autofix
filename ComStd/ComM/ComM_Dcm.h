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
* $Name______:ComM_Dcm$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
\defgroup COMM_DCM_H    COMM - AUTOSAR interfaces Upper Layer
*/

#ifndef COMM_DCM_H
#define COMM_DCM_H
/*
 ***************************************************************************************************
 * Include
 ***************************************************************************************************
 */
#include "ComM_Cfg.h"
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/**
 * @ingroup COMM_DCM_H
 *
 * This function Indicates active diagnostic by the DCM  \n
 *
 *  @param  In:      Channel - This parameter indicates Channel needed for Diagnostic communication \n
 *
 *  @return None \n
 */
extern FUNC(void,COMM_CODE) ComM_DCM_ActiveDiagnostic(NetworkHandleType Channel);

/**
 * @ingroup COMM_DCM_H
 *
 * This function Indicates Inactive diagnostic by the DCM  \n
 *
 *  @param  In:      Channel - This parameter indicates Channel no longer needed for Diagnostic communication \n
 *
 *  @return None \n
 */
extern FUNC(void,COMM_CODE) ComM_DCM_InactiveDiagnostic(NetworkHandleType Channel);

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

#endif /*COMM_DCM_H*/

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
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00824220;CSCRM00788949;CSCRM00835835;CSCRM00797954;CSCRM00823949;CSCRM0
*   0774569;CSCRM00797886;CSCRM00813329;CSCRM00793370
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
* AR40.10.0.0; 1     25.11.2013 KHS4KOR
*   CSCRM00591986	[ComM 4.0] ComM requested mode should be ignored if the ComM 
*   is already in the desired state and it should not overwrite the new Nm 
*   request
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
*   CSCRM00599905	[ComM40]Introduce module specific memmap header file
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00582061	[ComM AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00578309	[ComM] Support ethernet bus type for partial networking
*   CSCRM00573866	[ComM]:ComM_SWCD.arxml- Rte generates "Internal error 
*   warnings" for the C/S interface ComM_UserRequest when SwCalibrationAccess 
*   Enabled.
*   CSCRM00580080	[ComM AR40]ComMNmLightTimeout according AR4.0.3
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00537025	[comm] - Provide bugfixed comm component to DGS M05.
*   CSCRM00528679	[ComM] Synchronise Pnc & channel state machine
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
*   CSCRM00544805	[ComM] Dcm is unable to get the Channel names which are 
*   defined in ComM_Cfg.h so Include ComM_Cfg.h file in ComM_Dcm.h
*   CSCRM00519573	[ComM 4.0] Integration testing to check PNC functionality for 
*   Can and FlexRey Stack together
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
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
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00404502	[COMM4.0] P1 Changes in Header file inclusions
*   CSCRM00404528	[COMM4.0] P4 Enhancements in DET/DEM
*   CSCRM00410454	[ComM4.0] ComM shall support Ethernet
*   
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
* 
* $
*********************************************************************************************************
</BASDKey>*/
/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:ComM_Dcm$
**********************************************************************************************************************
</BASDKey>*/
