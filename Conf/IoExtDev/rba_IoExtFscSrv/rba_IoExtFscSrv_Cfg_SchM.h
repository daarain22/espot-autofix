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

#ifndef RBA_IOEXTFSCSRV_SCHM_H
#define RBA_IOEXTFSCSRV_SCHM_H

#include "rba_BswSrv.h"


/* Note on exclusive area "SetRequest":
 * If at least one rba_IoExtFscSrv interface function is called from other cores than the rba_IoExtFscSrv processes,
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive can be expanded to a interrupt lock
 */
 
#define SchM_Enter_rba_IoExtFscSrv_Error()           rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSrv_Error()            rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscSrv_DrvenStatus()     rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSrv_DrvenStatus()      rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscSrv_MethodStatus()    rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSrv_MethodStatus()     rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscSrv_MethodError()     rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSrv_MethodError()      rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscSrv_StartRegStatus()  rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSrv_StartRegStatus()   rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscSrv_StartRegError()   rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSrv_StartRegError()    rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscSrv_DiagInfo()        rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSrv_DiagInfo()         rba_BswSrv_ReleaseLockCommon()

/* endif SCHM_RBA_IOEXTFSCSRV_H */
#endif

