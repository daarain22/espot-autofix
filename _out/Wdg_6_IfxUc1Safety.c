/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "Wdg_6_IfxUc1Safety.h"
#include "Wdg.h"

#if (!defined(WDG_6_IFXUC1SAFETY_AR_RELEASE_MAJOR_VERSION) || (WDG_6_IFXUC1SAFETY_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(WDG_6_IFXUC1SAFETY_AR_RELEASE_MINOR_VERSION) || (WDG_6_IFXUC1SAFETY_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#if (!defined(WDG_6_IFXUC1SAFETY_SW_MAJOR_VERSION)         || (WDG_6_IFXUC1SAFETY_SW_MAJOR_VERSION         != 4))
    #error "WDG version undefined or mismatched"
#endif
#if (!defined(WDG_6_IFXUC1SAFETY_SW_MINOR_VERSION)         || (WDG_6_IFXUC1SAFETY_SW_MINOR_VERSION         != 0))
    #error "WDG version undefined or mismatched"
#endif

#include "rba_Reg.h"
#include RBA_REG_SCU_H

#include "rba_Gtm.h"
#if (!defined(RBA_GTM_AR_RELEASE_MAJOR_VERSION) || (RBA_GTM_AR_RELEASE_MAJOR_VERSION != WDG_6_IFXUC1SAFETY_AR_RELEASE_MAJOR_VERSION))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(RBA_GTM_AR_RELEASE_MINOR_VERSION) || (RBA_GTM_AR_RELEASE_MINOR_VERSION != WDG_6_IFXUC1SAFETY_AR_RELEASE_MINOR_VERSION))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#if (WDG_6_IFXUC1SAFETY_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != WDG_6_IFXUC1SAFETY_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != WDG_6_IFXUC1SAFETY_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Globals
 *-------------------------------------------------------------------------------------------------------------------*/
#define  RBA_WDGIFX_START_SEC_VAR_CLEARED_16BIT
#include RBA_WDGIFX_MEMMAP_H
uint16 				Wdg_6_IfxUc1Safety_TriggerCtr;
uint16 				Wdg_6_IfxUc1Safety_TriggerFreq;
#define  RBA_WDGIFX_STOP_SEC_VAR_CLEARED_16BIT
#include RBA_WDGIFX_MEMMAP_H

#define  RBA_WDGIFX_START_SEC_VAR_CLEARED_8BIT
#include RBA_WDGIFX_MEMMAP_H
uint8 Wdg_6_IfxUc1SafetyState_b;
#define  RBA_WDGIFX_STOP_SEC_VAR_CLEARED_8BIT
#include RBA_WDGIFX_MEMMAP_H

#define  RBA_WDGIFX_START_SEC_VAR_CLEARED_16BIT
#include RBA_WDGIFX_MEMMAP_H
WdgIf_ModeType  	Wdg_6_IfxUc1Safety_Mode;
const Wdg_6_IfxUc1Safety_ConfigType *Wdg_6_IfxUc1Safety_ConfigPtr;
#define  RBA_WDGIFX_STOP_SEC_VAR_CLEARED_16BIT
#include RBA_WDGIFX_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define  RBA_WDGIFX_START_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H

#if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_OFF)
  static Std_ReturnType Wdg_6_IfxUc1Safety_GtmTom_Prv(uint16 Wdg_Ticks);
#endif

#if (WDG_6_IFXUC1SAFETY_CFG_VERSION_INFO_API == STD_ON)
/*!
 ***************************************************************************************************
 * \brief Shall return the version information about this module
 *
 * \param[out] Pointer to where to store the version information
 *
 * \note API available only if enabled @ precompile time - WDG068
 *       WDG099 not applicable
 *
 * \retval None
 ***************************************************************************************************
 */
void Wdg_6_IfxUc1Safety_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
{
    /* WDG067 */
    VersionInfoPtr->vendorID = WDG_6_IFXUC1SAFETY_VENDOR_ID;
    VersionInfoPtr->moduleID = WDG_6_IFXUC1SAFETY_MODULE_ID;
#if (STD_TYPES_AR_RELEASE_MAJOR_VERSION == WDG_CONST_THREE)
    VersionInfoPtr->instanceID = WDG_6_IFXUC1SAFETY_INSTANCE_ID;
#endif
    VersionInfoPtr->sw_major_version = WDG_6_IFXUC1SAFETY_SW_MAJOR_VERSION;
    VersionInfoPtr->sw_minor_version = WDG_6_IFXUC1SAFETY_SW_MINOR_VERSION;
    VersionInfoPtr->sw_patch_version = WDG_6_IFXUC1SAFETY_SW_PATCH_VERSION;
}
#endif


/*!
 ***************************************************************************************************
 * \brief Init function for the wgd driver
 *
 * \param[in] None. (may be added if Post build selectable feature is implemented)
 *
 * \note   NA
 *
 * \retval  None
 *
 ***************************************************************************************************
 */

void Wdg_6_IfxUc1Safety_Init(const Wdg_6_IfxUc1Safety_ConfigType *ConfigPtr)
{
    uint8   Wdg_stResult_b;
    Std_ReturnType Wdg_Ret = E_NOT_OK;
    /* To avoid unused parameter compiler warning */
    #if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_OFF)
        uint16  Wdg_TriggerFreqTicks;
    #endif
    Wdg_stResult_b = WDG_CONST_ZERO;
    Wdg_6_IfxUc1SafetyState_b = WDG_UNINIT;
    /* Assign the pointer passed by the ECUM */
    Wdg_6_IfxUc1Safety_ConfigPtr = ConfigPtr;
/* DET check for NULL pointer */	
#if (WDG_6_IFXUC1SAFETY_CFG_DEV_ERROR_DETECT == STD_ON)
        if (Wdg_6_IfxUc1Safety_ConfigPtr == NULL_PTR)
        {

			(void) Det_ReportError(WDG_6_IFXUC1SAFETY_MODULE_ID, WDG_6_IFXUC1SAFETY_INSTANCE_ID, WDG_6_IFXUC1SAFETY_INIT_SRV_ID, WDG_E_PARAM_CONFIG);

			return;
        }
		else
		{
		    // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
		}
#endif
	
	#if (WDG_6_IFXUC1SAFETY_CFG_DISABLE_ALLOW == STD_ON)
		#error "Watchdog Disabling is not allowed. Correct the configuration tag 'WDG_CFG_DISABLE_ALLOW' "
	#elif (WDG_6_IFXUC1SAFETY_CFG_DISABLE_ALLOW == STD_OFF)

    Wdg_6_IfxUc1Safety_Mode = Wdg_6_IfxUc1Safety_ConfigPtr->WdgDefaultMode;

    if (Wdg_6_IfxUc1Safety_Mode == WDGIF_OFF_MODE)
    {
        /*---------------------
         * This mode is not be allowed for safety critical systems. In this case, the Wdg module has
         * to be configured to prevent switching to this mode. - WDG025
         *---------------------*/


        /* indicate that switching the mode was not possible */
        Wdg_stResult_b = WDG_CONST_ZERO;

    }
    else
    {
        if(Wdg_6_IfxUc1Safety_Mode == WDGIF_SLOW_MODE)
        {
            /* init global variables */
            Wdg_6_IfxUc1Safety_TriggerFreq = Wdg_6_IfxUc1Safety_ConfigPtr->PtrToWdgSlowMode->TriggerFreq_u16 / WDG_CONST_THREE;
            Wdg_6_IfxUc1Safety_TriggerCtr = WDG_CONST_ZERO;
            #if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_OFF)
                Wdg_TriggerFreqTicks = Wdg_6_IfxUc1Safety_ConfigPtr->PtrToWdgSlowMode->TriggerFreq_ticks_u16;
            #endif
            Wdg_stResult_b = WDG_CONST_ONE;
        }
        else if (Wdg_6_IfxUc1Safety_Mode == WDGIF_FAST_MODE)
        {
            /* init global variables */
            Wdg_6_IfxUc1Safety_TriggerFreq = Wdg_6_IfxUc1Safety_ConfigPtr->PtrToWdgFastMode->TriggerFreq_u16 / WDG_CONST_THREE;
            Wdg_6_IfxUc1Safety_TriggerCtr = WDG_CONST_ZERO;
            #if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_OFF)
                 Wdg_TriggerFreqTicks = Wdg_6_IfxUc1Safety_ConfigPtr->PtrToWdgFastMode->TriggerFreq_ticks_u16;
            #endif
            Wdg_stResult_b = WDG_CONST_ONE;
        }
        else
        {
            // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
        }

        if (Wdg_stResult_b == WDG_CONST_ONE)
        {
        #if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_OFF)
            Wdg_Ret = Wdg_6_IfxUc1Safety_GtmTom_Prv(Wdg_TriggerFreqTicks);
            #if (WDG_6_IFXUC1SAFETY_CFG_DEV_ERROR_DETECT == STD_ON)
                if (Wdg_Ret == E_NOT_OK)
                {
                   /* Raise the development error if the return value is E_NOT_OK */
                   (void) Det_ReportError(WDG_6_IFXUC1SAFETY_MODULE_ID, WDG_6_IFXUC1SAFETY_INSTANCE_ID, WDG_6_IFXUC1SAFETY_INIT_SRV_ID, WDG_E_PARAM_CONFIG);
                   return;
                }
            #endif
        #endif

            WDG_6_IFXUC1SAFETY_PARAM_UNUSED(Wdg_Ret);

            /* Configure the hw WDT with the initial timeout */
            rba_WdgIfx_InitSetHwTimeout(RBA_WDGIFX_SAFETY_WDT, WDG_6_IFXUC1SAFETY_CFG_INIT_TIMEOUT);

            /* Calculate the new trigger counter value */
            Wdg_6_IfxUc1Safety_TriggerCtr = WDG_6_IFXUC1SAFETY_CFG_INIT_TIMEOUT/Wdg_6_IfxUc1Safety_TriggerFreq;

        }
		else
		{
		    // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
		}

    }

    #if (WDG_6_IFXUC1SAFETY_CFG_DEV_ERROR_DETECT == STD_ON)
        if (Wdg_stResult_b == WDG_CONST_ZERO)
        {
            Wdg_6_IfxUc1SafetyState_b = WDG_UNINIT;
        }
        else
        {
            Wdg_6_IfxUc1SafetyState_b = WDG_IDLE;
        }
    #endif

#endif

}


/*!
 ***************************************************************************************************
 * \brief Shall switch the Wdg driver from the current mode into the mode given by the argument Mode
 *
 * \param[in] Mode  Mode into which the Wdg driver must be switched to.
 *                  Possible modes:
 *                      WDGIF_OFF_MODE
 *                      WDGIF_SLOW_MODE
 *                      WDGIF_FAST_MODE
 *
 * \note    Some description about DET responses
 *
 * \retval E_OK     Mode switch has been executed completely and successfully
 * \retval E_NOT_OK Switching of the wdg module and hardware into the requested mode was not possible
 *
 * \example
 * \code
 * void main(void)
 * {
 *      Std_ReturnType ModeSwitch;
 *      ModeSwitch = Wdg_SetMode(WDGIF_FAST_MODE);
 * }
 * \endcode
 ***************************************************************************************************
 */
Std_ReturnType Wdg_6_IfxUc1Safety_SetMode(WdgIf_ModeType Mode)
{

    WdgIf_ModeType Wdg_CurrentMode;
	uint32      Wdg_TimeOut_u32;
	uint16		Wdg_TriggerCtr_w;
	uint16		Wdg_TriggerFreq_w;
    #if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_OFF)
        uint16  Wdg_TriggerFreqTicks;
    #endif
    uint8       Wdg_stResult_b;             /* Return status */
    Std_ReturnType Wdg_Ret = E_NOT_OK;
    Wdg_stResult_b = WDG_CONST_ZERO;
	
/* DET check for Wdg internal state */
#if (WDG_6_IFXUC1SAFETY_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Wdg_6_IfxUc1SafetyState_b != WDG_IDLE)
    {

        /* Watchdog is not in IDLE state, do not allow mode switching and report error - WDG017 */
        (void) Det_ReportError(WDG_6_IFXUC1SAFETY_MODULE_ID, WDG_6_IFXUC1SAFETY_INSTANCE_ID, WDG_6_IFXUC1SAFETY_SET_MODE_SRV_ID, WDG_E_DRIVER_STATE);
		return E_NOT_OK;
    }
	else
	{
	    // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
	}



    /* Check if the new mode is within the allowed modes - WDG091 */
    if ((Mode != WDGIF_OFF_MODE) && (Mode != WDGIF_SLOW_MODE) && (Mode != WDGIF_FAST_MODE))
    {
        (void) Det_ReportError(WDG_6_IFXUC1SAFETY_MODULE_ID, WDG_6_IFXUC1SAFETY_INSTANCE_ID, WDG_6_IFXUC1SAFETY_SET_MODE_SRV_ID, WDG_E_PARAM_MODE);
		return E_NOT_OK;
    }
	else
	{
	    // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
	}
    /* Put the status of the Wdg module into busy state - WDG018 */
    Wdg_6_IfxUc1SafetyState_b = WDG_BUSY;
#endif

#if (WDG_6_IFXUC1SAFETY_CFG_DISABLE_ALLOW == STD_ON)
    #error "Watchdog Disabling is not allowed. Correct the configuration tag 'WDG_CFG_DISABLE_ALLOW' "
#elif (WDG_6_IFXUC1SAFETY_CFG_DISABLE_ALLOW == STD_OFF)

    /* Set the watchdog in the desired mode - WDG160 */
    if (Mode == WDGIF_OFF_MODE)
    {
        /* indicate that switching the mode was not possible */
        Wdg_stResult_b = WDG_CONST_ZERO;
    }
    else if( Mode == WDGIF_SLOW_MODE )
    {
        /*---------------------
         * Triggering the watchdog hardware has to be done with a long timeout period.
         * This mode is used in special cases where toggle mode of the Wdg has to be used.
         *---------------------*/
        Wdg_TriggerFreq_w = Wdg_6_IfxUc1Safety_TriggerFreq;
		Wdg_TriggerCtr_w = Wdg_6_IfxUc1Safety_TriggerCtr;
		Wdg_CurrentMode = Wdg_6_IfxUc1Safety_Mode;
        

        #if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_OFF)
            Wdg_TriggerFreqTicks = Wdg_6_IfxUc1Safety_ConfigPtr->PtrToWdgSlowMode->TriggerFreq_ticks_u16;
            Wdg_Ret = Wdg_6_IfxUc1Safety_GtmTom_Prv(Wdg_TriggerFreqTicks);
            #if (WDG_6_IFXUC1SAFETY_CFG_DEV_ERROR_DETECT == STD_ON)
                if (Wdg_Ret == E_NOT_OK)
                {

                    /* Raise the development error if the return value is E_NOT_OK */
                   (void) Det_ReportError(WDG_6_IFXUC1SAFETY_MODULE_ID, WDG_6_IFXUC1SAFETY_INSTANCE_ID, WDG_6_IFXUC1SAFETY_SET_MODE_SRV_ID, WDG_E_PARAM_MODE);
                   return E_NOT_OK;

                }
            #endif
        #endif

        WDG_6_IFXUC1SAFETY_PARAM_UNUSED(Wdg_Ret);

        /* Configure the hw WDT with the new timeout - 3 x IsrTriggerFrequency */
        Wdg_TimeOut_u32 = Wdg_6_IfxUc1Safety_ConfigPtr->PtrToWdgSlowMode->TriggerFreq_u16;
        //Wdg_TimeOut_u32 = Wdg_TimeOut_u32 >> 1;
        if (Wdg_TimeOut_u32 > WDG_CONST_MAX_VAL_32)
        {
            Wdg_TimeOut_u32 = WDG_CONST_MAX_VAL_32;
        }
		else
		{
		    // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
		}
		rba_WdgIfx_SetHwTimeout(RBA_WDGIFX_SAFETY_WDT, (uint16)Wdg_TimeOut_u32);

		/* Store mode and trigger info in static variable */
		Wdg_6_IfxUc1Safety_Mode = WDGIF_SLOW_MODE;
		Wdg_6_IfxUc1Safety_TriggerFreq = Wdg_6_IfxUc1Safety_ConfigPtr->PtrToWdgSlowMode->TriggerFreq_u16 / WDG_CONST_THREE;

		/* Calculate the new trigger counter value */
		/* Remaining timeout = Trigger counter * Mode Timer value */
		Wdg_TimeOut_u32 = (uint32)Wdg_TriggerCtr_w * Wdg_TriggerFreq_w;
		if (Wdg_TimeOut_u32 > WDG_CONST_MAX_VAL_32)
		{
			Wdg_TimeOut_u32 = WDG_CONST_MAX_VAL_32;
		}
		else
		{
		    // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
		}
		Wdg_6_IfxUc1Safety_SetTriggerCondition((uint16)Wdg_TimeOut_u32);


        Wdg_stResult_b = WDG_CONST_ONE;
        WDG_6_IFXUC1SAFETY_PARAM_UNUSED(Wdg_CurrentMode);
    }
    else if( Mode == WDGIF_FAST_MODE )
    {
        /*---------------------
         * Triggering the watchdog hardware has to be done with a short timeout period.
         * This mode is used during the normal run of the ECU after Ini.
         *---------------------*/
        Wdg_TriggerFreq_w = Wdg_6_IfxUc1Safety_TriggerFreq;
		Wdg_TriggerCtr_w = Wdg_6_IfxUc1Safety_TriggerCtr;
		Wdg_CurrentMode = Wdg_6_IfxUc1Safety_Mode;

        #if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_OFF)
            Wdg_TriggerFreqTicks = Wdg_6_IfxUc1Safety_ConfigPtr->PtrToWdgFastMode->TriggerFreq_ticks_u16;
            Wdg_Ret = Wdg_6_IfxUc1Safety_GtmTom_Prv(Wdg_TriggerFreqTicks);
            #if (WDG_6_IFXUC1SAFETY_CFG_DEV_ERROR_DETECT == STD_ON)
                if (Wdg_Ret == E_NOT_OK)
                {

                   /* Raise the development error if the return value is E_NOT_OK */
                   (void) Det_ReportError(WDG_6_IFXUC1SAFETY_MODULE_ID, WDG_6_IFXUC1SAFETY_INSTANCE_ID, WDG_6_IFXUC1SAFETY_SET_MODE_SRV_ID, WDG_E_PARAM_MODE);
                   return E_NOT_OK;

                }
            #endif
        #endif

        WDG_6_IFXUC1SAFETY_PARAM_UNUSED(Wdg_Ret);

        /* Configure the hw WDT with the new timeout - 3 x IsrTriggerFrequency */
        Wdg_TimeOut_u32 = Wdg_6_IfxUc1Safety_ConfigPtr->PtrToWdgFastMode->TriggerFreq_u16;
        //Wdg_TimeOut_u32 = Wdg_TimeOut_u32 >> 1;
        if (Wdg_TimeOut_u32 > WDG_CONST_MAX_VAL_32)
        {
            Wdg_TimeOut_u32 = WDG_CONST_MAX_VAL_32;
        }
		else
		{
		    // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
		}
		rba_WdgIfx_SetHwTimeout(RBA_WDGIFX_SAFETY_WDT, (uint16)Wdg_TimeOut_u32);

		/* Store mode and trigger info in static variable */
		Wdg_6_IfxUc1Safety_Mode = WDGIF_FAST_MODE;
		Wdg_6_IfxUc1Safety_TriggerFreq = Wdg_6_IfxUc1Safety_ConfigPtr->PtrToWdgFastMode->TriggerFreq_u16 / WDG_CONST_THREE;

		/* Calculate the new trigger counter value */
		/* Remaining timeout = Trigger counter * Mode Timer value */
		Wdg_TimeOut_u32 = (uint32)Wdg_TriggerCtr_w * Wdg_TriggerFreq_w;
		if (Wdg_TimeOut_u32 > WDG_CONST_MAX_VAL_32)
		{
			Wdg_TimeOut_u32 = WDG_CONST_MAX_VAL_32;
		}
		else
		{
		    // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
		}
		Wdg_6_IfxUc1Safety_SetTriggerCondition((uint16)Wdg_TimeOut_u32);

        Wdg_stResult_b = WDG_CONST_ONE;

        WDG_6_IFXUC1SAFETY_PARAM_UNUSED(Wdg_CurrentMode);
    }
    else
    {
        // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
    }

#endif


#if (WDG_6_IFXUC1SAFETY_CFG_DEV_ERROR_DETECT == STD_ON)

    Wdg_6_IfxUc1SafetyState_b = WDG_IDLE;
#endif

    /* return the status of the mode switch Successful: E_OK - WDG103*/
    return ((Wdg_stResult_b != WDG_CONST_ZERO) ? E_OK : E_NOT_OK);

}

/*!
 ***************************************************************************************************
 * \brief Shall reset the watchdog timeout counter according to the timeout value passed
 *
 * \param[in] TiWatchdog  Timeout value (milliseconds) for setting the trigger counter.
 *
 * \note    Should be possible to set a value of '0', which may cause immediate wdg reset
 *
 * \retval None
 *
 * \example
 * \code
 * void main(void)
 * {
 *      Wdg_SetTriggerCondition(1000U);
 * }
 * \endcode
 ***************************************************************************************************
 */
void Wdg_6_IfxUc1Safety_SetTriggerCondition(uint16 timeout)
{
    uint8  Wdg_AllowReload;


    /* Allow reload of the timer */
    Wdg_AllowReload = WDG_CONST_ONE;
/* DET check for max timeout limit */
#if (WDG_6_IFXUC1SAFETY_CFG_DEV_ERROR_DETECT == STD_ON)
    /* check for the timeout to be within limit */
    if (timeout > ((uint16)WDG_6_IFXUC1SAFETY_CFG_MAX_TIMEOUT))
    {

        /* timeout is greater than the configured maxtimeout, hence generate the DET and prevent reload of the timer - WDG146 */
        (void) Det_ReportError(WDG_6_IFXUC1SAFETY_MODULE_ID, WDG_6_IFXUC1SAFETY_INSTANCE_ID, WDG_6_IFXUC1SAFETY_SET_TRIGGER_CONDITION_SRV_ID, WDG_E_PARAM_TIMEOUT);

        Wdg_AllowReload = WDG_CONST_ZERO;
		return;
    }
    else
    {
        // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
    }
#endif
    if (rba_WdgIfx_ShutdownStarted == RBA_WDGIFX_SHUTDWN_BEGIN)
    {

        /* First check if the watchdog is disabled or not */
        if((SCU.WDTSSR & 0x00000008UL) == WDG_ENABLED)
        {
            /* The watchdog is not disabled, so initialize it with the value requested */
            rba_WdgIfx_SetHwTimeout(RBA_WDGIFX_SAFETY_WDT, timeout);
        }
        else
        {
            // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
        }

    }
    else
    {
        /* Check the current watchdog mode before setting the new timeout value - WDG139
         * Check if reloading of the timer is allowed incase DET is switched ON - WDG146 */
        if ((Wdg_6_IfxUc1Safety_Mode != WDGIF_OFF_MODE) && (Wdg_AllowReload == WDG_CONST_ONE))
        {
            /* Limit the range of the timeout from 0 to WDG_6_IFXUC1SAFETY_CFG_MAX_TIMEOUT
             * WDG_6_IFXUC1SAFETY_CFG_MAX_TIMEOUT is limited to 65.535 seconds */
            if (timeout > ((uint16)WDG_6_IFXUC1SAFETY_CFG_MAX_TIMEOUT))
            {
                timeout = ((uint16)WDG_6_IFXUC1SAFETY_CFG_MAX_TIMEOUT);
            }
			else
			{
				// MISRA-C:2004 Rule 14.10: concluding 'else' must exist
			}
			
			/* Enter the interrupt protected area */
            SchM_Enter_rba_WdgIfx_Driver();
		    /* Calculate the trigger counter for the new value */
		    Wdg_6_IfxUc1Safety_TriggerCtr = timeout/Wdg_6_IfxUc1Safety_TriggerFreq;
			/* Exit the interrupt protection */
            SchM_Exit_rba_WdgIfx_Driver();
        }
		else
		{
		    // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
		}
    }
}

#if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_OFF)
static Std_ReturnType Wdg_6_IfxUc1Safety_GtmTom_Prv(uint16 Wdg_Ticks)
{
    Std_ReturnType    Wdg_Ret = E_NOT_OK;
    /* Set the new ISR trigger frequency */
    /* complete the GTM handling */
    /* Disable the channel */
    Wdg_Ret = rba_Gtm_SetTomEndisStat(rba_Gtm_Tom_Wdg_6_IfxUc1Safety, WDG_CONST_ONE);
    if (Wdg_Ret == E_NOT_OK)
    {
        return E_NOT_OK;
    }


    /* Reset the CN0 register */
    Wdg_Ret = rba_Gtm_SetTomReg(rba_Gtm_Tom_Wdg_6_IfxUc1Safety, RBA_GTM_TOM_CH_CN0, WDG_CONST_ZERO);
    if (Wdg_Ret == E_NOT_OK)
    {
        return E_NOT_OK;
    }

    /* Disable the interrupt */
    Wdg_Ret = rba_Gtm_SetTomReg(rba_Gtm_Tom_Wdg_6_IfxUc1Safety, RBA_GTM_TOM_CH_IRQ_EN, WDG_CONST_ZERO);
    if (Wdg_Ret == E_NOT_OK)
    {
        return E_NOT_OK;
    }

    /* Clear the notification in the IRQ_NOTIFY register by writing '1' */
    Wdg_Ret = rba_Gtm_SetTomReg(rba_Gtm_Tom_Wdg_6_IfxUc1Safety, RBA_GTM_TOM_CH_IRQ_NOTIFY, WDG_CONST_ONE);
    if (Wdg_Ret == E_NOT_OK)
    {
        return E_NOT_OK;
    }

    /* Write the compare value into the CM0 and its shadow register */
    Wdg_Ret = rba_Gtm_SetTomReg(rba_Gtm_Tom_Wdg_6_IfxUc1Safety, RBA_GTM_TOM_CH_CM0, Wdg_Ticks);
    if (Wdg_Ret == E_NOT_OK)
    {
        return E_NOT_OK;
    }

    Wdg_Ret = rba_Gtm_SetTomReg(rba_Gtm_Tom_Wdg_6_IfxUc1Safety, RBA_GTM_TOM_CH_SR0, Wdg_Ticks);
    if (Wdg_Ret == E_NOT_OK)
    {
        return E_NOT_OK;
    }

    /* Enable the channel */
    Wdg_Ret = rba_Gtm_SetTomEndisStat(rba_Gtm_Tom_Wdg_6_IfxUc1Safety, WDG_CONST_TWO);
    if (Wdg_Ret == E_NOT_OK)
    {
        return E_NOT_OK;
    }

    /* now enable the interrupt */
    Wdg_Ret = rba_Gtm_SetTomReg(rba_Gtm_Tom_Wdg_6_IfxUc1Safety, RBA_GTM_TOM_CH_IRQ_EN, WDG_CONST_ONE);
    if (Wdg_Ret == E_NOT_OK)
    {
        return E_NOT_OK;
    }

    return E_OK;
}
#endif


#if (WDG_6_IFXUC1SAFETY_MEDC17_API == STD_ON)
/*!
 ***************************************************************************************************
 * \brief Shall return the timeout in ms of the watchdog
 *
 * \param[in] None
 *
 * \note   None
 *
 * \retval Timeout value in ms
 *
 * \example
 * \code
 * void main(void)
 * {
 *      uint16 Timeout;
 *
 *      Timeout = Wdg_6_IfxUc1Safety_GetTimeOut();
 * }
 * \endcode
 ***************************************************************************************************
 */
uint16 Wdg_6_IfxUc1Safety_GetTimeOut(void)
{

    volatile uint16 Wdg_RetVal;

    Wdg_RetVal = rba_WdgIfx_GetHwTimeOut(RBA_WDGIFX_SAFETY_WDT);

    return(Wdg_RetVal);

}
#endif

#define  RBA_WDGIFX_STOP_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
