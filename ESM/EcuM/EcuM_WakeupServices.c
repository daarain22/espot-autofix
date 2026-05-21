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
 * $Name______:EcuM_WakeupServices$
 * $Variant___:AR40.7.0.0$
 * $Revision__:0$
 * $History___:
 * 
 * AR40.7.0.0; 0     25.06.2015 KEL1COB
 *   Misra 2012 analysis & Rework
 * 
 * AR40.5.1.0; 0     15.10.2014 RRJ2COB
 *   CSCRM00636797:EcuM Auto Id Generation
 * 
 * AR40.5.0.0; 0     25.06.2014 KEL1COB
 *   CSCRM00636785 : EcuM_SetWakeupEvent filter for Expired sources added
 * 
 * AR40.4.1.0; 0     05.05.2014 JNA5COB
 *   CSCRM00620964:Split bsw implementation
 * 
 * AR40.4.0.0; 7     10.01.2014 KEL1COB
 *   Merged from AR40.4.0.0_CSCRM00594498
 * 
 * AR40.4.0.0; 6     07.01.2014 RMU9COB
 *   CSCRM00571430_EcuM Common Developement For Review.
 * 
 * AR40.4.0.0; 5     15.11.2013 RRJ2COB
 *   CSCRM00562300_ Forwarding of ECUM_CFG_NVM_BLOCK_Review Points Updated
 * 
 * AR40.4.0.0; 4     18.10.2013 JNA5COB
 *   CSCRM00568408:Review poits updated
 * 
 * AR40.4.0.0; 3     17.10.2013 JNA5COB
 *   CSCRM00568408:review points updated
 * 
 * AR40.4.0.0; 2     15.10.2013 JNA5COB
 *   CSCRM00568408: bug-fix EcuM_SetWakeupEvent and EcuM_ValidateWakeupEvent
 * 
 * $
 **********************************************************************************************************************
 </BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */

#include "EcuM.h"
#include "EcuM_Prv.h"
#include "BswM_EcuM.h"
#if (!defined(BSWM_AR_RELEASE_MAJOR_VERSION) || (BSWM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(BSWM_AR_RELEASE_MINOR_VERSION) || (BSWM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "ComM_EcuMBswM.h"
#if (!defined(COMM_AR_RELEASE_MAJOR_VERSION) || (COMM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(COMM_AR_RELEASE_MINOR_VERSION) || (COMM_AR_RELEASE_MINOR_VERSION != 0))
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
/*todo : This header has to be removed once Rte tool is ready with exclusive area generation*/
#include "EcuM_Cfg_SchM.h"

#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

/***********************************************************************************

  Function name :   void EcuM_SetWakeupEvent( EcuM_WakeupSourceType sources )
  Description   :   It sets the wakeup event.
  Parameter in  :   source
  Parameter out :   None
  Return value  :   None
  Remarks       :
 ************************************************************************************/
FUNC(void, ECUM_CODE) EcuM_SetWakeupEvent( EcuM_WakeupSourceType sources )
{
    /*Local variable declaration*/
    // Variable used to hold the splitted wkup events(which is not in pending or in validated wkup) from the passed sources
    uint32 EcuM_newWkupEvents_u32 = 0;
    // internal variable used to hold the wkup validation timeout
    uint16 EcuM_WkpSrcValidationTimeoutCtr_u16 = 0;
    // internal variable used to hold the wkup events with no validation timeout
    uint32 EcuM_dataValidatedWakeupEvents_u32 = 0;
    // internal variable used to hold the wkup events with validation timeout
    uint32 EcuM_dataPendingWakeupEvents_u32 = 0;
    uint8 ctrLoop_u8 = 0;

        /* DET raised for invalid wakeupsource*/
        if(EcuM_Prv_hasCheckWakeupSourceGetHandle_b(sources) == FALSE)
        {
           #if(ECUM_DEV_ERROR_DETECT == STD_ON)
             (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SET_WKEVENT_APIID, ECUM_E_UNKNOWN_WAKEUP_SOURCE);
           #endif
        }
        else
        {
            /* Splitting the received wkup source to filter out from the wkup events which already in pending or validated
		    or expired*/
            /* EcuM2712:If EcuM_SetWakeupEvent is called subsequently for the same wakeup source, the ECU Manager module
             * will not restart the wakeup validation timeout */
            /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
            SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
            EcuM_newWkupEvents_u32 = (sources & (~EcuM_Prv_dataPendingWakeupEvents_u32) & (~EcuM_Prv_dataValidatedWakeupEvents_u32)
                    & (~EcuM_Prv_dataExpiredWakeupEvents_u32));
            /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
            SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

            if (EcuM_newWkupEvents_u32 != ECUM_NO_WKUP_SRC)
            {
                // Splitting the received wkup source to filter out the wakeup sources which are not having validation timeout to validated wakeup
                EcuM_dataValidatedWakeupEvents_u32 = (EcuM_newWkupEvents_u32 & ECUM_WAKEUP_SOURCES_WITHOUT_VALIDATION);
                // Splitting the received wkup source to filter out the wakeup sources which having validation timeout to pending wakeup
                EcuM_dataPendingWakeupEvents_u32   = (EcuM_newWkupEvents_u32 & ECUM_WAKEUP_SOURCES_WITH_VALIDATION);

                /*When single timer used for all the wakeups then wakeup event having Validation timeout timer with the
                 *  greatest validation timeout value to be updated*/
                if (EcuM_dataPendingWakeupEvents_u32 != ECUM_NO_WKUP_SRC)
                {
                    for(ctrLoop_u8 = 0;ctrLoop_u8 < ECUM_NUM_OF_WKP_SOURCES;ctrLoop_u8++)
                    {

                        /* Update the Validation timeout timer with the greatest validation timeout value */
                        if (((EcuM_dataPendingWakeupEvents_u32 & EcuM_Cfg_idxWakeupSourcesPC_au32[ctrLoop_u8].WakeupSourceId) != ECUM_NO_WKUP_SRC) \
                                && (EcuM_Cfg_idxWakeupSourcesPC_au32[ctrLoop_u8].ValidationTimeout > EcuM_WkpSrcValidationTimeoutCtr_u16))
                        {


                            EcuM_WkpSrcValidationTimeoutCtr_u16 = EcuM_Cfg_idxWakeupSourcesPC_au32[ctrLoop_u8].ValidationTimeout;

                        }


                    }
                }
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
                /*Updating the Global variables*/
                EcuM_Prv_dataValidatedWakeupEvents_u32 |= EcuM_dataValidatedWakeupEvents_u32;
                EcuM_Prv_dataValWkpEventsInd_u32 |= EcuM_dataValidatedWakeupEvents_u32;
                EcuM_Prv_dataPendingWakeupEvents_u32 |=EcuM_dataPendingWakeupEvents_u32;
                EcuM_Prv_dataPndWkpEventsInd_u32 |=EcuM_dataPendingWakeupEvents_u32;
                if(EcuM_WkpSrcValidationTimeoutCtr_u16 > EcuM_Prv_WkpSrcValidationTimeoutCtr_u16)
                {
                    EcuM_Prv_WkpSrcValidationTimeoutCtr_u16 = EcuM_WkpSrcValidationTimeoutCtr_u16;
                }
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*leave Critical Sectiont*/

            }
        }


}

/***********************************************************************************

  Function name :   void EcuM_ValidateWakeupEvent( EcuM_WakeupSourceType sources )
  Description   :   After wakeup, the ECU State Manager will stop the process during the WAKEUP VALIDATION state/sequence
                    to wait for validation of the wakeup event.This API service is used to indicate to the ECU Manager module
                    that the wakeup events indicated in the sources parameter have been validated.
  Parameter in  :   source
  Parameter out :   None
  Return value  :   None
  Remarks       :
 ************************************************************************************/

FUNC( void, ECUM_CODE ) EcuM_ValidateWakeupEvent( EcuM_WakeupSourceType sources )
{
    /*Local variable declaration*/

    // Variable used to hold only the wkup sources with Comm channel reference from the passed sources
    uint32 EcuM_CommchlWkupEvents_u32 = 0;
    uint8 ctrLoop_u8 = 0;
    // Variable used to hold only the wkup sources with Comm channel reference from the passed sources
    VAR(EcuM_WakeupSourceType,AUTOMATIC)  dataPendingWakeupEvents_u32 = 0;

    /*DET raised for service called before EcuM Initialised */
    if ( EcuM_Prv_flgIsModuleInitialised_b == FALSE )
    {
#if (ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_VAL_WKEVENT_APIID, ECUM_E_UNINIT);
#endif
        return;
    }

    /* DET raised for invalid wakeupsource*/
    if(EcuM_Prv_hasCheckWakeupSourceGetHandle_b(sources) == FALSE)
    {
#if(ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_VAL_WKEVENT_APIID, ECUM_E_UNKNOWN_WAKEUP_SOURCE);
#endif
    }
    else
    {
        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
        dataPendingWakeupEvents_u32 = EcuM_Prv_dataPendingWakeupEvents_u32;
        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*Exit Critical Sectiont*/

         /*Check whether the source is in PENDING state or not. If not in PENDING , it should return from VALIDATION api*/
        if( (sources & dataPendingWakeupEvents_u32) == ECUM_NO_WKUP_SRC)
        {
            sources = ECUM_NO_WKUP_SRC;
        }
        else
        {
            sources &= dataPendingWakeupEvents_u32;

            /* splitting the wkup events which are having comm channel reference */
            for(ctrLoop_u8 = 0;ctrLoop_u8 < ECUM_NUM_OF_WKP_SOURCES;ctrLoop_u8++)
            {
                /* indicate to ComM module if Communication Channel is configured and  Validation is off */
                if (((sources & EcuM_Cfg_idxWakeupSourcesPC_au32[ctrLoop_u8].WakeupSourceId) != ECUM_NO_WKUP_SRC) \
                        && (EcuM_Cfg_idxWakeupSourcesPC_au32[ctrLoop_u8].IsComChannelPresent == TRUE))
                {

                    ComM_EcuM_WakeUpIndication (EcuM_Cfg_idxWakeupSourcesPC_au32[ctrLoop_u8].ComChannelReferance);
                    EcuM_CommchlWkupEvents_u32 |= EcuM_Cfg_idxWakeupSourcesPC_au32[ctrLoop_u8].WakeupSourceId;

                }
            }

            /*If the current phase is UP phase no other wakeup sources except wakeupsource with ComM channel referance should not be validated*/

            if (EcuM_Prv_dataPresentPhase_u8 == ECUM_PRV_PHASE_UP )
            {
                if(EcuM_CommchlWkupEvents_u32 == ECUM_NO_WKUP_SRC)
                {
                    sources = ECUM_NO_WKUP_SRC;
                }
                else
                {
                    sources = EcuM_CommchlWkupEvents_u32;
                }


            }
        }


        if (sources != ECUM_NO_WKUP_SRC)
        {
            /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
            SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
            /*Update the validated events*/
            EcuM_Prv_dataValidatedWakeupEvents_u32 |= sources;
            /*Update the Pending events with the sources passed removed*/
            EcuM_Prv_dataPendingWakeupEvents_u32 &= (~sources);
            EcuM_Prv_dataPndWkpEventsInd_u32 &= (~sources);
            /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
            SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*Exit Critical Sectiont*/
            /* indicate BswM module with the current state of a Wakeup source*/
            BswM_EcuM_CurrentWakeup(sources, ECUM_WKSTATUS_VALIDATED);
        }
    }

}


/***********************************************************************************

  Function name:    void EcuM_ClearWakeupEvent(EcuM_WakeupSourceType sources )
  Description   :   Clears wakeup events.It will clear the source bit from all the internal wakeup source state variables.
  Parameter in  :   source
  Parameter out :   None
  Return value  :   None
  Remarks       :
 ************************************************************************************/
FUNC( void, ECUM_CODE )EcuM_ClearWakeupEvent ( EcuM_WakeupSourceType sources )
{

    /*DET raised for service called before EcuM Initialised */
    if ( EcuM_Prv_flgIsModuleInitialised_b == FALSE )
    {
#if (ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_CLEAR_WKEVENT_APIID, ECUM_E_UNINIT);
#endif
    }

    else
    {

       /* DET raised for invalid wakeupsource*/
        if(EcuM_Prv_hasCheckWakeupSourceGetHandle_b(sources) == FALSE)
        {
#if(ECUM_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_CLEAR_WKEVENT_APIID, ECUM_E_UNKNOWN_WAKEUP_SOURCE);
#endif
        }

        else
        {
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
                /* while doing Xor operation 0 XOR 0 will be 1 and that will lead to wrong updation of internal wakeup variables.
       instead of clearing the bitmask it will give a false value hence the following checks are used */

                if ((sources &(EcuM_Prv_dataPendingWakeupEvents_u32 | EcuM_Prv_dataValidatedWakeupEvents_u32 |
                        EcuM_Prv_dataExpiredWakeupEvents_u32 )) == ECUM_NO_WKUP_SRC)
                {
                    /* EcuM Golbal flags will not be updated and return without doing anything */
                }

                else
                {
                    /*This is an indication variable and it is used to send BswM and ComM wakeup inductions in EcuM main function for the wakeup sources
          which are set to cleared in EcuM_ClearWakeupEvent for the current main function cycle*/
                    EcuM_Prv_dataClrWkpEventsInd_u32 |= (sources &(EcuM_Prv_dataPendingWakeupEvents_u32 | EcuM_Prv_dataValidatedWakeupEvents_u32 |
                            EcuM_Prv_dataExpiredWakeupEvents_u32 ));

                    /*Check whether the wakeup source state is pending. if so clear the bitmask from Pending wakeup sources*/
                    if  ((EcuM_Prv_dataPendingWakeupEvents_u32 & sources)!= ECUM_NO_WKUP_SRC )
                    {
                        EcuM_Prv_dataPendingWakeupEvents_u32  ^= (EcuM_Prv_dataPendingWakeupEvents_u32 & sources);

                        /*Updated the pending wakeup status indication variable for BswM wakeup indication in mainfunction */
                        EcuM_Prv_dataPndWkpEventsInd_u32 ^= (EcuM_Prv_dataPndWkpEventsInd_u32 & sources);
                    }

                    /*Check whether the wakeup source state is Validated. if so clear the bitmask from Pending wakeup sources*/
                    if ((EcuM_Prv_dataValidatedWakeupEvents_u32 & sources)!= ECUM_NO_WKUP_SRC)
                    {
                        EcuM_Prv_dataValidatedWakeupEvents_u32^=(EcuM_Prv_dataValidatedWakeupEvents_u32 & sources);

                        /*Updated the Validated wakeup status indication variable for BswM wakeup indication in mainfunction */
                        EcuM_Prv_dataValWkpEventsInd_u32 ^= (EcuM_Prv_dataValWkpEventsInd_u32 & sources);
                    }

                    /*Check whether the wakeup source state is Expired. if so clear the bitmask from Expired wakeup sources*/
                    if ((EcuM_Prv_dataExpiredWakeupEvents_u32 & sources)!= ECUM_NO_WKUP_SRC)
                    {
                        EcuM_Prv_dataExpiredWakeupEvents_u32 ^=(EcuM_Prv_dataExpiredWakeupEvents_u32 & sources);

                        /*Updated the Expired wakeup status indication variable*/
                        EcuM_Prv_dataExpWkpEventsInd_u32 ^=(EcuM_Prv_dataExpWkpEventsInd_u32 & sources);
                    }
                }

                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Exit_EcuM(ECUM_SCHM_EXCLSV_AREA); /*Exit Critical Sectiont*/

        }
    }
}
/***********************************************************************************

  Function name :   EcuM_WakeupSourceType EcuM_GetPendingWakeupEvents( void )
  Description   :   EcuM_GetPendingWakeupEvents will return wakeup events which have been set to pending but not yet validated
                    as bits set in a EcuM_WakeupSourceType bitmask.
  Parameter in  :   None
  Parameter out :   None
  Return value  :   EcuM_WakeupSourceType
  Remarks       :
 ************************************************************************************/

FUNC( EcuM_WakeupSourceType, ECUM_CODE ) EcuM_GetPendingWakeupEvents( void )
{

    /*DET raised for service called before EcuM Initialised */
    if ( EcuM_Prv_flgIsModuleInitialised_b == FALSE )
    {
      #if (ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_PEND_APIID, ECUM_E_UNINIT);
      #endif
      return ECUM_NO_WKUP_SRC;
    }

    return EcuM_Prv_dataPendingWakeupEvents_u32;

}

/***********************************************************************************

  Function name :   EcuM_WakeupSourceType EcuM_GetValidatedWakeupEvents( void  )
  Description   :   EcuM_GetValidatedWakeupEvents will return wakeup events which have been set to validated in the internal validated
                    events variable as bits set in a EcuM_WakeupSourceType bitmask.
  Parameter in  :   None
  Parameter out :   None
  Return value  :   EcuM_WakeupSourceType
  Remarks       :
 ************************************************************************************/

FUNC( EcuM_WakeupSourceType, ECUM_CODE ) EcuM_GetValidatedWakeupEvents( void )
{

    /*DET raised for service called before EcuM Initialised */
    if ( EcuM_Prv_flgIsModuleInitialised_b == FALSE )
    {
      #if (ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_VALIDATE_APIID, ECUM_E_UNINIT);
      #endif
      return ECUM_NO_WKUP_SRC;
    }

    return EcuM_Prv_dataValidatedWakeupEvents_u32;

}

/***********************************************************************************

  Function name :   EcuM_WakeupSourceType EcuM_GetExpiredWakeupEvents( void  )
  Description   :   Returns all events for which validation has failed. Events which do not need validation must never be reported by this function.
  Parameter in  :   None
  Parameter out :   None
  Return value  :   EcuM_WakeupSourceType
  Remarks       :
 ************************************************************************************/

FUNC( EcuM_WakeupSourceType, ECUM_CODE ) EcuM_GetExpiredWakeupEvents( void )
{


    /*DET raised for service called before EcuM Initialised */
    if ( EcuM_Prv_flgIsModuleInitialised_b == FALSE )
    {
      #if (ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_EXPIRED_APIID, ECUM_E_UNINIT);
      #endif
      return ECUM_NO_WKUP_SRC;
    }

    return EcuM_Prv_dataExpiredWakeupEvents_u32;

}

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

