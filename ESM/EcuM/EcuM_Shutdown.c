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
* $Name______:EcuM_Shutdown$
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
* AR40.5.1.0; 0     15.10.2014 RRJ2COB
*   CSCRM00636797:EcuM Auto Id Generation
* 
* AR40.4.1.0; 1     05.05.2014 JNA5COB
*   CSCRM00620964:Split bsw implementation
* 
* AR40.4.1.0; 0     03.04.2014 RRJ2COB
*   CSCRM00633219 EcuM Block updation Bugfix in NvM
* 
* AR40.4.0.0; 4     14.01.2014 JNA5COB
*   CSCRM00594498:Review poits updated after merge
* 
* AR40.4.0.0; 3     10.01.2014 KEL1COB
*   Bsw SplitUp - merging from AR40.4.0.0_CSCRM00594498
* 
* AR40.4.0.0; 2     07.01.2014 RMU9COB
*   CSCRM00571430_EcuM Common Developement For Review.
* 
* AR40.4.0.0; 1     15.11.2013 RRJ2COB
*   CSCRM00562300_ Forwarding of ECUM_CFG_NVM_BLOCK_Review Points Updated
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */

#include "EcuM.h"       /* specified in SWS. It include Std_Types.h */
#include "EcuM_Prv.h"


#include "NvM.h" /*For NvM_SetRamBlockStatus api*/
#if (!defined(NVM_AR_RELEASE_MAJOR_VERSION) || (NVM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(NVM_AR_RELEASE_MINOR_VERSION) || (NVM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "Dem.h" 		/* specified in SWS.*/
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || (DEM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "Mcu.h" 		/* specified in SWS.*/
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "Os.h" 		/* specified in SWS.*/
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || (OS_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || (OS_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "SchM_EcuM.h"
/*todo : This header has to be removed once Rte tool is ready with exclusive area generation*/
#include "EcuM_Cfg_SchM.h"

#if(ECUM_DEV_ERROR_DETECT == STD_ON)/*Det included when Det is enabled in EcuM*/
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif/*ECUM_DEV_ERROR_DETECT*/

#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

/***********************************************************************************

  Function name :   Std_ReturnType EcuM_GoDown( caller )
  Description   :   Instructs the ECU State Manager module to perform a power off or a reset
                    depending on the selected shutdown target.
  Parameter in  :   Caller
  Parameter out :   None
  Return value  :   Std_ReturnType
  Remarks       :
 ************************************************************************************/

FUNC(Std_ReturnType, ECUM_CODE) EcuM_GoDown(uint16 caller)
{
    /*Local Variables*/
    #if(ECUM_DEF_BEHAVIOUR_ENABLED == STD_ON)
    VAR(boolean, AUTOMATIC) flgModuleValid_b = FALSE;
    VAR(uint8, AUTOMATIC) cntrLoop_u8;
#endif
    VAR(Std_ReturnType, AUTOMATIC) return_value;
        /*EcuM_GoDown should not be called before init*/
    if ( EcuM_Prv_flgIsModuleInitialised_b == FALSE )
    {
            #if(ECUM_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GODOWN_APIID, ECUM_E_UNINIT );
            #endif

            return_value = E_NOT_OK;
    }
    else
    {
            /*Check for the repeated Call of EcuM_GoDown*/
            if(EcuM_Prv_flgGoDown_b)
            {
                /*If GoDown is already in process, no action should be taken*/
                return_value = E_OK;
            }
            else
            {
                    /* The validity of the module needs to be checked if defensive behaviour of the module is enabled,
                    as only special modules are allowed to call this function*/
                    #if(ECUM_DEF_BEHAVIOUR_ENABLED == STD_ON)
                    for (cntrLoop_u8 = 0; cntrLoop_u8 < ECUM_CFG_GODOWN_CALLER_ARR_LEN; cntrLoop_u8++)
                    {
                        if (EcuM_Cfg_idxGoDownValidCallerArr_au16[cntrLoop_u8] == caller)
                        {
                            flgModuleValid_b = TRUE;
                            break;
                        }
                    }

                    /* If the module not valid to call this function, return E_NOT_OK */
                    if( flgModuleValid_b == FALSE)
                    {

                        return_value =  E_NOT_OK;
                    }
                    else
                    {
                    #endif
                        /* check if the selected shutdown target and mode is proper or not */
                        /*getting the shutdown target and mode*/
                        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                        SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
                        if( !(((EcuM_Prv_dataSelectedShutdownTarget_u8.ShutdownTarget) == ECUM_STATE_OFF) || (((EcuM_Prv_dataSelectedShutdownTarget_u8.ShutdownTarget) == ECUM_STATE_RESET) && ((EcuM_Prv_dataSelectedShutdownTarget_u8.mode) < ECUM_CFG_NUM_RESET_MODES)))) /* check for selected shutdown target */
                        {
                            return_value = E_NOT_OK;
                        }
                        else
                        {

                        /*Set the flag to make the GoDown valid. This flag will be read in EcuM_MainFunction to proceed to shutdown*/
                        EcuM_Prv_flgGoDown_b   =   TRUE;
                        /*Disable the possiblity of updating the shutdown target*/
                        EcuM_Prv_flgShutdownTargetDoNotUpdate_b = TRUE;
                        /*In case of NvM not configured, the shutdown target should not be changed once GoDown initiated.*/
                          #if (ECUM_CFG_NVM_BLOCK_CONFIGURED == FALSE)
                              EcuM_Prv_flgShutdownInfoDoNotUpdate_b = TRUE;
                           #endif
                        EcuM_Prv_dataPresentPhase_u8 = ECUM_PRV_PHASE_OFF_PREOS;
                        return_value = E_OK;
                        }
                        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                        SchM_Exit_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Exit Critical Section*/
                    #if(ECUM_DEF_BEHAVIOUR_ENABLED == STD_ON)
                    }
                    #endif /* ECUM_DEF_BEHAVIOUR_ENABLED */
            }

    }
    return return_value;

}

/***********************************************************************************

 Function name	:	void EcuM_Shutdown (void)
 Description	:	The final steps to reach the shutdown target after the OS has been
					shutdown is taken care by this function.
 Parameter in	:	None
 Parameter out	:   None
 return    		:	void
 ************************************************************************************/

FUNC(void , ECUM_CODE) EcuM_Shutdown(void )
{
    /*Local Variables*/
    VAR(uint8, AUTOMATIC) dataResetmode_u8;
    VAR(EcuM_StateType, AUTOMATIC) stTarget_st;
    VAR(boolean, AUTOMATIC) isModuleInitialised_b;

    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    /*MISRA RULE 8.1 VIOLATION: The declaration is expected from Os */
    if(GetCoreID() == OS_CORE_ID_MASTER)
    {
    #endif
    /* Initialization of Local Variables*/
    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
    stTarget_st = EcuM_Prv_dataSelectedShutdownTarget_u8.ShutdownTarget;
    dataResetmode_u8 = EcuM_Prv_dataSelectedShutdownTarget_u8.mode;
    EcuM_Prv_dataPresentPhase_u8 = ECUM_PRV_PHASE_OFF_POSTOS;
    isModuleInitialised_b = EcuM_Prv_flgIsModuleInitialised_b;
    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Exit_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Exit Critical Section*/
        /*Check if module was initialized*/
        if ( isModuleInitialised_b == FALSE )
        {
            #if(ECUM_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SHUTDOWN_APIID, ECUM_E_UNINIT );
            #endif
            /*EcuM_Shutdown function cannot return*/
        }

        /*This call allows the system designer to notify that the GO OFF II state is about to be entered.*/
        EcuM_OnGoOffTwo();

        /* For ShutdownTarget selected as RESET*/
        if(stTarget_st == ECUM_STATE_RESET)
        {
            /* Callout for resetting the ECU*/
            EcuM_AL_Reset( (EcuM_ResetType) dataResetmode_u8 );
        }
        else
        {
            EcuM_AL_SwitchOff();/* Callout for switching OFF the ECU*/
        }
    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    }
    #endif
}

/***********************************************************************************

 Function name  :   EcuM_Rb_UpdateNvMMirror (void)
 Description    :   The shutdown info stack will be updated here. After the update it is not possible to change
                    the shutdown target and cause. once this function call is over BswM will call NvM_WriteAll.
 Parameter in   :   None
 Parameter out  :   None
 return         :   void
 ************************************************************************************/

FUNC(void , ECUM_CODE) EcuM_Rb_UpdateNvMMirror (void )
{

        VAR(EcuM_Rb_dataShutdownInfo_t, AUTOMATIC) dataShutdownInfo_st;

        /* NvM stack should be updated only once for a shutdown/Reset cycle
         * If it is called more than one time, the shutdown info should not be updated
         */
       if ( EcuM_Prv_flgShutdownInfoDoNotUpdate_b == FALSE )
        {

           SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
            dataShutdownInfo_st.target.ShutdownTarget  = EcuM_Prv_dataSelectedShutdownTarget_u8.ShutdownTarget;
            dataShutdownInfo_st.target.mode            = EcuM_Prv_dataSelectedShutdownTarget_u8.mode;
            dataShutdownInfo_st.cause                  = EcuM_Prv_dataSelectedShutdownCause_u8;
            dataShutdownInfo_st.isValid = 123;
            #if(ECUM_ALARM_CLOCK_PRESENT == STD_ON)
             /* todo: get the current shutdown time information*/
            #else
             dataShutdownInfo_st.time = 0; /*shutdown time information cannot be determined*/
            #endif
            EcuM_Prv_flgShutdownInfoDoNotUpdate_b = TRUE; /* to disable the selection of shutdown target and cause*/
           SchM_Exit_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Exit Critical Section*/
#if (ECUM_CFG_NVM_BLOCK_CONFIGURED == TRUE)
        EcuM_Prv_ShutdownInfoPush( dataShutdownInfo_st );
        /*Setting RAM block status for shutdown info block of NvM */
        /*The reurn value of NvM_SetRamBlockStatus is not considered with the assumption that failed cases are taken care in NvM.
         * The sevice can be failed in cases like NvM not initialized or passed Id already in Queue or passed id is
         * out of range. In all these cases corresponding DET will be raised directly from NvM module.*/
        (void)NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_ECUM_CFG_NVM_BLOCK,TRUE);
#endif
        }

}

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

