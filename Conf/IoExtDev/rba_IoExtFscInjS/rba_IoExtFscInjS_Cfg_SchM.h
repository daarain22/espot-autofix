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

#ifndef RBA_IOEXTFSCINJS_CFG_SCHM_H
#define RBA_IOEXTFSCINJS_CFG_SCHM_H

#include "rba_BswSrv.h"

#define SchM_Enter_rba_IoExtFscInjS_Diag()          rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscInjS_Diag()           rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscInjS_CommonError()   rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscInjS_CommonError()    rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscInjS_InternalError() rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscInjS_InternalError()  rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscInjS_SpiRequest()    rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscInjS_SpiRequest()     rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscInjS_InitDram()      rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscInjS_InitDram()       rba_BswSrv_ReleaseLockCommon()

/* endif RBA_IOEXTFSCINJS_CFG_SCHM_H */
#endif
