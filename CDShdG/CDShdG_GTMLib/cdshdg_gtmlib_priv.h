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
 *    Administrative Information (automatically filled in by [N]estor)   *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef _CDSHDG_GTMLIB_PRIV
#define _CDSHDG_GTMLIB_PRIV

/**
 * Read the register REG.
 */
#define CDSHDG_GTMLIB_REG_GET(reg) (reg)

/**
 * Set the register REG.
 */
#define CDSHDG_GTMLIB_REG_SET(reg, v) (reg) = (v)


#if(CDSHDG_GTM_VAR == CDSHDG_GTM_VER_LESS_1_5_x)
/* definitions for ifx */
# define __MCS_CTRL CTRL
# define __MCS_MEM MCS
# define __MCS_RST RST

#else
/* definitions for jdp */
# define __MCS_CTRL GC.CTRL
# define __MCS_MEM MCS_MEM
# define __MCS_RST GC.RST
#endif

#endif
