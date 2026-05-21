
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
* $Name______:EcuM_Prv$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
* $History___:
* 
* AR40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.6.1.0; 1     29.04.2015 RMU9COB
*   CSCRM00636819_ImplementationOfEcuMGoHalt
* 
* AR40.6.1.0; 0     02.04.2015 JNA5COB
*   CSCRM00773746: EcuM Default shutdown cause
* 
* AR40.6.0.0; 0     15.12.2014 RMU9COB
*   CSCRM00663718-MultipleCallingOfEcuM_StartupTwo
* 
* AR40.5.1.0; 0     15.10.2014 RRJ2COB
*   CSCRM00636797:EcuM Auto Id Generation
* 
* AR40.4.1.0; 0     05.05.2014 JNA5COB
*   CSCRM00620964:Split bsw implementation
* 
* AR40.4.0.0; 8     02.01.2014 RRJ2COB
*   CSCRM00536533:SLEEP PHASE_TEST FINDINGS FIXED
* 
* AR40.4.0.0; 7     30.12.2013 RRJ2COB
*    CSCRM00536533:Sleep phase_Review Findings From Kelna_Corrected
* 
* AR40.4.0.0; 6     20.12.2013 RRJ2COB
*   CSCRM00536533:Sleep phase_Review Points Updated
* 
* AR40.4.0.0; 5     02.12.2013 RRJ2COB
*   CSCRM00536533:Sleep phase_For Review
* 
* $
**********************************************************************************************************************
 </BASDKey>*/

/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "EcuM.h" /* specified in SWS. It include Std_Types.h */
#include "EcuM_Prv.h"
#include "BswM_EcuM.h"
#if (!defined(BSWM_AR_RELEASE_MAJOR_VERSION) || (BSWM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(BSWM_AR_RELEASE_MINOR_VERSION) || (BSWM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#include "Os.h"
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || (OS_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || (OS_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#if(ECUM_DEV_ERROR_DETECT == STD_ON)/*Det included when Det is enabled in EcuM*/
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif/*ECUM_DEV_ERROR_DETECT*/
#include "SchM_EcuM.h"
#include "EcuM_Cfg_SchM.h"
/*************************************************************************************************
 Variables
*************************************************************************************************
*/
#define ECUM_START_SEC_VAR_POWER_ON_CLEARED_8
#include "EcuM_Cfg_MemMap.h"

 /* Variable to store the Selected Boot target*/
VAR(EcuM_BootTargetType,ECUM_VAR)  EcuM_Prv_dataSelectedBootTarget_u8;

/* Variable which stores the informaition if EcuM_Prv_dataSelectedBootTarget_u8 has been set with EcuM_SelectBootTarget
 * This is needed because ECUM_START_SEC_VAR_POWER_ON_INIT_8 does not exist */
VAR(uint8,ECUM_VAR)  EcuM_Prv_dataSelectedBootTargetInit_u8;

#define ECUM_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "EcuM_Cfg_MemMap.h"


#define ECUM_START_SEC_VAR_CLEARED_8
#include "EcuM_Cfg_MemMap.h"

/*Tells the present Phase of the EcuM*/
VAR(uint8, ECUM_VAR)  EcuM_Prv_dataPresentPhase_u8;

#if ECUM_SLEEP_SUPPORT_ENABLE
/*Holds the sleep mode for which the EcuM_GoPoll/EcuM_GoHalt called*/
VAR( uint8, ECUM_VAR ) EcuM_Prv_SleepMode_u8;
#endif//ECUM_SLEEP_SUPPORT_ENABLE
/*holds the shutdown info stack index value */
VAR(uint8, ECUM_VAR)   EcuM_Prv_idxShutdownInfoIndex_u8;

/* Variable to store the selected Shutdown target*/
VAR(EcuM_ShutdownTargetType, ECUM_VAR)   EcuM_Prv_dataSelectedShutdownTarget_u8;
/* Slave core timeout counter for shutdown synchronization*/
VAR( uint8, ECUM_VAR )  EcuM_Prv_SlaveCoreTimeoutCtr_u8;
#define ECUM_STOP_SEC_VAR_CLEARED_8
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_INIT_8
#include "EcuM_Cfg_MemMap.h"

VAR( EcuM_ShutdownCauseType, ECUM_VAR )  EcuM_Prv_dataSelectedShutdownCause_u8 = 0;/* Variable to store the selected Shutdown cause*/

#define ECUM_STOP_SEC_VAR_INIT_8
#include "EcuM_Cfg_MemMap.h"


#define ECUM_START_SEC_VAR_CLEARED_32
#include "EcuM_Cfg_MemMap.h"
/* Variable to store the Old Pending Wakeup Events*/
VAR( EcuM_WakeupSourceType, ECUM_VAR ) EcuM_Prv_dataOldPendingWakeupEvents_u32;

/* Variable to store the Pending Wakeup Events*/
VAR( EcuM_WakeupSourceType, ECUM_VAR ) EcuM_Prv_dataPendingWakeupEvents_u32;

/* Variable to store the Validated Wakeup Events*/
VAR( EcuM_WakeupSourceType, ECUM_VAR ) EcuM_Prv_dataValidatedWakeupEvents_u32;

/* Variable to store the Expired Wakeup Events*/
VAR( EcuM_WakeupSourceType, ECUM_VAR ) EcuM_Prv_dataExpiredWakeupEvents_u32;

/* Variable to store the Cleared Wakeup Events*/
VAR( EcuM_WakeupSourceType, ECUM_VAR ) EcuM_Prv_dataClrWkpEventsInd_u32;

/* Variable to store the Pending Wakeup Events used for BswM indication in main function for current cycle*/
VAR( EcuM_WakeupSourceType, ECUM_VAR ) EcuM_Prv_dataPndWkpEventsInd_u32;

/* Variable to store the Validated Wakeup Events used for BswM indication in main function for current cycle*/
VAR( EcuM_WakeupSourceType, ECUM_VAR ) EcuM_Prv_dataValWkpEventsInd_u32;

/* Variable to store the Clear Wakeup Events */
VAR( EcuM_WakeupSourceType, ECUM_VAR )EcuM_Prv_dataExpWkpEventsInd_u32;


#define ECUM_STOP_SEC_VAR_CLEARED_32
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_CLEARED_16
#include "EcuM_Cfg_MemMap.h"
/* Variable to store the wake up validation Timeout Timer counter */
VAR( uint16, ECUM_VAR )  EcuM_Prv_WkpSrcValidationTimeoutCtr_u16;

#define ECUM_STOP_SEC_VAR_CLEARED_16
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"

/*The ptr to the EcuM whole config pb structure*/
P2CONST(EcuM_ConfigType, AUTOMATIC, ECUM_APPL_CONST) EcuM_Rb_adrConfigPtr_st; /*Pointer to EcuM config Type*/

#define ECUM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_SAVED_ZONE0_BOOLEAN
#include "EcuM_Cfg_MemMap.h"
/* EcuM_Prv_isNvMReadAllFinished_b-->to enable or disable EcuM_Get.. api's which needs NvM support.
 * If TRUE EcuM_Get.. api's will return the shutdown info .
 * If FALSE EcuM_Get.. api's will return E_NOT_OK.  */
VAR(boolean, ECUM_VAR) EcuM_Prv_isNvMReadAllFinished_b;
#define ECUM_STOP_SEC_VAR_SAVED_ZONE0_BOOLEAN
#include "EcuM_Cfg_MemMap.h"


#define ECUM_START_SEC_VAR_CLEARED_BOOLEAN
#include "EcuM_Cfg_MemMap.h"
/*holds the status of EcuM_Init is called or not*/
VAR( boolean, ECUM_VAR ) EcuM_Prv_flgIsModuleInitialised_b;
/*array used to hold the initalization status of startupTwo*/
VAR( boolean, ECUM_VAR ) EcuM_Prv_flgIsStartupTwoCalled_ab[ECUM_CFG_NUM_OS_CORES];
/* array used to hold the core status to proceed with shutdown*/
VAR( boolean, ECUM_VAR ) EcuM_Prv_flgCoreReady_ab[ECUM_CFG_NUM_OS_CORES];
/*variable used to store the indication for shutdown stack updated or not*/
VAR(boolean, ECUM_VAR) EcuM_Prv_flgShutdownInfoDoNotUpdate_b;
/*Flag to indicate the updatability of shutdown target*/
VAR(boolean, ECUM_VAR) EcuM_Prv_flgShutdownTargetDoNotUpdate_b;

#if ECUM_SLEEP_SUPPORT_ENABLE
/*variable holds the info whether Gopoll called or not*/
VAR(EcuM_Prv_SleepType_Enum_ten, ECUM_VAR) EcuM_Prv_SleepReqType;
/*variable holds the Wakeup Restart Reason*/
VAR(EcuM_Prv_WakeupRestartReason_Enum_ten, ECUM_VAR) EcuM_Prv_WakeupRestartReason;
/*variable used to indicate the wakeup restart event*/
VAR(boolean, ECUM_VAR) EcuM_Prv_flgwakeupRestart_b;
/*Flag to enable clearing the wakeup restart flag*/
VAR(boolean, ECUM_VAR) EcuM_Prv_flgClearWakeupRestart_b=FALSE;
#if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
/*variable holds the core synchronization info to proceed with polling*/
VAR(boolean, ECUM_VAR) EcuM_Prv_AllCoreSleepReady_b;
/*array used to hold the sleep status of individual */
volatile VAR( boolean, ECUM_VAR ) EcuM_Prv_flgSleepReady_ab[ECUM_CFG_NUM_OS_CORES];
/*variable result of RAM Integerity check which acts as flag for slave to come out of Halt*/
volatile VAR(boolean, ECUM_VAR) EcuM_Prv_RAMCheckPassed_b = FALSE;
#endif //ECUM_CFG_MULTICORE_ENABLED
#endif//ECUM_SLEEP_SUPPORT_ENABLE


/*Flag to  validate shutdown from EcuM_GoDown */
VAR(boolean, ECUM_VAR) EcuM_Prv_flgGoDown_b;


#define ECUM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"
#if (ECUM_CFG_NVM_BLOCK_CONFIGURED == TRUE)
/***********************************************************************************
  Function name :   EcuM_Prv_ShutdownInfoPush
  Description   :   EcuM maintains a stack for storing the information about previous Shutdowns.
                    This stack is stored in NvM. EcuM_Prv_ShutdownInfoPush pushes the latest shutdown information into the stack.
                    Previous shutdown information will be pushed lower down the stack.
  Parameter in  :   dataInfo_u32
  Parameter out :
  Return value  :   void
  Remarks       :
 ************************************************************************************/

FUNC( void, ECUM_CODE ) EcuM_Prv_ShutdownInfoPush( EcuM_Rb_dataShutdownInfo_t dataInfo_u32 )
{
    VAR( uint8, AUTOMATIC ) cntrI_u8;

    for( cntrI_u8=ECUM_CFG_SHUTDOWN_STACK_SIZE-1U; cntrI_u8>0; cntrI_u8-- )
    {
        EcuM_Rb_dataShutdownInfo_ast[cntrI_u8] = EcuM_Rb_dataShutdownInfo_ast[cntrI_u8-1];
    }

    EcuM_Rb_dataShutdownInfo_ast[0] = dataInfo_u32;
}
#endif

/***********************************************************************************
  Function name :   EcuM_Prv_hasCheckWakeupSourceGetHandle_b
  Description   :   To check whether the source is a configured known WakeupSource
                    to EcuM. If yes returns the ValidityFlag as TRUE.
  Parameter in  :   wakeup sources
  Parameter out :   None
  Return value  :   boolean
  Remarks       :
 ************************************************************************************/
FUNC(boolean, ECUM_CODE) EcuM_Prv_hasCheckWakeupSourceGetHandle_b(EcuM_WakeupSourceType datasource_u32)
{
    /*Local variable declaration*/
    VAR(boolean, AUTOMATIC) flgValidity_b = FALSE;

    /* check all the configured wakeup sources with the passed wkup sources */
    if((datasource_u32 != ECUM_NO_WKUP_SRC) && ((ECUM_KNOWN_WAKEUP_SOURCES & datasource_u32) == datasource_u32) )
	{
	   flgValidity_b = TRUE;

	}
	else
	{
	   /*If any of the passed wakeup source(s) is not valid then the flgValidity_b value is ratained as FALSE*/
	}
    return flgValidity_b;
}

#if ECUM_SLEEP_SUPPORT_ENABLE

/**********************************************************************************************************************
  Function name :   EcuM_Prv_GoSleepSequence
  Description   :   This api is common to EcuM_GoHalt and EcuM_GoPoll.In GoSleep sequence the ECU Manager module
                    configures hardware for the upcoming sleep phase and sets the ECU up for the next wakeup event.
  Parameter in  :   dataSleepModeHandle_u8 which has the index of the selected sleep mode in
                    EcuM_Cfg_idxSleepModes_au32 array
  Parameter out :   None
  Return value  :   None
  Remarks       :
 *********************************************************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Prv_GoSleepSequence(uint8 dataSleepModeHandle_u8)
{

    /*Local variable declaration*/
    StatusType Os_api_returnvalue=E_OK;
    VAR( EcuM_WakeupSourceType, AUTOMATIC )  EcuM_dataPendingWakeupEvents_u32;
    VAR( EcuM_WakeupSourceType, AUTOMATIC )  EcuM_dataValidatedWakeupEvents_u32;
    VAR(EcuM_Prv_SleepType_Enum_ten, AUTOMATIC) RequestedSleepType;

     #if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
       VAR(uint16, AUTOMATIC) Core_ID;
     #endif//ECUM_CFG_MULTICORE_ENABLED

    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)

       Core_ID = GetCoreID();
    /*MISRA RULE 8.1 VIOLATION: The declaration is expected from Os */
    if(OS_CORE_ID_MASTER == Core_ID)
    {
      if(FALSE != EcuM_Prv_AllCoreSleepReady_b)
      {
    #endif//ECUM_CFG_MULTICORE_ENABLED

        /*Get a resource for EcuM so that it cannot be interrupted by other Os tasks*/
     #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
          Os_api_returnvalue = EcuM_Prv_GetResource (Core_ID);
     #else//ECUM_CFG_MULTICORE_ENABLED
        Os_api_returnvalue = GetResource (RES_AUTOSAR_ECUM);
     #endif//ECUM_CFG_MULTICORE_ENABLED
       /*Proceed with Polling sequence in case of sucessful resource aquiring*/
        if(Os_api_returnvalue == E_OK)
        {
            SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
            EcuM_dataPendingWakeupEvents_u32 = EcuM_Prv_dataPendingWakeupEvents_u32;
            EcuM_dataValidatedWakeupEvents_u32 = EcuM_Prv_dataValidatedWakeupEvents_u32;
            SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/
            if((ECUM_NO_WKUP_SRC == EcuM_dataPendingWakeupEvents_u32)&&(ECUM_NO_WKUP_SRC == EcuM_dataValidatedWakeupEvents_u32))
            {
                /*Getting Sleep Type in critical region*/
                SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
                RequestedSleepType = EcuM_Prv_SleepReqType;
                SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/
              if(ECUM_PRV_GOPOLL_E == RequestedSleepType)
              {
                  EcuM_Prv_PollingSequence(dataSleepModeHandle_u8);
              }
              else
              {

                  if(ECUM_PRV_GOHALT_E == RequestedSleepType)
                  {

                      EcuM_Prv_HaltingSequence(dataSleepModeHandle_u8);

                  }
                  else
                  {
                        //Should Not happen at all
                  }

              }
            }
            else
            {
                EcuM_Prv_WakeupRestartReason = ECUM_PRV_WAKEUP_REQUEST_E;
            }
        }
        else
        {
            EcuM_Prv_WakeupRestartReason = ECUM_PRV_RESOURCE_NOT_ACQUIRED_E;
        }
    #if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
       }
    }
    if(OS_CORE_ID_MASTER != Core_ID )
    {


        /*execute gosleep sequence If Gosleep sequence for particular core not executed*/
      if((FALSE == EcuM_Prv_flgSleepReady_ab[Core_ID]) && (FALSE != EcuM_Prv_flgSleepReady_ab[OS_CORE_ID_MASTER]))
      {
        /*Get a resource for EcuM so that it cannot be interrupted by other Os tasks*/
          Os_api_returnvalue = EcuM_Prv_GetResource (Core_ID);
          /*Proceed with Polling sequence in case of sucessful resource aquiring*/
        if(Os_api_returnvalue == E_OK)
        {
            /*Getting Sleep Type in critical region*/
            SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
            RequestedSleepType = EcuM_Prv_SleepReqType;
            SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

            if(ECUM_PRV_GOPOLL_E == RequestedSleepType)
            {
                EcuM_Prv_PollingSequence(dataSleepModeHandle_u8);
            }
            else
            {
                if(ECUM_PRV_GOHALT_E == RequestedSleepType)
                {

                    EcuM_Prv_HaltingSequence(dataSleepModeHandle_u8);

                }
				else
				{
					//Should Not happen at all
				}

             }
        }
        else
        {
            EcuM_Prv_WakeupRestartReason = ECUM_PRV_RESOURCE_NOT_ACQUIRED_E;
        }
	  }
    }
    #endif//ECUM_CFG_MULTICORE_ENABLED
    /*if resource aquiring failed then quit from sleep sequence and
     * execute wakeup restart sequence for the cores where Gosleep sequence executed*/
    if((Os_api_returnvalue != E_OK)||(ECUM_PRV_NORMAL_E !=EcuM_Prv_WakeupRestartReason ))
    {
      SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
       /*signal for wakeup restart*/
      EcuM_Prv_flgwakeupRestart_b = TRUE;
      /*signal to quit sleep mode*/
      EcuM_Prv_SleepReqType = ECUM_PRV_NO_SLEEP_E;
      /*error for get resource failed*/
      SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

      #if(ECUM_DEV_ERROR_DETECT == STD_ON)

      if(ECUM_PRV_RESOURCE_NOT_ACQUIRED_E == EcuM_Prv_WakeupRestartReason )
      {

          (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_MAIN_FUNC_APIID, ECUM_E_OS_GET_RESOURCE_FAILED );

      }

      #endif//ECUM_DEV_ERROR_DETECT
    }
    return;
}
/***********************************************************************************
  Function name :   EcuM_Prv_PollingSequence
  Description   :   In Polling sequence, The ECU Manager module shall execute the Poll Sequence in sleep modes
                     that reduce the power consumption of the microcontroller but still execute
  Parameter in  :   dataSleepModeHandle_u8 which has the index of the selected sleep mode in  EcuM_Cfg_idxSleepModes_au32 array
  Parameter out :   None
  Return value  :   None
  Remarks       :
 ************************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Prv_PollingSequence(uint8 dataSleepModeHandle_u8)
{

  #if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
   VAR(uint16, AUTOMATIC) Core_ID;
  #endif//ECUM_CFG_MULTICORE_ENABLED


    /*Internal variable which holds the bit mask of wakeup events that are in pending state*/
    EcuM_WakeupSourceType dataPendingWakeupEvents_u32 =0;
    /*Internal variable which holds the bit mask of wakeup events that are in validated state*/
    EcuM_WakeupSourceType dataValidatedWakeupEvents_u32 =0;
    /*internal variable to store the iteration value*/
    uint8 cntrLoopCtr_u8 =0;

   #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    /*MISRA RULE 8.1 VIOLATION: The declaration is expected from Os */
    Core_ID = GetCoreID();
    if(Core_ID == OS_CORE_ID_MASTER)
    {
    #endif//ECUM_CFG_MULTICORE_ENABLED
      /* Disable all interrupts before changing the Mcu Mode*/
          DisableAllInterrupts ();

          /*Change Mcu mode with the Mcu mode mapped with the selected sleep mode.*/
          Mcu_SetMode(EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].EquivalentMcuMode);

          /* Enable all interrupts after changing the Mcu Mode*/
          EnableAllInterrupts ();

          SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/

          /*Get the latest PENDING events list*/
          dataPendingWakeupEvents_u32 = EcuM_Prv_dataPendingWakeupEvents_u32;

          /*Get the latest VALIDATED events list*/
          dataValidatedWakeupEvents_u32 = EcuM_Prv_dataValidatedWakeupEvents_u32;

          SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

          /*Stay in a blocking loop until a  wakeup event is detected. The state of the wakeup event can be either pending or validated. */
          while (((dataPendingWakeupEvents_u32 | dataValidatedWakeupEvents_u32) &
                      (EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask)) == ECUM_NO_WKUP_SRC)
          {
              /*EcuM_SleepActivity - Callout for integrators */
              EcuM_SleepActivity();

              /*Check  wakeupsources for validation for the wakeup sources that needs polling*/
              /*Loop through the configured wakeupsources*/
              for ( cntrLoopCtr_u8 = 0; cntrLoopCtr_u8 < ECUM_NUM_OF_WKP_SOURCES; cntrLoopCtr_u8++ )
              {
                  /*Check whether the wakeup sources assosiated with the sleep mode needs polling or not */
                  if (((EcuM_Cfg_idxWakeupSourcesPC_au32[cntrLoopCtr_u8].WakeupSourceId) & (EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask)) != ECUM_NO_WKUP_SRC )
                  {

                      /*Check only the wakeup source that need polling else do not the check for wakeup event*/
                      if( TRUE == (EcuM_Cfg_idxWakeupSourcesPC_au32[cntrLoopCtr_u8].IsWakeupSourcePolling))
                      {

                          /*Check  wakeupsources for validation for the wakeup sources that needs polling*/
                          EcuM_CheckWakeup(EcuM_Cfg_idxWakeupSourcesPC_au32[cntrLoopCtr_u8].WakeupSourceId);

                      }


                  }

              }
              /*Check for the occurence of wakeup events*/
              SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/

              /*Get the latest PENDING events list*/
              dataPendingWakeupEvents_u32 = EcuM_Prv_dataPendingWakeupEvents_u32;
              /*Get the latest VALIDATED events list*/
              dataValidatedWakeupEvents_u32 = EcuM_Prv_dataValidatedWakeupEvents_u32;

              SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Section*/

          }
          if ((dataPendingWakeupEvents_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask) != ECUM_NO_WKUP_SRC)
          {
             /*Indicate wake up status change to BswM as ECUM_WKSTATUS_PENDING*/
              BswM_EcuM_CurrentWakeup((dataPendingWakeupEvents_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask),ECUM_WKSTATUS_PENDING);

              /*Indication variable may get modified if any pending wakeup event associated with the current sleep mode occurs. If so clear the variable to avoid multiple wakeup status indication to BswM*/
              EcuM_Prv_dataPndWkpEventsInd_u32 ^= EcuM_Prv_dataPndWkpEventsInd_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask;
          }

          if ((dataValidatedWakeupEvents_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask) != ECUM_NO_WKUP_SRC)
          {
              /*Indicate wake up status change to BswM as ECUM_WKSTATUS_VALIDATED*/
              BswM_EcuM_CurrentWakeup((dataValidatedWakeupEvents_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask),ECUM_WKSTATUS_VALIDATED);

              /*Indication variable may get modified if any wakeup source associated with the current sleep mode is validated. If so clear the variable to avoid multiple wakeup status indication to BswM*/
              EcuM_Prv_dataValWkpEventsInd_u32 ^= EcuM_Prv_dataValWkpEventsInd_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask;
          }
		EcuM_Prv_WakeupRestartSequence();


   #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
   }
    /*Slave core Polling Sequence*/
    if(Core_ID != OS_CORE_ID_MASTER)
    {
        /* Disable all interrupts before changing the Mcu Mode*/
        DisableAllInterrupts ();

        /*Change Mcu mode with the Mcu mode mapped with the selected sleep mode.*/
        Mcu_SetMode(EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].EquivalentMcuMode);

        /* Enable all interrupts after changing the Mcu Mode*/
        EnableAllInterrupts ();
        /*update the core status that sleep sequence executed sucessfully*/
        EcuM_Prv_flgSleepReady_ab[Core_ID] = TRUE;

        /*wait for signal from master core to proceed wakeup restart sequence after sleep when a
         * valid wakeup event detected for the particular sleep mode*/
        while(EcuM_Prv_flgSleepReady_ab[Core_ID] == TRUE)
        {
            /*check for wakeup restart signal*/
          if(FALSE != EcuM_Prv_flgwakeupRestart_b)
          {
            EcuM_Prv_WakeupRestartSequence();
          }
        }
    }
   #endif//ECUM_CFG_MULTICORE_ENABLED
}

/**********************************************************************************************************************
  Function name :   EcuM_Prv_HaltingSequence
  Description   :   In Halting sequence, The ECU Manager module shall generates RAM content
                    Hash (callout) and enters into MCU halt mode.
                    In case Multicore, slave cores signals the master just before entering MCU halt mode.
                    Master core waits for all slave core to sleep and generates the Hash for RAM content
                    (system designer has to implement corresponding code for Hash computation).
  Parameter in  :   dataSleepModeHandle_u8 - the index of the selected sleep mode in EcuM_Cfg_idxSleepModes_au32 array
  Parameter out :   None
  Return value  :   None
  Remarks       :
 *********************************************************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Prv_HaltingSequence(uint8 dataSleepModeHandle_u8)
{

    /*Internal variable which holds the bit mask of wakeup events that are in pending state*/
    EcuM_WakeupSourceType dataPendingWakeupEvents_u32 =0;

    /*Internal variable which holds the bit mask of wakeup events that are in validated state*/
    EcuM_WakeupSourceType dataValidatedWakeupEvents_u32 =0;

    #if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)

    /*Local variable to haod the core id and initilazed with invalid value*/
    VAR(uint16, AUTOMATIC) Core_ID=0xFF;

    Core_ID = GetCoreID();

    #endif//ECUM_CFG_MULTICORE_ENABLED


    #if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
    if(OS_CORE_ID_MASTER == Core_ID)
    {
    #endif

        /*Disable All the interrupts*/
        DisableAllInterrupts();

        /*Callout (to be implemented by System designer) which calculates the Hash/checksum of RAM contents*/
        EcuM_GenerateRamHash();

        /*Change Mcu mode with the Mcu mode mapped with the selected sleep mode.*/
        Mcu_SetMode(EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].EquivalentMcuMode);

        /*Enable All the interrupts*/
        EnableAllInterrupts();

        /*Check for the RAM Content Integrity*/
        if( (uint8)0 == EcuM_CheckRamHash())
        {

        /*Raise the EcuM Error Hook, Because the RAM integrity check has failed.*/
        EcuM_ErrorHook(ECUM_E_RAM_CHECK_FAILED);

        }

        /*Check for the occurence of wakeup events*/
        SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/

        /*Get the latest PENDING events list*/
        dataPendingWakeupEvents_u32 = EcuM_Prv_dataPendingWakeupEvents_u32;

        /*Get the latest VALIDATED events list*/
        dataValidatedWakeupEvents_u32 = EcuM_Prv_dataValidatedWakeupEvents_u32;

        SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Section*/

        if (ECUM_NO_WKUP_SRC != (dataPendingWakeupEvents_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask)  )
        {
           /*Indicate wake up status change to BswM as ECUM_WKSTATUS_PENDING*/
            BswM_EcuM_CurrentWakeup((dataPendingWakeupEvents_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask),ECUM_WKSTATUS_PENDING);

            /*Indication variable may get modified if any pending wakeup event associated with the current sleep mode occurs. If so clear the variable to avoid multiple wakeup status indication to BswM*/
            EcuM_Prv_dataPndWkpEventsInd_u32 ^= EcuM_Prv_dataPndWkpEventsInd_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask;
        }

        if (ECUM_NO_WKUP_SRC != (dataValidatedWakeupEvents_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask))
        {
            /*Indicate wake up status change to BswM as ECUM_WKSTATUS_VALIDATED*/
            BswM_EcuM_CurrentWakeup((dataValidatedWakeupEvents_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask),ECUM_WKSTATUS_VALIDATED);

            /*Indication variable may get modified if any wakeup source associated with the current sleep mode is validated. If so clear the variable to avoid multiple wakeup status indication to BswM*/
            EcuM_Prv_dataValWkpEventsInd_u32 ^= EcuM_Prv_dataValWkpEventsInd_u32 & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask;
        }

        #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)

        /*Signal the slave to come out of Halt*/
        EcuM_Prv_RAMCheckPassed_b = TRUE;

        #endif

        /*Proceeding for Wakeup Restart Sequence*/
        EcuM_Prv_WakeupRestartSequence();

    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
         }
        if(OS_CORE_ID_MASTER != Core_ID)
        {
            /*update the core status that Halt sequence executed sucessfully*/
            EcuM_Prv_flgSleepReady_ab[Core_ID] = TRUE;

            /*Disable All the interrupts*/
            DisableAllInterrupts();

            /*Change Mcu mode with the Mcu mode mapped with the selected sleep mode.*/
            Mcu_SetMode(EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].EquivalentMcuMode);

            /*Enable All the interrupts*/
            EnableAllInterrupts();

            /*Waiting for the master core to continue*/
            while(FALSE == EcuM_Prv_RAMCheckPassed_b )
            {
                /*Looping here until master checks for RAM Integerity*/
            }

            /*Proceeding for Wakeup restart*/
            EcuM_Prv_WakeupRestartSequence();
        }

     #endif
}

/***********************************************************************************
  Function name :   EcuM_Prv_WakeupRestartSequence
  Description   :   It will perform the following operations.Restore Mcu to normal mode,
                    Initialize drivers that needs a restart and release the Os resource so that the other Os task starts running.
  Parameter in  :   dataPendingWakeupEvents_u32, which holds the list of pending wakeup events.
  Parameter out :   None
  Return value  :   StatusType
  Remarks       :
 ************************************************************************************/
FUNC(void, ECUM_CODE)EcuM_Prv_WakeupRestartSequence (void)
{
   #if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
    VAR(uint16, AUTOMATIC) cntrLoopOsCore_u16;
    VAR(uint16, AUTOMATIC) Core_ID;
   #endif//ECUM_CFG_MULTICORE_ENABLED

    /*Local variable declaration*/

    EcuM_WakeupSourceType dataWakeupSrcMask_u32;

    /*Local variable for storing the return value of os_GetResource()*/
    StatusType Os_api_returnvalue=E_OK;
    /*wakeup source mask for the sleep mode */
    dataWakeupSrcMask_u32 = EcuM_Cfg_idxSleepModes_au32[EcuM_Prv_SleepMode_u8].WakeupSourceMask;


  #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    /*Get the core Id to proceed with wakeup restart for the particular core*/
    Core_ID = GetCoreID();
   if(Core_ID  == OS_CORE_ID_MASTER)
   {
     if(FALSE != EcuM_Prv_flgSleepReady_ab[OS_CORE_ID_MASTER])
     {
  #endif//ECUM_CFG_MULTICORE_ENABLED

         /*Enable the possiblity of updating the shutdown target*/
         EcuM_Prv_flgShutdownTargetDoNotUpdate_b = FALSE;

         /*wakeup restart sequence for the master core*/
         if(ECUM_PRV_NORMAL_E == EcuM_Prv_WakeupRestartReason)
         {
             /* Disable all interrupts before changing the Mcu Mode*/
             DisableAllInterrupts ();

             /*Restore the configured MCU normal mode*/
             Mcu_SetMode (ECUM_NORMAL_MCU_MODE);

             /* Enable all interrupts after changing the Mcu Mode*/
             EnableAllInterrupts ();
         }
         /*Disable all wakeup sources mapped withe the current sleep mode but leave the others armed so that later wakeups are possible*/
         EcuM_DisableWakeupSources (dataWakeupSrcMask_u32);

         if(ECUM_PRV_RESOURCE_NOT_ACQUIRED_E!=EcuM_Prv_WakeupRestartReason)
         {
                 /*Re initialize the Drivers configured in Driver init restartlist in EcuM*/
                 EcuM_AL_DriverRestart (EcuM_Rb_adrConfigPtr_st);


                /*Release the EcuMresource for EcuM so that it cannot be interrupted by other Os tasks*/
             #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
                Os_api_returnvalue = EcuM_Prv_ReleaseResource (Core_ID);
                /*clear the core ready flag after master core wakeup reatart sequence executed*/
                EcuM_Prv_flgSleepReady_ab[OS_CORE_ID_MASTER] = FALSE;
             #else //ECUM_CFG_MULTICORE_ENABLED
                Os_api_returnvalue=ReleaseResource (RES_AUTOSAR_ECUM);
             #endif //ECUM_CFG_MULTICORE_ENABLED

                /*Report error if relaseing the master core rsource failed*/
                if(Os_api_returnvalue != E_OK)
                {
                   #if(ECUM_DEV_ERROR_DETECT == STD_ON)
                     (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_MAIN_FUNC_APIID, ECUM_E_OS_RELEASE_RESOURCE_FAILED );
                   #endif//ECUM_DEV_ERROR_DETECT
                }
        }
        #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
        /*wakeup restart signal to slave cores */

        EcuM_Prv_flgSleepReady_ab[OS_CORE_ID_MASTER] = FALSE;

        EcuM_Prv_flgwakeupRestart_b = TRUE;
        #endif
        SchM_Enter_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Section*/

        /*clear gopoll flag to quit sleep mode*/
        EcuM_Prv_SleepReqType        = ECUM_PRV_NO_SLEEP_E;

        SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Section*/

		#if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)

        }
   }
        #endif//ECUM_CFG_MULTICORE_ENABLED

  #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
   if(Core_ID  != OS_CORE_ID_MASTER)
   {
       /*Execute wakeup restart sequence for the cores where sleep sequence executed*/
     if(FALSE != EcuM_Prv_flgSleepReady_ab[Core_ID])
     {
        /* Disable all interrupts before changing the Mcu Mode*/
         DisableAllInterrupts ();

         /*Restore the configured MCU normal mode*/
         Mcu_SetMode (ECUM_NORMAL_MCU_MODE);

         /* Enable all interrupts after changing the Mcu Mode*/
         EnableAllInterrupts ();
         /*Release the EcuMresource for EcuM so that it cannot be interrupted by other Os tasks*/
         Os_api_returnvalue = EcuM_Prv_ReleaseResource (Core_ID);
         EcuM_Prv_flgSleepReady_ab[Core_ID] = FALSE;
         /*Report error if release resource failed*/
         if(Os_api_returnvalue != E_OK)
         {
            #if(ECUM_DEV_ERROR_DETECT == STD_ON)
              (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_MAIN_FUNC_APIID, ECUM_E_OS_RELEASE_RESOURCE_FAILED );
            #endif//ECUM_DEV_ERROR_DETECT
         }

     }
   }
   /*claer wakeup restart flag once wakeup restart sequence executed for all the cores */
        for(cntrLoopOsCore_u16 = 0; cntrLoopOsCore_u16 < ECUM_CFG_NUM_OS_CORES ; cntrLoopOsCore_u16++)
        {
            if (FALSE != EcuM_Prv_flgSleepReady_ab[cntrLoopOsCore_u16])
            {
                EcuM_Prv_flgClearWakeupRestart_b = FALSE;
                break;
            }
            else
            {
    #endif//ECUM_CFG_MULTICORE_ENABLED
                EcuM_Prv_flgClearWakeupRestart_b = TRUE;
    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
            }
        }
  #endif//ECUM_CFG_MULTICORE_ENABLED

        if(TRUE == EcuM_Prv_flgClearWakeupRestart_b)
        {
            /*claer wakeup restart flag once wakeup restart sequence executed for all the cores */
             EcuM_Prv_flgwakeupRestart_b = FALSE;

             /*Set the wakeup Restart reason to Normal for next gopoll or gohalt request*/
             EcuM_Prv_WakeupRestartReason = ECUM_PRV_NORMAL_E;

             /*wakeup restart sequece completed, Shutdown target can be updated further for next cycle.*/
             EcuM_Prv_flgShutdownInfoDoNotUpdate_b = FALSE;

             EcuM_Prv_flgClearWakeupRestart_b = FALSE;

        }

}

#endif//ECUM_SLEEP_SUPPORT_ENABLE
#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

