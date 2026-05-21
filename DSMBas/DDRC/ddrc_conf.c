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


/*********************************************************************************************
 *   This file only include a generated headerfile which contains the C-Code for the
 *   definition of calibration parameters. This will be removed as soon as a data specification
 *   tool is available..
 *
 *********************************************************************************************/
/*
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h"           /* Project definitions                                            */
#include "ddrc_inf.h"         /* Interface header                                               */

#if (DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0)

#if (DDRC_CT_MULCYCL_DEB > 0)
/* Debounce envram used for large debounce methods to support debouncing over multiple DC */
MEMLAY_USE_ENVRAM(uint32, DSM_ctPreDebEnvram[DDRC_CT_MULCYCL_DEB]);
#endif

#if (DDRC_CT_MULCYCL_DEBSM > 0)
/* Debounce envram used for small debounce methods to support debouncing over multiple DC */
MEMLAY_USE_ENVRAM(uint16, DSM_ctPreDebSmEnvram[DDRC_CT_MULCYCL_DEBSM]);
#endif

#endif


#if (DDRC_CT_ARDEB > 0)
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
sint16 DDRC_ctArDebLvl[DDRC_CT_ARDEB]; /* corresponds to Dem_Deb debounceLevel */
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
uint8 DDRC_stLstRprtEve[DDRC_CT_ARDEB]; /* corresponds to Dem_Deb lastReportedEvent */
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END
#endif
