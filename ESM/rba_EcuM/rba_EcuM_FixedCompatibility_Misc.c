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
* $Namespace_:\Comp\rba_EcuM$
* $Class_____:C$
* $Name______:rba_EcuM_FixedCompatibility_Misc$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
* $History___:
* 
* AR40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* AR40.1.0.0; 1     21.06.2013 JNA5COB
*   CSCRM00528276: Review points updated - EI100332FOR0140
* 
* AR40.1.0.0; 0     18.06.2013 JNA5COB
*   Initial version
* 
* $
**********************************************************************************************************************
 </BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/

#include "rba_EcuM_FixedCompatibility.h"

#include "rba_EcuM_FixedCompatibility_Prv.h"

#if(RBA_ECUM_DEV_ERROR_DETECT == STD_ON)/*Det included when Det is enabled in EcuM*/
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif/*RBA_ECUM_DEV_ERROR_DETECT*/
/***********************************************************************************
 Function name	:   void rba_EcuM_GetVersionInfo( Std_VersionInfoType* versioninfo)
 Description	:   Returns the version information of this module
 Parameter in	:   None
 Parameter out	:   versioninfo
 return			:	None
 ************************************************************************************/
#if(RBA_ECUM_VERSION_INFO_API	==	STD_ON)

#define RBA_ECUM_START_SEC_CODE
#include "rba_EcuM_Cfg_MemMap.h"
FUNC(void, RBA_ECUM_CODE) rba_EcuM_GetVersionInfo (Std_VersionInfoType * versioninfo)
{
#if (RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE == TRUE)
if (/* Checking whether the pointer passed is a NULL pointer */
       versioninfo == NULL_PTR)
    {
    #if (RBA_ECUM_DEV_ERROR_DETECT==STD_ON)
        /**DET if the passed parameter is a NULL pointer*/
        (void)Det_ReportError(RBA_ECUM_MODULE_ID, RBA_ECUM_INSTANCE_ID, RBA_ECUM_GETVERINFO_APIID, ECUM_E_NULL_POINTER);
    #endif       /*ECUM_DEV_ERROR_DETECT*/
    return ;
    }
    versioninfo->vendorID       =   RBA_ECUM_VENDOR_ID;
    versioninfo->moduleID       =   RBA_ECUM_MODULE_ID;
    versioninfo->sw_major_version   =   RBA_ECUM_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version   =   RBA_ECUM_SW_MINOR_VERSION;
    versioninfo->sw_patch_version   =   RBA_ECUM_SW_PATCH_VERSION;
    return;
#else
/*This function is empty because rba_EcuM Fixed Addon is not configured or feature is disabled */
    (void)versioninfo;
#endif /*RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE*/
}


#define RBA_ECUM_STOP_SEC_CODE
#include "rba_EcuM_Cfg_MemMap.h"
#endif
