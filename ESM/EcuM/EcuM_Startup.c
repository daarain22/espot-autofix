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
 * $Name______:EcuM_Startup$
 * $Variant___:AR40.6.1.0$
 * $Revision__:0$
 * $History___:
 * 
 * AR40.6.1.0; 0     02.04.2015 JNA5COB
 *   CSCRM00773746: EcuM Default shutdown cause
 * 
 * AR40.6.0.0; 2     18.12.2014 JNA5COB
 *   CSCRM00726610:Improve EcuM Error Handling
 * 
 * AR40.6.0.0; 1     15.12.2014 RMU9COB
 *   CSCRM00663718-MultipleCallingOfEcuM_StartupTwo
 * 
 * AR40.6.0.0; 0     01.12.2014 KEL1COB
 *   CSCRM00722315 : Initialization with Different Cores
 * 
 * AR40.5.0.0; 0     25.06.2014 KEL1COB
 *   CSCRM00636785 : Shutdown Cause symbolic name added
 * 
 * AR40.4.0.0; 5     14.01.2014 JNA5COB
 *   CSCRM00594498:Review poits updated after merge
 * 
 * AR40.4.0.0; 4     10.01.2014 KEL1COB
 *   Bsw SplitUp - merging from AR40.4.0.0_CSCRM00594498
 * 
 * AR40.4.0.0; 3     07.01.2014 RMU9COB
 *   CSCRM00571430_EcuM Common Developement For Review.
 * 
 * AR40.4.0.0; 2     20.11.2013 JNA5COB
 *   CSCRM00589391:OffPreOS behaviour of EcuM
 * 
 * AR40.4.0.0; 1     13.11.2013 RRJ2COB
 *   CSCRM00562300_ Forwarding of ECUM_CFG_NVM_BLOCK_For Review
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
/*todo : This header has to be removed once Rte tool is ready with exclusive area generation*/
#include "EcuM_Cfg_SchM.h"
#include "Rte_Main.h"
#include "EcuM_Prv.h" /* required for ECUM_PHASE_START_PREOS */

#include "Mcu.h" /* specified in SWS. required for Mcu_ResetType */
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "Dem.h" /* specified in SWS. required for Dem_ReportErrorStatus */
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || (DEM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "Os.h" /* specified in SWS. required for StartOS */
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || (OS_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || (OS_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "BswM.h"
#if (!defined(BSWM_AR_RELEASE_MAJOR_VERSION) || (BSWM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(BSWM_AR_RELEASE_MINOR_VERSION) || (BSWM_AR_RELEASE_MINOR_VERSION != 0))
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

/**************************************************************************************************/
/* static global variables                                                                          */
/**************************************************************************************************/


/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"
/***********************************************************************************

 Function name:   void EcuM_Init (void)
 Description:     Initialise EcuM and Carries out STARTUP_ONE
 Parameter in:    None
 Parameter out:   None
 \return    void
 \nRemarks:       Initializes the ECU state manager and carries out the startup one
 procedure ,which is done before the OS is started.At the end of
 this service OS is started and the contol is handed over to OS.
 ************************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Init(void)
{

    /*local variables*/
    VAR(uint8, AUTOMATIC) cntrLoopCtr_u8;
    P2CONST(uint8, AUTOMATIC, ECUM_APPL_CONST) adrTempPBHashPtr_u8;
    VAR(Mcu_ResetType, AUTOMATIC) dataMcuResetReason_e = MCU_RESET_UNDEFINED;
    VAR (boolean,AUTOMATIC) flgupdateValid = FALSE;
    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    VAR (StatusType,AUTOMATIC) dataStatus_chr;
    VAR(uint16, AUTOMATIC) cntrLoopCtr_u16;
    #endif

    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    /*MISRA RULE 8.1 VIOLATION: The declaration is expected from Os */
    if(GetCoreID() == OS_CORE_ID_MASTER)
    {
    #endif

        /*EcuM STARTUP ONE is carried out when the EcuM_Init is called and here
        EcuM cuurent state is set as ECUM_PRV_PHASE_START_PREOS*/
        EcuM_Prv_dataPresentPhase_u8 = ECUM_PRV_PHASE_START_PREOS;

        /*EcuM_AL_SetProgrammableInterrupts shall set the interrupts on ECUs with programmable interrupts.*/
        EcuM_AL_SetProgrammableInterrupts();

        /*This callout initialize BSW modules that do not use post-build
        configuration parameters. The callout not only contain driver initialization
        but any kind of pre-OS, low level initialization code*/
        EcuM_AL_DriverInitZero();

        /*
         This callout is expected to return a pointer to a fully initialized
         EcuM_ConfigType structure containing the post-build configuration data for
         EcuM and all other BSW modules
         */

        EcuM_Rb_adrConfigPtr_st = EcuM_DeterminePbConfiguration();

    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    }
    #endif

    if(EcuM_Rb_adrConfigPtr_st == NULL_PTR)
            {
                EcuM_ErrorHook( ECUM_E_NULL_PTR_RETURNED );
            }

            /*Check the selected post build pointer EcuM_Rb_adrConfigPtr_st, if it is a invalid pointer
             * ie.) a pointer which is not generated from configured EcuM Configsets*/
            for(cntrLoopCtr_u8 = 0;cntrLoopCtr_u8 < ECUM_NO_OF_ECUMCONFIGSETS; cntrLoopCtr_u8++)
            {
                if(EcuM_Rb_adrConfigPtr_st == EcuM_EcuMConfigurations_cpcast[cntrLoopCtr_u8])
                {
                    flgupdateValid = TRUE;
                    break;
                }

            }
            /*if the selected post build pointer is a invalid then call EcuM_ErrorHook() with ECUM_E_INVALID_PTR_RETURNED as
             * parameter*/
            if(flgupdateValid != TRUE)
            {
                EcuM_ErrorHook( ECUM_E_INVALID_PTR_RETURNED );
            }
            /*
             Checking consistency of configuration data
             The array of Hash values generated at the time of PB ,it's base address is moved to a local ptr
             */
            adrTempPBHashPtr_u8 = &(EcuM_Rb_adrConfigPtr_st->PostBuildHash[0]);
            for (cntrLoopCtr_u8 = 0; cntrLoopCtr_u8 < ECUM_CFG_LENGTH_OF_HASH; cntrLoopCtr_u8++)
            {
                if( EcuM_Cfg_dataPreCompileHash_au8[cntrLoopCtr_u8] != adrTempPBHashPtr_u8[cntrLoopCtr_u8] )
                {
                    /*Configuration check is failed and error hook is called here. It is up the
                    system integrator to react accordingly.
                    This function will never returns.*/
                    EcuM_ErrorHook( ECUM_E_CONFIGURATION_DATA_INCONSISTENT );

                }
            }

        /*The callout not only contain driver initialization but any kind of pre-OS,
        low level initialization code. The Base Address of the EcuM PB init structure obtained
        by the above call to EcuM_DeterminePbConfiguration is passed as the parameter*/
        EcuM_AL_DriverInitOne( EcuM_Rb_adrConfigPtr_st );

    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    if(GetCoreID() == OS_CORE_ID_MASTER)
    {
    #endif
        /*The reset reason is derived from a call to Mcu_GetResetReason and the mapping defined
        via the EcuMWakeupSource configuration containers*/
        dataMcuResetReason_e = Mcu_GetResetReason();
    /*
     Default shutdown target is selected
     */
    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
    EcuM_Prv_dataSelectedShutdownTarget_u8.ShutdownTarget = EcuM_Rb_adrConfigPtr_st->DefaultShutdownTarget.ShutdownTarget;

    EcuM_Prv_dataSelectedShutdownTarget_u8.mode = EcuM_Rb_adrConfigPtr_st->DefaultShutdownTarget.mode;

    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/


        /*if the mcu reset reason is an undefined one it should not set any wakeup event. else the corresponding wakeup event should */
        if (dataMcuResetReason_e != MCU_RESET_UNDEFINED)
        {
            /*loop through all the configured wkup source and find which one is the cause
                    for reset by mapping the reset reason that is obtained from the MCU driver*/
            for ( cntrLoopCtr_u8 = 0; cntrLoopCtr_u8 < ECUM_NUM_OF_WKP_SOURCES; cntrLoopCtr_u8++ )
            {
                if ( EcuM_Cfg_idxWakeupSourcesPC_au32[cntrLoopCtr_u8].ResetReason == dataMcuResetReason_e )
                {
                    /*Set the wakeup event for  wakeup sources which is mapped to the reset reason which matches with the Mcu reset reason*/
                    EcuM_SetWakeupEvent( EcuM_Cfg_idxWakeupSourcesPC_au32[cntrLoopCtr_u8].WakeupSourceId );

                }

            }
        }


        /* As per reqirement EcuM2601: If hardware cannot detect a specific wakeup source, then
            the ECU State Manager shall report a ECUM_WKSOURCE_RESET instead. */
        if ((EcuM_Prv_dataPendingWakeupEvents_u32 | EcuM_Prv_dataValidatedWakeupEvents_u32) == ECUM_NO_WKUP_SRC)
        {
            /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
            SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
            EcuM_Prv_dataValidatedWakeupEvents_u32 |= EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_RESET;
            EcuM_Prv_dataValWkpEventsInd_u32 |= EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_RESET;
            /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
            SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/
        }


    /* The StartCore function will be called on all slave cores if Multicore is enabled*/
    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
      }


    if(GetCoreID()==OS_CORE_ID_MASTER)
    {
        /*Starting all the OS Cores in a loop*/
        for( cntrLoopCtr_u16=0; cntrLoopCtr_u16<ECUM_CFG_NUM_OS_CORES ; cntrLoopCtr_u16++ )
        {
            StartCore( cntrLoopCtr_u16, &dataStatus_chr);
            if(dataStatus_chr != E_OK)
            {
                /* StartCore Failed*/

                EcuM_ErrorHook(ECUM_E_START_CORE_FAILED);

            }
        }
    }
    #endif

    /*This callout will be called from Master and Slave core Init api's */
    EcuM_SwitchOsAppMode();

    /* Check for Multicore system */
    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    if(GetCoreID()==OS_CORE_ID_MASTER)
    {
    #endif
    /*  Before starting the OS EcuM is made as Initialised at the end of this API */
    EcuM_Prv_flgIsModuleInitialised_b  = TRUE;

    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    }
    #endif

      /* Finally at the end of startup one OS is started with the default APP mode
            and by this control is handed over to OS from EcuM */
      /* MISRA RULE 16.10,8.1,10.1 VIOLATION:  Returned value can be ignored.The declaration is
         expected from Os and it can be ignored as Os.h is a auto generated file from RTA OS Tool */
    StartOS( EcuM_Rb_adrConfigPtr_st->DefaultAppMode )
}


/***********************************************************************************

  Function name:  void EcuM_StartupTwo(void )
  Description:    Carries ou statup two sequence.
  \nRemarks:      The integrator can configure the OS to activate the
                  EcuM_StartupTwo task by any mechanism, as long as it
                  is started immediately after StartOS is called. The task
                  can also be activated from within another task and this
                  other task could be an autostart task.
 ************************************************************************************/

FUNC(void, ECUM_CODE) EcuM_StartupTwo(void)
 {
        /* Check for Multicore system */
        #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
        /*EcuM_StartupTwo should NOT be called more than one time in each core*/
        if( TRUE == EcuM_Prv_flgIsStartupTwoCalled_ab[GetCoreID()] )
        #else
         /*EcuM_StartupTwo should NOT be called more than one time*/
        if( TRUE == EcuM_Prv_flgIsStartupTwoCalled_ab[0] )
        #endif
        {
            return;
        }
        else
        {
        #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
            /*Setting the core specific flag that EcuM_StartupTwo is called*/
            EcuM_Prv_flgIsStartupTwoCalled_ab[GetCoreID()] = TRUE;
        #else
            /*Setting the flag that EcuM_StartupTwo is called.[In Single core scenario array size is one that is
             the flag variable */
            EcuM_Prv_flgIsStartupTwoCalled_ab[0] = TRUE;
        #endif
        }


        /* Check for Multicore system */
        #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
        /*MISRA RULE 8.1 VIOLATION: The declaration is expected from Os */
        if(GetCoreID()==OS_CORE_ID_MASTER)
        {
        #endif

        /*Updating the EcuM State (In Multi Core scenario: only in master core)*/
        EcuM_Prv_dataPresentPhase_u8 = ECUM_PRV_PHASE_START_POSTOS;

        /* Check for Multicore system */
        #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
        }
        #endif

        /*Initialize the Schedule Manager in All cores.*/
        SchM_Init();


        /* Check for Multicore system */
        #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
        /*MISRA RULE 8.1 VIOLATION: The declaration is expected from Os */
        if(GetCoreID()==OS_CORE_ID_MASTER)
        {
        #endif

        /*Initialize the BswM Module. (In Multi Core scenario: only in master core)*/
        BswM_Init(NULL_PTR);

        /* Check for Multicore system */
        #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
        }
        #endif
}

/***********************************************************************************

 Function name  :   EcuM_Rb_EcuMReadblockFinished (void)
 Description    :   This function is called by BswM once when the NvM_ReadAll job is finished.
                    Here EcuM_Prv_isNvMReadAllFinished_b flag is set to TRUE.
 Parameter in   :   None
 Parameter out  :   None
 return         :   void
 ************************************************************************************/

FUNC(void , ECUM_CODE) EcuM_Rb_EcuMReadblockFinished (void )
        {
    #if (ECUM_CFG_NVM_BLOCK_CONFIGURED == TRUE)

    EcuM_Prv_isNvMReadAllFinished_b = TRUE;
    #else
    EcuM_Prv_isNvMReadAllFinished_b = FALSE;

    #endif
        }

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"


