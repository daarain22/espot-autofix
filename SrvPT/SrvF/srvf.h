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

#ifndef _SRVF_H
#define _SRVF_H


/*
 **********************************************************************************************************************
 * Import headers
 **********************************************************************************************************************
 */

/* Memlay is required to alocate the routines in SPRAM or make them INLINE */
#include "memlay.h"

/* Is needed because some basic services are used inside float services (e.g. ramps) */
#include "srvb.h"
/* Is needed because some search distribution services are used in the mixed data type interpolation functionalities */
#include "srvx.h"

/*
 **********************************************************************************************************************
 * Configuration of package
 **********************************************************************************************************************
 */

/* Configuration of memory-location */
#include "srvf_conf.h"


/*
 **********************************************************************************************************************
 * Public definitions and types of package
 **********************************************************************************************************************
 */

/* Common definitions and types */
#include "srvf_pub.h"
#include "srvf_ipo.h"
#include "srvf_convert.h"
#include "srvf_convert_inl.h"

/*TC27 and JDP asm APIs */
#if (SRVF_CFG_OPTIMIZATION == SRVF_CFG_TC27XX)
    #include "srvf_tc27_asm_inl.h"
#endif

#if (SRVF_CFG_OPTIMIZATION == SRVF_CFG_MPCCOMMON)
    #include "srvf_jdp_asm_inl.h"
#endif
/*
 **********************************************************************************************************************
 * Adapters of package
 **********************************************************************************************************************
 */

/* Adapter DGS --> AUTOSAR */
#include "srvf_autosar.h"
/* Adapter DS/GS --> DGS, and DS/GS specific implementations */
#include "srvf_adapter.h"
#include "srvf_adapter_inl.h"


/*
 **********************************************************************************************************************
 * Public headers package with DGS services
 **********************************************************************************************************************
 */

#include "srvf_controller.h"
#include "srvf_controller_inl.h"
#include "srvf_sort.h"
#include "srvf_filter.h"
#include "srvf_filter_inl.h"
#include "srvf_limit.h"
#include "srvf_limit_inl.h"


/* _SRVF_H */
#endif
