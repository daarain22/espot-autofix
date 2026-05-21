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

#ifndef _IGNH_CFG_H
#define _IGNH_CFG_H

#include "Std_types.h"
#include "rba_Gtm.h"
#include "rba_reg.h"

/* active pin state [CDSHDG_GTMLIB_OUTLVL_LOW | CDSHDG_GTMLIB_OUTLVL_HIGH] */
#define IGNH_PIN_ACTIVE CDSHDG_GTMLIB_OUTLVL_LOW

#define IGNH_ATOMIR_REMAP 0
#if (IGNH_ATOMIR_REMAP == 1)
void IgnH_InitIRMapTab(void);
#endif

#if 1
/* Workaround for cdshdg_gtmlib_prot.h */
#define RBA_REG_GTM_ATOM0_CH0_CTRL_SL_POS  RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS
#endif

#endif
/* _IGNH_CFG_H */
