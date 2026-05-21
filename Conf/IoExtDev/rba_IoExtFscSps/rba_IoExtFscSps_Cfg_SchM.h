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

#ifndef SCHM_RBA_IOEXTFSCSPS_H
#define SCHM_RBA_IOEXTFSCSPS_H

#include "rba_BswSrv.h"

#define SchM_Enter_rba_IoExtFscSps_GlobalVariables()   rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSps_GlobalVariables()    rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscSps_Error()   rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSps_Error()    rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscSps_Diag()   rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSps_Diag()    rba_BswSrv_ReleaseLockCommon()

#define SchM_Enter_rba_IoExtFscSps_Curr()   rba_BswSrv_GetLockCommon()
#define SchM_Exit_rba_IoExtFscSps_Curr()    rba_BswSrv_ReleaseLockCommon()

// Include protection
#endif 
