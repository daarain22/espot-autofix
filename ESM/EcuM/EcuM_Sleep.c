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
 * $Name______:EcuM_Sleep$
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
 * AR40.4.1.0; 0     05.05.2014 JNA5COB
 *   CSCRM00620964:Split bsw implementation
 * 
 * AR40.4.0.0; 5     10.01.2014 KEL1COB
 *   Bsw SplitUp - merging from AR40.4.0.0_CSCRM00594498
 * 
 * AR40.4.0.0; 4     02.01.2014 RRJ2COB
 *   CSCRM00536533:SLEEP PHASE_TEST FINDINGS FIXED
 * 
 * AR40.4.0.0; 3     30.12.2013 RRJ2COB
 *    CSCRM00536533:Sleep phase_Review Findings From Kelna_Corrected
 * 
 * AR40.4.0.0; 2     20.12.2013 RRJ2COB
 *   CSCRM00536533:Sleep phase_Review Points Updated
 * 
 * AR40.4.0.0; 1     02.12.2013 RRJ2COB
 *   CSCRM00536533:Sleep phase_For Review
 * 
 * AR40.4.0.0; 0     07.08.2013 JNA5COB
 *   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */


#include "EcuM.h"
#include "EcuM_Prv.h"
#if ECUM_SLEEP_SUPPORT_ENABLE
#include "BswM_EcuM.h"
#if (!defined(BSWM_AR_RELEASE_MAJOR_VERSION) || (BSWM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(BSWM_AR_RELEASE_MINOR_VERSION) || (BSWM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#include "SchM_EcuM.h"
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


/*******************************************************************************************************************
  Function name :   EcuM_GoPoll
  Description   :   Instructs the ECU State Manager module to go into a polling sleep mode depending on the selected
                    shutdown target.
  Parameter in  :   None
  Parameter out :   None
  Return value  :   Std_ReturnType.
  Remarks       :   This call is NOT Synchronous call. It is implemented as asysnchronous call.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE) EcuM_GoPoll(void)
{
    /*Local variable declaration*/
    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    VAR(uint16, AUTOMATIC) cntrLoopOsCore_u16=0;
	#endif

	VAR(boolean, AUTOMATIC) FlagGoPollCalledAgain_b = FALSE;
	VAR(boolean, AUTOMATIC) return_value = E_NOT_OK;

	/*Internal Variable to hold the sleep mode and intiliaze with invalid value of 0xFF */
	VAR(uint8, AUTOMATIC) ecum_sleepmode =0xFF;

	/*Internal Variable to hold the shutdown target and intiliaze with invalid value*/
	VAR(EcuM_StateType, AUTOMATIC) shutdownTarget = ECUM_STATE_RESET;

    /*DET raised for service called before EcuM Initialised */
    if (FALSE != EcuM_Prv_flgIsModuleInitialised_b)
    {
		/*Check for completion of wakeup restart, incase ECU is restart phase*/
		if(FALSE == EcuM_Prv_flgwakeupRestart_b)
		{
				SchM_Enter_EcuM(ECUM_SCHM_EXCLSV_AREA); /*Enter Critical Section*/
				/*Check for the EcuM_GoPoll or EcuM_GoHalt has not been called*/
				if(ECUM_PRV_NO_SLEEP_E == EcuM_Prv_SleepReqType)
				{
					/*Get the selected shutdown target and mode*/
					shutdownTarget = EcuM_Prv_dataSelectedShutdownTarget_u8.ShutdownTarget;
					ecum_sleepmode = EcuM_Prv_dataSelectedShutdownTarget_u8.mode;

						if ((ECUM_STATE_SLEEP == shutdownTarget ) &&(ecum_sleepmode <  ECUM_CFG_NUM_SLEEP_MODES)
								&&(FALSE == EcuM_Cfg_idxSleepModes_au32[ecum_sleepmode].IsCPUSuspend)
								  &&(ECUM_NO_WKUP_SRC != EcuM_Cfg_idxSleepModes_au32[ecum_sleepmode].WakeupSourceMask ))
						{
							EcuM_Prv_SleepReqType = ECUM_PRV_GOPOLL_E;
							EcuM_Prv_WakeupRestartReason = ECUM_PRV_NORMAL_E;
							/*Disable the possiblity of updating the shutdown target*/
							EcuM_Prv_flgShutdownTargetDoNotUpdate_b = TRUE;
							return_value = E_OK;
						}
				}//if(ECUM_PRV_NO_SLEEP_E == EcuM_Prv_SleepReqType)
				else
				{
					/*Check for the repeated Call of EcuM_GoPoll*/
					if(ECUM_PRV_GOPOLL_E == EcuM_Prv_SleepReqType)
					{
					    FlagGoPollCalledAgain_b= TRUE;
						return_value= E_OK;

					}//if(ECUM_PRV_GOPOLL_E == EcuM_Prv_SleepReqType)
					else
					{
						/*EcuM_GoHalt has been called already, Hence Go_Poll cann't be processed*/
						return_value= E_NOT_OK;
					}
				}
				SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Section*/
		}//if(FALSE == EcuM_Prv_flgwakeupRestart_b)
		else
		{
			return_value= E_NOT_OK;

		}
    }//if (FALSE != EcuM_Prv_flgIsModuleInitialised_b)
	else
	{
        #if (ECUM_DEV_ERROR_DETECT == STD_ON)
          (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GOPOLL_APIID, ECUM_E_UNINIT);
        #endif//ECUM_DEV_ERROR_DETECT
        return_value = E_NOT_OK;

	}
	if((FALSE == FlagGoPollCalledAgain_b) && (E_OK == return_value ))
	{

		  #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
			for(cntrLoopOsCore_u16 = 0;cntrLoopOsCore_u16 < ECUM_CFG_NUM_OS_CORES ; cntrLoopOsCore_u16++)
			{
				EcuM_Prv_flgSleepReady_ab[cntrLoopOsCore_u16] = FALSE;
			}
		  #endif
			/*In case of NvM not configured, the shutdown target should not be changed once GoPoll initiated.
			 * flag will be cleared at the completion of wakeup restart sequence for all cores.*/
			#if (ECUM_CFG_NVM_BLOCK_CONFIGURED == FALSE)
			  EcuM_Prv_flgShutdownInfoDoNotUpdate_b = TRUE;
			#endif

			SchM_Enter_EcuM(ECUM_SCHM_EXCLSV_AREA); /*Enter Critical Section*/

			/*update the Sleep Mode*/
			EcuM_Prv_SleepMode_u8 = ecum_sleepmode;

			SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Section*/

	}

	return return_value;

}
/*********************************************************************************************************************
  Function name :   EcuM_GoHalt
  Description   :   Instructs the ECU State Manager module to go into a sleep mode where the micro controller is halted,
                    depending on the selected shutdown target.
  Parameter in  :   None
  Parameter out :   None
  Return value  :   Std_ReturnType.
  Remarks       :   This call is NOT Synchronous call. It is implemented as asysnchronous call.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE) EcuM_GoHalt(void)
{

    /*Local variable declaration*/
    #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
    VAR(uint16, AUTOMATIC) cntrLoopOsCore_u16=0;
    #endif

    VAR(boolean, AUTOMATIC) FlagGoHaltCalledAgain_b = FALSE;
    VAR(boolean, AUTOMATIC) return_value = E_NOT_OK;

    /*Internal Variable to hold the sleep mode and intiliaze with invalid value of 0xFF */
    VAR(uint8, AUTOMATIC) ecum_sleepmode =0xFF;

    /*Internal Variable to hold the shutdown target and intiliaze with invalid value*/
    VAR(EcuM_StateType, AUTOMATIC) shutdownTarget = ECUM_STATE_RESET;

    /*DET raised for service called before EcuM Initialised */
    if (FALSE != EcuM_Prv_flgIsModuleInitialised_b)
    {
        /*Check for completion of wakeup restart, incase ECU is restart phase*/
        if(FALSE == EcuM_Prv_flgwakeupRestart_b)
        {
                SchM_Enter_EcuM(ECUM_SCHM_EXCLSV_AREA); /*Enter Critical Section*/
                /*Check for the EcuM_GoPoll or EcuM_GoHalt has not been called*/
                if(ECUM_PRV_NO_SLEEP_E == EcuM_Prv_SleepReqType)
                {
                    /*Get the selected shutdown target and mode*/
                    shutdownTarget = EcuM_Prv_dataSelectedShutdownTarget_u8.ShutdownTarget;
                    ecum_sleepmode = EcuM_Prv_dataSelectedShutdownTarget_u8.mode;

                        if ((ECUM_STATE_SLEEP == shutdownTarget ) &&(ecum_sleepmode <  ECUM_CFG_NUM_SLEEP_MODES)
                                && (TRUE == EcuM_Cfg_idxSleepModes_au32[ecum_sleepmode].IsCPUSuspend) &&
                                    (ECUM_NO_WKUP_SRC != EcuM_Cfg_idxSleepModes_au32[ecum_sleepmode].WakeupSourceMask ))
                        {
                            EcuM_Prv_SleepReqType = ECUM_PRV_GOHALT_E;
                            EcuM_Prv_WakeupRestartReason = ECUM_PRV_NORMAL_E;
                            /*Disable the possiblity of updating the shutdown target*/
                            EcuM_Prv_flgShutdownTargetDoNotUpdate_b = TRUE;
                            return_value= E_OK;
                        }
                }//if(ECUM_PRV_NO_SLEEP_E == EcuM_Prv_SleepReqType)
                else
                {
                    /*Check for the repeated Call of EcuM_GoHalt*/
                    if(ECUM_PRV_GOHALT_E == EcuM_Prv_SleepReqType)
                    {

                        FlagGoHaltCalledAgain_b= TRUE;
                        return_value= E_OK;

                    }//if(ECUM_PRV_GOPOLL_E == EcuM_Prv_SleepReqType)
                    else
                    {
                        /*EcuM_GoPoll has been called already, Hence EucM_GoHalt cann't be processed*/
                        return_value = E_NOT_OK;
                    }
                }
                SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Section*/
        }//if(FALSE == EcuM_Prv_flgwakeupRestart_b)
        else
        {
            return_value = E_NOT_OK;

        }

    }//if (TRUE == EcuM_Prv_flgIsModuleInitialised_b)
    else
    {
        #if (ECUM_DEV_ERROR_DETECT == STD_ON)
          (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GOHALT_APIID, ECUM_E_UNINIT);
        #endif//ECUM_DEV_ERROR_DETECT
        return_value = E_NOT_OK;

    }
    if((FALSE == FlagGoHaltCalledAgain_b) && (E_OK == return_value  ))
    {

          #if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
            for(cntrLoopOsCore_u16 = 0;cntrLoopOsCore_u16 < ECUM_CFG_NUM_OS_CORES ; cntrLoopOsCore_u16++)
            {
                EcuM_Prv_flgSleepReady_ab[cntrLoopOsCore_u16] = FALSE;
            }
          #endif

            /*In case of NvM not configured, the shutdown target should not be changed once GoPoll initiated.
             * flag will be cleared at the completion of wakeup restart sequence for all cores.*/
            #if (ECUM_CFG_NVM_BLOCK_CONFIGURED == FALSE)
              EcuM_Prv_flgShutdownInfoDoNotUpdate_b = TRUE;
            #endif

          SchM_Enter_EcuM(ECUM_SCHM_EXCLSV_AREA); /*Enter Critical Section*/

          /*update the Sleep Mode*/
          EcuM_Prv_SleepMode_u8 = ecum_sleepmode;

          SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Section*/

    }

    return return_value;
}

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

#endif//ECUM_SLEEP_SUPPORT_ENABLE
