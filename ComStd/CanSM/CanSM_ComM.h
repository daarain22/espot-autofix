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
* $Namespace_:\Comp\CanSM$
* $Class_____:H$
* $Name______:CanSM_ComM$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#ifndef  CANSM_COMM_H
#define  CANSM_COMM_H

#include "ComM.h"
#include "CanSM.h"
#if (!defined(COMM_AR_RELEASE_MAJOR_VERSION) || (COMM_AR_RELEASE_MAJOR_VERSION != CANSM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMM_AR_RELEASE_MINOR_VERSION) || (COMM_AR_RELEASE_MINOR_VERSION != CANSM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
/**
 * \defgroup CANSM_COMM_H    CanSM - AUTOSAR interfaces to Upper Layer ComM
 * This interface provides the public export of Component CanSM and is to be included by the upper layer ComM \n
 * To use this interface include the header <b>CanSM_ComM.h</b>
 */

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
/**
 * @ingroup CANSM_COMM_H
 *
 * The API is used to Request CanSM to Change the Network Mode States. The CanSM first checks if there
 * is no pending request which is still not processed. If there are none, CanSM stores the Request and the
 * desired ComM mode. The Network Mode State change taskes place in next CanSM_Main_Function call.
 * This is done to ensure data consistency in case of pre-emtive function calls and Bus-Off Callback Functions
 *\n
 * @param   In:        NetworkHandle - Network Index of CanSM's networks
 * @param   In:        ComM_Mode - Requested Communication state from Com Manager
 *\n
 *
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(Std_ReturnType, CANSM_CODE) CanSM_RequestComMode( VAR(NetworkHandleType, AUTOMATIC) NetworkHandle,
                                     VAR(ComM_ModeType, AUTOMATIC) ComM_Mode );
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_COMM_H
 *
 *This API returns the current Network Communication Mode
 *\n
 * @param   In:        NetworkHandle - Network handle, whose current communication mode shall be put out
 * @param   Out:       ComM_ModePtr - Pointer, where to put out the current communication mode
 *\n
 *
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(Std_ReturnType, CANSM_CODE) CanSM_GetCurrentComMode( VAR(NetworkHandleType, AUTOMATIC) NetworkHandle,
                                                            P2VAR(ComM_ModeType, AUTOMATIC, CANSM_APPL_DATA) ComM_ModePtr );
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/*CANSM_COMM_H*/
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00784040;CSCRM00893937;CSCRM00894636;CSCRM00934604;CSCRM00723824;CSCRM0
*   0892708;CSCRM00902183;CSCRM00910862;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00797122;CSCRM00878628;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00614659;CSCRM00797164;CSCRM00823542;CSCRM00782091;CSCRM00824660
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00670224	[ComStd][CanSM][AR40]Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration ans measurement data in A2L
*   CSCRM00669713	[CUBAS][CanSM] CDG-SMT identification in BAMF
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
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00581170	[CanSM AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00506380 [CanSM4.0]Support of BswM
*   CSCRM00505900 [CanSM4.0]Implementation of left out DET checks
*   CSCRM00492399 [ComStd AR40]Update OAW scripts due to discontinuation of 
*   CUBEC compatiblity support
*   CSCRM00510601 [CanSMAR40] All SchM_xxx files should have a possibility to 
*   distinguish between different resources
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00404015	[CanSM40]CanSM Trcv and CanSM Controller Mode indication APIs.
*   CSCRM00403995	[CanStackAR40]Support Change Baudrate feature as per CanSM SWS
*    Ar40 Rev 3
*   CSCRM00403996	[CanStackAR40]Support Change Baudrate feature as per CanSM SWS
*    Ar40 Rev 3
*   CSCRM00403999	[CanStackAR40]Support Change Baudrate feature as per CanSM SWS
*    Ar40 Rev 3
*   
*   
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
*   
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
*   
*   
*   CSCRM00403999 : [CanSMAR40]Support Change Baudrate feature as per CanSM SWS 
*   Ar40 Rev 3
* 
* AR40.3.0.0; 1     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* $
*********************************************************************************************************
</BASDKey>*/
/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:CanSM_ComM$
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
