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
* $Name______:EcuM_ShutdownServices$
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
* 
* AR40.6.1.0; 0     02.04.2015 JNA5COB
*   CSCRM00773746: EcuM Default shutdown cause
* 
* AR40.5.1.0; 0     15.10.2014 RRJ2COB
*   CSCRM00636797:EcuM Auto Id Generation
* 
* AR40.5.0.0; 0     25.06.2014 KEL1COB
*   CSCRM00636785 : compiler error solved
* 
* AR40.4.1.0; 1     05.05.2014 JNA5COB
*   CSCRM00620964:Split bsw implementation
* 
* AR40.4.1.0; 0     20.03.2014 RRJ2COB
*    CSCRM00625754 : EcuM to NvM Forward Bugfix
* 
* AR40.4.0.0; 10     10.01.2014 KEL1COB
*   Bsw SplitUp - merging from AR40.4.0.0_CSCRM00594498
* 
* AR40.4.0.0; 9     07.01.2014 RMU9COB
*   CSCRM00571430_EcuM Common Developement For Review.
* 
* AR40.4.0.0; 8     02.01.2014 RRJ2COB
*   CSCRM00536533:SLEEP PHASE_TEST FINDINGS FIXED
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
#endif/*ECUM_DEV_ERROR_DETECT*/

#include "Os.h"
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || (OS_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || (OS_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#include "SchM_EcuM.h"
/*todo : This header has to be removed once Rte tool is ready with exclusive area generation*/
#include "EcuM_Cfg_SchM.h"


/*************************************************************************************************
 Variables
*************************************************************************************************
*/
#if (ECUM_CFG_NVM_BLOCK_CONFIGURED == TRUE)
#define ECUM_START_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
/* Stack of shutdown info. This is stored in NvM */
VAR( EcuM_Rb_dataShutdownInfo_t, ECUM_VAR ) EcuM_Rb_dataShutdownInfo_ast[ECUM_CFG_SHUTDOWN_STACK_SIZE];

#define ECUM_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
#endif




#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

/***********************************************************************************

  Function name :   Std_ReturnType EcuM_SelectShutdownCause( EcuM_ShutdownCauseType cause )
  Description   :   Elects the cause for a shutdown and it is a part of the ECU Manager Module port interface.
  Parameter in  :   Cause
  Parameter out :   None
  Return value  :   Std_ReturnType
  Remarks       :
 ************************************************************************************/

FUNC( Std_ReturnType, EcuM_CODE ) EcuM_SelectShutdownCause( EcuM_ShutdownCauseType cause )
{

    /*local variable declaration*/
    Std_ReturnType returnvalue_u8 = E_NOT_OK;

    /*If the service is called before Init then return E_NOT_OK. This is because during Init ECUM_CAUSE_ECU_STATE is
     assigned */
    if ( TRUE == EcuM_Prv_flgIsModuleInitialised_b  )
    {

        /* checking if the parameter passed is a valid shutdown cause*/
        if(cause >= ECUM_CFG_NUM_SHUTDOWN_CAUSE)
        {
#if(ECUM_DEV_ERROR_DETECT == STD_ON)
            /*Report error to DET if the passed shutdown cause is invalid*/
            (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SELECT_SHUT_CAUSE_APIID , ECUM_E_INVALID_PAR);
#endif //ECUM_DEV_ERROR_DETECT
        }

        else
        {
            /* update the shutdown cause */
            /*The service shall not update the shutdown cause once Shutdown info is updated to the stack,
             * This is because if any change in shutdown cause allowed after stack update, then the shutdown info
             * which is read from stack and actual may vary*/
            if    (FALSE == EcuM_Prv_flgShutdownInfoDoNotUpdate_b )
            {
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/

                EcuM_Prv_dataSelectedShutdownCause_u8 = cause;

                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Exit_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Exit Critical Section*/

                returnvalue_u8 = E_OK;
            }
            else
            {
#if(ECUM_DEV_ERROR_DETECT == STD_ON)
                /*Report error to DET if select shutdown cause is called after the shutdown stack update*/
                (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SELECT_SHUT_CAUSE_APIID , ECUM_E_SHUTDOWN_STACK_UPDATED);
#endif //ECUM_DEV_ERROR_DETECT
            }

        }

    }
    else
    {
#if(ECUM_DEV_ERROR_DETECT == STD_ON)
        /*Report error to DET if select shutdown cause is called before EcuM Module is initialized*/
        (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SELECT_SHUT_CAUSE_APIID, ECUM_E_UNINIT );
#endif //ECUM_DEV_ERROR_DETECT

    }

    return returnvalue_u8;

}

/***********************************************************************************

  Function name :   Std_ReturnType EcuM_GetShutdownCause( EcuM_ShutdownCauseType shutdowncause )
  Description   :   Returns the selected shutdown cause as set by EcuM_SelectShutdownCause
                    and it is a part of the ECU Manager Module port interface.
  Parameter in  :   ShutdownCause
  Parameter out :   None
  Return value  :   Std_ReturnType
  Remarks       :
 ************************************************************************************/

FUNC( Std_ReturnType, EcuM_CODE ) EcuM_GetShutdownCause( EcuM_ShutdownCauseType * shutdownCause )
{
    /*
            If the service is called before Init then return E_NOT_OK.
            This is because After Os start only the SchM_Enter_EcuM and
            SchM_Exit_EcuM will be available.As the Os start will be only after EcuM_Init
            the check for EcuM_Prv_flgIsModuleInitialised_b is mandatory.
     */
    if (FALSE == EcuM_Prv_flgIsModuleInitialised_b)
    {
      #if(ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_SHUT_CAUSE_APIID, ECUM_E_UNINIT );
      #endif //ECUM_DEV_ERROR_DETECT
      return E_NOT_OK;
    }

    /* Parameter Checking */
    if(shutdownCause == NULL_PTR)
    {
      #if(ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_SHUT_CAUSE_APIID, ECUM_E_NULL_POINTER );
      #endif //ECUM_DEV_ERROR_DETECT
      return E_NOT_OK;
    }

    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
    *shutdownCause = EcuM_Prv_dataSelectedShutdownCause_u8;
    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Exit_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Exit Critical Section*/

    return E_OK;

}

/***********************************************************************************

  Function name :   Std_ReturnType EcuM_GetMostRecentShutdown( EcuM_StateType target, mode, EcuM_ShutdownCauseType cause, time )
  Description   :   Returns information about the most recent shutdown operation
                    and it is a part of the ECU Manager Module port interface.
  Parameter in  :   Target, Mode, Cause, s_time_u32
  Parameter out :   None
  Return value  :   Std_ReturnType
  Remarks       :
 ************************************************************************************/

FUNC( Std_ReturnType, EcuM_CODE) EcuM_GetMostRecentShutdown(
    EcuM_StateType * target,
    uint8 * mode,
    EcuM_ShutdownCauseType * cause,
    uint32 * s_time_u32
)
{
    /* If StackSize configured to ZERO, shutdown info wont be updated in NVM and by default it will return E_NOT_OK*/
#if (ECUM_CFG_NVM_BLOCK_CONFIGURED == TRUE)

    /* local variables declaration */
    VAR( EcuM_Rb_dataShutdownInfo_t, AUTOMATIC) dataShutdownInfo_st;
    /*Flag variable used to get the status of EcuM_Prv_dataSelectedShutdownCause_u8 update */
    VAR(boolean, AUTOMATIC) flgUpdateStatus_b = FALSE;

    /*
        If the service is called before Init then return E_NOT_OK.
        This is because during NvM read operation cannot be done before Init.
     */
    if (FALSE == EcuM_Prv_flgIsModuleInitialised_b)
    {
      #if(ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_MOST_REC_SHUT_APIID, ECUM_E_UNINIT );
      #endif //ECUM_DEV_ERROR_DETECT
      return E_NOT_OK;
    }

    /* check if NvM block is read or not */
    if (FALSE == EcuM_Prv_isNvMReadAllFinished_b )
    {
        return E_NOT_OK;
    }

    /* Parameter Checking */
    if( (target == NULL_PTR) && (mode == NULL_PTR) && (cause == NULL_PTR) && (s_time_u32 == NULL_PTR) )
    {
      #if(ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_MOST_REC_SHUT_APIID, ECUM_E_NULL_POINTER );
      #endif //ECUM_DEV_ERROR_DETECT
      return E_NOT_OK; // return if all tha parameters are NULL
    }
    else if( (target == NULL_PTR) || (mode == NULL_PTR) || (cause == NULL_PTR) || (s_time_u32 == NULL_PTR) )
    {
      #if(ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_MOST_REC_SHUT_APIID, ECUM_E_NULL_POINTER );
      #endif //ECUM_DEV_ERROR_DETECT

        // do not return if at least one of the parameters is valid
    }
    else
    {
        /* parameters are proper. no action. */
    }


    /*Once the shutdown stack got updated, the Shutdown info stack index [0] will be updated with
     * the shutdown info for the next immediate shutdown and all the previous shutdown infos will be
     * pushed one step down. So Calling EcuM_GetNextRecentShutdown after shutdown stack update will not be
     * the correct values.*/
    if(FALSE != EcuM_Prv_flgShutdownInfoDoNotUpdate_b)
    {
      #if(ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_MOST_REC_SHUT_APIID, ECUM_E_SHUTDOWN_STACK_UPDATED );
      #endif //ECUM_DEV_ERROR_DETECT
      return E_NOT_OK;
    }

    /* make local copy of global variables */
    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
    if (EcuM_Rb_dataShutdownInfo_ast[0].isValid == 123)
    {
        dataShutdownInfo_st = EcuM_Rb_dataShutdownInfo_ast[0];

        /* Initialize the Shutdown Info stack */
        EcuM_Prv_idxShutdownInfoIndex_u8 = 1; /* point to element 1 for EcuM_GetNextRecentShutdown */

        flgUpdateStatus_b = TRUE;
    }
    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Exit_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Exit Critical Section*/


    if (FALSE != flgUpdateStatus_b)
    {
        /* return the shutdown info */
        if(target != NULL_PTR)
        /*MISRA RULE 9.1 VIOLATION: The variable will never be unset at this point as we are checking
         * a flag variable for the data availablity*/
        {*target = dataShutdownInfo_st.target.ShutdownTarget;}

        if(mode != NULL_PTR)
         /*MISRA RULE 9.1 VIOLATION: The variable will never be unset at this point as we are checking
         * a flag variable for the data availablity*/
        {*mode = dataShutdownInfo_st.target.mode;}

        if(cause != NULL_PTR)
       /*MISRA RULE 9.1 VIOLATION: The variable will never be unset at this point as we are checking
         * a flag variable for the data availablity*/
        {*cause = dataShutdownInfo_st.cause;}

        if(s_time_u32 != NULL_PTR)
        /*MISRA RULE 9.1 VIOLATION: The variable will never be unset at this point as we are checking
         * a flag variable for the data availablity*/
        {*s_time_u32 = dataShutdownInfo_st.time;}

        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }

#else //ECUM_CFG_NVM_BLOCK_CONFIGURED == FALSE

    return E_NOT_OK; //If NvM is not enabled E_NOT_OK will be returned as last shutdown info cant be retrieved

#endif
}

/***********************************************************************************

  Function name :   Std_ReturnType EcuM_GetNextRecentShutdown( EcuM_StateType target, mode, EcuM_ShutdownCauseType cause, time )
  Description   :   Returns information about the next recent shutdown operation.
                    All stored shutdown information can be read by first calling EcuM_GetMostRecentShutdown and
                    then looping over EcuM_GetNextRecentShutdown until an error is returned.
  Parameter in  :   Target, Mode, Cause, s_time_u32
  Parameter out :   None
  Return value  :   Std_ReturnType
  Remarks       :
 ************************************************************************************/

FUNC( Std_ReturnType, EcuM_CODE ) EcuM_GetNextRecentShutdown(
    EcuM_StateType * target,
    uint8 * mode,
    EcuM_ShutdownCauseType * cause,
    uint32 * s_time_u32
)
{
    /* If StackSize configured to ZERO, shutdown info wont be updated in NVM and by default it will return E_NOT_OK*/
#if (ECUM_CFG_NVM_BLOCK_CONFIGURED == TRUE)

    /* local variables declaration */
    VAR( EcuM_Rb_dataShutdownInfo_t, AUTOMATIC) dataShutdownInfo_st;
    boolean flgUpdateStatus_b=FALSE;

    /*
                If the service is called before Init then return E_NOT_OK.
                This is because during NvM read operation cannot be done before Init.
     */
        if (FALSE == EcuM_Prv_flgIsModuleInitialised_b)
        {
           #if(ECUM_DEV_ERROR_DETECT == STD_ON)
             (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_NEXT_REC_SHUT_APIID, ECUM_E_UNINIT );
           #endif //ECUM_DEV_ERROR_DETECT

           return E_NOT_OK;
        }

        /* check if NvM block is read or not */
        if (FALSE ==EcuM_Prv_isNvMReadAllFinished_b)
        {
            return E_NOT_OK;
        }
        /*Once the shutdown stack got updated, the Shutdown info stack index [0] will be updated with
         * the shutdown info for the next immediate shutdown and all the previous shutdown infos will be
         * pushed one step down. So Calling EcuM_GetNextRecentShutdown after shutdown stack update will not be
         * the correct values.*/
        if(FALSE != EcuM_Prv_flgShutdownInfoDoNotUpdate_b)
        {
            #if(ECUM_DEV_ERROR_DETECT == STD_ON)
              (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_NEXT_REC_SHUT_APIID, ECUM_E_SHUTDOWN_STACK_UPDATED );
            #endif//ECUM_DEV_ERROR_DETECT

            return E_NOT_OK;
        }


        /* Parameter Checking */
        if( (target == NULL_PTR) && (mode  == NULL_PTR) && (cause == NULL_PTR) && (s_time_u32 == NULL_PTR) )
        {
            #if(ECUM_DEV_ERROR_DETECT == STD_ON)
              (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_NEXT_REC_SHUT_APIID, ECUM_E_NULL_POINTER );
            #endif //ECUM_DEV_ERROR_DETECT

            return E_NOT_OK; // return if all tha parameters are NULL
        }
        else if( (target == NULL_PTR) || (mode  == NULL_PTR) || (cause == NULL_PTR) || (s_time_u32 == NULL_PTR) )
        {
            #if(ECUM_DEV_ERROR_DETECT == STD_ON)
              (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_NEXT_REC_SHUT_APIID, ECUM_E_NULL_POINTER );
            #endif //ECUM_DEV_ERROR_DETECT

            // do not return if at least one of the parameters is valid
        }
        else
        {
            /* parameters are proper. no action. */
        }

        /* make local copies of global variables */
        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
        if ((EcuM_Prv_idxShutdownInfoIndex_u8 < ECUM_CFG_SHUTDOWN_STACK_SIZE) &&
                 (EcuM_Prv_idxShutdownInfoIndex_u8 != 0)  &&
                 (EcuM_Rb_dataShutdownInfo_ast[EcuM_Prv_idxShutdownInfoIndex_u8].isValid == 123))
        {
            dataShutdownInfo_st = EcuM_Rb_dataShutdownInfo_ast[EcuM_Prv_idxShutdownInfoIndex_u8];

            EcuM_Prv_idxShutdownInfoIndex_u8 ++;

            flgUpdateStatus_b = TRUE;
        }

        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Exit_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Exit Critical Section*/


        if (FALSE != flgUpdateStatus_b)
        {
            /* return the shutdown info */
                    if(target != NULL_PTR)
                    /*MISRA RULE 9.1 VIOLATION: The variable will never be unset at this point as we are checking
                     * a flag variable for the data availablity*/
                    {*target = dataShutdownInfo_st.target.ShutdownTarget;}

                    if(mode != NULL_PTR)
                    /*MISRA RULE 9.1 VIOLATION: The variable will never be unset at this point as we are checking
                     * a flag variable for the data availablity*/
                    {*mode = dataShutdownInfo_st.target.mode;}

                    if(cause != NULL_PTR)
                    /*MISRA RULE 9.1 VIOLATION: The variable will never be unset at this point as we are checking
                     * a flag variable for the data availablity*/
                    {*cause = dataShutdownInfo_st.cause;}

                    if(s_time_u32 != NULL_PTR)
                   /*MISRA RULE 9.1 VIOLATION: The variable will never be unset at this point as we are checking
                     * a flag variable for the data availablity*/
                    {*s_time_u32 = dataShutdownInfo_st.time;}

                    return E_OK;
        }
        else
        {
            return E_NOT_OK;
        }
#else //ECUM_CFG_NVM_BLOCK_CONFIGURED == FALSE

    return E_NOT_OK; //If NvM is not enabled E_NOT_OK will be returned as last shutdown info cant be retrieved

#endif
}

/***********************************************************************************

  Function name :   Std_ReturnType EcuM_SelectShutdownTarget( EcuM_StateType target, mode )
  Description   :   Selects the shutdown target and it is part of the ECU Manager Module port interface.
  Parameter in  :   Target, Mode
  Parameter out :   None
  Return value  :   Std_ReturnType
  Remarks       :
 ************************************************************************************/

FUNC(Std_ReturnType, EcuM_CODE) EcuM_SelectShutdownTarget(EcuM_StateType target, uint8 mode )
{
    /*local variable declaration*/
    Std_ReturnType returnvalue_u8 = E_NOT_OK;

    /* If the service is called before Init then return E_NOT_OK. This is because during Startup operation, the
     * shutdown target will be updated with default shutdown target, if the service called before Init then the
     * selected shutdown target will be over written with the default shutdown target.
     */
    if (TRUE == EcuM_Prv_flgIsModuleInitialised_b)
    {
        /* Check if Shutdown target could be updated or not*/
        if(FALSE == EcuM_Prv_flgShutdownTargetDoNotUpdate_b)
        {
#if ECUM_SLEEP_SUPPORT_ENABLE
        /*check if the requested target is sleep with correct sleep mode*/
        if ((target == ECUM_STATE_SLEEP) && (mode < ECUM_CFG_NUM_SLEEP_MODES))
        {
            returnvalue_u8   =   E_OK;
        } else
        {
#endif/*ECUM_SLEEP_SUPPORT_ENABLE */
                /*check if the requested target is Off/Reset with correct reset mode*/
                if( ((target == ECUM_STATE_RESET) && ( mode < ECUM_CFG_NUM_RESET_MODES)) ||
                        (target == ECUM_STATE_OFF))
                {

                    returnvalue_u8   =   E_OK;
                }

                else
                {
                #if(ECUM_DEV_ERROR_DETECT == STD_ON)
                    /*Report to DET if the requested target/mode does not match with the configured targets/modes*/
                    (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SELECT_SHUT_TAR_APIID , ECUM_E_STATE_PAR_OUT_OF_RANGE);
                #endif //ECUM_DEV_ERROR_DETECT
                }

#if ECUM_SLEEP_SUPPORT_ENABLE
        }
#endif/*ECUM_SLEEP_SUPPORT_ENABLE */
        }
        /*if the selected shutdown taerget/mode is proper then proceed*/
        if (E_OK == returnvalue_u8)
        {


            /*The service shall not update the shutdown target once Shutdown info updated to the stack,
             * This is because if any change in shutdown target allowed after stack update, then the shutdown info
             * which is read from stack and actual may vary*/
            if (FALSE == EcuM_Prv_flgShutdownInfoDoNotUpdate_b)
            {
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
                EcuM_Prv_dataSelectedShutdownTarget_u8.ShutdownTarget = target;
                if( (target == ECUM_STATE_SLEEP) || (target == ECUM_STATE_RESET) )
                {
                    EcuM_Prv_dataSelectedShutdownTarget_u8.mode = mode;
                }
                SchM_Exit_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Exit Critical Section*/
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */

            }

            else
            {
                returnvalue_u8   =   E_NOT_OK;
#if(ECUM_DEV_ERROR_DETECT == STD_ON)
                /*Report error to DET if select shutdown target is called after the shutdown stack update*/
                (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SELECT_SHUT_TAR_APIID , ECUM_E_SHUTDOWN_STACK_UPDATED);
#endif //ECUM_DEV_ERROR_DETECT

            }
        }

    }

    else
    {

#if(ECUM_DEV_ERROR_DETECT == STD_ON)
        /*Report error to DET if select shutdown target is called before EcuM Module is initialized*/
        (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SELECT_SHUT_TAR_APIID, ECUM_E_UNINIT );
#endif //ECUM_DEV_ERROR_DETECT

    }

 return returnvalue_u8;
}

/***********************************************************************************

  Function name :   Std_ReturnType EcuM_GetShutdownTarget( EcuM_StateType shutdowntarget, mode )
  Description   :   Returns the currently selected shutdown target as set by EcuM_SelectShutdownTarget
                    and it is part of the ECU Manager Module port interface.
  Parameter in  :   ShutdownTarget, Mode
  Parameter out :   None
  Return value  :   Std_ReturnType
  Remarks       :
 ************************************************************************************/

FUNC( Std_ReturnType, EcuM_CODE ) EcuM_GetShutdownTarget( EcuM_StateType * shutdownTarget, uint8 * Mode )
{
    /* Local Variable Declaration */
        VAR(EcuM_StateType, AUTOMATIC) dataShutdownTarget_st;
        VAR(uint8, AUTOMATIC) dataMode_u8;

        /*check if module is initialized.
          This will ensure that at least the default shutdown target is set*/
        if(FALSE == EcuM_Prv_flgIsModuleInitialised_b)
        {
            #if(ECUM_DEV_ERROR_DETECT == STD_ON)
              (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_SHUT_TAR_APIID, ECUM_E_UNINIT);
            #endif //ECUM_DEV_ERROR_DETECT

            return E_NOT_OK;
        }

        /*parameter checking for shutdownTarget*/
        if (shutdownTarget == NULL_PTR)
        {
            #if(ECUM_DEV_ERROR_DETECT == STD_ON)
              (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_SHUT_TAR_APIID, ECUM_E_NULL_POINTER);
            #endif

            return E_NOT_OK;
        }

        /*Initialization of Local Variables*/
        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/
        dataShutdownTarget_st   =   EcuM_Prv_dataSelectedShutdownTarget_u8.ShutdownTarget;
        dataMode_u8         =   EcuM_Prv_dataSelectedShutdownTarget_u8.mode;
        /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
        SchM_Exit_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Exit Critical Section*/
        /*parameter checking for mode*/
        if((Mode == NULL_PTR) && ( (dataShutdownTarget_st == ECUM_STATE_SLEEP) || (dataShutdownTarget_st == ECUM_STATE_RESET) ))
        {
            #if(ECUM_DEV_ERROR_DETECT == STD_ON)
              (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_GET_SHUT_TAR_APIID, ECUM_E_NULL_POINTER);
            #endif //ECUM_DEV_ERROR_DETECT

            /* do not return if at least the target is valid */
        }

        *shutdownTarget	=	dataShutdownTarget_st;
        if( (Mode != NULL_PTR) && ( (dataShutdownTarget_st == ECUM_STATE_SLEEP) || (dataShutdownTarget_st == ECUM_STATE_RESET) ) )
        {
            *Mode = dataMode_u8;
        }
         /* The shutdown target and the mode parameter is given as OUT parameter*/

        return E_OK;
}

/***********************************************************************************

  Function name :   Std_ReturnType EcuM_GetLastShutdownTarget( EcuM_StateType shutdowntarget, mode )
  Description   :   Returns the shutdown target of the previous shutdown process
                    and it is part of the ECU Manager Module port interface.
  Parameter in  :   ShutdownTarget, Mode
  Parameter out :   None
  Return value  :   Std_ReturnType
  Remarks       :
 ************************************************************************************/

FUNC(Std_ReturnType, EcuM_CODE) EcuM_GetLastShutdownTarget( EcuM_StateType * shutdownTarget, uint8 * Mode )
        {
    /* If StackSize configured to ZERO, shutdown info wont be updated in NVM and by default it will return E_NOT_OK*/
#if (ECUM_CFG_NVM_BLOCK_CONFIGURED == TRUE)

    /*Local Variable Declaration*/
    VAR(EcuM_Rb_dataShutdownInfo_t, AUTOMATIC) dataShutdownInfo_st;

    /*
                    If the service is called before Init then return E_NOT_OK.
                    This is because during NvM read operation cannot be done before Init.
     */
    if ( FALSE == EcuM_Prv_flgIsModuleInitialised_b  )
    {
      #if(ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_LAST_SHUT_TAR_APIID, ECUM_E_UNINIT );
      #endif //ECUM_DEV_ERROR_DETECT
      return E_NOT_OK;
    }

    /* check if NvM block is read or not */
    if (FALSE == EcuM_Prv_isNvMReadAllFinished_b )
    {
        return E_NOT_OK;
    }

    /*parameter check: report DET error and return if parameter shutdownTarget is NULL*/
    if (shutdownTarget == NULL_PTR)
    {
      #if(ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_LAST_SHUT_TAR_APIID, ECUM_E_NULL_POINTER);
      #endif //ECUM_DEV_ERROR_DETECT
      return E_NOT_OK;
    }

    /*Once the shutdown stack got updated, the Shutdown info stack index [0] will be updated with
     * the shutdown info for the next immediate shutdown and all the previous shutdown infos will be
     * pushed one step down. So Calling EcuM_GetNextRecentShutdown after shutdown stack update will not be
     * the correct values.*/
    if(FALSE != EcuM_Prv_flgShutdownInfoDoNotUpdate_b)
    {
      #if(ECUM_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError( ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_LAST_SHUT_TAR_APIID, ECUM_E_SHUTDOWN_STACK_UPDATED );
      #endif//ECUM_DEV_ERROR_DETECT
      return E_NOT_OK;
    }

    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Enter_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Enter Critical Section*/

        dataShutdownInfo_st = EcuM_Rb_dataShutdownInfo_ast[0];

    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Exit_EcuM( ECUM_SCHM_EXCLSV_AREA );  /*Exit Critical Section*/

    if(dataShutdownInfo_st.isValid == 123)
    {
        /*parameter checking for mode*/
        if( (Mode == NULL_PTR) && ((dataShutdownInfo_st.target.ShutdownTarget == ECUM_STATE_SLEEP)||(dataShutdownInfo_st.target.ShutdownTarget == ECUM_STATE_RESET)) )
        {
          #if(ECUM_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_LAST_SHUT_TAR_APIID, ECUM_E_NULL_POINTER);
          #endif //ECUM_DEV_ERROR_DETECT

            /* do not return if at least the target is valid */
        }

        /* The shutdown target and the mode parameter is given as OUT parameter*/
        *shutdownTarget = dataShutdownInfo_st.target.ShutdownTarget;
        if( (Mode != NULL_PTR) && ((dataShutdownInfo_st.target.ShutdownTarget == ECUM_STATE_SLEEP)||(dataShutdownInfo_st.target.ShutdownTarget == ECUM_STATE_RESET)) )
        {
            *Mode = dataShutdownInfo_st.target.mode;
        }

        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }

#else //ECUM_CFG_NVM_BLOCK_CONFIGURED == FALSE

    return E_NOT_OK; //If NvM is not enabled E_NOT_OK will be returned as last shutdown info cant be retrieved

#endif
}

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"


