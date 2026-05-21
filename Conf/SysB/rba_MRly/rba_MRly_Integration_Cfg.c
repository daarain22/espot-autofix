/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_MRly$
* $Class_____:C$
* $Name______:rba_MRly_Integration_Cfg$
* $Variant___:AR40.6.0.0_PRE$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/**
 * @rba_comp rba_MRly_Integration
 * @ingroup rba_MRly
 * @{
 */

/*
 ***********************************************************************************************************************
 * INTEGRATION HINTS:
 * ------------------
 * The content of this file is divided into two different sections:
 * 1. Section "PREFERRED": Settings in this section are typically used by the most projects.
 * 2. Section "PROJECT"  : Settings in this section are can only be set by projects.
 *
 ***********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */


// Check version
#include "rba_MRly.h"
#if ( (!defined(RBA_MRLY_SW_MAJOR_VERSION)) || (!defined(RBA_MRLY_SW_MINOR_VERSION)) || (!defined(RBA_MRLY_SW_PATCH_VERSION)) )
    #error "rba_MRly version information missing or incomplete"
#else
    #if ( (RBA_MRLY_SW_MAJOR_VERSION != 7) || (RBA_MRLY_SW_MINOR_VERSION != 0) || (RBA_MRLY_SW_PATCH_VERSION < 0) )
        #error "rba_MRly version mismatch between component and configuration"
    #endif
#endif

#include "rba_MRly_Prv.h"

#include "rba_Syc.h"                    /* Get SyC state */
#include "rba_T15.h"

/*
 ***********************************************************************************************************************
 * Begin section: PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED
 ***********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************
 * End section: PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED -- PREFERRED
 ***********************************************************************************************************************
 */



/*
 ***********************************************************************************************************************
 * Begin section: PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT
 ***********************************************************************************************************************
 */



#define RBA_MRLY_START_SEC_VAR_INIT_32
#include RBA_MRLY_MEMMAP_H

/* Battery Voltage for testing purpose [mV/20] */
/*MISRA RULE 8.8 VIOLATION: Variable is used in TestCD for debugging. */
//VAR(uint32, AUTOMATIC) rba_MRly_Sens_Measd_uBattTest = 475;

#define RBA_MRLY_STOP_SEC_VAR_INIT_32
#include RBA_MRLY_MEMMAP_H



#define RBA_MRLY_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H

/** Main relay switch behaviour for testing purpose */
/*MISRA RULE 8.8 VIOLATION: Variable is used in TestCD for debugging. */
//volatile VAR(rba_MRly_Ctrl_States_ten, AUTOMATIC) TestCd_rba_MRly_Ctlr_SwitchBehaviour_en = rba_MRly_Ctrl_Close_e;

#define RBA_MRLY_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H


/*
 ***********************************************************************************************************************
 * Callouts for rba_MRly_Ctrl
 ***********************************************************************************************************************
 */


#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H


/*NOTE : The following callout is relevant only if MRly Switch Behavior parameter configured as "DEPENDS ON CALLOUT"*/

/**
 * @brief   Configuration if main relay shall be closed in Ini
 *
 * Callout will be evaluated in initialization. Callout won't be evaluated if PbConfig of rba_MRly_Ctrl_SwitchBehaviour is set to rba_MRly_Cfg_Ctrl_AlwaysOn_e.
 * In this case the main relay is closed always. If callout returns rba_MRly_Ctrl_Open_e the main relay will be opened. If callout returns rba_MRly_Ctrl_Close_e the main relay will be closed.
 *
 * @rba_example
 * First example: Main relay should be closed in "PreDrive" (SyC_swtPreDrv == 1)
 * @code
 * FUNC(rba_MRly_Ctrl_States_ten, AUTOMATIC) rba_MRly_Ctrl_Callout_State_Ini(void)
 * {
 *    return rba_MRly_Ctrl_Close_e;
 * }
 * @endcode
 * Second example: Main relay should be open in "PreDrive" (SyC_swtPreDrv == 0)
 * @code
 * FUNC(rba_MRly_Ctrl_States_ten, AUTOMATIC) rba_MRly_Ctrl_Callout_State_Ini(void)
 * {
 *    return rba_MRly_Ctrl_Open_e;
 * }
 * @endcode
 *
 */
FUNC(rba_MRly_Ctrl_States_ten, AUTOMATIC) rba_MRly_Ctrl_Callout_State_Ini(void)
{
    rba_MRly_Ctrl_States_ten _retVal_en;
    rba_T15_Signal_Status_ten signalstate_en;

    signalstate_en = rba_T15_Signal_Get();
    /* Close the main relay if T15 is detected as ON
     * Use HW undebounced for CY32X to avoid problems with software debouncing */
    if (signalstate_en == rba_T15_Signal_On_e)
    {
        _retVal_en = rba_MRly_Ctrl_Close_e;
    }
    else
    {
        _retVal_en = rba_MRly_Ctrl_Open_e;
    }

    return _retVal_en;
}



/*NOTE : The following callout is relevant only if MRly Switch Behavior parameter configured as "DEPENDS ON CALLOUT"*/

/**
 * @brief   Configuration to close/open main relay during cyclical execution
 *
 * Callout will be evaluated during 10ms raster. Callout won't be evaluated if PbConfig of rba_MRly_Ctrl_SwitchBehaviour is set to rba_MRly_Cfg_Ctrl_AlwaysOn_e. In this case the main
 * relay is closed always.
 *
 * @rba_example
 * First example: Main relay should be closed in "PreDrive" (SyC_swtPreDrv == 1)
 * @code
 * FUNC(rba_MRly_Ctrl_States_ten, AUTOMATIC) rba_MRly_Ctrl_Callout_State(void)
 * {
 *     // Open main relay if Prepare Shutdown is active or if ShutDown is active
 *     if ((rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_PREPARE_SHUTDOWN) ||
 *         (rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_SHUTDOWN) )
 *     {
 *         return rba_MRly_Ctrl_Open_e;
 *     }
 *     else
 *     {
 *     return rba_MRly_Ctrl_Close_e;
 *     }
 * }
 *
 * @endcode
 * Second example: Main relay should be open in "PreDrive" (SyC_swtPreDrv == 0)
 * @code
 * FUNC(rba_MRly_Ctrl_States_ten, AUTOMATIC) rba_MRly_Ctrl_Callout_State(void)
 * {
 *     // Open main relay if Wait is active or if Prepare Shutdown is active or if ShutDown is active
 *     if ((rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_PREPARE_SHUTDOWN) ||
 *         (rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_SHUTDOWN) ||
 *         (rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_INIT)||
 *         (rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_WAIT))
 *     {
 *         return rba_MRly_Ctrl_Open_e;
 *     }
 *     else
 *     {
 *         return rba_MRly_Ctrl_Close_e;
 *     }
 * }
 *
 * @endcode
 */
FUNC(rba_MRly_Ctrl_States_ten, AUTOMATIC) rba_MRly_Ctrl_Callout_State(void)
{
    // Open main relay if Wait is active or if Prepare Shutdown is active or if ShutDown is active
    if ((rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_PREPARE_SHUTDOWN) ||
        (rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_SHUTDOWN) ||
        (rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_WAIT) )
    {
        return rba_MRly_Ctrl_Open_e;
    }
    else
    {
        return rba_MRly_Ctrl_Close_e;
    }
}

/*
 ***********************************************************************************************************************
 * Callouts for rba_Mrly_Sens_Measd
 ***********************************************************************************************************************
 */

/**
 * Get battery voltage measured after the main relay. Ensure consitency of returned value.
 * @return 	Battery voltage as uint32 value [mV/20].\n
 * IntVal = 1/20 * PhysVal [mV] \n
 * @rba_example
 * @code
 * extern sint16 BattU_uSens;
 * 
 * FUNC(uint32, AUTOMATIC) rba_MRly_Sens_Measd_GetBatteryVoltage(void)
 * {
 *		uint32 voltage;
 * 	
 *  	if (BattU_uSens < 0)
 * 		{
 * 			voltage = 0;
 * 		}
 * 		else
 * 		{
 * 			voltage = (uint32) BattU_uSens;
 * 		}
 * 
 * 		return voltage;
 * 	}
 *
 * @endcode
 */
extern sint16 BattU_uSens;
FUNC(uint32, AUTOMATIC) rba_MRly_Sens_Measd_GetBatteryVoltage(void)
{
    uint32 voltage;
 	
    if (BattU_uSens < 0)
    {
        voltage = 0;
    }
    else
    {
        voltage = (uint32) BattU_uSens;
    }
 
    return voltage;
}

#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

/*
 ***********************************************************************************************************************
 * End section: PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT -- PROJECT
 ***********************************************************************************************************************
 */

//! @}

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
