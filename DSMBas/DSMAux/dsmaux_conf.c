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
 ***************************************************************************************************
 * \moduledescription
 *              DSM - Auxiliary
 *              Definition of the Trigger status array
 *
 * \scope       CONF
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"             /* Project definitions                                          */
#include "dsmaux_inf.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
    Array with status information of all diagnostic triggers.

    This array must be accessed DSM wide, so it must be a global variable.
    Access from outside DSM is only possible via DSM interface functions.
*/

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
/* definition of Trigger state variables array */
MEMLAY_USE_ENVRAM(uint8, DSMAUX_DTRG[DSMAUX_CT_DTRG]);
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif


/* lock variable for NoNestLock at DSM */
__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
rba_BswSrv_Lock_to DSMAUX_stNoNestLockDsm;
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END
