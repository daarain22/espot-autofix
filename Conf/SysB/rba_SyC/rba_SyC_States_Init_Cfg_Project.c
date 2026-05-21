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
* $Name______:rba_SyC_States_Init_Cfg_Project$
* $Variant___:AR40.6.0.0_PRE$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
 * @file rba_SyC_States_Init_Cfg_Project.c
 * @brief Integration Code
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


#include "Dem.h"
#include "Dcm.h"


#include "rba_Reset.h"
#include "rba_T15.h"
#include "NvM.h"

#include "rba_IoSigPwr.h" // access to Stabi e.g. CY327 FIN_WAK

//#ifdef RBA_SYC_TESTING
//#include "TestCd_rba_SyC.h"
//#endif

#include "Rte_Main.h" //Rte_Start()

//#ifdef RBA_SYC_TESTING
/* external variables */
//#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
//#include "rba_SyC_Cfg_MemMap.h"
/* MISRA RULE 8.8 VIOLATION: This variable is only for demonstration purposes and can be removed by the integrator. */
//extern uint8 RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG; //description see: rba_SyC_States_Cfg_Project.c
//boolean RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG_initialzed_b;
//#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
//#include "rba_SyC_Cfg_MemMap.h"
//#endif

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/******************************************************************************************
 INIT hooks
 ******************************************************************************************/

void rba_SyC_States_Init_OnEnter_Startup1_Hook(void)
{
/*
#ifdef RBA_SYC_TESTING

    // set default example to 3 to run TC_21 and a POWER_ON_INIT_8 section is not available
    {
        if(RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG_initialzed_b == FALSE)
        {
            RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG = 3;
            RBA_SYC_STATESTRANSITIONS_REQUESTWAIT_EXAMPLE_CFG_initialzed_b = TRUE;
        }
    }

    TestCd_rba_SyC_States_10ms(); // needed for TC_12
#endif
*/
    intNvMReadAllTimestamp_u32 = Mcu_Rb_GetTIM1;
    intNvMReadAllLastStart_us_u32 = MCU_RB_TIM1TICKS_TO_US(intNvMReadAllTimestamp_u32);
    NvM_ReadAll();
}

void rba_SyC_States_Init_OnLeave_Startup1_Hook(void)
{
/*
#ifdef RBA_SYC_TESTING
    TestCd_rba_SyC_States_10ms(); // needed for TC_12
#endif
*/
}

void rba_SyC_States_Init_OnEnter_Startup2_Hook(void)
{
/*
#ifdef RBA_SYC_TESTING
    TestCd_rba_SyC_States_10ms(); // needed for TC_12
#endif
*/
    Dem_Init();
    Dcm_Init();
    rba_SyC_Init5();
}

void rba_SyC_States_Init_OnLeave_Startup2_Hook(void)
{
/*
#ifdef RBA_SYC_TESTING
    TestCd_rba_SyC_States_10ms(); // needed for TC_12
#endif
*/
    Rte_Start();
    //rba_OsShell_SwitchTasklist(PHASE2); //activate OS_Ini task (PHASE2)
}

void rba_SyC_States_Init_OnEnter_Startup3_Hook(void)
{
/*
#ifdef RBA_SYC_TESTING
    TestCd_rba_SyC_States_10ms(); // needed for TC_12
#endif
*/
}

void rba_SyC_States_Init_OnLeave_Startup3_Hook(void)
{
/*
#ifdef RBA_SYC_TESTING
    TestCd_rba_SyC_States_10ms(); // needed for TC_12
#endif
*/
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

