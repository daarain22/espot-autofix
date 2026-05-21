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
* $Class_____:H_TPL$
* $Name______:ComM_MemMap$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/* this template has to be used when generation of module specific mem map files is disabled during RTE generation*/
/* Integrator has to map these sections to appropriate memmap sections*/
/* MISRA RULE 19.15 VIOLATION: */

#if defined ComM_START_SEC_CODE
    #undef ComM_START_SEC_CODE
    /* Integrator has to Map it with the configured value */

#elif defined ComM_STOP_SEC_CODE
    #undef ComM_STOP_SEC_CODE
    /* Integrator has to Map it with the configured value */
#endif

#include "MemMap.h"


/*<BASDKey>
**********************************************************************************************************************
* Administrative Information (automatically filled in)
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
* AR40.11.0.0; 0     05.03.2014 BSH4KOR
*   CSCRM00625229	[ComM 4.0]:If CommunicationAllowed is TRUE, the ComM state 
*   machine should immediately switch to state COMM_FULL_COMM_NETWORK_REQUESTED
*   CSCRM00628705	[ComM 4.0]:MemMap Related changes for ComM
*   CSCRM00627906	[ComM_SWCD] Regarding category atribute ModeDeclarationGroup
*   CSCRM00625032	[ComM4.0]:Compilation Error in ComM due to updation of RTE 
*   version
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
* $
**********************************************************************************************************************
</BASDKey>*/