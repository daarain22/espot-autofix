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
* $Namespace_:\Comp\rba_EcuM$
* $Class_____:C$
* $Name______:rba_EcuM_FixedCompatibility$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: RBA_ECUM_CODE, RBA_ECUM_APPL_CODE, RBA_ECUM_CALLOUT_CODE, etc. is not defined.
 * This is to be defined in Compiler_Cfg.h by integrator */

/****************************************************************************************************/
/* Preprocessor includes
                                                                         */
/****************************************************************************************************/

#include "rba_EcuM_FixedCompatibility.h"
#include "rba_EcuM_FixedCompatibility_Prv.h"
/*todo : This header has to be removed once Rte tool is ready with exclusive area generation*/
#include "rba_EcuM_Cfg_SchM.h"
#include "BswM.h"
#if (!defined(BSWM_AR_RELEASE_MAJOR_VERSION) || (BSWM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(BSWM_AR_RELEASE_MINOR_VERSION) || (BSWM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#if(RBA_ECUM_DEV_ERROR_DETECT == STD_ON)/*Det included when Det is enabled in EcuM*/
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif/*RBA_ECUM_DEV_ERROR_DETECT*/

/*************************************************************************************************
                            API's
*************************************************************************************************/
#define RBA_ECUM_START_SEC_CODE
#include "rba_EcuM_Cfg_MemMap.h"

/***************************************************************************************************
 Function name    : Std_ReturnType EcuM_RequestRUN( rba_EcuM_UserType user )
 Syntax           : Std_ReturnType EcuM_RequestRUN( rba_EcuM_UserType user )
 Description      : Places a request for the RUN state. Requests can be placed by every user made
                     known to the state manager at configuration time.
 Parameter        : EcuM_UserType user
 Return value     : Std_ReturnType
 ***************************************************************************************************/
FUNC(Std_ReturnType, RBA_ECUM_CODE) EcuM_RequestRUN(rba_EcuM_UserType user)

{
#if (RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE == TRUE)
    VAR(uint8, AUTOMATIC) cntrLoop_u8;
     VAR(uint8, AUTOMATIC) UserPosition_u8 = 0;
    VAR(boolean,AUTOMATIC) Is_UserValidation = FALSE;
    /*Check whether EcuM_KillAllRUNRequest raised*/
    if(rba_EcuM_Prv_KillAllRUNRequest_b == FALSE)
    {
        for(cntrLoop_u8 = 0;cntrLoop_u8 < RBA_ECUM_CFG_TOTAL_USERS;cntrLoop_u8++)
        {
           if(rba_EcuM_FixedCompatibilityUsers_au8[cntrLoop_u8] == user)
           {
              UserPosition_u8 = cntrLoop_u8;
              Is_UserValidation = TRUE;
              break;
           }
        }
        if(Is_UserValidation == TRUE)
        {
           if(rba_EcuM_Prv_userRUNReqStatus_b[UserPosition_u8] == FALSE)
           {
                /*The request from the user is acknowledged */
               /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Enter_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                rba_EcuM_Prv_userRUNReqStatus_b[UserPosition_u8] = TRUE;
                /*Check for GobacktoRun condition if current mode is POST_RUN*/
                if(rba_EcuM_Prv_CompatibilityMode_en == ECUMCOMPATIBILITY_PostRun)
                {
                    rba_EcuM_Prv_CompatibilityMode_en = ECUMCOMPATIBILITY_Run;
                    BswM_RequestMode(RBA_ECUM_CFG_APPMODE_USER_ID ,(uint16)rba_EcuM_Prv_CompatibilityMode_en);
                }
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Exit_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                return(E_OK);
           }
           else
           {
                /*EcuM2668: ECUM_E_MULTIPLE_RUN_REQUESTS */
                #if (RBA_ECUM_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_ECUM_MODULE_ID, RBA_ECUM_INSTANCE_ID,ECUM_REQUESTRUN_APIID, ECUM_E_MULTIPLE_RUN_REQUESTS);
                #endif
                return(E_NOT_OK);
           }
        }
        else
        {
                /*EcuM2143: ECUM_E_INVALID_PAR */
                #if (RBA_ECUM_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_ECUM_MODULE_ID, RBA_ECUM_INSTANCE_ID,ECUM_REQUESTRUN_APIID, ECUM_E_INVALID_PAR);
                #endif
                return(E_NOT_OK);
        }

    }

    else
     {
        /*EcuM2668: RUN requests shall be ignored after EcuM_KillAllRUNRequests has been executed until the shutdown has completed.*/
        return(E_NOT_OK);
     }
#else
    (void)user;
    return E_NOT_OK;

/*This function is empty because rba_EcuM Fixed Addon is not configured or feature is disabled */
#endif /*RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE*/

}

/***************************************************************************************************
 Function name    : Std_ReturnType EcuM_ReleaseRUN( rba_EcuM_UserType user )
 Syntax           : Std_ReturnType EcuM_ReleaseRUN( rba_EcuM_UserType user )
 Description      : Releases a RUN request previously done with a call to EcuM_RequestRUN.
 Parameter        : EcuM_UserType user
 Return value     : Std_ReturnType
 ***************************************************************************************************/

FUNC(Std_ReturnType, RBA_ECUM_CODE) EcuM_ReleaseRUN(rba_EcuM_UserType user)
{
#if (RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE == TRUE)
    VAR(uint8, AUTOMATIC) cntrLoop_u8;
    VAR(uint8, AUTOMATIC) UserPosition_u8 = 0;
    VAR(boolean,AUTOMATIC) Is_UserValidation = FALSE;
    /*Check whether the Request is from a vaild user*/

        for(cntrLoop_u8 = 0;cntrLoop_u8 < RBA_ECUM_CFG_TOTAL_USERS;cntrLoop_u8++)
        {
           if(rba_EcuM_FixedCompatibilityUsers_au8[cntrLoop_u8] == user)
           {
              UserPosition_u8 = cntrLoop_u8;
              Is_UserValidation = TRUE;
              break;
           }
        }
        if(Is_UserValidation == TRUE)
        {
           if(rba_EcuM_Prv_userRUNReqStatus_b[UserPosition_u8] == TRUE)
           {
                /*The request from the user is acknowledged */
               /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Enter_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                rba_EcuM_Prv_userRUNReqStatus_b[UserPosition_u8] = FALSE;
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Exit_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                return(E_OK);
           }
           else
           {
                /*EcuM2668: ECUM_E_MULTIPLE_RUN_REQUESTS */
                #if (RBA_ECUM_DEV_ERROR_DETECT == STD_ON)
                     (void)Det_ReportError(RBA_ECUM_MODULE_ID, RBA_ECUM_INSTANCE_ID, ECUM_RELEASERUN_APIID, ECUM_E_MISMATCHED_RUN_RELEASE);
                #endif
                return(E_NOT_OK);
           }
        }
        else
        {
                /*EcuM2143: ECUM_E_INVALID_PAR */
                #if (RBA_ECUM_DEV_ERROR_DETECT == STD_ON)
                        (void)Det_ReportError(RBA_ECUM_MODULE_ID, RBA_ECUM_INSTANCE_ID,ECUM_RELEASERUN_APIID, ECUM_E_INVALID_PAR);
                #endif
                return(E_NOT_OK);
        }

#else
        (void)user;
        return E_NOT_OK;

/*This function is empty because rba_EcuM Fixed Addon is not configured or feature is disabled */
#endif /*RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE*/
}
/***************************************************************************************************
 Function name    : Std_ReturnType EcuM_RequestPOST_RUN( rba_EcuM_UserType user )
 Syntax           : Std_ReturnType EcuM_RequestPOST_RUN( rba_EcuM_UserType user )
 Description      : Places a request for the Post_RUN state. Requests can be placed by every user made
                     known to the state manager at configuration time.
 Parameter        : EcuM_UserType user
 Return value     : Std_ReturnType
 ***************************************************************************************************/
FUNC(Std_ReturnType, RBA_ECUM_CODE) EcuM_RequestPOST_RUN(rba_EcuM_UserType user)
{
#if (RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE == TRUE)
    VAR(uint8, AUTOMATIC) cntrLoop_u8;
     VAR(uint8, AUTOMATIC) UserPosition_u8 = 0;
    VAR(boolean,AUTOMATIC) Is_UserValidation = FALSE;
    /*Check whether EcuM_KillAllRUNRequest raised*/
    if(rba_EcuM_Prv_KillAllRUNRequest_b == FALSE)
    {
        for(cntrLoop_u8 = 0;cntrLoop_u8 < RBA_ECUM_CFG_TOTAL_USERS;cntrLoop_u8++)
        {
           if(rba_EcuM_FixedCompatibilityUsers_au8[cntrLoop_u8] == user)
           {
              UserPosition_u8 = cntrLoop_u8;
              Is_UserValidation = TRUE;
              break;
           }
        }
        if(Is_UserValidation == TRUE)
        {
           if(rba_EcuM_Prv_userPost_RUNReqStatus_b[UserPosition_u8] == FALSE)
           {
                /*The request from the user is acknowledged */
               /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Enter_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                rba_EcuM_Prv_userPost_RUNReqStatus_b[UserPosition_u8] = TRUE;
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Exit_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                return(E_OK);
           }
           else
           {
                /*EcuM2668: ECUM_E_MULTIPLE_RUN_REQUESTS */
                #if (RBA_ECUM_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(RBA_ECUM_MODULE_ID, RBA_ECUM_INSTANCE_ID,ECUM_REQUESTPOST_RUN_APIID, ECUM_E_MULTIPLE_RUN_REQUESTS);
                #endif
                return(E_NOT_OK);
           }
        }
        else
        {
                /*EcuM2143: ECUM_E_INVALID_PAR */
                #if (RBA_ECUM_DEV_ERROR_DETECT == STD_ON)
                        (void)Det_ReportError(RBA_ECUM_MODULE_ID, RBA_ECUM_INSTANCE_ID,ECUM_REQUESTPOST_RUN_APIID, ECUM_E_INVALID_PAR);
                #endif
                return(E_NOT_OK);
        }

    }

    else
     {
        /*EcuM2668: RUN requests shall be ignored after EcuM_KillAllRUNRequests has been executed until the shutdown has completed.*/
        return(E_NOT_OK);
     }
#else
    (void)user;
    return E_NOT_OK;

/*This function is empty because rba_EcuM Fixed Addon is not configured or feature is disabled */
#endif /*RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE*/

}
/***************************************************************************************************
 Function name    : Std_ReturnType EcuM_ReleasePOST_RUN( rba_EcuM_UserType user )
 Syntax           : Std_ReturnType EcuM_ReleasePOST_RUN( rba_EcuM_UserType user )
 Description      : Releases a Post_RUN request previously done with a call to EcuM_RequestPost_RUN.
 Parameter        : EcuM_UserType user
 Return value     : Std_ReturnType
 ***************************************************************************************************/
FUNC(Std_ReturnType, RBA_ECUM_CODE) EcuM_ReleasePOST_RUN(rba_EcuM_UserType user)
{
#if (RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE == TRUE)
    VAR(uint8, AUTOMATIC) cntrLoop_u8;
    VAR(uint8, AUTOMATIC) UserPosition_u8 = 0;
    VAR(boolean,AUTOMATIC) Is_UserValidation = FALSE;
    /*Check whether the Request is from a vaild user*/

        for(cntrLoop_u8 = 0;cntrLoop_u8 < RBA_ECUM_CFG_TOTAL_USERS;cntrLoop_u8++)
        {
           if(rba_EcuM_FixedCompatibilityUsers_au8[cntrLoop_u8] == user)
           {
              UserPosition_u8 = cntrLoop_u8;
              Is_UserValidation = TRUE;
              break;
           }
        }
        if(Is_UserValidation == TRUE)
        {
           if(rba_EcuM_Prv_userPost_RUNReqStatus_b[UserPosition_u8] == TRUE)
           {
                /*The request from the user is acknowledged */
               /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Enter_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                rba_EcuM_Prv_userPost_RUNReqStatus_b[UserPosition_u8] = FALSE;
                /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                SchM_Exit_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                return(E_OK);
           }
           else
           {
                /*EcuM2668: ECUM_E_MULTIPLE_RUN_REQUESTS */
                #if (RBA_ECUM_DEV_ERROR_DETECT == STD_ON)
                     (void)Det_ReportError(RBA_ECUM_MODULE_ID, RBA_ECUM_INSTANCE_ID,ECUM_RELEASEPOST_RUN_APIID,ECUM_E_MISMATCHED_RUN_RELEASE);
                #endif
                return(E_NOT_OK);
           }
        }
        else
        {
                /*EcuM2143: ECUM_E_INVALID_PAR */
                #if (RBA_ECUM_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(RBA_ECUM_MODULE_ID, RBA_ECUM_INSTANCE_ID,ECUM_RELEASEPOST_RUN_APIID, ECUM_E_INVALID_PAR);
                #endif
                return(E_NOT_OK);
        }

#else
        (void)user;
        return E_NOT_OK;

/*This function is empty because rba_EcuM Fixed Addon is not configured or feature is disabled */
#endif /*RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE*/
}

/***************************************************************************************************
 Function name    : FUNC(void, RBA_ECUM_CODE) EcuM_KillAllRUNRequests( void )
 Syntax           : FUNC(void, RBA_ECUM_CODE) EcuM_KillAllRUNRequests( void )
 Description      : The benefit of this function over an ECU reset is that the shutdown sequence is executed, which e.g. takes care of writing back NV memory contents.
 Parameter        : void
 Return value     : void
 ***************************************************************************************************/
FUNC(void, RBA_ECUM_CODE) EcuM_KillAllRUNRequests( void )
{
#if (RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE == TRUE)
    VAR(uint8, AUTOMATIC) cntrLoop_u8;
    /*EcuM_KillAllRUNRequest has been raised*/
    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Enter_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
    rba_EcuM_Prv_KillAllRUNRequest_b = TRUE;
    /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
    SchM_Exit_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);

    /*Release all the RUN and Post_RUN requests*/
    for(cntrLoop_u8 = 0;cntrLoop_u8<RBA_ECUM_CFG_TOTAL_USERS;cntrLoop_u8++)
    {
        rba_EcuM_Prv_userPost_RUNReqStatus_b[cntrLoop_u8] = FALSE;
        rba_EcuM_Prv_userRUNReqStatus_b[cntrLoop_u8] = FALSE;
    }


   /*Changing the EcuM_Compatibility mode as ECUMCOMPATIBILITY_Off to initiate shutdown  */
    rba_EcuM_Prv_CompatibilityMode_en = ECUMCOMPATIBILITY_Off;
    BswM_RequestMode(RBA_ECUM_CFG_APPMODE_USER_ID ,(uint16)rba_EcuM_Prv_CompatibilityMode_en);
#else
/*This fuction is empty because rba_EcuM Fixed Addon is not configured or feature is disabled */
#endif /*RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE*/
}

#define RBA_ECUM_STOP_SEC_CODE
#include "rba_EcuM_Cfg_MemMap.h"

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.6.1.0; 0     16.04.2015 KEL1COB
*   rba_EcuM : CSCRM00762460,CSCRM00762459: Diamler IOT requirements
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* AR40.1.0.0; 4     27.06.2013 JNA5COB
*   Test findings updated
* 
* AR40.1.0.0; 3     25.06.2013 JNA5COB
*   review points updated
* 
* AR40.1.0.0; 2     21.06.2013 JNA5COB
*   CSCRM00528276: Review points updated - EI100332FOR0140
* 
* AR40.1.0.0; 1     18.06.2013 JNA5COB
*   CSCRM00528276: Review points updated
* 
* AR40.1.0.0; 0     05.06.2013 JNA5COB
*   Initial version
* 
* $
**********************************************************************************************************************
</BASDKey>*/
