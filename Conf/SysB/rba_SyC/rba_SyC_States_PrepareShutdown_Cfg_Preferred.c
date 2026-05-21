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
* $Name______:rba_SyC_States_PrepareShutdown_Cfg_Preferred$
* $Variant___:AR40.6.0.0_PRE$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
 * @file rba_SyC_States_PrepareDrive_cfg_Project.c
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


#include "rba_MRly.h"       // on-request (check if Main-Relay has finished its operation before we enter shutdown)

// MEDC17 legacy headers
#ifdef RBA_SYC_ENV_DGS
#include "common.h"
#include "Eep.h"
#include "dsm.h"
#endif


//#ifdef RBA_SYC_TESTING
/* header for tests */
//#include "TestCd_rba_SyC.h"
/* hint: remove this include for real projects, otherwise only simulation components instead of real Dsm, Eep, NwM and MRly are used! */
//#endif




#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

// =========================================================================================================
// Transition Callouts
// =========================================================================================================

/**
 * \brief
 * \param
 * \retval
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_Init_Done(void)
{
    return TRUE;
}


/**
 * \brief
 * \param
 * \retval
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_MainRelay_Done(void)
{
    boolean retval = FALSE;

    retval =  rba_MRly_OnRequest_Finished();
    return retval;
}


/**
 * \brief
 * \param
 * \retval
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_Diagnosis_Done(void)
{
    boolean retval = FALSE;

#if defined(RBA_SYC_ENV_DGS)
    /* check DSM is finished */
    if(DSM_PreDrive_End() != 0U)
    {
        retval = TRUE;
    }
#else
    retval = TRUE;
#endif

    return retval;
}


/**
 * \brief
 * \param
 * \retval
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_Storage_Done(void)
{
    boolean retval = FALSE;

#if defined(RBA_SYC_ENV_DGS)
    /* check EEP and NvM are finished */
    if(Eep_PreDrive_End() != FALSE)
    {
	retval = TRUE;
    }
#else
#warning No query for Eep or NvM in rba_SyC_States_PrepareShutdown_Storage_Done
    retval = TRUE;
#endif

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
* AR40.5.0.0; 1     23.07.2014 TSS1FE
*   Update for Delivery E07/2014 (Release)
* 
* AR40.5.0.0; 0     04.07.2014 EGN2FE
*   Delivery E07/2014 (Release)
*   (git 08414d0d7a4075aa1b089328d063def3de63e9c5)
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
