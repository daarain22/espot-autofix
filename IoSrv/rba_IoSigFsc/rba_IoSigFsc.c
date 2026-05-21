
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

#include "rba_IoSigFsc_Prv.h"

#if (RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define RBA_IOSIGFSC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"

rba_IoSigFsc_Prv_DriverState_ten rba_IoSigFsc_Prv_DriverState_en = RBA_IOSIGFSC_STATE_POWER_ON;

#define RBA_IOSIGFSC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"

#define  RBA_IOSIGFSC_START_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"

const rba_IoSigFsc_Prv_PbConfig_tst * rba_IoSigFsc_Prv_PbConfig_pcst;

#define  RBA_IOSIGFSC_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"


#endif //(RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)

