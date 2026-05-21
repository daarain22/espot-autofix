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

#ifndef MFPSDIA_CONF_H_
#define MFPSDIA_CONF_H_

#if (ECU_GENR_SY == 6)    /* MDGC1 */
/* the following line can be added when fscinjs_pub.h has to be included to close open interfaces */
/*  #include "fscinjs_pub.h"  */
#define MFPS_FSCQCV_POS_CE_LOSSCLK  RBA_IOEXTFSCSRV_CERR_LOSSCLK_POS
#endif  /* if (ECU_GENR_SY == 6) */

#if ((ECU_GENR_SY == 2) || (ECU_GENR_SY == 4))   /* MX17 or VMx17 */
#define MFPS_FSCQCV_POS_CE_LOSSCLK  FSCSRV_CERR_LOSSCLK_PB
#endif  /* ((ECU_GENR_SY == 2) || (ECU_GENR_SY == 4)) */

#endif /* MFPSDIA_CONF_H_ */
