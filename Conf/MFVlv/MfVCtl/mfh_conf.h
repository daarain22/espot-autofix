/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#ifndef _MFH_CONF_H
#define _MFH_CONF_H

#include "mfh_priv.h"
#include "mfps_concy.h"
#include "cpu.h"
#include "cdshdg_gtmlib.h"
#include "rba_Gtm.h"
#include "rba_Reg.h"
#include "fsc.h"
#include RBA_REG_GTM_H
#include "mcu.h"
#include "epm.h"
#include "Bfx.h"
#include "cdshdg_gtmlib_aru_write_addr_map.h"


#define MFH_DEBUG 0

/* Time base */
#define MfH_TBU_CH0_BASE (rba_Gtm_GetTbuTs0())

/*  */

/* PreRun time by BSW (FSC) */
#define MFH_TI_PRERUN (Fsc_CmplxGetConfig(QCV_PRETIM))

#define MFH_MIN_DELTA_ANGLE_TO_START 1000 /* ~20 deg KW */

/* deg in 0p1 deg */
#define MFH_ANG2TICK(deg) (((deg)*0x8000)/7200)

/* Minimum delay time between set of state signal and begin of start signal */
#define MFH_MIN_STATE_START_DELAY MFH_US2TICK(200)
/* Minimum tvzmsv */
#define MFH_MIN_TVZMSV MFH_US2TICK(10)
/* Minimum time phase 1 */
#define MFH_MIN_TIMEPHASE1 MFH_US2TICK(10)

/* 4 deg = 40 0p1 deg */
#define MFH_MIN_DELIVERY_ANGLE MFH_ANG2TICK(40)

#define MFH_MIN_DELIVERY_TIME 200
#define MFH_PREANGLE MFH_ANG2TICK(200) /* 20 deg KW */

#endif
/* _MFH_CONF_H */
