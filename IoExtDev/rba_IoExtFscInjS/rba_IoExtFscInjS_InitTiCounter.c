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

/*!
 * \rba_comp rba_IoExtFscInjS
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscInjS.h"
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE /* include rba_IoExtFscInjS.h before! */

#include "rba_IoExtFscInjS_Cfg_SchM.h"
#include "rba_IoExtFscInjS_Prv.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Init injector duration counter value (not implemented)
 *
 * This is not possible since we have a read / modify / write problem which can not be solved
 * with small effort, and setting the value is not necessary according to requirements
 *
 * \note                This function is not implemented
 *
 * \param [in]          xDest_cs32 ignored
 *
 * \retval E_NOT_OK     Always returns E_NOT_OK
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_InitTiCounter ( const sint32 xDest_cs32 )
{
    (void) xDest_cs32;
    return E_NOT_OK;
}

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
