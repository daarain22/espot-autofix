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


/**
 *************************************************************************************************
 * \moduledescription
 *             DSM - fault check status array definition
 *              Definition of the status array data
 *
 * \scope      CONF
 *************************************************************************************************
 */

/*
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h"           /* Project definitions                                            */
#include "dfc_inf.h"


/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */

/**
   Array with status information of all fault checks.

    This array must be accessed DSM wide, so it must be a global variable.
    Access from outside DSM is only possible via DSM interface functions.
    At the moment the complete array is non volatile. For resource saving this can be stored
    compressed later (but then will need more RAM;-).
*/

/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(DSM_SFCInt_t, DFC_st[DSM_NUM_DFC_MAX]);

/* DFES memory status of DFC as single bit array */
MEMLAY_USE_ENVRAM(uint16, DFC_stMem[DSM_NUM_DFC_ADD_BITS]);
/* bit array for PID01 Readiness */
MEMLAY_USE_ENVRAM(uint16, DFC_stRdy[DSM_NUM_DFC_ADD_BITS]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

#if (DSMCONF_SUP_TNPSCPU == 1)
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
/* Collection message array for testNotPassedSinceCurrentPowerUp */
uint16 DFC_stTnpsCPU[DSM_NUM_DFC_ADD_BITS];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END
#endif

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
/* additional bit array for final flags */
uint16 DFC_stFinal[DSM_NUM_DFC_ADD_BITS];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

#if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC == 1)
__PRAGMA_USE__dsm__1_5ms__RAM__arr32__START
/* additional bit array for Unconfirmed This KeyOn-Cycle flags */
uint32 DFC_stUnCfmdThisKeyOnCyc[(DSM_NUM_DFC_MAX/32)+1];
__PRAGMA_USE__dsm__1_5ms__RAM__arr32__END
#endif

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* transition progress of DFCs */
uint16 DFC_idxTripTran;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

#ifdef DSM_CONF_SUP_DFC_STCLCT
#if (DSM_CONF_SUP_DFC_STCLCT == 1)
#if (DSM_CONF_SUP_DFC_CTTSTD == 1)
__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* Message containing the number of DFCs Tested */
uint16 DFC_ctTstd;

/* Temporary message containing the number of DFCs Tested. This message is required because number
   of DFCs Tested is calculated in dfc_measurement.c which is called in the back ground process.
   This message is cleared whenever there is a clear request or during a post drive. If a static
   variable is used instead of this message, then during a clear request there will be delay
   till the number of  DFCs Tested are updated again. Functions using this message could get a
   wrong value during this period. Hence, this message is cleared during a clear request */
uint16 DFC_ctTstdTmp;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END
#endif
#endif
#endif
