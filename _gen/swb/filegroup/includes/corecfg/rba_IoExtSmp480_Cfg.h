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

#ifndef RBA_IOEXTSMP480_CFG_H
#define RBA_IOEXTSMP480_CFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOEXTSMP480_CFG_MEMMAP_H                 "rba_IoExtSmp480_MemMap.h"

#define RBA_IOEXTSMP480_CFG_MODULE_ACTIVE                                      STD_ON
#define RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT                                   STD_ON
#define RBA_IOEXTSMP480_CFG_VERSION_INFO_API                                   STD_ON

// Device indexes
#define RBA_IOEXTSMP480_CFG_SMP480_01                                          0
#define RBA_IOEXTSMP480_CFG_SMP480_DUMMY                                       255

#define RBA_IOEXTSMP480_CFG_NUM_DEVICES                                        1

// Signal IDs
#define rba_IoExtSmp480Conf_rba_IoExtSmp480_SignalObs_I_D_PENV                 0x00
#define rba_IoExtSmp480Conf_rba_IoExtSmp480_SignalObs_I_D_PENV_Plaus           0x01
#define rba_IoExtSmp480Conf_rba_IoExtSmp480_SignalObs_I_D_TECU                 0x02
#define rba_IoExtSmp480Conf_rba_IoExtSmp480_SignalObs_I_D_TECU_Plaus           0x03

#define RBA_IOEXTSMP480_CFG_NUM_SIGNALS                                        4

#endif

