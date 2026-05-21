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
 * $Filename$ 
 * 
 * $Author$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
 * $Domain____:$ 
 * $User$ 
 * $Date______:$ 
 * $Class_____:$ 
 * $Name$ 
 * $Variant___:$ 
 * $Revision$ 
 * $Typ$ 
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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "dsched_inf.h"


/*
 ***************************************************************************************************
 *                 Check of system constants used in this module
 ***************************************************************************************************
*/

#ifndef DSCHED_FTI_SY
    #error >>>> 'DSCHED_FTI_SY' undefined!
#endif

#ifndef DSCHED_PRIOACTVJMP_SY
    #error >>>> 'DSCHED_PRIOACTVJMP_SY' undefined!
#endif

#ifndef DSCHED_PRIOPHYSURGENCY_SY
    #error >>>> 'DSCHED_PRIOPHYSURGENCY_SY' undefined!
#endif

#ifndef DSCHED_PRIORMPCALC_SY
    #error >>>> 'DSCHED_PRIORMPCALC_SY' undefined!
#endif

#ifndef DSCHED_RATECALC_SY
    #error >>>> 'DSCHED_RATECALC_SY' undefined!
#endif

#ifndef DSCHED_WTT_SY
    #error >>>> 'DSCHED_WTT_SY' undefined!
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__1_5ms__constant__x32__START
const uint  DSCHED_numFIdMaxNoAckn = DSCHED_FID_MAX_NUM_NO_ACKN;
const uint  DSCHED_numFIdMaxAckn   = DSCHED_FID_MAX_NUM_ACKN;
__PRAGMA_USE__dsm__1_5ms__constant__x32__END

#if (DSCHED_WTT_SY != 0)
__PRAGMA_USE__dsm__1_5ms__constant__x8__START
const uint8 DSCHED_numWTT          = DSCHED_CONF_SIZE_WTT;
__PRAGMA_USE__dsm__1_5ms__constant__x8__END
#endif
#if (DSCHED_FTI_SY != 0)
__PRAGMA_USE__dsm__1_5ms__constant__x8__START
const uint8 DSCHED_numFktTst       = DSCHED_CONF_SIZE_FKTTST;
__PRAGMA_USE__dsm__1_5ms__constant__x8__END
#endif

__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START

/* Scheduler status  of FId */
uint8 DSCHED_St[DSCHED_FID_MAX_NUM_NO_ACKN];

#if (DSCHED_PRIOPHYSURGENCY_SY != 0)
/* physical priority of FId */
uint8 DSCHED_PhysPrio[DSCHED_FID_MAX_NUM_NO_ACKN];
#endif

__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START

/* dynamic priority of FId */
sint16 DSCHED_DynPrio[DSCHED_FID_MAX_NUM_NO_ACKN];

/* Exclusion cause of FId */
uint16 DSCHED_WhyExcl[DSCHED_FID_MAX_NUM_NO_ACKN];

#if (DSCHED_PRIORMPCALC_SY != 0 && DSCHED_PRIOACTVJMP_SY != 0)
/* Ramp priority of FId */
uint16 DSCHED_RmpPrio[DSCHED_FID_MAX_NUM_NO_ACKN];
#endif

#if (DSCHED_RATECALC_SY != 0)
/* Active time of FId */
uint16 DSCHED_TiActv[DSCHED_FID_MAX_NUM_NO_ACKN];

/* passive time of FId */
uint16 DSCHED_TiPas[DSCHED_FID_MAX_NUM_NO_ACKN];
#endif

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

