/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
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
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_CalWup
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_CalWup.h"

#if (!defined(RBA_CALWUP_AR_RELEASE_MAJOR_VERSION) || \
	(RBA_CALWUP_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_CALWUP_AR_RELEASE_MINOR_VERSION) || \
    (RBA_CALWUP_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#if (RBA_CALWUP_ENABLE == STD_ON)

#include "Mcu.h" /* specified in SWS. required for StartOS */
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Os.h" /* specified in SWS. required for StartOS */
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || (OS_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || (OS_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "rba_IoSigPwr.h"
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION) || \
	(RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION) || \
	(RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "WdgIf.h"
#if (!defined(WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION) || \
	(WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDGIF_TYPES_AR_RELEASE_MINOR_VERSION) || \
	(WDGIF_TYPES_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
#error “AUTOSAR minor version undefined or mismatched“
#endif


#include "rba_CalWup_Prv.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define  RBA_CALWUP_START_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H
uint32 rba_CalWup_stStartCore_u32;
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H

#define  RBA_CALWUP_START_SEC_SAVED_ZONE_UNSPECIFIED
#include RBA_CALWUP_MEMMAP_H
#if (RBA_CALWUP_NOPINWAK == STD_ON)
uint8 rba_CalWup_LastStatus_u8;
#endif
#define  RBA_CALWUP_STOP_SEC_SAVED_ZONE_UNSPECIFIED
#include RBA_CALWUP_MEMMAP_H

/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_CALWUP_START_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/*!
 ***************************************************************************************************
 * \brief rba_CalWup_Init() Function rba_CalWup decide CalWup or not. Called in EcuM
 *
 * This function rba_CalWup_Init() start OS with mode CalWup if conditions for CalWup are present.
 * rba_CalWup_Init() has to be called at end of initialization of the BSW
 *
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_Init();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_Init(void)
{
    VAR (StatusType,AUTOMATIC) dataStatus_u32;
    uint32 ct_u32;

    /* Checks Conditions for CalWup are set */
    if (rba_CalWup_Prv_Detect())
    {
        /* If CalWup conditions is set, starts Os with AppMode CALWUP_MODE */

#if (RBA_CALWUP_NOPINWAK == STD_ON)
         /* Check the status of protected variable to check the last status of Calibration Wakeup */
        if (rba_CalWup_LastStatus_u8 != RBA_CALWUP_STATE_CALWUP )
        {
            /* Save the status of Calibration Wakeup in PROTRAM */
            /* This is to ensure that the software does not ends in endless loop of entering CalWup mode */
            rba_CalWup_LastStatus_u8 = rba_CalWup_GetState();

            /* Set the bit NL_RST in L9779 to generate a reset */
             rba_IoSigPwr_SetReg_NlRst(TRUE);
#endif

        /* Init of communication with external watchdog */
        rba_CalWup_ExtWdtCom_Init();

        /* avoid immediate switch-off after a wakeup */
            (void)rba_IoSigPwr_SetReg_Fin_Wak (FALSE);
        /* start available cores */
#if defined (StartCore)
        for (ct_u32 = 0; ct_u32 < OS_NUM_OS_CORES; ct_u32++)
        {
            /* todo DEM, DET or using Callout EcuM_Init if available */
            StartCore( (CoreIdType)ct_u32, &dataStatus_u32);
        }
#endif
        rba_CalWup_stStartCore_u32 = (uint32) dataStatus_u32;
        /* StartOs() */
        /* MISRA RULE 14.3 VIOLATION: Macro is generated by RTAOS tool in Os.h header. I can not expect generated code where a semicolon is necessary */
        StartOS( (AppModeType)OS_CALIBRATION_WAKEUP);

#if (RBA_CALWUP_NOPINWAK == STD_ON)

        }
#endif
    }
    /* Otherwise proceeding with initialization of BSW */
}

/*!
 ***************************************************************************************************
 * \brief rba_CalWup_CoreX_Init() Function rba_CalWup_CoreX_Init starts OS in Multicore system
 *
 * Function rba_CalWup_CoreX_Init starts OS on core 1 and 2 when core 0 is the starting core.
 * Function has to be started in main functions of core 1 and 2 before EcuM Init.
 * The function isn't going back because calibration wakeup is left by reset.
 *
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_CoreX_Init();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_CoreX_Init(void)
{
    uint8 stCalWup_u8;
    /* Checks Conditions for CalWup are set */
    stCalWup_u8 = rba_CalWup_GetState();
    if ((stCalWup_u8 & RBA_CALWUP_STATE_CALWUP) == RBA_CALWUP_STATE_CALWUP)
    {
        /* StartOs() */
        /* MISRA RULE 14.3 VIOLATION: Macro is generated by RTAOS tool in Os.h header. I can not expect generated code where a semicolon is necessary */
        StartOS( (AppModeType)OS_CALIBRATION_WAKEUP);
    }
    /* Otherwise proceeding with initialization of BSW */
}

#define  RBA_CALWUP_STOP_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/* (RBA_CALWUP_ENABLE == STD_ON) */
#endif
/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
