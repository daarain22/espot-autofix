/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_WdgTaskMonitor.h"
#if((RBA_WDGDEADLINE_CFG_ENABLE_SHUTDOWN_BEHAVIOUR) == (STD_ON))
#include "rba_SyC.h"
#if (!defined(RBA_SYC_AR_RELEASE_MAJOR_VERSION) || (RBA_SYC_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(RBA_SYC_AR_RELEASE_MINOR_VERSION) || (RBA_SYC_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif /*(RBA_WDGDEADLINE_CFG_ENABLE_SHUTDOWN_BEHAVIOUR == STD_ON)*/
#include "WdgM.h"
#if (!defined(WDGM_AR_RELEASE_MAJOR_VERSION) || (WDGM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDGM_AR_RELEASE_MINOR_VERSION) || (WDGM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#if ((RBA_WDGDEADLINE_CFG_DEV_ERROR_DETECT)	==	(STD_ON))
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif /*RBA_WDGDEADLINE_CFG_DEV_ERROR_DETECT*/



/* Please check the configuration....!! No valid  Application and Mode configured....!! Hence rba_WdgDeadline_Application[] and rba_WdgDeadline_Mode[] not generated...!! */



/*
 ***************************************************************************************************
 * Function Definition
 ***************************************************************************************************
 */


#define RBA_WDGDEADLINE_START_SEC_CODE_SLOW
#include "rba_WdgDeadline_MemMap.h"

/************************************************************************************************************************
* Name              :	rba_WdgDeadline_GetVersionInfo
* Description       :   Returns the version information of the rba_WdgDeadline module
* Parameters[in]	:	None
* Limitations       :   None
* Return Value   	:	Pointer to where to store the version information of rba_WdgDeadline module
************************************************************************************************************************/
FUNC(void, RBA_WDGDEADLINE_CODE_SLOW) rba_WdgDeadline_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, RBA_WDGDEADLINE_APPL_DATA)VersionInfoPtr)
{   
    if (VersionInfoPtr == NULL_PTR)
    {
        /* As per AUTOSAR spec of DET, the function 'Det_ReportError' always returns E_OK. So the return value can be ignored, and hence it is type casted to type void.*/
        (void)Det_ReportError(RBA_WDGDEADLINE_MODULE_ID, RBA_WDGDEADLINE_INSTANCE_ID, RBA_WDGDEADLINE_GETVERSIONINFO_APIID, RBA_WDGDEADLINE_E_INV_POINTER);
        return;
    }
	
    VersionInfoPtr->vendorID = RBA_WDGDEADLINE_VENDOR_ID;
    VersionInfoPtr->moduleID = RBA_WDGDEADLINE_MODULE_ID;
    VersionInfoPtr->sw_major_version = RBA_WDGDEADLINE_SW_MAJOR_VERSION;
    VersionInfoPtr->sw_minor_version = RBA_WDGDEADLINE_SW_MINOR_VERSION;
    VersionInfoPtr->sw_patch_version = RBA_WDGDEADLINE_SW_PATCH_VERSION;

    return;
}

#define RBA_WDGDEADLINE_STOP_SEC_CODE_SLOW
#include "rba_WdgDeadline_MemMap.h"


#define RBA_WDGDEADLINE_START_SEC_CODE
#include "rba_WdgDeadline_MemMap.h"

/**************************************************************************************************
 * Name         :   rba_WdgDeadline_Application0_Task0_Proc
 * Description  :   This provides the Api for the Deadline monitoring. It is to
 *                  monitor Base Software partition
 *                  "rba_WdgDeadlineBswPartition" and Task container "rba_WdgDeadlineMonitoringTask_Bsw_Bg"
 *                  for background task monitoring.
 *                  
 *                  
 * Parameters   :   None
 * Return Value :   None
 * Limitations  :   None
 ***************************************************************************************************/
FUNC(void, RBA_WDGDEADLINE_CODE) rba_WdgDeadline_Application0_Task0_Proc (void)
{
    VAR(WdgM_LocalStatusType,AUTOMATIC) LocalStatus;
    VAR(Std_ReturnType,AUTOMATIC) ReturnStatus;
	
    VAR(WdgM_GlobalStatusType,AUTOMATIC) GlobalStatus;

    ReturnStatus = WdgM_GetGlobalStatus(&GlobalStatus);
    if (ReturnStatus != E_OK)
    {
        /* As per AUTOSAR spec of DET, the function 'Det_ReportError' always returns E_OK. So the return value can be ignored, and hence it is type casted to type void.*/
        (void)Det_ReportError(RBA_WDGDEADLINE_MODULE_ID,
        				RBA_WDGDEADLINE_INSTANCE_ID,
        				RBA_WDGDEADLINE_APPLICATION0_TASK0_PROC_APIID,
						RBA_WDGDEADLINE_E_WDGM_NOT_INIT);
        return;
    }
    

	/* MR12 RULE 17.7 VIOLATION: Function 'WdgM_GetLocalStatus' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	WdgM_GetLocalStatus(WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw, &LocalStatus);

    if (LocalStatus  != WDGM_LOCAL_STATUS_DEACTIVATED)
    {	
	 	/* store new system timer value as stamped time for rba_WdgDeadlineMonitoringTask_Bsw_Bg raster */
	    /* MR12 RULE 17.7 VIOLATION: Function 'WdgM_CheckpointReached' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	    WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw, WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_Bg);
	}
	
}

/**************************************************************************************************
 * Name         :   rba_WdgDeadline_Application0_Task1_Proc
 * Description  :   This provides the Api for the Deadline monitoring. It is to
 *                  monitor Base Software partition
 *                  "rba_WdgDeadlineBswPartition" and Task container "rba_WdgDeadlineMonitoringTask_Bsw_1ms"
 *                  with timing 1 [ms].
 *                  
 * Parameters   :   None
 * Return Value :   None
 * Limitations  :   None
 ***************************************************************************************************/
FUNC(void, RBA_WDGDEADLINE_CODE) rba_WdgDeadline_Application0_Task1_Proc (void)
{
    VAR(WdgM_LocalStatusType,AUTOMATIC) LocalStatus;
    VAR(Std_ReturnType,AUTOMATIC) ReturnStatus;
	
    VAR(WdgM_GlobalStatusType,AUTOMATIC) GlobalStatus;

    ReturnStatus = WdgM_GetGlobalStatus(&GlobalStatus);
    if (ReturnStatus != E_OK)
    {
        /* As per AUTOSAR spec of DET, the function 'Det_ReportError' always returns E_OK. So the return value can be ignored, and hence it is type casted to type void.*/
        (void)Det_ReportError(RBA_WDGDEADLINE_MODULE_ID,
        				RBA_WDGDEADLINE_INSTANCE_ID,
        				RBA_WDGDEADLINE_APPLICATION0_TASK1_PROC_APIID,
						RBA_WDGDEADLINE_E_WDGM_NOT_INIT);
        return;
    }
    

	/* MR12 RULE 17.7 VIOLATION: Function 'WdgM_GetLocalStatus' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	WdgM_GetLocalStatus(WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw, &LocalStatus);

    if (LocalStatus  != WDGM_LOCAL_STATUS_DEACTIVATED)
    {	
	 	/* store new system timer value as stamped time for rba_WdgDeadlineMonitoringTask_Bsw_1ms raster */
	    /* MR12 RULE 17.7 VIOLATION: Function 'WdgM_CheckpointReached' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	    WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw, WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_1ms);
	}
	
}

/**************************************************************************************************
 * Name         :   rba_WdgDeadline_MainFunction
 * Description  :   This provides the Api for the Deadline monitoring. It is to
 *                  monitor Base Software partition
 *                  "rba_WdgDeadlineBswPartition" and Task container "rba_WdgDeadlineMonitoringTask_Bsw_10ms"
 *                  with timing 10 [ms].
 *                  It also does the Mode setting of WdgM as per rba_WdgDeadline Mode requirements.
 * Parameters   :   None
 * Return Value :   None
 * Limitations  :   None
 ***************************************************************************************************/
FUNC(void, RBA_WDGDEADLINE_CODE) rba_WdgDeadline_MainFunction (void)
{
    VAR(WdgM_LocalStatusType,AUTOMATIC) LocalStatus;
    VAR(Std_ReturnType,AUTOMATIC) ReturnStatus;
	static boolean CalledFirstTime = TRUE;
	VAR(WdgM_ModeType,AUTOMATIC) Mode;

	
    
    VAR(WdgM_GlobalStatusType,AUTOMATIC) GlobalStatus;

    ReturnStatus = WdgM_GetGlobalStatus(&GlobalStatus);
    if (ReturnStatus != E_OK)
    {
        /* As per AUTOSAR spec of DET, the function 'Det_ReportError' always returns E_OK. So the return value can be ignored, and hence it is type casted to type void.*/
        (void)Det_ReportError(RBA_WDGDEADLINE_MODULE_ID,
        				RBA_WDGDEADLINE_INSTANCE_ID,
        				RBA_WDGDEADLINE_MAINFUNCTION_APIID,
						RBA_WDGDEADLINE_E_WDGM_NOT_INIT);
        return;
    }
    
	/* MR12 RULE 17.7 VIOLATION: Function 'WdgM_GetMode' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	WdgM_GetMode(&Mode);

#if(RBA_WDGDEADLINE_CFG_ENABLE_SHUTDOWN_BEHAVIOUR == STD_ON)
	/* TODO: Remove this check when in shutdown mode also, OS will be active and so the cyclic execution of BSW tasks. */
	if(rba_SyC_States_GetCurrentState() != RBA_SYC_STATES_SHUTDOWN)
	{
#if(RBA_WDGDEADLINE_CFG_ENABLE_MODE_SWITCH == STD_ON)
	
	    if (Mode  != WdgMConf_WdgMMode_Run)
	    {   /* during cyclic execution activate the respective Deadline supervision */
	        /* MR12 RULE 17.7 VIOLATION: Function 'WdgM_SetMode' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	        WdgM_SetMode(WdgMConf_WdgMMode_Run, RBA_WDGDEADLINE_MODULE_ID);
	    }
	
#endif /* RBA_WDGDEADLINE_CFG_ENABLE_MODE_SWITCH */
    }
    /* TODO: Remove this patch code once BswM does the mode change of WdgM using EcuM States in ShutDown.  */
    else
    {
	    if (Mode  != WdgMConf_WdgMMode_Sleep)
	    {   /* during Shutdown execution activate the respective mode of WdgM */
	        /* MR12 RULE 17.7 VIOLATION: Function 'WdgM_SetMode' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	        WdgM_SetMode(WdgMConf_WdgMMode_Sleep, RBA_WDGDEADLINE_MODULE_ID);
	    }
    }

#else /*(RBA_WDGDEADLINE_CFG_ENABLE_SHUTDOWN_BEHAVIOUR == STD_OFF)*/
#if(RBA_WDGDEADLINE_CFG_ENABLE_MODE_SWITCH == STD_ON)                   /* RBA_WDGDEADLINE_CFG_ENABLE_SHUTDOWN_BEHAVIOUR == STD_OFF */

	    if (Mode  != WdgMConf_WdgMMode_Run)
	    {   /* during cyclic execution activate the respective Deadline supervision */
	        /* MR12 RULE 17.7 VIOLATION: Function 'WdgM_SetMode' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	        WdgM_SetMode(WdgMConf_WdgMMode_Run, RBA_WDGDEADLINE_MODULE_ID);
	    }
	    
#endif  /*  (RBA_WDGDEADLINE_CFG_ENABLE_MODE_SWITCH == STD_ON)   */
#endif   /* (RBA_WDGDEADLINE_CFG_ENABLE_SHUTDOWN_BEHAVIOUR == STD_ON) */
    

	/* MR12 RULE 17.7 VIOLATION: Function 'WdgM_GetLocalStatus' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	WdgM_GetLocalStatus(WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw, &LocalStatus);

    if (LocalStatus  != WDGM_LOCAL_STATUS_DEACTIVATED)
    {	
	    if (CalledFirstTime == TRUE)
	    {
	    	/* this is the first entry to rba_WdgDeadlineMonitoringTask_Bsw_10ms raster */
	        CalledFirstTime = FALSE;

	        /*
	         * Background task/s has/have lower priority than rba_WdgDeadlineMonitoringTask_Bsw_10ms.
	         * Thus, it can take many rba_WdgDeadlineMonitoringTask_Bsw_10ms
	         * until the bg task/s is/are activated for first time.
	         * In order to avoid not detecting the errors, the first time stamp for bg is done here.
	         */
            
	        /* MR12 RULE 17.7 VIOLATION: Function 'WdgM_CheckpointReached' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	        WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw, WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_Bg);
	        
	        /* MR12 RULE 17.7 VIOLATION: Function 'WdgM_CheckpointReached' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	        WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw, WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_2Bg);
	        
	    }
	    
	 	/* store new system timer value as stamped time for rba_WdgDeadlineMonitoringTask_Bsw_10ms raster */
	    /* MR12 RULE 17.7 VIOLATION: Function 'WdgM_CheckpointReached' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	    WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw, WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_10ms);
	}
	
}

/**************************************************************************************************
 * Name         :   rba_WdgDeadline_Application0_Task3_Proc
 * Description  :   This provides the Api for the Deadline monitoring. It is to
 *                  monitor Base Software partition
 *                  "rba_WdgDeadlineBswPartition" and Task container "rba_WdgDeadlineMonitoringTask_Bsw_2Bg"
 *                  for background task monitoring.
 *                  
 *                  
 * Parameters   :   None
 * Return Value :   None
 * Limitations  :   None
 ***************************************************************************************************/
FUNC(void, RBA_WDGDEADLINE_CODE) rba_WdgDeadline_Application0_Task3_Proc (void)
{
    VAR(WdgM_LocalStatusType,AUTOMATIC) LocalStatus;
    VAR(Std_ReturnType,AUTOMATIC) ReturnStatus;
	
    VAR(WdgM_GlobalStatusType,AUTOMATIC) GlobalStatus;

    ReturnStatus = WdgM_GetGlobalStatus(&GlobalStatus);
    if (ReturnStatus != E_OK)
    {
        /* As per AUTOSAR spec of DET, the function 'Det_ReportError' always returns E_OK. So the return value can be ignored, and hence it is type casted to type void.*/
        (void)Det_ReportError(RBA_WDGDEADLINE_MODULE_ID,
        				RBA_WDGDEADLINE_INSTANCE_ID,
        				RBA_WDGDEADLINE_APPLICATION0_TASK3_PROC_APIID,
						RBA_WDGDEADLINE_E_WDGM_NOT_INIT);
        return;
    }
    

	/* MR12 RULE 17.7 VIOLATION: Function 'WdgM_GetLocalStatus' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	WdgM_GetLocalStatus(WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw, &LocalStatus);

    if (LocalStatus  != WDGM_LOCAL_STATUS_DEACTIVATED)
    {	
	 	/* store new system timer value as stamped time for rba_WdgDeadlineMonitoringTask_Bsw_2Bg raster */
	    /* MR12 RULE 17.7 VIOLATION: Function 'WdgM_CheckpointReached' reports a DET in case of returning value other than E_OK (that is E_NOT_OK). Hence the return value can be ignored. */
	    WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw, WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_2Bg);
	}
	
}



#define RBA_WDGDEADLINE_STOP_SEC_CODE
#include "rba_WdgDeadline_MemMap.h"
