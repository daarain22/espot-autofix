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
* $Name______:rba_EcuM_FixedCompatibility_MainFunction$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: RBA_ECUM_CODE, RBA_ECUM_APPL_CODE, RBA_ECUM_CALLOUT_CODE, etc. is not defined.
 * This is to be defined in Compiler_Cfg.h by integrator */

/****************************************************************************************************/
/* Preprocessor includes                                                                            */
/****************************************************************************************************/
#include "rba_EcuM_FixedCompatibility.h"
#include "rba_EcuM_FixedCompatibility_Prv.h"
#include "BswM.h"
#if (!defined(BSWM_AR_RELEASE_MAJOR_VERSION) || (BSWM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(BSWM_AR_RELEASE_MINOR_VERSION) || (BSWM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "rba_EcuM_Cfg_SchM.h"

/****************************************************************************************************/
/* Type definitions
 ***************************************************************************************************
 */
/****************************************************************************************************/
/* Variables
                                                                                   */
/****************************************************************************************************/

#define RBA_ECUM_START_SEC_CODE
#include "rba_EcuM_Cfg_MemMap.h"

/***************************************************************************************************
 Function name    : void rba_EcuM_MainFunction(void)
 Syntax           : void rba_EcuM_MainFunction(void)
 Description      : Main function will be called cyclically to evaluate the run request from users.
 Parameter        : None
 Return value     : None
 ***************************************************************************************************/

FUNC(void, RBA_ECUM_CODE) rba_EcuM_MainFunction(void)
{
   #if (RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE == TRUE)
    VAR(uint8, AUTOMATIC) cntrLoop_u8;

    /*Initial Mode switch to STARTUP_ONE should be doce by rba_EcuM itself. As BswM will start the
     * condition checking with only mode switch events.*/
    if(rba_EcuM_Prv_InitialModeRequest_b == FALSE)
    {
        /*BswM will check the current mode as ECUMCOMPATIBILITY_Ini and if its true BswM will switch the
         * EcuM mode to STARTUP_ONE.*/
        BswM_RequestMode(RBA_ECUM_CFG_APPMODE_USER_ID ,(uint16)ECUMCOMPATIBILITY_Ini);
        rba_EcuM_Prv_InitialModeRequest_b = TRUE;
        return;
    }
/* Check in mainfunction with respect to the current EcuM compatibility mode */
         switch(rba_EcuM_Prv_CompatibilityMode_en)
           {
             /*When the EcuM compatibility mode is "ECUMCOMPATIBILITY_Ini" switch the mode to ECUMCOMPATIBILITY_Run,
              * so that next main function on Run requests will be evaluated.*/
             case ECUMCOMPATIBILITY_Ini:
                 rba_EcuM_Prv_CompatibilityMode_en = ECUMCOMPATIBILITY_Run;
                 BswM_RequestMode(RBA_ECUM_CFG_APPMODE_USER_ID ,(uint16)rba_EcuM_Prv_CompatibilityMode_en);
                 break;

             /*When the EcuM compatibility mode is "ECUMCOMPATIBILITY_Run" the check will be only for any that mode*/
             case ECUMCOMPATIBILITY_Run:
                 /*Check for Minimum period of Run state even there is no any request from its users */
                             if(rba_EcuM_Prv_runMinDuration_u16 != 0)
                             {
                                 /*Decrementing the run duration*/
                                 rba_EcuM_Prv_runMinDuration_u16 --;
                                 break;
                             }
                             /*Once the Minimum Run duration is expired, there will be a check for any pendig active request from any of the users.
                             If there is any request  it will stay in ECUMCOMPATIBILITY_Run mode */
                              for(cntrLoop_u8 = 0;cntrLoop_u8 < RBA_ECUM_CFG_TOTAL_USERS;cntrLoop_u8++)
                              {
                                  if(rba_EcuM_Prv_userRUNReqStatus_b[cntrLoop_u8]== TRUE)
                                  {
                                      break;
                                  }
                              }

                              /* If there is no any active request the compatibility mode will be switched to ECUMCOMPATIBILITY_PostRun*/
                                  if(cntrLoop_u8 == RBA_ECUM_CFG_TOTAL_USERS)
                                  {
                                      /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                                      SchM_Enter_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                                      rba_EcuM_Prv_CompatibilityMode_en = ECUMCOMPATIBILITY_PostRun;
                                      /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                                      SchM_Exit_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                                      BswM_RequestMode(RBA_ECUM_CFG_APPMODE_USER_ID ,(uint16)rba_EcuM_Prv_CompatibilityMode_en);
                                  }

                             break;
                             /*When the EcuM compatibility mode is "ECUMCOMPATIBILITY_PostRun" the check will be only for any that mode*/
             case ECUMCOMPATIBILITY_PostRun:
                               /*Check for any pendig active request from any of the users.If there is any request  it will stay in ECUMCOMPATIBILITY_PostRun mode */
                               for(cntrLoop_u8 = 0;cntrLoop_u8 < RBA_ECUM_CFG_TOTAL_USERS;cntrLoop_u8++)
                               {
                                   if(rba_EcuM_Prv_userPost_RUNReqStatus_b[cntrLoop_u8] == TRUE)
                                   {
                                       break;
                                   }
                               }
                                   /* If there is no any active request the compatibility mode will be switched to ECUMCOMPATIBILITY_Off*/

                                       if(cntrLoop_u8 == RBA_ECUM_CFG_TOTAL_USERS)
                                       {
                                           /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                                           SchM_Enter_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                                           rba_EcuM_Prv_CompatibilityMode_en = ECUMCOMPATIBILITY_Off;
                                           /*MISRA RULE 14.3 VIOLATION: SchM area definition with suitable method should be done by integrator  */
                                           SchM_Exit_rba_EcuM(RBA_ECUM_SCHM_EXCLSV_AREA);
                                           BswM_RequestMode(RBA_ECUM_CFG_APPMODE_USER_ID ,(uint16)rba_EcuM_Prv_CompatibilityMode_en);
                                       }

                             break;
             default :
                   break;

            }


#else
/*This function is empty because rba_EcuM Fixed Addon is not configured or feature is disabled */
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
* AR40.6.0.0; 0     14.01.2015 KEL1COB
*   CSCRM00771173 : BswM compatibilty issue resolved
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* AR40.1.0.0; 5     26.06.2013 JNA5COB
*   Misra warnings updated
* 
* AR40.1.0.0; 4     25.06.2013 JNA5COB
*   review points updated
* 
* AR40.1.0.0; 3     24.06.2013 JNA5COB
*   review change updated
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

