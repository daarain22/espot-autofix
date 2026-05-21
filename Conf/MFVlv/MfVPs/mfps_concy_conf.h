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

#ifndef MFPS_CONCY_CONF_H_
#define MFPS_CONCY_CONF_H_

#if (ECU_GENR_SY >= 6)    /* MDGC1 */
/* the following line can be added when fscinjs_pub.h has to be included to close open interfaces */
/* #include "fscinjs_pub.h"   */


/* PWM periods */
#define MFPS_PWM1PER_NS 125000   /* 8kHz */
#if (MFVLV_NVHTYP_SC !=4)
#define MFPS_PWM2PER_NS 125000   /* 8kHz */
#endif
#define MFPS_PWM3PER_NS 125000   /* 8kHz */

/* (MFPS_PWM{1,2,3}PER_NS / MFPS_CALCDIFFAK) should be < 2^31 (sint32)
 * see calculation if MfPs_ConCY */
#define MFPS_CALCDIFFAK 15          /* for PWM on time calculation */
#define MFPS_DTYCYCLMAX 65535       /* for PWM on time calculation */

/* Maximum difference between data send and read back that is allowed  [1 ns] */
#define MFPS_MAXDIFF 2000

#define MFPS_DSETRECAPPHYS          rba_IoExtFscQcv_DSetRecapPhys_tst
#define MFPS_DSETNORMALPHYS         rba_IoExtFscQcv_DSetNormalPhys_tst

#endif  /* if (ECU_GENR_SY >= 6) */

#endif /* MFPS_CONCY_CONF_H_ */
