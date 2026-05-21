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

#ifndef RBA_IOSIGOBS_CFG_H
#define RBA_IOSIGOBS_CFG_H

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Name of the file containing the memory mapping for this module
#define RBA_IOSIGOBS_CFG_MEMMAP_H "rba_IoSigObs_Cfg_MemMap.h"

#define RBA_IOSIGOBS_CFG_MODULE_ACTIVE      STD_ON
#define RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT   STD_ON
#define RBA_IOSIGOBS_CFG_VERSION_INFO_API   STD_ON

// Signal IDs
#define rba_IoSigObsConf_rba_IoSigObs_Signal_I_D_PENV                          0x00
#define rba_IoSigObsConf_rba_IoSigObs_Signal_I_D_PENV_Plaus                    0x01
#define rba_IoSigObsConf_rba_IoSigObs_Signal_I_D_TECU                          0x02
#define rba_IoSigObsConf_rba_IoSigObs_Signal_I_D_TECU_Plaus                    0x03

#define RBA_IOSIGOBS_NUM_SIGNALS            4

#endif
