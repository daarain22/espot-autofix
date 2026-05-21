
/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtLib.h"

#ifdef RBA_IOEXTLIB_CFG_MODULE_ACTIVE

#include "rba_Gtm.h"
#if (!defined(RBA_GTM_AR_RELEASE_MAJOR_VERSION) || (RBA_GTM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_GTM_AR_RELEASE_MINOR_VERSION) || (RBA_GTM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtLib_Prv.h"

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_ProcIniEnd
 * Ini end function used for KeepAlive functionality.
 * If KeepAlive is active start the KeepAlive Ini. KeepAlive Ini check if a failure occures at
 * an external Device during initialisation.
 *
 * \return    void
 *
 ***************************************************************************************************
 */

FUNC(void, RBA_IOEXTLIB_CODE) rba_IoExtLib_ProcIniEnd(
     void
)
{
    Std_ReturnType retVal_u8;

    /* Clear UPEN_CTRL register for timer functionality */
    retVal_u8 = rba_Gtm_SetTomUpenCtrl(rba_Gtm_Tom_IoExtLibTom, 0x01);

    if( retVal_u8 != E_OK )
    {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
         (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_PROCINIEND,
                 RBA_IOEXTLIB_E_TIMER_SETGTM_ENOTOK);
#endif
    }

#if RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON

    rba_IoExtLibKeepAlive_State_en            = RBA_IOEXTLIB_KEEPALIVE_READVALUE_E;

    rba_IoExtLibKeepAlive_NvmReadStateIni_en  = RBA_IOEXTLIB_KEEPALIVE_NVM_START_E;
    rba_IoExtLibKeepAlive_NvmReadStateDrv_en  = RBA_IOEXTLIB_KEEPALIVE_NVM_START_E;
    rba_IoExtLibKeepAlive_NvmWriteStateIni_en = RBA_IOEXTLIB_KEEPALIVE_NVM_START_E;
    rba_IoExtLibKeepAlive_NvmWriteStateDrv_en = RBA_IOEXTLIB_KEEPALIVE_NVM_START_E;

#endif

    /* initialize TestedFlags-Stuff */
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE
    rba_IoExtLib_TstdFlg_Ini();
#endif /*RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE*/

}

#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

#endif

