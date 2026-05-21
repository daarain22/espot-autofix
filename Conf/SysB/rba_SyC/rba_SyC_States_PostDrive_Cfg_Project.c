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
* $Name______:rba_SyC_States_PostDrive_Cfg_Project$
* $Variant___:AR40.6.0.0_PRE$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
 * @file rba_SyC_States_PostDrive_Cfg_Project.c
 * @brief Integration Code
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


/******************************************************************************************
 POSTDRIVE hooks
 ******************************************************************************************/

/* MEDC17 headers */
#if defined(RBA_SYC_ENV_DGS)
#include "common.h"
#include "std_type.h" // needed by epm.h
#include "epm.h"
extern sint16 Epm_nEng; //needed as 'Epm_nEng' undeclared
#endif

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/**
 * \brief Callout called once on tranition from substate Delay to substate Network of state PostDrive.
 *
 * \image html rba_SyC_PostDriveRestart.png
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
void rba_SyC_States_PostDrive_OnTransition_Delay2Network_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code
}


/**
 * \brief Callout called in PostDrive to disable timout machnism.
 *
 * \retval TRUE Timeout in PostDrive is disabled
 * \retval FALSE Timeout in PostDrive is enabled
 *
 * \note Everytime the the return of this callout go from TRUE to FALSE
 * the time for the timeout starts from beginning.
 *
 * Here the integrator can enter VERY SHORT sequences of code.
 *
 * \warning This is NOT a place to implement fucntionality which belongs to an other component.
 * Other components shall read and evaluate states and state changed inside thier component.
 * This callout is only to instert some glue-code if necessary.
 * If this callout is missused it will be removed in future deliveries.
 */
boolean rba_SyC_States_PostDrive_TimeoutDisableCondition(void)
{
    boolean retVal_b;

    /* default statement */
    retVal_b = FALSE;

#if defined(RBA_SYC_ENV_DGS)
    //Platform: Disable timeout mechanism in PostDrive if engine revolution is not zero
    if(Epm_nEng != ENG_N_ZERO)
    {
        retVal_b = TRUE;
    }
#endif

    return retVal_b;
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
