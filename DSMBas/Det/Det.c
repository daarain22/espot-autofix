/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Det$
* $Class_____:C$
* $Name______:Det$
* $Variant___:AR40.6.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

 #include "Det.h"
 #include "Det_cfg.h"
 #include "Det_Cfg_SchM.h"


 #if (DET_FORWARD_TO_DLT == DET_CFG_ON)
   #include "Dlt.h"
 #endif
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* Global variable to check if DET was initialized */
static VAR(boolean, DET_VAR) Det_FirstEntry = TRUE;
VAR(boolean, DET_VAR) DetAppl_Initialized_b = FALSE;
VAR(uint16, DET_VAR ) Det_ErrorEntryBufferIndex;

Det_ErrorEntryBufferType Det_ErrorEntryBuffer[Det_ErrorEntryBufferSize];

/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

#if (DET_VERSION_INFO_API == DET_CFG_ON)
FUNC(void, DET_CODE) Det_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, DET_APPL_DATA) versioninfo)
{
  if(versioninfo != 0)
  {
    versioninfo->vendorID = DET_VENDOR_ID;
    versioninfo->moduleID = DET_MODULE_ID;
	versioninfo->instanceID = DET_INSTANCE_ID;

    versioninfo->sw_major_version = DET_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version = DET_SW_MINOR_VERSION;
    versioninfo->sw_patch_version = DET_SW_PATCH_VERSION;
  }
  else
  {
    /* throw the error DET_E_PARAM_POINTER */
    Det_ReportError(DET_MODULE_ID, DET_INSTANCE_ID, DET_GET_VERSION_INFO, DET_E_PARAM_POINTER);
  }
}
#endif

FUNC(Std_ReturnType, DET_CODE) Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId)
{
  /* Check if DET was initialized, otherwise exit direclty */
  if(TRUE == DetAppl_Initialized_b)
  {

#if  (DET_HOOK_COUNT > 0)
         
		 DetCallHooks(ModuleId, InstanceId, ApiId, ErrorId)

#endif

#if  (Det_ErrorEntryBufferSize > 0)

	/* Enter Interrupt Lock */
	SchM_Enter_Det_WriteToBuffer_NoNest();
	
	 /* Check if there are free place in Det_ErrorEntryBuffer, then enter the new Development error in the buffer*/
	 if( (Det_ErrorEntryBufferIndex < (Det_ErrorEntryBufferSize - 1)) || (Det_FirstEntry == TRUE) )
	 {
		 if ( Det_FirstEntry == FALSE )
		 {
			 Det_ErrorEntryBufferIndex++;
		 }
		 Det_ErrorEntryBuffer[Det_ErrorEntryBufferIndex].ModuleId = ModuleId;

		 Det_ErrorEntryBuffer[Det_ErrorEntryBufferIndex].InstanceId= InstanceId;

		 Det_ErrorEntryBuffer[Det_ErrorEntryBufferIndex].ApiId= ApiId;

		 Det_ErrorEntryBuffer[Det_ErrorEntryBufferIndex].ErrorId= ErrorId;

		 if ( Det_FirstEntry == TRUE )
		 {
			 Det_FirstEntry = FALSE;
		 }
	 }

	 	/* Exit Interrupt Lock */
	 SchM_Exit_Det_WriteToBuffer_NoNest();

#endif

#if (DET_FORWARD_TO_DLT == DET_CFG_ON)
    Dlt_DetForwardErrorTrace(ModuleId, InstanceId, ApiId, ErrorId);
#endif
  }
  else
  {
    /* Avoid Misra */
  }

  return E_OK;
}

FUNC(void, DET_CODE) Det_Init(void)
{

    rba_BswSrv_MemSet8( (uint8*)Det_ErrorEntryBuffer , 0x00 , sizeof(Det_ErrorEntryBuffer) );
	
    Det_ErrorEntryBufferIndex=0;

	Det_FirstEntry = TRUE;

    DetAppl_Initialized_b = TRUE;

}
FUNC(void, DET_CODE) Det_Start(void)
{
	Det_ErrorEntryBufferIndex=0;

	Det_FirstEntry = TRUE;

}

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.6.0.0; 3     02.07.2013 SKK2ABT
*   Correction of DetGeneralRB, it should not be mandatory
* 
* AR40.6.0.0; 2     28.06.2013 SKK2ABT
*   CSCRM00547679
* 
* AR40.6.0.0; 1     12.06.2013 SKK2ABT
*   CSCRM00541163
* 
* AR40.6.0.0; 0     22.04.2013 SKK2ABT
*   Changing SchM include
* 
* AR40.5.0.0; 0     08.01.2013 HNH2ABT
*   Changed only variant name to match upcoming release.
*   Content of the files were not changed.
* 
* AR40.05.0.0; 1     28.11.2012 SKK2ABT
*   Exlusive Area NoNest
* 
* AR40.05.0.0; 0     22.11.2012 SKK2ABT
*   release version
*   
* 
* AR40.4.0.0; 8     22.11.2012 SKK2ABT
*   Interrupt Lock
* 
* AR40.4.0.0; 7     15.11.2012 SKK2ABT
*   removing qac warning
* 
* AR40.4.0.0; 6     24.09.2012 SKK2ABT
*   Errata correction CSCRM00445558
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
