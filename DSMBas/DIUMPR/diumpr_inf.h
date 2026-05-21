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


#ifndef _DIUMPR_INF_H
#define _DIUMPR_INF_H

/**
 ***************************************************************************************************
 * \moduledescription
 * Diagnostic In Use Monitor Performace Ratio
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "srvb.h"

#ifndef _LIBRARYABILITY_H
#include "eep.h"
#endif

#include "signals.h"
#include "esc.h"
#include "dsm.h"


/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "diumpr_priv.h"    /* private header restricts the access to diumpr variables */

/* necessary to get _SY conditions for control/disable bit positions in dfc_confprot.h
libraryability is not longer supported for a library conform implementation
every access to configurable data must be via linkable objects  */
#ifndef _LIBRARYABILITY_H
#include "dfc_dat.h"
#include "dfc_confprot.h"   /* mask and access macros to configurable control,disable mask        */
#include "dfes_dat.h"
#include "dfes_inl.h"
#include "dfc_inl.h"        /* access to disable mask */
#include "diumpr_dat.h"
#endif

#ifndef _LIBRARYABILITY_H
#include "diumpr_auto_confprot.h"
#endif

#include "diumpr_prot.h"
#include "dsmaux_prot.h"
#include "dinh_prot.h"
#include "dfc_prot.h"
#include "dfes_prot.h"
#include "dsm_confprot.h"

#if ((DIUMPR_EVAPDEN_SY > 0) || (DIUMPR_COLDSTARTDEN_SC > 0) || (DIUMPR_DSTTRVLDSNCERST_SC > 0))
#include "diumpr_msg.h"
#endif

#ifndef _LIBRARYABILITY_H
#include "diumpr_inl.h"
#endif

#endif
