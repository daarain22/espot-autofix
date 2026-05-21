/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\EcuM$
* $Class_____:C$
* $Name______:EcuM_Misc$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
* $History___:
* 
* AR40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.4.0.0; 1     07.01.2014 RMU9COB
*   CSCRM00571430_EcuM Common Developement For Review.
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* AR40.3.0.0; 1     16.05.2013 GNE1COB
*   CSCRM00528272:Robert Bosch specific addons made "Code Stripper" tool 
*   compatible to support COMASSO
* 
* AR40.3.0.0; 0     20.03.2013 GNE1COB
*   CSCRM00509696:Enhancement points updated
* 
* AR40.2.0.0; 0     10.12.2012 KEL1COB
*   Commented lines removed
* 
* AR40.1.0.0; 0     02.07.2012 KEL1COB
*   Misra check
* 
* AR40.0.1.0; 4     08.06.2012 KEL1COB
*   Header inclusion re-designed
* 
* AR40.0.1.0; 3     17.04.2012 RRJ2COB
*   SchM quickfix: SchM version check removed
* 
* AR40.0.1.0; 2     29.02.2012 JYD1KOR
*   EcuM Pre-release for AR4.0
* 
* $
**********************************************************************************************************************
 </BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/

#include "EcuM.h"
#include "SchM_EcuM.h"

#include "EcuM_Prv.h"

#if(ECUM_DEV_ERROR_DETECT == STD_ON)/*Det included when Det is enabled in EcuM*/
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif/*ECUM_DEV_ERROR_DETECT*/
/***********************************************************************************
 Function name	:   void EcuM_GetVersionInfo( Std_VersionInfoType* versioninfo)
 Description	:   Returns the version information of this module
 Parameter in	:   None
 Parameter out	:   versioninfo
 return			:	None
 ************************************************************************************/
#if(ECUM_VERSION_INFO_API	==	STD_ON)

#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"
FUNC(void, ECUM_CODE) EcuM_GetVersionInfo (Std_VersionInfoType * versioninfo)
{

if (/* Checking whether the pointer passed is a NULL pointer */
       versioninfo == NULL_PTR)
    {
    #if (ECUM_DEV_ERROR_DETECT==STD_ON)
        /**DET if the passed parameter is a NULL pointer*/
        (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GETVERINFO_APIID, ECUM_E_NULL_POINTER);
    #endif       /*ECUM_DEV_ERROR_DETECT*/
    return ;
    }
    versioninfo->vendorID       =   ECUM_VENDOR_ID;
    versioninfo->moduleID       =   ECUM_MODULE_ID;
    versioninfo->sw_major_version   =   ECUM_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version   =   ECUM_SW_MINOR_VERSION;
    versioninfo->sw_patch_version   =   ECUM_SW_PATCH_VERSION;
    return;
}


#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"
#endif
