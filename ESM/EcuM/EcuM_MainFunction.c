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
 * $Name______:EcuM_MainFunction$
 * $Variant___:AR40.7.0.0$
 * $Revision__:0$
 * $History___:
 * 
 * AR40.7.0.0; 0     25.06.2015 KEL1COB
 *   Misra 2012 analysis & Rework
 * 
 * AR40.6.1.0; 0     29.04.2015 RMU9COB
 *   CSCRM00636819_ImplementationOfEcuMGoHalt
 * 
 * AR40.5.0.0; 0     19.07.2014 RRJ2COB
 *   CSCRM00668133 and CSCRM00636986 : BCT stop on Error And Input validation
 * 
 * AR40.4.1.0; 0     05.05.2014 JNA5COB
 *   CSCRM00620964:Split bsw implementation
 * 
 * AR40.4.0.0; 8     14.01.2014 JNA5COB
 *   CSCRM00594498:Review poits updated after merge
 * 
 * AR40.4.0.0; 7     10.01.2014 KEL1COB
 *   Bsw SplitUp - merging from AR40.4.0.0_CSCRM00594498
 * 
 * AR40.4.0.0; 6     07.01.2014 RMU9COB
 *   CSCRM00571430_EcuM Common Developement For Review.
 * 
 * AR40.4.0.0; 5     22.11.2013 JNA5COB
 *   CSCRM00589391:Review points updated
 * 
 * AR40.4.0.0; 4     20.11.2013 JNA5COB
 *   CSCRM00589391:OffPreOS behaviour of EcuM
 * 
 * AR40.4.0.0; 3     13.11.2013 RRJ2COB
 *   CSCRM00562300_ Forwarding of ECUM_CFG_NVM_BLOCK_For Review
 * 
 * $
 **********************************************************************************************************************
 </BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */

/****************************************************************************************************/
/* Preprocessor includes                                                                            */
/****************************************************************************************************/

#include "EcuM_Prv.h"
#include "EcuM.h"
#include "BswM_EcuM.h"
#if (!defined(BSWM_AR_RELEASE_MAJOR_VERSION) || (BSWM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(BSWM_AR_RELEASE_MINOR_VERSION) || (BSWM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "SchM_EcuM.h"
/*todo : This header has to be removed once Rte tool is ready with exclusive area generation*/

#include "EcuM_Cfg_SchM.h"
#include "ComM_EcuMBswM.h"
#if (!defined(COMM_AR_RELEASE_MAJOR_VERSION) || (COMM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(COMM_AR_RELEASE_MINOR_VERSION) || (COMM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "Rte_Main.h"

#if(ECUM_DEV_ERROR_DETECT == STD_ON)/*Det included when Det is enabled in EcuM*/
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif/*ECUM_DEV_ERROR_DETECT*/


/****************************************************************************************************/
/* Type definitions
 ***************************************************************************************************
 */
/****************************************************************************************************/
/* Variables                                                                                        */
/****************************************************************************************************/
#if (ECUM_CFG_MULTICORE_ENABLED == STD_ON)

#define ECUM_START_SEC_VAR_CLEARED_BOOLEAN
#include "EcuM_Cfg_MemMap.h"
 static VAR(boolean, ECUM_VAR) EcuM_Prv_ShutDownflgCoresStopped;
 static VAR(boolean, ECUM_VAR) EcuM_Prv_ShutDownflgCoresTimeout;
#define ECUM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "EcuM_Cfg_MemMap.h"

#endif

#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

/***************************************************************************************************
 Function name    : void EcuM_MainFunction(void)
 Syntax           : void void EcuM_MainFunction(void)
 Description      : EcuM sheduled functions which is called by the BSW sheduler in a cyclic interval defined by the
                    configuration parameter EcuM_MainFunctionPeriod.Carries out all the functionality of the
                    EcuM when the OS is running.
 Parameter        : None
 Return value     : None
 ***************************************************************************************************/

FUNC(void, ECUM_CODE) EcuM_MainFunction(void)
{
    #if ECUM_SLEEP_SUPPORT_ENABLE
        VAR(EcuM_Prv_SleepType_Enum_ten, AUTOMATIC) RequestedSleepType;
        VAR(boolean, AUTOMATIC) WakeRestartStatus;
    #endif



    if (FALSE ==  EcuM_Prv_flgIsModuleInitialised_b)
    {
        #if (ECUM_DEV_ERROR_DETECT == STD_ON)
        /*DET raised for service called before EcuM Initialised */
        (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_MAIN_FUNC_APIID, ECUM_E_UNINIT);
        #endif
        return;
    }
   #if ECUM_SLEEP_SUPPORT_ENABLE

    /*Getting the Sleep type in critical region*/
    SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/

    RequestedSleepType = EcuM_Prv_SleepReqType;

    SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

    /*Check for RequestedSleepType GoPoll flag is set from EcuM_GoPoll*/
    if((ECUM_PRV_GOPOLL_E == RequestedSleepType)||(ECUM_PRV_GOHALT_E == RequestedSleepType))
    {

       EcuM_Prv_ProceedSleep();

    }

    /*Getting the WakeupRestart flag in critical region*/
    SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/

    WakeRestartStatus  = EcuM_Prv_flgwakeupRestart_b;

    SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

    /*Check for wakeup restart flag is set, if set then proceed with wakeup restart*/
    if(FALSE != WakeRestartStatus)
    {
      EcuM_Prv_WakeupRestartSequence();
    }
    if((((ECUM_PRV_GOPOLL_E != RequestedSleepType)&&(ECUM_PRV_GOHALT_E != RequestedSleepType))&&(TRUE!=WakeRestartStatus)))
    {
   #endif
    /*Check for GoDown flsg is set from EcuM_GoDown*/
    if(FALSE != EcuM_Prv_flgGoDown_b)
    {
        /*Call to Shutodwn operations if GoDown flag is set*/
        EcuM_Prv_ProceedShutdown();
    }
    else
    {
        /*If shutdown flag is not set, proceed to the wakeup source validations*/
        EcuM_Prv_WakeupValidation();
    }
    #if ECUM_SLEEP_SUPPORT_ENABLE
    }
    #endif
}
#if ECUM_SLEEP_SUPPORT_ENABLE
/**********************************************************************************************************************
  Function name :   EcuM_Prv_ProceedSleep
  Description   :   In Multicore Environment, Core synchronization is done and Sleep request is proceed to Go sleep
                    sequence.
  Parameter in  :   None
  Parameter out :   None
  Return value  :   None
  Remarks       :
 *********************************************************************************************************************/

FUNC(void, ECUM_CODE) EcuM_Prv_ProceedSleep(void)
{

#if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
    VAR(uint16, AUTOMATIC) cntrLoopOsCore_u16=0;
#endif//ECUM_CFG_MULTICORE_ENABLED

  /*Local variable declaration*/
   /*Local variable to hold sleep mode and intiliazed with invalid value*/
   VAR(uint8, AUTOMATIC) dataSleepModeHandle_u8 = 0xFF;


   SchM_Enter_EcuM(ECUM_SCHM_EXCLSV_AREA); /*Enter Critical Section*/
   /*sleep mode for which EcuM_GoPoll/EcuM_GoHalt was called*/
   dataSleepModeHandle_u8 = EcuM_Prv_SleepMode_u8;
   SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Section*/

   #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    /*MISRA RULE 8.1 VIOLATION: The declaration is expected from Os */
    if(GetCoreID() == OS_CORE_ID_MASTER)
    {

      /*Loop to check core ready flag for all cores. If one core is not ready don't proceed with shutdown */
        for(cntrLoopOsCore_u16 = 0; cntrLoopOsCore_u16 < ECUM_CFG_NUM_OS_CORES ; cntrLoopOsCore_u16++)
        {
            if ( FALSE == EcuM_Prv_flgSleepReady_ab[cntrLoopOsCore_u16])
            {
                /*Set the flag to FALSE if any of the cores are not ready and stopped*/
                EcuM_Prv_AllCoreSleepReady_b = FALSE;
                break;
            }
            else
            {
                /*Set the flag to TRUE if all the cores are ready and stopped */
                EcuM_Prv_AllCoreSleepReady_b = TRUE;
            }
        }

      if(FALSE == EcuM_Prv_flgSleepReady_ab[OS_CORE_ID_MASTER])
      {
    #endif//ECUM_CFG_MULTICORE_ENABLED
          /*Master core GoSleep sequence*/

        /*Enable the wakeup sources configured in Wakeupsourcemask of the selected sleep mode*/
        EcuM_EnableWakeupSources (EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask);

        /*Clear the wakeup sources */
        SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/

        /*Clear the enabled wakeup source from internal pending variable*/
        EcuM_Prv_dataPendingWakeupEvents_u32  ^= (EcuM_Prv_dataPendingWakeupEvents_u32
                & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask);

        /*Clear the enabled wakeup source from internal validated variable*/
        EcuM_Prv_dataValidatedWakeupEvents_u32  ^= (EcuM_Prv_dataValidatedWakeupEvents_u32
                & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask);

        /*Clear the enabled wakeup source from internal validated variable*/
        EcuM_Prv_dataExpiredWakeupEvents_u32  ^= (EcuM_Prv_dataExpiredWakeupEvents_u32
                & EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask);

        SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

        /*Inidicate the wakeup status (NONE) to BswM*/
        BswM_EcuM_CurrentWakeup(EcuM_Cfg_idxSleepModes_au32[dataSleepModeHandle_u8].WakeupSourceMask, ECUM_WKSTATUS_NONE);


    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
        EcuM_Prv_flgSleepReady_ab[OS_CORE_ID_MASTER] = TRUE;
     }
    }
    #endif//ECUM_CFG_MULTICORE_ENABLED

    EcuM_Prv_GoSleepSequence(dataSleepModeHandle_u8);
}

#endif
/***********************************************************************************************
  Function name :   EcuM_Prv_Shutdown
  Description   :   Contains the shutdown functionalities for Multicore Shutodwn Synchronization
  Parameter in  :   None
  Parameter out :   None
  Return value  :   None
  Remarks       :
 *************************************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Prv_ProceedShutdown(void)
{

#if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
    VAR(uint16, AUTOMATIC) cntrLoopOsCore_u16;
    EcuM_Prv_ShutDownflgCoresStopped = FALSE;
    EcuM_Prv_ShutDownflgCoresTimeout = FALSE;
#endif

#if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    /*MISRA RULE 8.1 VIOLATION: The declaration is expected from Os */
    if(GetCoreID() == OS_CORE_ID_MASTER)
    {
#endif

#if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)

        /*Increment the core ready timeout for slave cores*/
        EcuM_Prv_SlaveCoreTimeoutCtr_u8++;

        /* Set MasterCore also to finished in case OS_CORE_ID_MASTER is unequal to zero */
        EcuM_Prv_flgCoreReady_ab[OS_CORE_ID_MASTER] = TRUE;


         /*Loop to check core ready flag for all cores. If one core is not ready don't proceed with shutdown */
        for(cntrLoopOsCore_u16 = 0; cntrLoopOsCore_u16 < ECUM_CFG_NUM_OS_CORES ; cntrLoopOsCore_u16++)
        {
            if (EcuM_Prv_flgCoreReady_ab[cntrLoopOsCore_u16] == FALSE )
            {
                /*Set the flag to FALSE if any of the cores are not ready and stopp */
                EcuM_Prv_ShutDownflgCoresStopped = FALSE;
                break;
            }
            else
            {
                EcuM_Prv_ShutDownflgCoresStopped = TRUE;
            }
        }

        /*Check for timeout of Slave core readiness*/
        if(EcuM_Prv_SlaveCoreTimeoutCtr_u8 > ECUM_CFG_SLAVE_CORE_TIMEOUT)
        {
            EcuM_Prv_ShutDownflgCoresTimeout = TRUE;

            /*Call to Det_ReportError for CoreReady timeout error*/
            (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_MAIN_FUNC_APIID, ECUM_E_COREREADY_TIMEOUT_EXPIRED);
        }


#endif

#if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)

        /*Call ShutdownAllCores if all cores have stopped or a timeout has occured  */
        if ((EcuM_Prv_ShutDownflgCoresStopped == TRUE) || (EcuM_Prv_ShutDownflgCoresTimeout == TRUE))
        {
#endif
            EcuM_OnGoOffOne();

            /* De-Initialization of BSW Mode Manager*/
            BswM_DeInit();

            /* De-Initialization of Schedule Manager*/
            SchM_Deinit();

#if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
            /*Unsetting the Shutdown Flag is specified by AUTOSAR*/
            EcuM_Prv_flgGoDown_b =   FALSE;

            /*Call ShutdownAllCores*/
            ShutdownAllCores(E_OS_SYS_NO_RESTART);
        }

#else
        /*Call of ShutdownOS function for Single core system*/
        ShutdownOS(E_OS_SYS_NO_RESTART);

#endif

#if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)

    }
#endif
    /*Check for Multicore*/
#if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
    /*MISRA RULE 8.1 VIOLATION: The declaration is expected from Os */
    if(GetCoreID() != OS_CORE_ID_MASTER)
    {
        /* Check if EcuM_GoDown is called and CoreReady Flag is not set for the Specific core */
        if((FALSE == EcuM_Prv_flgCoreReady_ab[GetCoreID()]) && (EcuM_Prv_flgGoDown_b  == TRUE))
        {

            EcuM_OnGoOffOne();

            /* De-Initialization of Schedule Manager*/
            SchM_Deinit();

            /*Set the core ready flag*/
            EcuM_Prv_flgCoreReady_ab[GetCoreID()] = TRUE;

            return;
        }

    }

#endif

}


/***********************************************************************************************
  Function name :   EcuM_Prv_WakeupValidation
  Description   :   Contains the Wakeup validation functionality for the wakeup sources
  Parameter in  :   None
  Parameter out :   None
  Return value  :   None
  Remarks       :
 *************************************************************************************************/
FUNC( void, ECUM_CODE ) EcuM_Prv_WakeupValidation(void)
        {
    /*Local variable declaration*/
    VAR(uint8, AUTOMATIC) cntrLoopCtr_u8;
    VAR(EcuM_WakeupSourceType,AUTOMATIC) dataPendingWakeupEvents_u32;
    VAR( uint16, ECUM_VAR ) datawkpSrcValidationTimeoutCtr_u16;

#if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
    /*MISRA RULE 8.1 VIOLATION: The declaration is expected from Os */
    if(GetCoreID() == OS_CORE_ID_MASTER)
    {
#endif
        EcuM_Prv_dataPresentPhase_u8 = ECUM_PRV_PHASE_UP;

        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
        /*Get the latest PENDING events list*/
        dataPendingWakeupEvents_u32 = EcuM_Prv_dataPendingWakeupEvents_u32;
        /*Get the Validation timeout value with the current main cycle*/
        datawkpSrcValidationTimeoutCtr_u16 = EcuM_Prv_WkpSrcValidationTimeoutCtr_u16;
        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

    /* check for sending Bswm indication for the wakeup sources which is set to pending during set wakeup event */
    if (EcuM_Prv_dataPndWkpEventsInd_u32 != ECUM_NO_WKUP_SRC)
    {
        BswM_EcuM_CurrentWakeup (EcuM_Prv_dataPndWkpEventsInd_u32, ECUM_WKSTATUS_PENDING);
    }

    /* check for sending Bswm indication for the wakeup sources which is set to validated during set wakeup event */
    if (EcuM_Prv_dataValWkpEventsInd_u32 !=ECUM_NO_WKUP_SRC)
    {
        BswM_EcuM_CurrentWakeup (EcuM_Prv_dataValWkpEventsInd_u32, ECUM_WKSTATUS_VALIDATED);
        for(cntrLoopCtr_u8 = 0;cntrLoopCtr_u8 < ECUM_NUM_OF_WKP_SOURCES ; cntrLoopCtr_u8++)
        {
            if (((EcuM_Cfg_idxWakeupSourcesPC_au32 [cntrLoopCtr_u8].WakeupSourceId & EcuM_Prv_dataValWkpEventsInd_u32) != ECUM_NO_WKUP_SRC) &&(EcuM_Cfg_idxWakeupSourcesPC_au32 [cntrLoopCtr_u8].IsComChannelPresent == TRUE))
            {
                /*Give ComM Indication*/
                ComM_EcuM_WakeUpIndication (EcuM_Cfg_idxWakeupSourcesPC_au32[cntrLoopCtr_u8].ComChannelReferance);
            }
        }
    }

    /* check for sending Bswm indication for the wakeup sources which is cleared  during clear wakeup event */
    if (EcuM_Prv_dataClrWkpEventsInd_u32 != ECUM_NO_WKUP_SRC)
    {
        if((EcuM_Prv_dataClrWkpEventsInd_u32 &  (EcuM_Prv_dataPndWkpEventsInd_u32 | EcuM_Prv_dataValWkpEventsInd_u32|EcuM_Prv_dataExpWkpEventsInd_u32)) == ECUM_NO_WKUP_SRC)
              {
            BswM_EcuM_CurrentWakeup (EcuM_Prv_dataClrWkpEventsInd_u32, ECUM_WKSTATUS_NONE);
              }
    }

    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
    EcuM_Prv_dataPndWkpEventsInd_u32 = ECUM_NO_WKUP_SRC;
    EcuM_Prv_dataValWkpEventsInd_u32 =ECUM_NO_WKUP_SRC;
    EcuM_Prv_dataClrWkpEventsInd_u32 = ECUM_NO_WKUP_SRC;
    EcuM_Prv_dataExpWkpEventsInd_u32 = ECUM_NO_WKUP_SRC;
    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

    /* Check whether any new wakeup event has occured . if so start the new wakeupsource using EcuM_StartWakeupSource api */
    if (dataPendingWakeupEvents_u32 != (EcuM_Prv_dataOldPendingWakeupEvents_u32&dataPendingWakeupEvents_u32))
    {
        EcuM_StartWakeupSources (EcuM_Prv_dataOldPendingWakeupEvents_u32 ^ dataPendingWakeupEvents_u32);
    }

    /*Update the EcuM_Prv_dataOldPendingWakeupEvents_u32 with the latest pending wakeup events, so that with
     * the next main cycle these sources are not getting started again*/
    EcuM_Prv_dataOldPendingWakeupEvents_u32 = dataPendingWakeupEvents_u32;

    if (EcuM_Prv_dataOldPendingWakeupEvents_u32 != ECUM_NO_WKUP_SRC )
    {
        /*Iterate the configured wakeup sources*/
        for (cntrLoopCtr_u8 = 0;cntrLoopCtr_u8 < ECUM_NUM_OF_WKP_SOURCES ; cntrLoopCtr_u8++)
        {
            if ((EcuM_Cfg_idxWakeupSourcesPC_au32[cntrLoopCtr_u8].WakeupSourceId & EcuM_Prv_dataOldPendingWakeupEvents_u32) != ECUM_NO_WKUP_SRC)
            {
                /* if configured wakeup source state is EcuM wakeupsource pending (or not valdated) and the validation timeout is not expired */
                /*call EcuM_CheckValidation with the wakeup source as the parameter */
                EcuM_CheckValidation (EcuM_Cfg_idxWakeupSourcesPC_au32[cntrLoopCtr_u8].WakeupSourceId);
            }

            /*if any wakeup is validated in between the corresponding pending wakeup event will get cleared.
             * if so update the Pending wakeup event variable corresponding to this main cycle with the latest pending wakeup event */
            if ((EcuM_Cfg_idxWakeupSourcesPC_au32[cntrLoopCtr_u8].WakeupSourceId &
                    EcuM_Prv_dataValidatedWakeupEvents_u32) != ECUM_NO_WKUP_SRC)
            {
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
                EcuM_Prv_dataOldPendingWakeupEvents_u32 = EcuM_Prv_dataPendingWakeupEvents_u32;
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                 SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/
            }
        }
    }

    /* Check whether validation timeout counter is expired AND is there still any Pending Wakeup events
     * that is evaluated in the current main cycle, then make the wakeupsource state as Expired */
    if ((datawkpSrcValidationTimeoutCtr_u16 == 0) &&
            ( (EcuM_Prv_dataOldPendingWakeupEvents_u32 & dataPendingWakeupEvents_u32) != ECUM_NO_WKUP_SRC))
    {
        /*Update the Expired wakeup event variable */
        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
        EcuM_Prv_dataExpiredWakeupEvents_u32 ^= EcuM_Prv_dataOldPendingWakeupEvents_u32 ;
        EcuM_Prv_dataPendingWakeupEvents_u32 ^= EcuM_Prv_dataOldPendingWakeupEvents_u32;
        /*Update the EcuM_Prv_dataOldPendingWakeupEvents_u32 to Zero so that with the next cycle new sources
         * will be evaluated for Validation*/
        EcuM_Prv_dataOldPendingWakeupEvents_u32 = ECUM_NO_WKUP_SRC;
	/*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

        /* Give wakeup state indication to BswM*/
        BswM_EcuM_CurrentWakeup ( EcuM_Prv_dataExpiredWakeupEvents_u32 , ECUM_WKSTATUS_EXPIRED);

        /*Stop the validation of all sources that got expired with the current main cycle*/
        EcuM_StopWakeupSources (EcuM_Prv_dataExpiredWakeupEvents_u32 );
    }

    /*This check is to perform to avoid sub zero value for wakeup validation timeout*/
    if (EcuM_Prv_WkpSrcValidationTimeoutCtr_u16 > 0)
    {
	/*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
        /*Decrement the validation timeout counter value*/
        EcuM_Prv_WkpSrcValidationTimeoutCtr_u16--;
	/*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/
    }

    return;
    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    }
    else
    {
        return; /* currently EcuM services are only supported on master core */
    }
    #endif
}

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"
