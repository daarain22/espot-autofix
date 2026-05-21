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
* $Name______:EcuM_BootTarget$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
* $History___:
* 
* AR40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.4.0.0; 2     07.01.2014 RMU9COB
*   CSCRM00571430_EcuM Common Developement For Review.
* 
* AR40.4.0.0; 1     20.08.2013 JNA5COB
*   CSCRM00523739:Review points updated
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* AR40.3.0.0; 2     10.07.2013 KDD2FE
*   EcuM BootTarget fixed CSCRM00551836
* 
* AR40.3.0.0; 1     16.05.2013 GNE1COB
*   CSCRM00528272:Robert Bosch specific addons made "Code Stripper" tool 
*   compatible to support COMASSO
* 
* AR40.3.0.0; 0     20.03.2013 GNE1COB
*   CSCRM00509696:Enhancement points updated
* 
* AR40.1.0.0; 2     09.07.2012 KEL1COB
*   RTE interface changes
* 
* AR40.1.0.0; 1     02.07.2012 KEL1COB
*   Misra check
* 
* AR40.1.0.0; 0     26.06.2012 KEL1COB
*   EcuM_Cfg_SchM.h included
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

#include "EcuM_Prv.h"

#if(ECUM_DEV_ERROR_DETECT == STD_ON)/*Det included when Det is enabled in EcuM*/
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif /* ECUM_DEV_ERROR_DETECT */

#include "SchM_EcuM.h"
/*todo : This header has to be removed once Rte tool is ready with exclusive area generation*/
#include "EcuM_Cfg_SchM.h"

#define BOOT_TARGET_NOT_INITIALIZED 0
#define BOOT_TARGET_INITIALIZED 1

/***********************************************************************************
 Function name	:   Std_ReturnType EcuM_GetBootTarget(EcuM_BootTargetType* target)
 Description	:   Returns the current Boot Target
 Parameter in	:   None
 Parameter out	:   target
 return			:	Std_ReturnType
 ************************************************************************************/
#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"
FUNC(Std_ReturnType, EcuM_CODE) EcuM_GetBootTarget(EcuM_BootTargetType * target)
{
	if (target == NULL_PTR)
    {
	#if(ECUM_DEV_ERROR_DETECT == STD_ON)
      /**DET raised if the in parameter is a NULL PTR */
      (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_BOOT_APIID, ECUM_E_NULL_POINTER);
    #endif /* ECUM_DEV_ERROR_DETECT */
	return E_NOT_OK;
	}
	/*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
	SchM_Enter_EcuM(ECUM_SCHM_EXCLSV_AREA); /**Enter Critical Section*/
   /**Update the selected shutdown target */

	/* Check if Boot target has been set by EcuM_SelectBootTarget before */
	if (EcuM_Prv_dataSelectedBootTargetInit_u8 == BOOT_TARGET_NOT_INITIALIZED)
	{
	    /* Return default Boot target */
	    *target = ECUM_BOOT_TARGET_OEM_BOOTLOADER;
	}
	else
	{
	    /* Return Boot target selected by EcuM_SelectBootTarget  */
	    *target = EcuM_Prv_dataSelectedBootTarget_u8;
	}

   /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
   SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA);  /**Leave critical section*/
   return E_OK;
}

/***********************************************************************************
 Function name	:   Std_ReturnType EcuM_SelectBootTarget(EcuM_BootTargetType* target)
 Description	:   Selects the current Boot Target
 Parameter in	:   None
 Parameter out	:   target
 return			:	Std_ReturnType
 ************************************************************************************/

FUNC(Std_ReturnType, EcuM_CODE) EcuM_SelectBootTarget(EcuM_BootTargetType target)
{

    if((target!=ECUM_BOOT_TARGET_APP)&&(target!=ECUM_BOOT_TARGET_OEM_BOOTLOADER)&&(target!=ECUM_BOOT_TARGET_SYS_BOOTLOADER))
	{
	#if(ECUM_DEV_ERROR_DETECT == STD_ON)
		/**DET raised for wrong parameter */
		(void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SEL_BOOT_APIID , ECUM_E_INVALID_PAR);
	#endif /* ECUM_DEV_ERROR_DETECT */
	return E_NOT_OK;
    }
    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
	SchM_Enter_EcuM(ECUM_SCHM_EXCLSV_AREA); /**Enter Critical Sectiont*/
   /**The shutdown target is passed to the selected state*/

   EcuM_Prv_dataSelectedBootTarget_u8 = target;

   /* Set information that Boot target has been initialized by EcuM_SelectBootTarget */
   EcuM_Prv_dataSelectedBootTargetInit_u8 = BOOT_TARGET_INITIALIZED;

   /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
   SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA);  /**Leave critical section*/
   return E_OK;

}

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"
