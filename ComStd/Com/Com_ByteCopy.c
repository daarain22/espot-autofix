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
* $Namespace_:\Comp\Com$
* $Class_____:C$
* $Name______:Com_ByteCopy$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"

/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_ByteCopy
 Syntax           : void Com_ByteCopy(uint8 *dest,const uint8 *src,uint32 Len)
 Description      : Service for copying the bytes from source to destination
 Parameter        : dest -> Pointer to Destination
                  : src  -> Pointer to Source 
                  : Length -> No.of bytes
 Return value     : None
***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
/* MISRA RULE 81 VIOLATION: changing to cont not required */
FUNC(void,COM_CODE) Com_ByteCopy(P2VAR(uint8, AUTOMATIC, COM_APPL_DATA) dest,P2CONST(uint8, AUTOMATIC, COM_APPL_DATA) src, VAR(uint32, AUTOMATIC) Len)
{
/* FC_VariationPoint_START */
    /* Call to rba_BswSrv_MemCopy8 is made, the implementation is a rb specific Memory copy */
    rba_BswSrv_MemCopy8(dest,src,Len);
/* FC_VariationPoint_END */

}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     10.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00848828;CSCRM00874858;CSCRM00857403
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00684117	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00621295	[Com Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
*   CSCRM00675923	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00672785	[Com-AR40] Com_Constraints.ext: ComSignals - Validation Error
*   CSCRM00683412	[Com40]BSWDM shall contain the configured value fo the main 
*   cycle.
*   CSCRM00678330	[COM Ar40]BSW03/14 ComStack BMW Anpassung fuer _PduControl  
*   _PduCtrl_C - Platform
*   CSCRM00683522	[ComStd]BSW03/14 ComStack BMW Anpassung fuer 
*   Com_TriggerTransmit - Platform
*   CSCRM00682381	[ComStd]BSW03/14 ComStack BMW Anpassung fuer kein Warning bei 
*   konfiguierter aber nicht vorhandener PDU Gruppe - Platform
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
*   CSCRM00585613	[COM40]Generate correct symbolic names for ComSignal, 
*   ComSignalGroup and ComGroupSignal
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582024	[Com] oAW TypeSystem BugFix
*   CSCRM00584437	BugFix: [Com4.0] Fix problem with timing of Rx Timeout 
*   notification call
*   CSCRM00582034 [Com AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00514078 Fix the defect CSCRM00514007
*   CSCRM00491200 [Com40] Optimize critical sections
*   CSCRM00504738 [ComStd-AR40]Use of service lib functions instead of own 
*   implementations
* 
* AR40.5.0.0; 1     28.12.2012 BIJ4KOR
*   CSCRM00412503 [ComStd]  ComIpduSize shall be moved to PduCollection as 
*   specified in AR4.0
* 
* AR40.5.0.0; 0     24.09.2012 KNA1COB
*   CSCRM00439152 : [COM4.0]Disable/enable  Rx/Tx Pdu processing via XCP
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00404127	[COM3.1] Replace bitfields by macro functions for bit 
*   manipulations
*   CSCRM00404129	[COM4.0] P10 Update-bits (Sender Side)
*   CSCRM00404130	[COM4.0] P12 InterModule Checks
*   CSCRM00404133	[COM4.0] P4 Sign extension
*   CSCRM00404135	[COM4.0] P6 MDT
*   CSCRM00404136	[COM4.0] P7 Handling of I-PDU Groups
*   CSCRM00404137	[COM4.0] P8 Reception Deadline Monitoring
*   CSCRM00404138	[COM4.0] P9 Validations
*   
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
*   
*   CSCRM00404136 : [COM4.0] P7 Handling of I-PDU Groups
* 
* AR40.3.0.0; 1     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* $
*********************************************************************************************************
</BASDKey>*/
