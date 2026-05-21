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
 *************************************************************************
 </RBHead>*/

#ifndef RBA_IOEXTSMP480_PBCFG_H
#define RBA_IOEXTSMP480_PBCFG_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtSmp480.h"

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------
// number of config sets
#define RBA_IOEXTSMP480_NUM_CONFIGSETS                                         1

// index mapping for duplicate config-sets
// --> no duplicate config-sets

// postbuild selection index according to AUTOSAR V 4.2.1
#define rba_IoExtSmp480_Config                                                 rba_IoExtSmp480_ConfigSet_4Cyl


#define  RBA_IOEXTSMP480_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

extern const rba_IoExtSmp480_SignalConfig_tst rba_IoExtSmp480_ConfigSet_4Cyl_SignalDescs_acst[];
extern const rba_IoExtSmp480_DeviceConfig_tst rba_IoExtSmp480_ConfigSet_4Cyl_DeviceDescs_acst[];

extern const rba_IoExtSmp480_PbConfig_tst rba_IoExtSmp480_PbConfigTable_ast[];

// indexes of config-sets
extern const rba_IoExtSmp480_ConfigType rba_IoExtSmp480_ConfigSet_4Cyl;

#define  RBA_IOEXTSMP480_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif

