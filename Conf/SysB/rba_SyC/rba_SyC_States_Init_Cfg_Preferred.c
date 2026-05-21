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
* $Name______:rba_SyC_States_Init_Cfg_Preferred$
* $Variant___:AR40.6.0.0_PRE$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
 * @file rba_SyC_States_Init_Cfg_Preferred.c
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


#include "rba_SyC_Cfg_SchM.h"

#include "NvM.h"        // NvM_Readall()
#include "EcuM.h"       // EcuM_Rb_EcuMReadblockFinished()
#include "BswM_NvM.h"   // BswM_NvM_CurrentJobMode()


//#ifdef RBA_SYC_TESTING
//#include "TestCd_rba_SyC.h"
//#endif


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define INT_NVM_READALL_TIMEOUT_MS 600            //timeout after which is continued in initialization until NvM_ReadAll has not finished


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

       uint32  intNvMReadAllTimestamp_u32;                  // timestamp for timeout calculation of NvM_ReadAll operation
       uint32  intNvMReadAllLastStart_us_u32;               // Display when NvM_ReadAll was started in microseconds
/* MISRA RULE VIOLATION: Variables are read via debugger. */
static uint16  intNvMReadAllLastDuration_ms_u16;            // Display how long NvM_ReadAll took in milliseconds
/* MISRA RULE VIOLATION: Variables are read via debugger. */
static uint16  intNvMReadAllLastDuration_us_u16;            // Display how long NvM_ReadAll took in microseconds
/* MISRA RULE VIOLATION: Variables are read via debugger. */
static boolean intNvMReadAllTimeout_b = FALSE;              // TRUE = NvM_ReadAll timeout


#define RBA_SYC_START_SEC_VAR_INIT_8
#include "rba_SyC_Cfg_MemMap.h"
static boolean intNvMReadAllHasFinished_b   = FALSE;        // condition set to TRUE after NvM_ReadAll operation has finished
       boolean intNvMWriteAllHasFinished_b  = FALSE;        // condition set to TRUE after NvM_WriteAll operation has finished
	   /* workaround proposed by Rong Xiaoyu (DGS-EC/ESB3) */
	   //not used anymore//boolean intEepWriteFinished_b  = FALSE;        		// check if Eep Storage has been finished
	   /* workaround proposed by Rong Xiaoyu (DGS-EC/ESB3) */
static boolean intOsIniTaskFinished_b       = FALSE;        // TRUE = ASW initialization done
#define RBA_SYC_STOP_SEC_VAR_INIT_8
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
static uint8   intNvMReadAllCounter_u8;                     //counter how often ReadAll was finished
static uint8   intNvMErrorCounter_u8;                       //counter how often the callback was called with unexpected result
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

// =========================================================================================================
// Transition Callouts
// =========================================================================================================

// Initial transition condition
FUNC(boolean, AUTOMATIC) rba_SyC_States_Init_Init_Done(void)
{
    return TRUE;
}


// Transition condition from Startup1 to Startup2
FUNC(boolean, AUTOMATIC) rba_SyC_States_Init_Startup1_Done(void)
{
    boolean                   ret_b = FALSE;

    // check NvM_ReadAll condition
    if(intNvMReadAllHasFinished_b == TRUE)
    {
        ret_b = TRUE;
    }

    // calculate NvM_ReadAll duration
    if(intNvMReadAllHasFinished_b != TRUE)
    {
        intNvMReadAllLastDuration_ms_u16 = (uint16)MCU_RB_TIM1TICKS_TO_MS(Mcu_Rb_GetTIM1 - intNvMReadAllTimestamp_u32);
        intNvMReadAllLastDuration_us_u16 = (uint16)MCU_RB_TIM1TICKS_TO_US(Mcu_Rb_GetTIM1 - intNvMReadAllTimestamp_u32);
    }
    // calculate NvM_ReadAll timeout
    if((Mcu_Rb_GetTIM1 - intNvMReadAllTimestamp_u32) > MCU_RB_MS_TO_TIM1TICKS(INT_NVM_READALL_TIMEOUT_MS))
    {
        intNvMReadAllTimeout_b = TRUE;
        intNvMErrorCounter_u8++;
        ret_b = TRUE;
    }


    return ret_b;
}


// Transition condition from Startup2 to Startup3
FUNC(boolean, AUTOMATIC) rba_SyC_States_Init_Startup2_Done(void)
{
    return TRUE;
}


// Transition condition from Startup3 to normal operation
FUNC(boolean, AUTOMATIC) rba_SyC_States_Init_Startup3_Done(void)
{
    boolean retval_b = FALSE;

    /* check if OS_Ini task has finished */
    if(intOsIniTaskFinished_b == TRUE)
    {
        //rba_OsShell_SwitchTasklist(RBA_OSSHELL_ST_ASWON_E); //activate ASW cyclic tasks (PHASE3)
        //SchM_Switch_rba_SyC_rba_SyC_ModeDeclarationGroupPrototype(RTE_MODE_rba_SyC_ModeDeclarationGroup_rba_SyC_Mode_Wait);
        retval_b = TRUE;
    }

    return retval_b;
}


// =========================================================================================================
// Code for indication ASW initialization has finished
// =========================================================================================================


// function to be entered at the end of OS_Ini task by the integrator
void intIndicateOsIniHasFinished(void)
{
    intOsIniTaskFinished_b = TRUE;
}

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


// =========================================================================================================
// Code for receiving NvM multiblock information
// =========================================================================================================

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
/* MISRA RULE 8.8 VIOLATION: No header available. */
static uint8 intNvMWriteAllCounter_u8;                     //counter how often NvM_WriteAll was finished
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
/* MISRA RULE VIOLATION: Variables are read via debugger. */
static NvM_RequestResultType    intNvMReadAllLastResult;   //store the result of the last ReadAll operation
/* MISRA RULE VIOLATION: Variables are read via debugger. */
static NvM_RequestResultType    intNvMWriteAllLastResult;  //store the result of the last WriteAll operation
static enum {intNvmNotDone,intNvmReadAllFinished,intNvmWriteAllFinished}    intNvMMultiBlockState_en; //expected order of operations
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


// callback which must be configured in NvM
void intNvmMultiBlockOperationCallback (uint8 ServiceId, NvM_RequestResultType JobResult)
{
    // evaluation of parameters
    switch(ServiceId)
    {
        case NVM_SERVICE_ID_READ_ALL:
        {
            intNvMReadAllHasFinished_b = TRUE;
            intNvMReadAllCounter_u8++;
            intNvMReadAllLastDuration_ms_u16 = (uint16)MCU_RB_TIM1TICKS_TO_MS(Mcu_Rb_GetTIM1 - intNvMReadAllTimestamp_u32);
            intNvMReadAllLastDuration_us_u16 = (uint16)MCU_RB_TIM1TICKS_TO_US(Mcu_Rb_GetTIM1 - intNvMReadAllTimestamp_u32);
            intNvMReadAllLastResult = JobResult;
            EcuM_Rb_EcuMReadblockFinished(); //inform EcuM

            if(JobResult != NVM_REQ_OK)
            {
                intNvMErrorCounter_u8++;
            }
        }
        break;

        case NVM_SERVICE_ID_WRITE_ALL:
        {
            intNvMWriteAllHasFinished_b = TRUE;
            intNvMWriteAllCounter_u8++;
            intNvMWriteAllLastResult = JobResult;
            if(JobResult != NVM_REQ_OK)
            {
                intNvMErrorCounter_u8++;
            }
        }
        break;

        default:
        {
            //unkown or un-handled service id
        }
        break;
    } // end switch


    //inform BswM
    BswM_NvM_CurrentJobMode(ServiceId, JobResult);


    // Check expected behaviour:
    // 1. ReadAll  is called once in initialization      after PowerOn (not on other resets)
    // 2. WriteAll is called once in while shutting down after PowerOn (not on other resets)
    switch(intNvMMultiBlockState_en)
    {
        case intNvmNotDone:
        {
            if(ServiceId == NVM_SERVICE_ID_READ_ALL)
            {
                intNvMMultiBlockState_en = intNvmReadAllFinished;
            }
            else
            {
                intNvMErrorCounter_u8++;
            }
        }
        break;

        case intNvmReadAllFinished:
        {
            if((ServiceId == NVM_SERVICE_ID_WRITE_ALL) && (intNvMReadAllHasFinished_b == TRUE))
            {
                intNvMMultiBlockState_en = intNvmWriteAllFinished;
            }
            else
            {
                intNvMErrorCounter_u8++;
            }
        }
        break;

        case intNvmWriteAllFinished:
        {
            intNvMErrorCounter_u8++;
        }
        break;

        default:
        {
            intNvMErrorCounter_u8++;
        }
        break;
    } // end switch


    (void)(intNvMReadAllLastDuration_ms_u16);
    (void)(intNvMReadAllLastDuration_us_u16);
    (void)(intNvMReadAllTimeout_b);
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
* AR40.5.0.0; 1     23.07.2014 TSS1FE
*   Update for Delivery E07/2014 (Release)
* 
* AR40.5.0.0; 0     04.07.2014 EGN2FE
*   Delivery E07/2014 (Release)
*   (git 08414d0d7a4075aa1b089328d063def3de63e9c5)
* 
* AR40.5.0.0_PRE; 0     16.04.2014 TSS1FE
*   Delivery E04/2014 (PreRelease)
*   (git 7b9b1537a68fa80c6d3edeb420a94ebe0de85150)
* 
* AR40.4.0.0; 0     20.01.2014 TSS1FE
*   Delivery E01/2014
*   (git ed3d3949b41561dfe0ecc06b3b24f192a2be13ae)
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
