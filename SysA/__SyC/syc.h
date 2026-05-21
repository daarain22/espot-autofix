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

#ifndef _SYC_H /* protect multiple includes */
#define _SYC_H


/*
 ***************************************************************************************************
 * STC Section: include public header of other structural components
 ***************************************************************************************************
 */

#include "memlay.h"

/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */

#include "syc_vld2lcy_pub.h"
#include "rba_syc.h"

#if(SYC_AFTRUNDIAG_SC != 0)
#include "syc_aftrundiag_pub.h"
#endif

#if(SYC_COORD_SC == 1)
#include "syc_coord_pub.h"
#endif

#if(SYC_PROLGPREDRV_SC == 1)
#include "syc_propredrv_pub.h"
#endif

#if(SYC_CNTPOSTDRV_SC == 1)
#include "syc_cntpostdrv_pub.h"
#endif

#endif /* _SYC_H */
