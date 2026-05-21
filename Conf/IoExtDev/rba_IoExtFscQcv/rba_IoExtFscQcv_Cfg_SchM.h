/*<RBHead>
 *************************************************************************
 * *
 * ROBERT BOSCH GMBH * 
 * STUTTGART * 
 * * 
 * Alle Rechte vorbehalten - All rights reserved * 
 * * 
 ************************************************************************* 
 * 
 *   __   __   ___  ___ 
 *  /_ / /  / /__  /    /__/ 
 * /__/ /__/ __ / /__  /  / 
 * 
 * 
 ************************************************************************* 
 * Administrative Information (automatically filled in by eASEE) * 
 ************************************************************************* 
 * 
 * $$Filename__:$$ 
 * 
 * $$Author____:$$ 
 * 
 * $$Function__:$            ECU_CFG : rba_IoExtFscQcv \ 13.03.00_JDP4_BGA_416; 0$$ 
 * 
 ************************************************************************* 
 * $$Domain____:$$ 
 * $$User______:$$ 
 * $$Date______:$$ 
 * $$Class_____:$$ 
 * $$Name______:$$ 
 * $$Variant___:$$ 
 * $$Revision__:$$ 
 * $$Type______:$$ 
 * $$State_____:$$ 
 * 
 ************************************************************************* 
 * List Of Changes 
 * 
 * $$History$
 * $1.12.0; 0     09.03.2015 LENZSI
 * $  put SDOM header
 * $
 * $1.7.0_ESA_COMMON; 0     04.04.2014 SMT6KOR
 * $  Transferred from BASD:
 * $  ECU_CFG : rba_IoExtFscQcv \ AR40.3.0.0_COMMON; 0 (\Comp\rba_IoExtFscQcv)
 * $
 * $1.4.0_ESA_COMMON; 0     14.06.2013 MOR2ABT
 * $  Transferred from BASD:
 * $  ECU_CFG : rba_IoExtFscQcv \ AR40.1.2.0_COMMON; 1
 * $
 * $1.3.0; 0     27.03.2013 MOR2ABT
 * $  Transferred from BASD:
 * $  ECU_CFG : rba_IoExtFscQcv \ 13.03.00_IFX3A_LQFP; 0
 * $
 * $$$ 
 * 
 * 
 *************************************************************************************************** 
 </RBHead>*/

#ifndef _RBA_IOEXTFSCQCV_CFG_SCHM_H
#define _RBA_IOEXTFSCQCV_CFG_SCHM_H

#include "rba_BswSrv.h"

#define SchM_Enter_rba_IoExtFscQcv_ClrSetDiaFlags()         rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_ClrSetDiaFlags()          rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_GetDiagFunc()            rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_GetDiagFunc()             rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_GetCErrFunc()            rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_GetCErrFunc()             rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_GetDSetNFunc()           rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_GetDSetNFunc()            rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_GetDSetRBFunc()          rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_GetDSetRBFunc()           rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_GetDSetRCFunc()          rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_GetDSetRCFunc()           rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_GetVarFunc()             rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_GetVarFunc()              rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_GetVarCallback_x()       rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_GetVarCallback_x()        rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_SetDSetNFunc()           rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_SetDSetNFunc()            rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_SetDSetRBFunc()          rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_SetDSetRBFunc()           rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_SetDSetRCFunc()          rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_SetDSetRCFunc()           rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_SetVarFunc()             rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_SetVarFunc()              rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_SetVarCallback_x()       rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_SetVarCallback_x()        rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscQcv_CommonError()            rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscQcv_CommonError()             rba_BswSrv_ReleaseLockCommon()

/* endif SCHM_RBA_IOEXTFSCQCV_H */
#endif
