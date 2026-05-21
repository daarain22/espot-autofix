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
* $Name______:rba_SyC_States_Cfg_Project$
* $Variant___:AR40.6.0.0_PRE$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
 * @file rba_SyC_States_Cfg_Project.c
 * @brief Integration Code
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_SyC_Cbk.h"
#include "rba_SyC_Environment_Cfg.h"
#include "rba_SyC_Cfg_Prv.h"
#include "Std_Types.h"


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
#include "rba_IoSigPwr.h"           // access to Stabi-Pins, e.g. CY327 WAK-Pins

#include "Bfx.h"
#include "BswM.h"
#include "EcuM.h"                   // GoDown
#include "rba_Reset.h"
#include "gconf_sy_dat.h"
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

/* check TESTMODE */

//#ifdef RBA_SYC_STATES_TESTMODE
//    #if (RBA_SYC_STATES_TESTMODE == TRUE)
        /* MISRA RULE 19.16 VIOLATION: branch only active for testing purposes */
//        #warning 'rba_SyC TESTMODE for TestCd is on; must be off in read projects and for series'
//        #include "TestCd_rba_SyC_States.h"
//    #endif
//#endif

/* global variable - made it as global from static inorder to implement a Reset in PreDrive-after-PostDrive in rba_SyC_States_OnLeave_PrepareShutdown_Hook  */
boolean intPostDriveCompleted = FALSE; // needed by VW/Audi for Reset in PreDrive-after-PostDrive

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/******************************************************************************************
 main hooks
 ******************************************************************************************/

/**
 * \brief Callout called once if Wait is left.
 *
 * \image html rba_SyC_OnLeaveWait.png
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnLeave_Wait_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code

    // some VW/Audi projects had a reset in PreDrive-after-PostDrive
    // when T15 is switched on
    // see also explanation in: rba_SyC_States_OnLeave_Postdrive_Hook()
    if(    (intPostDriveCompleted == TRUE)
        && (rba_T15_Signal_Get() == rba_T15_Signal_On_e)
       )
    {
      rba_Reset_Request(RBA_SYC, SWRESET_POWERON_KL15_E, 42);
    }

}


/**
 * \brief Callout called once if Drive is entered.
 *
 *
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnEnter_Drive_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code
}

/**
 * \brief Callout called once if Drive is left.
 *
 *
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnLeave_Drive_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code
}


/**
 * \brief Callout called once if PostDrive is left.
 *
 *
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_OnLeave_Postdrive_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code

    /* General explanation of MEDC17 (reset) behaviours in/after PostDrive:
     *
     * 1. Platfrom DS (Diesel) Projects: no reset at all
     * 2. Platfrom GS (Gasoline) Projects: SoftReset if PostDrive is left
     *
     * 3. VW/Audi DS (Diesel) Projects: SoftwareReset if T15 on; no reset if PostDrive completed (T15=off)
     *   (aditionally: SoftwareReset in PreDrive-after-PostDrive if T15 on; see: rba_SyC_States_OnLeave_Wait_Hook())
     *
     * 4. VW/Audi GS (Gasoline) Projects: SoftwareReset if T15 on; SoftReset if PostDrive completed (T15=off)
     *
     * Below you will find example calls to trigger resets. They have to be combined by the integrator according to the projects needs.
     */


    // needed by VW/Audi DS for Reset in PreDrive-after-PostDrive
    intPostDriveCompleted = TRUE;


    // On VW/Audi projects uncomment the following reset:
    if(rba_T15_Signal_Get() == rba_T15_Signal_On_e)
    {
        rba_Reset_SoftReset(RBA_SYC, SWRESET_POWERON_KL15_E, 42);
    }
    else
    {
		rba_Reset_SoftReset(RBA_SYC, RBA_SYC_RESET_RESTART, 42);
    }



    // On GS projects (which are not technology migrated with "Neustart-ohne-Reset")
    // uncomment and adapte the following reset:
    //rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_RESTART, 42);

}


/**
 * \brief Callout called cyclically if system is in state Shutdown until OS exits.
 *
 *
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_Shutdown_Hook(void)
{
    /*
     * Example Configuration is: Shutdown the OS via EcuM
     */

    //Note: This hook is called cyclically until the OS is really switched off

#if (defined(RBA_SYC_USE_ECUM_SHUTDOWN) || !defined(OS_Shutdown_Seq_Task))
    // old Shutdown via EcuM_GoDown
    Std_ReturnType retEcuM;
    EcuM_ClearWakeupEvent(ECUM_KNOWN_WAKEUP_SOURCES);
    EcuM_SelectShutdownTarget(ECUM_STATE_OFF, 0);   //note: any previous target might be overwritten
    retEcuM = EcuM_GoDown(RBA_SYC_MODULE_ID);       //note: on multicore systems EcuM can take a while until all cores are shuted down
    if(retEcuM == E_NOT_OK)
    {
        //call Det
    }
#endif
}

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * TRANSITION callouts
 ***************************************************************************************************
 */


/* switch between different Examples */
#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
/* 0 = disable all Examples         */
/* 1 = Example 1 = wak pin status   */
/* 2 = Example 2 = wak pin events   */
/* 3 = Example 3 = wakup sources    */
/* 4 = Example 4 = ON-Pin (BMW)      */
/* MISRA RULE 8.8 VIOLATION: No header available. */
uint8 RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG; // this is used by TC_05;

/* Important: Example 3 is using Wakeup-Registers of e.g. CY327. If in any callout of rba_SyC_States_Wait
 * these Wakeup-Registers are used, FIN_WAK has to be set after Prolong to avoid unwanted behaviour, e.g.
 * unwanted loops in the execution control.
 * So if Example 3 is used call also rba_IoSigPwr_SetReg_Fin_Wak(TRUE); in rba_SyC_States_Wait_OnLeave_Prolong_Hook()!
 *
 * Note: Each of the Examples have advantages and drawbacks. There is no "best" way.
 * Before taking an a certain example as basement for an project configuration,
 * the information what is connected to the individual WAK pins (and internal CAN-Transceivers)
 * is necessary to determine which of the individial Wakeup Pins/Event/Registers are needed for the
 * conditions of transitions.
 *
 * Note: the setting here is also used in rba_SyC_States_Wait_OnLeave_Prolong_Hook() in file rba_SyC_Callouts_Cfg.c
 */
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

// prototypes of local functions
static boolean rba_SyC_States_Cfg_Prv_RequestWait_Example1(void);
static boolean rba_SyC_States_Cfg_Prv_RequestWait_Example2(void);
static boolean rba_SyC_States_Cfg_Prv_RequestWait_Example3(void);


// ================================================================================================
/* Example 1: get WAK-pins state directly */
// ================================================================================================
static boolean rba_SyC_States_Cfg_Prv_RequestWait_Example1(void)
{
    /* variables */
    boolean        retval     = FALSE;
    Std_ReturnType retValPwr  = E_NOT_OK;

    /* Important: Example 1 is reading Wakeup-Pins of e.g. CY327 directly.
     * Wakeups can be missed in case of the signal on the pin is shorter than the polling interval
     * within the rba_IoSigPwr_GetReg_Wak_Pin#() functions are called (e.g. in a 10ms Task)
     * The Example 1 can only used with the WAK-Pins, not with wakups from STC (StopCounter) or
     * internal CAN transceiver (e.g. of CY327).
     * Note: The usage of the WAK Pins 2 & 3 are commented out, because they are not available of CJ721 devices.
     */

    boolean        wakeupPinStatePwr_b;

    #ifndef RBA_SYC_NUM_WAK_PINS
        #error RBA_SYC_NUM_WAK_PINS is not defined. Check rba_SyC_Environment_Cfg.h and update your configuration.
    #else
        #if (RBA_SYC_NUM_WAK_PINS >= 1)
        /* WAK1 pin */
        retValPwr = rba_IoSigPwr_GetReg_Wak_Pin1(&wakeupPinStatePwr_b);

        if( (retValPwr == E_OK) && (wakeupPinStatePwr_b == TRUE))
        {
            retval = TRUE;
        }
        #endif
        #if (RBA_SYC_NUM_WAK_PINS >= 2)
        /* WAK2 pin */
        retValPwr = rba_IoSigPwr_GetReg_Wak_Pin2(&wakeupPinStatePwr_b);

        if( (retValPwr == E_OK) && (wakeupPinStatePwr_b == TRUE))
        {
            retval = TRUE;
        }
        #endif
        #if (RBA_SYC_NUM_WAK_PINS >= 3)
        /* WAK3 pin */
        retValPwr = rba_IoSigPwr_GetReg_Wak_Pin3(&wakeupPinStatePwr_b);

        if( (retValPwr == E_OK) && (wakeupPinStatePwr_b == TRUE))
        {
            retval = TRUE;
        }
        #endif
    #endif

    return retval;
}
/* end of Example 1 */
// ================================================================================================


// ================================================================================================
/* Example 2: get stored WAK-pin event */
// ================================================================================================
static boolean rba_SyC_States_Cfg_Prv_RequestWait_Example2(void)
{
    /* variables */
    boolean        retval     = FALSE;
    Std_ReturnType retValPwr  = E_NOT_OK;

    /* Note: Example 2 is reading the Event-Registers of the Wakeup-Pins of e.g. CY327.
     * Wakeup cannot be missed because the rising-edge is stroed in the hardware.
     * rba_IoSigPwr is reading the hardware (and clear in hardware at the same time) and stores the Event in a variable.
     * So if Example 2 is used call also rba_IoExtCy327_SetReg_R_Wak#_Event(); in rba_SyC_States_Wait_OnLeave_Prolong_Hook() is needed!
     * The Example 2 can only used with the WAK-Pins, not with wakups from STC (StopCounter) or
     * internal CAN transceiver (e.g. of CY327).
     * Note: The usage of the WAK Pins 2 & 3 are commented out, because they are not available of CJ721 devices.
     */

    boolean        wakeupPinEventStatePwr_b;

    #ifndef RBA_SYC_NUM_WAK_PINS
        #error RBA_SYC_NUM_WAK_PINS is not defined. Check rba_SyC_Environment_Cfg.h and update your configuration.
    #else
        #if (RBA_SYC_NUM_WAK_PINS >= 1)
        /* WAK1 pin */
        retValPwr = rba_IoSigPwr_GetReg_R_Wak1_Event(&wakeupPinEventStatePwr_b);

        if( (retValPwr == E_OK) && (wakeupPinEventStatePwr_b == TRUE))
        {
            retval = TRUE;
        }
        #endif
        #if (RBA_SYC_NUM_WAK_PINS >= 2)
        /* WAK2 pin */
        retValPwr = rba_IoSigPwr_GetReg_R_Wak2_Event(&wakeupPinEventStatePwr_b);

        if( (retValPwr == E_OK) && (wakeupPinEventStatePwr_b == TRUE))
        {
            retval = TRUE;
        }
        #endif
        #if (RBA_SYC_NUM_WAK_PINS >= 3)
        /* WAK3 pin */
        retValPwr = rba_IoSigPwr_GetReg_R_Wak3_Event(&wakeupPinEventStatePwr_b);

        if( (retValPwr == E_OK) && (wakeupPinEventStatePwr_b == TRUE))
        {
            retval = TRUE;
        }
        #endif
    #endif

    return retval;
}
/* end of Example 2 */
// ================================================================================================


// ================================================================================================
/* Example 3: get stored wakeups (WAK-pins, StopCounter wakeup and CAN wakeup) */
// ================================================================================================
static boolean rba_SyC_States_Cfg_Prv_RequestWait_Example3(void)
{
    /* variables */
    boolean        retval     = FALSE;
    Std_ReturnType retValPwr  = E_NOT_OK;

    /* Important: Example 3 is using Wakeup-Registers of e.g. CY327. If in any callout of rba_SyC_States_Wait
     * these Wakeup-Registers are used, FIN_WAK has to be set after Prolong to avoid unwanted behaviour, e.g.
     * unwanted loops in the execution control.
     * So if Example 3 is used call also rba_IoSigPwr_SetReg_Fin_Wak(TRUE); in rba_SyC_States_Wait_OnLeave_Prolong_Hook()  is needed!
     * The Example 3 can be used with all Wakeup sources (including internal CAN transceiver of e.g. CY327).
     * Note: The usage of the WAK Pins 2 & 3 are commented out, because they are not available of CJ721 devices.
     */

    rba_IoSigPwr_stWakeUpSources_tu8 wakeupSourcePwr_u8;

    retValPwr = rba_IoSigPwr_ReadWakeUpSources(&wakeupSourcePwr_u8);

    /* WAK pins */
    #ifndef RBA_SYC_NUM_WAK_PINS
        #error RBA_SYC_NUM_WAK_PINS is not defined. Check rba_SyC_Environment_Cfg.h and update your configuration.
    #else
        #if (RBA_SYC_NUM_WAK_PINS >= 1)
        /* WAK1 pin */
        if( (retValPwr == E_OK) && (Bfx_TstBitMask_u8u8_u8(wakeupSourcePwr_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN1) == TRUE))
        {
            retval = TRUE;
        }
        #endif
        #if (RBA_SYC_NUM_WAK_PINS >= 2)
        /* WAK2 pin */
        if( (retValPwr == E_OK) && (Bfx_TstBitMask_u8u8_u8(wakeupSourcePwr_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN2) == TRUE))
        {
            retval = TRUE;
        }
        #endif
        #if (RBA_SYC_NUM_WAK_PINS >= 3)
        /* WAK3 pin */
        if( (retValPwr == E_OK) && (Bfx_TstBitMask_u8u8_u8(wakeupSourcePwr_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN3) == TRUE))
        {
            retval = TRUE;
        }
        #endif
    #endif

    /* StopCounter wakeup */
    if( (retValPwr == E_OK) && (Bfx_TstBitMask_u8u8_u8(wakeupSourcePwr_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_TIMER) == TRUE))
    {
        retval = TRUE;
    }

    /* CAN wakeup */
    if( (retValPwr == E_OK) && (Bfx_TstBitMask_u8u8_u8(wakeupSourcePwr_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_CAN) == TRUE))
    {
        retval = TRUE;
    }

    return retval;
}
// ================================================================================================


/**
 * @brief Callout from rba_SyC to indicate a request for state Wait.
 *
 * @return Condition for tranistion.
 * @retval TRUE: Wait is requested
 * @retval FALSE: Wait is not requested
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 *
 * The integrator can enter conditions when the statemachine shall
 * go back from PREPARE_SHUTDOWN to WAIT (via reset).
 * This callout can be useful e.g. to interrupt the preperation of shutdown when
 * a signal on a WAK pin is detected.
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_RequestWait(void)
{

    /* variables */
    boolean        retval     = FALSE;


    if (RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG == 1)
    {
        retval = rba_SyC_States_Cfg_Prv_RequestWait_Example1(); // get WAK-pins state directly
    }
    else if (RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG == 2)
    {
        retval = rba_SyC_States_Cfg_Prv_RequestWait_Example2(); // get stored WAK-pin event
    }
    else if (RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG == 3)
    {
        retval = rba_SyC_States_Cfg_Prv_RequestWait_Example3(); // get stored wakeups (WAK-pins, StopCounter wakeup and CAN wakeup)
    }
    else
    {
        // no more examples of this kind
    }


    /* other Examples are below this line */

    /* jump back to Wait if prolong is requested from software */
    /*
    if(rba_SyC_Wait_GetProlongRequest() == TRUE)
    {
        retval = TRUE;
    }
    // not forseen anymore remove it soon
    */

    /* Wait is requested by NWM */
//    if(NWM_...() == TRUE)
//    {
//        retval = TRUE;
//    }

    // Example to query ON-Pin
    if(RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG == 4)
    {
        /* the integrator can use below code-lines as example for BMW */
        /* to allow network communication at BMW jump back to Wait in case of CY327 ON-Pin is high */
        /* hint: BMW specific signal on ON-Pin: Wakeup + T15 after 500 ms if no T15 over CAN was received */
        /* hint: all other projects have T15 signal directly attached to ON-Pin. See also rba_SyC_States_RequestDrive() */

        //check T15 Debug possibility is not active
        if(rba_T15_Signal_GetDbgValidity()  != rba_T15_Signal_Valid_e)
        {
            boolean        onPinStatePwr_b;
            Std_ReturnType retValPwr  = E_NOT_OK;
            retValPwr = rba_IoSigPwr_GetReg_St(&onPinStatePwr_b);
            if((retValPwr == E_OK) && (onPinStatePwr_b == TRUE))      // alternative A1
            //if(onPinStatePwr_b == TRUE)                             // alternative A2
            //if(rba_T15_Signal_GetHWRaw() == rba_T15_stSignalOn_e)   // alternative B
            {
                retval = TRUE;
            }
            /*
             * Important hint: rba_IoSigPwr_GetReg_St() can be used here not to react in case it returns E_NOT_OK (alternative A2),
             * while rba_T15_Signal_GetHWRaw() (alternative B) returns rba_T15_stSignalOn_e in case of E_NOT_OK from Io-Stack.         *
             */
        }
    }


    /* fast switch off for tesetmode */
    /* This feature was requested by mail from Webel Kay (DGS-EC/EHT) and Kececi Hasan-Ferit (DGS-EC/ECA1)
     * in November 2011.
     * Note: this is a prototype implementation; as long as "testmode" is FALSE this should not harm
     * The integrator should remove it if it does not fit to the project.
     */
    if ((rba_T15_Signal_Get() == rba_T15_Signal_Off_e) && (testmode == TRUE))
    {
        retval = FALSE;
    }

    return retval;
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
