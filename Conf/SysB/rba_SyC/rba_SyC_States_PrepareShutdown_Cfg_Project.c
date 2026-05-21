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
* $Name______:rba_SyC_States_PrepareShutdown_Cfg_Project$
* $Variant___:AR40.6.0.0_PRE$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
 * \file rba_SyC_States_PrepareShutdown_Cfg_project.c
 * \brief Integration Code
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


/******************************************************************************************
 PREPARE SHUTDOWN hooks
 ******************************************************************************************/

#include "Rte_Main.h"   // Rte_Stop()
#include "EcuM.h"       // EcuM_Rb_UpdateNvMMirror()
#include "Dem.h"        // Dem_Shutdown()
#include "rba_T15.h"
#include "rba_Reset.h"
#include "gconf_sy_dat.h"
#include "NvM.h"        // NvM_WriteAll()

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/**
 * \brief Callout called once if PrepareShutdown is entered.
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
void rba_SyC_States_OnEnter_PrepareShutdown_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code

    Rte_Stop();
}

/**
 * \brief Callout called once if PrepareShutdown is left.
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
void rba_SyC_States_OnLeave_PrepareShutdown_Hook(void)
{
    if(    (intPostDriveCompleted == TRUE)
        && (rba_T15_Signal_Get() == rba_T15_Signal_On_e)
       )
    {
        #ifdef PREDRV_T15RST_SY
			#if(PREDRV_T15RST_SY == 1)
				rba_Reset_Request(RBA_SYC, RBA_SYC_RESET_T15, 44);
			#elif(PREDRV_T15RST_SY == 0)
			/* Do nothing */
			#endif
		#else
			#error "PREDRV_T15RST_SY not defined"
		#endif
    }
}

/**
 * \brief Callout called once if substate MainRelay is entered inside state PrepareShutdown.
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
void rba_SyC_States_PrepareShutdown_OnEnter_MainRelay_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code
}

/**
 * \brief Callout called once if substate MainRelay is left inside state PrepareShutdown.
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
void rba_SyC_States_PrepareShutdown_OnLeave_MainRelay_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code
}

/**
 * \brief Callout called once if substate Diagnosis is entered inside state PrepareShutdown.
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
void rba_SyC_States_PrepareShutdown_OnEnter_Diagnosis_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code
}

/**
 * \brief Callout called once if substate Diagnosis is left inside state PrepareShutdown.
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
void rba_SyC_States_PrepareShutdown_OnLeave_Diagnosis_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code

    /* shutdown some Autosar modules */
    EcuM_Rb_UpdateNvMMirror();
    Dem_Shutdown(); // TODO: call Bswm_RequestMode
}

/**
 * \brief Callout called once if substate Storage is entered inside state PrepareShutdown.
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
void rba_SyC_States_PrepareShutdown_OnEnter_Storage_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code
}

/**
 * \brief Callout called once if substate Storage is left inside state PrepareShutdown.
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
void rba_SyC_States_PrepareShutdown_OnLeave_Storage_Hook(void)
{
    // integrator can enter here VERY SHORT sequences of code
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
