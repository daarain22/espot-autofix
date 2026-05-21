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

#ifndef _DSM_DEMDEMB_SHARE_H
#define _DSM_DEMDEMB_SHARE_H



/**
 ***************************************************************************************************
 * moduledescription
 *                     DSM shared declarations DemDeb module
 *
 * scope               INTERN
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* abstraction of DSM multicore locking */
/* instrumentation of lock measurement can be introduced in code
 * without resource consumption (lock instance ID is ignored) */
#define DSM_MEAS_LCK_START(LOCK_ID)   DSM_LCK_START()
#define DSM_MEAS_LCK_END(LOCK_ID)     DSM_LCK_END()

/* In case of instrumentation - insert
 * the line #include "testcd_dsmdisp_friends.h" here.
 * It replaces the #define above and includes controlled stubs ... */

#define DSM_LCK_START() RBA_BSWSRV_GET_LOCK_NONEST(&DSMAUX_stNoNestLockDsm)
#define DSM_LCK_END() RBA_BSWSRV_RELEASE_LOCK_NONEST(&DSMAUX_stNoNestLockDsm)

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* lock variable for NoNestLock at DSM */
__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
extern rba_BswSrv_Lock_to DSMAUX_stNoNestLockDsm;
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END

#endif
