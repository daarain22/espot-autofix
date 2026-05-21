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
* $Namespace_:\Comp\rba_SyC$
* $Class_____:C$
* $Name______:rba_SyC_States_Cfg_Preferred$
* $Variant___:AR40.6.0.0_PRE$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
 * @file rba_SyC_States_Cfg_Preferred.c
 * @brief Integration Code
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_SyC_Environment_Cfg.h"
#include "rba_SyC_Cfg_Prv.h"
#include "Std_Types.h"

#include "rba_SyC_Cbk.h"            // prototypes of the callouts


// Check rba_SyC version
#include "rba_SyC.h"
#if ( (!defined(RBA_SYC_SW_MAJOR_VERSION)) || (!defined(RBA_SYC_SW_MINOR_VERSION)) || (!defined(RBA_SYC_SW_PATCH_VERSION)) )
    #error "rba_SyC version information missing or incomplete"
#else
    #if ( (RBA_SYC_SW_MAJOR_VERSION != 7) || (RBA_SYC_SW_MINOR_VERSION != 0) || (RBA_SYC_SW_PATCH_VERSION < 0) )
        #error "rba_SyC version mismatch between component and configuration"
    #endif
#endif


#include "rba_T15.h"                // access to T15 signal
#include "rba_OsShell.h"            // rba_OsShell_SwitchTasklist()
#include "SchM_rba_SyC.h"           // mode manager
#include "rba_Reset.h"              // access to API to trigger a reset
/* Hint: If the integrator wants to enter a reset in a callout
 * he have to configure a reset in arxml and then call the rba_Reset API.
 */
#include "EcuM_Callout.h"           // GoOffOne
#include "Os.h"

// set this to TURE for testing with TestCd
//#define RBA_SYC_STATES_TESTMODE FALSE
// !!! Attention: must be off in read projects and for series


/* special DGS testmode for ECU end-of-production tests */
/* This feature was requested by mail from Webel Kay (DGS-EC/EHT) and Kececi Hasan-Ferit (DGS-EC/ECA1)
 * in November 2011.
 * Note: this is a prototype implementation; as long as "testmode" is FALSE this should not harm
 * The integrator should remove it if it does not fit to the project.
 */
/* MISRA RULE 8.8 VIOLATION: No header available. */
boolean testmode = FALSE;

/* check TESTMODE */
//#ifdef RBA_SYC_STATES_TESTMODE
//    #if (RBA_SYC_STATES_TESTMODE == TRUE)
        /* MISRA RULE 19.16 VIOLATION: branch only active for testing purposes */
//       #warning 'rba_SyC TESTMODE for TestCd is on; must be off in read projects and for series'
//        #include "TestCd_rba_SyC_States.h"
//    #endif
//#endif


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/******************************************************************************************
 TRANSITION hooks
 ******************************************************************************************/

/**
 * \brief Callout called once on transition from Init to Wait.
 *
 * This hook is called once on transition from Init to Wait
 * shortly after the new state is updated.
 *
 * \image html rba_SyC_Init2Wait.png
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnTransition_Init2Wait_Hook(void)
{
    /**
     * Example configuration
     */
    (void)(SchM_Switch_rba_SyC_rba_SyC_ProvidedModeGroup(RTE_MODE_rba_SyC_ModeDeclarationGroup_rba_SyC_Mode_Wait));
}


/**
 * \brief Callout called once on transition from PrepareDrive to Drive.
 *
 * This hook is called once on transition from PrepareDrive to Drive
 * shortly after the new state is updated.
 *
 * \image html rba_SyC_PrepareDrive2Drive.png
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnTransition_PrepareDrive2Drive_Hook(void)
{
    /**
     * Example configuration is:
     * Trigger the switch of the tasklist in the OS to RBA_OSSHELL_ST_DRIVE_E.
     */
    rba_OsShell_SwitchTasklist(RBA_OSSHELL_ST_DRIVE_E);
    (void)(SchM_Switch_rba_SyC_rba_SyC_ProvidedModeGroup(RTE_MODE_rba_SyC_ModeDeclarationGroup_rba_SyC_Mode_Drive));
}


/**
 * \brief Callout called once on transition from Drive to PostDrive.
 *
 * This hook is called once on transition from Drive to PostDrive
 * shortly after the new state is updated.
 *
 * \image html rba_SyC_Drive2PostDrive.png
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnTransition_Drive2PostDrive_Hook(void)
{
    /**
     * Example configuration is:
     * Trigger the switch of the tasklist in the OS to RBA_OSSHELL_ST_POSTDRIVE_E.
     */
    rba_OsShell_SwitchTasklist(RBA_OSSHELL_ST_POSTDRIVE_E);
    (void)(SchM_Switch_rba_SyC_rba_SyC_ProvidedModeGroup(RTE_MODE_rba_SyC_ModeDeclarationGroup_rba_SyC_Mode_PostDrive));
}


/**
 * \brief Callout called once on transition from PostDrive to Drive.
 *
 * This hook is called once on transition from PostDrive to Drive
 * shortly after the new state is updated.
 *
 * \image html rba_SyC_Drive2PostDrive.png
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnTransition_PostDrive2Drive_Hook(void)
{
    /**
     * Example configuration is:
     * Trigger the switch of the tasklist in the OS to RBA_OSSHELL_ST_DRIVE_E.
     */
    rba_OsShell_SwitchTasklist(RBA_OSSHELL_ST_DRIVE_E);
    (void)(SchM_Switch_rba_SyC_rba_SyC_ProvidedModeGroup(RTE_MODE_rba_SyC_ModeDeclarationGroup_rba_SyC_Mode_Drive));
}


/**
 * \brief Callout called once on transition from PostDrive to Wait.
 *
 * This hook is called once on transition from PostDrive to Wait
 * shortly after the new state is updated.
 *
 * \image html rba_SyC_PostDrive2Wait.png
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnTransition_PostDrive2Wait_Hook(void)
{
    /**
     * Example configuration is:
     * Trigger the switch of the tasklist in the OS to RBA_OSSHELL_ST_PREDRIVE_E.
     */
    rba_OsShell_SwitchTasklist(RBA_OSSHELL_ST_PREDRIVE_E);
    (void)(SchM_Switch_rba_SyC_rba_SyC_ProvidedModeGroup(RTE_MODE_rba_SyC_ModeDeclarationGroup_rba_SyC_Mode_Wait));
}


/**
 * \brief Callout called once on transition from Wait to PrepareShutdown.
 *
 * This hook is called once on transition from Wait to PrepareShutdown
 * shortly after the new state is updated.
 *
 * \image html rba_SyC_PrepareShutdown2Wait.png
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnTransition_Wait2PrepareShutdown_Hook(void)
{
    /**
     * Example configuration:
     */
    //DSM_PreDrive_Rst();
    //Epm_DeInit();
    (void)(SchM_Switch_rba_SyC_rba_SyC_ProvidedModeGroup(RTE_MODE_rba_SyC_ModeDeclarationGroup_rba_SyC_Mode_PrepareShutdown));
}


/**
 * \brief Callout called once on transition from PrepareShutdown to Shutdown.
 *
 * This hook is called once on transition from PrepareShutdown to Shutdown
 * shortly after the new state is updated.
 *
 * \image html rba_SyC_PrepareShutdown2Shutdown.png
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnTransition_PrepareShutdown2Shutdown_Hook(void)
{
    /**
     * Example configuration
     */
    #if (!defined(RBA_SYC_USE_ECUM_SHUTDOWN) && defined(OS_Shutdown_Seq_Task))
    EcuM_OnGoOffOne();
    rba_OsShell_SwitchTasklist(RBA_OSSHELL_ST_SHUTDOWN_E);
    #endif
    (void)(SchM_Switch_rba_SyC_rba_SyC_ProvidedModeGroup(RTE_MODE_rba_SyC_ModeDeclarationGroup_rba_SyC_Mode_Shutdown));
}



/******************************************************************************************
 TRANSITION conditions
 ******************************************************************************************/

/**
 * @brief Callout from rba_SyC to indicate state Init is finished.
 *
 * @return Condition for tranistion.
 * @retval TRUE: Boot is finsihed
 * @retval FALSE: Boot is not finished
 *
 * @internal The code of this template represents the Bosch DGS MDG1C Platform behaviour.
 * @internal An integrator has to adapt this in case of project specific requirement.
 *
 * This callout can be used to stay in INIT while the system is in cyclic execution.
 * In this case the callout is calles multiple times until a suitable condition
 * which must be entered here by the integrator is fullfilled.
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_InitFinished(void)
{
/*
#if(RBA_SYC_STATES_TESTMODE == TRUE)
    return TestCd_rba_SyC_States_CO_InitFinished_b;
#else
*/
    /* platform behaviour:
     * switch from INIT to WAIT after all Init steps are finished
     */
    /* MISRA RULE 10.1 VIOLATION: TRUE and FALSE are defined as 1 and 0; implicit type conversion is not a problem here */
    return (boolean)((rba_SyC_States_Init_GetState() == RBA_SYC_STATES_INIT_FINISHED)?(TRUE):(FALSE));

}


/**
 * @brief Callout from rba_SyC to indicate the request for state Drive.
 *
 * @return Condition for tranistion.
 * @retval TRUE: Drive is requested
 * @retval FALSE: Drive is not requested
 *
 * @internal The code of this template represents the Bosch DGS MDG1C Platform behaviour.
 * @internal An integrator has to adapt this in case of project specific requirement.
 *
 * This callout contains the condition of a DRIVE request.
 * Normally these are the transitions: WAIT -> PREPARE_DRIVE or POSTDRIVE ->DRIVE.
 * The integrator has to enter a suitable condition for the current project.
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_RequestDrive(void)
{
    /* platform behaviour:
     * when T15 is on switch to PREPARE_DRIVE or DRIVE (depending on the current state)
     */
    /* MISRA RULE 10.1 VIOLATION: TRUE and FALSE are defined as 1 and 0; implicit type conversion is not a problem here */
    return (boolean)((rba_T15_Signal_Get() == rba_T15_Signal_On_e)?(TRUE):(FALSE));
}


/**
 * @brief Callout from rba_SyC to indicate the request for state Drive.
 *
 * @return Condition for tranistion.
 * @retval TRUE: Drive is requested
 * @retval FALSE: Drive is not requested
 *
 * @internal The code of this template represents the Bosch DGS MDG1C Platform behaviour.
 * @internal An integrator has to adapt this in case of project specific requirement.
 *
 * This callout contains the condition when a DRIVE request is released.
 * Normally these are the transition: DRIVE ->POSTDRIVE.
 * The integrator has to enter a suitable condition for the current project.
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_DriveReleased(void)
{
    /* platform behaviour:
     * when T15 is off switch to POSTDRIVE
     * if current state is DRIVE and there is no DRIVE request
     * otherwise nothing will happen
     * hint: a "DRIVE request" is always stronger than a "DRIVE release".
     * hint: if both are true at the same time, the "DRIVE request" wins.
     */
    /* MISRA RULE 10.1 VIOLATION: TRUE and FALSE are defined as 1 and 0; implicit type conversion is not a problem here */
    return (boolean)((rba_T15_Signal_Get() == rba_T15_Signal_Off_e)?(TRUE):(FALSE));
}


/**
 * @brief Callout from rba_SyC to indicate state PrepareDrive is finished.
 *
 * @return Condition for tranistion.
 * @retval TRUE: PrepareDrive is finsihed
 * @retval FALSE: PrepareDrive is not finished
 *
 * @internal The code of this template represents the Bosch DGS MDG1C Platform behaviour.
 * @internal An integrator has to adapt this in case of project specific requirement.
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareDriveFinished(void)
{
    /* platform behaviour:
     * PREPARE_DRIVE is finished when the last state of its sub-state machine, FINISHED, is reached
     */
    /* MISRA RULE 10.1 VIOLATION: TRUE and FALSE are defined as 1 and 0; implicit type conversion is not a problem here */
    return (boolean)((rba_SyC_States_PrepareDrive_GetState() == RBA_SYC_STATES_PREPARE_DRIVE_FINISHED)?(TRUE):(FALSE));
}


/**
 * @brief Callout from rba_SyC to indicate state PostDrive is finished.
 *
 * @return Condition for tranistion.
 * @retval TRUE: PostDrive is finsihed
 * @retval FALSE: PostDrive is not finished
 *
 * @internal The code of this template represents the Bosch DGS MDG1C Platform behaviour.
 * @internal An integrator has to adapt this in case of project specific requirement.
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_PostDriveFinished(void)
{
    boolean retval = FALSE;

    /* platform behaviour:
     * POSTDRIVE is finished when the last state of its sub-state machine, FINISHED, is reached
     */
    if (rba_SyC_States_PostDrive_GetState() == RBA_SYC_STATES_POSTDRIVE_FINISHED)
    {
        retval = TRUE;
    }

    /* fast switch off for tesetmode */
    /* This feature was requested by mail from Webel Kay (DGS-EC/EHT) and Kececi Hasan-Ferit (DGS-EC/ECA1)
     * in November 2011.
     * Note: this is a prototype implementation; as long as "testmode" is FALSE this should not harm
     * The integrator should remove it if it does not fit to the project.
     */
    if ((rba_T15_Signal_Get() == rba_T15_Signal_Off_e) && (testmode == TRUE))
    {
        retval = TRUE;
    }


    return retval;
}


/**
 * @brief Callout from rba_SyC to indicate the state Wait is finished.
 *
 * @return Condition for tranistion.
 * @retval TRUE: Wait is frinished
 * @retval FALSE: Wait is not finished
 *
 * @internal The code of this template represents the Bosch DGS MDG1C Platform behaviour.
 * @internal An integrator has to adapt this in case of project specific requirement.
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_WaitFinished(void)
{
    boolean retval = FALSE;

    /* platform behaviour:
     * WAIT is finished when the last state of its sub-state machine, FINISHED, is reached
     */
    if(rba_SyC_States_Wait_GetState() == RBA_SYC_STATES_WAIT_FINISHED)
    {
        retval = TRUE;
    }

    /* fast switch off for tesetmode */
    /* This feature was requested by mail from Webel Kay (DGS-EC/EHT) and Kececi Hasan-Ferit (DGS-EC/ECA1)
     * in November 2011.
     * Note: this is a prototype implementation; as long as "testmode" is FALSE this should not harm
     * The integrator should remove it if it does not fit to the project.
     */
    if ((rba_T15_Signal_Get() == rba_T15_Signal_Off_e) && (testmode == TRUE))
    {
        retval = TRUE;
    }

    return retval;
}


/**
 * @brief Callout from rba_SyC to indicate state PrepareShutdown is finished.
 *
 * @return Condition for tranistion.
 * @retval TRUE: PrepareShutdown is finsihed
 * @retval FALSE: PrepareShutdown is not finished
 *
 * @internal The code of this template represents the Bosch DGS MDG1C Platform behaviour.
 * @internal An integrator has to adapt this in case of project specific requirement.
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdownFinished(void)
{
    boolean retval = FALSE;

    /* default DGS platform functionality */
    if(rba_SyC_States_PrepareShutdown_GetState() == RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED)
    {
        retval = TRUE;
    }

    /* fast switch off for tesetmode */
    /* This feature was requested by mail from Webel Kay (DGS-EC/EHT) and Kececi Hasan-Ferit (DGS-EC/ECA1)
     * in November 2011.
     * Note: this is a prototype implementation; as long as "testmode" is FALSE this should not harm
     * The integrator should remove it if it does not fit to the project.
     */
    if ((rba_T15_Signal_Get() == rba_T15_Signal_Off_e) && (testmode == TRUE))
    {
        retval = TRUE;
    }

    return retval;
}



/* Reset Transitions */

FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_RequestDrive_Reset(void)
{
    rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_RESTART, 0xA0);
}

FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_RequestWait_Reset(void)
{
    rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_RESTART, 0xA1);
}

FUNC(void, AUTOMATIC) rba_SyC_States_Shutdown_RequestDrive_Reset(void)
{
    rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_RESTART, 0xA2);
}

FUNC(void, AUTOMATIC) rba_SyC_States_Shutdown_RequestWait_Reset(void)
{
    rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_RESTART, 0xA3);
}

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.6.0.0_PRE; 0     16.10.2014 RKS2COB
*   Delivery E10/2014 (PreRelease)
*   20d4a69abaa038247a65f359f6217b9baa6f7af2
* 
* AR40.5.0.0; 0     04.07.2014 EGN2FE
*   Delivery E07/2014 (Release)
*   (git 08414d0d7a4075aa1b089328d063def3de63e9c5)
* 
* AR40.4_CSCRM00602649; 0     15.01.2014 TSS1FE
*   Tigger new shutdown with OS tasks
* 
* AR40.3_CSCRM00564996; 1     17.10.2013 TSS1FE
*   Fixed review findings
* 
* AR40.3_CSCRM00564996; 0     14.10.2013 TSS1FE
*   CSCRM00564996: [SysB][rba_SyC] Rework integration code
*     
*   + Adapt usage of Wak-Pin 2 and 3 in configuration and TestCd (background: 
*   CJ721)
*   + In configuration of SoftwareResets configure SoftReset explicitly to 
*   false.
*   + The Resets in rba_SyC_States_OnLeave_Postdrive_Hook() has to be reworked 
*   to represent all cases.
*   + Replace all calls to rba_Reset_SoftReset with rba_Reset_Request (also for 
*   SoftResets)
*   + Split the files in Conf/ECU_CFG in "preferred" and "project".
*   + move constant code into COMP
*   + check version: 4.0.0
*   
*   (git: 417abdac4a4636c9c3a0c36ad39b2b2b481264d6)
* 
* $
**********************************************************************************************************************
</BASDKey>*/
