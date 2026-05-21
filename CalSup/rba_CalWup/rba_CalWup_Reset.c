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
/**********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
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

#if (RBA_CALWUP_USERSHUTDOWN_ENABLE == STD_ON)

#include "rba_IoSigPwr.h"
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_CalWup_Prv.h"
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_CALWUP_START_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/*!
 ***************************************************************************************************
 * \brief rba_CalWup_Reset_Proc()
 *
 * This function requests for reset due to CalWup when the debug feature is enabled and in use.
 *
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_Reset_Proc();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_Reset_Proc(void)
{
    #if (RBA_CALWUP_DEBUGENABLE == STD_ON)
    if (rba_CalWup_DisableResetDebug_u16 != 0x1975)
    {
        rba_Reset_Request(RBA_RESET_RBA_CALWUP_E, RBA_RESET_RBA_CALWUPFINISH_E, TRUE);
    }
    #else
    rba_Reset_Request(RBA_RESET_RBA_CALWUP_E, RBA_RESET_RBA_CALWUPFINISH_E, TRUE);
    #endif
}

#define  RBA_CALWUP_STOP_SEC_CODE
#include RBA_CALWUP_MEMMAP_H
/* (RBA_CALWUP_USERSHUTDOWN_ENABLE == STD_ON) */
#endif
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
