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

#ifndef _DSM2AUTOSAR_DEM_INF_H
#define _DSM2AUTOSAR_DEM_INF_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "dsm.h"
#include "signals.h"
#include "esc.h"                              /* To access DT parameter                           */
#include "dcm.h"
#include "dem.h"
#include "Det.h"                              /* To access Det definations                        */


/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */
#include "ddrc_prot.h"                        /* To access last Check assigned to Debounce method */
#include "dfc_prot.h"                         /* access to DSM_ctCfgDFCMax                        */
#include "dfes_prot.h"                        /* Access to DSM internal interfaces of DFES        */
#include "dinh_prot.h"                        /* To trigger inhibit update                        */
#include "dinh_inlfct.h"                      /* handle inline function                           */
#include "dfes_dia_prot.h"                    /* Access to DFES_IsVisible                         */
#include "dtr_prot.h"                         /* access to DGS DTR values                         */
#include "dsmdur_prot.h"                      /* access DSM PIDs direclty without signals         */
#include "dsm2autosar_dem_prot.h"             /* Own protected header                             */
#include "dsm2autosar_dem_priv.h"             /* Declaration of internal variables                */


#ifndef _LIBRARYABILITY_H
#include "dsm2autosar_dem_dcm_conf.h"         /* Own configuration header                         */
#include "dsm_confprot.h"                     /* DSM lock macros                                  */
#include "dsm2autosar_dat.h"                  /* DAMOS header for system constant values          */
#include "dsm2autosar_dem_auto_pub.h"         /* Access to configuration switch values            */
#include "dfes_dat.h"                         /* required by dfes_inl                             */
#include "dfc_dat.h"                          /* access to DFC specific calibration labels        */
#include "dfc_confprot.h"                     /* required by dfes_decouple_inlfct                 */
#include "dfc_inl.h"                          /* required by dfes_decouple_inlfct                 */
#include "dfes_inl.h"

#include "dfes_decouple_inlfct.h"
#endif

#if (DSM2AUTOSAR_DCMIF_SC == 1)
#include "dfesobsvr_pub.h"                     /* Access to DFESObsvr                            */
#endif

#endif /* _DSM2AUTOSAR_DEM_INF_H */

