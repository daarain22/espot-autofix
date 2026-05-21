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
#include "rba_Eec.h"
#include "rba_Dme.h"
#include "rba_SyC.h"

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
 * \brief rba_CalWup_Shutdown_Proc() Shutdown Proc
 * 
 * This function is used for a proper shutdown after CalWup mode is exited and to lock the EDRAM to
 * ensure that the data modified during CalWup mode is not lost. 
 * This is ensured by calling rba_Dme_Shutdown which shutdowns calibration memory for data retention 
 * and rba_Eec_Shutdown is called to lock EDRAM.
 * 
 * \return      void
 *
 * \rba_example
 * \code
 *      rba_CalWup_Shutdown_Proc();
 * \endcode
 ***************************************************************************************************
 */
void rba_CalWup_Shutdown_Proc(void)
{
    rba_BswSrv_PrvSuspendCoreLocalInt();
    rba_Dme_Shutdown();
    rba_Eec_Shutdown();
    rba_BswSrv_PrvResumeCoreLocalInt();
    // Cy327 Enter Polling mode since OS Schedule is stopped
    rba_IoSigPwr_ShDwn();
    //Finish Wake Up
    rba_IoSigPwr_FinishWakeUp();
    //Open the Main Relay
    rba_IoSigPwr_OpenMrly();
    //Shutoff Power Supplies in loop until ECU loses power
    rba_SyC_PowerOff();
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
