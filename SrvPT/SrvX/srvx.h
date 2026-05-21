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

#ifndef _SRVX_H
#define _SRVX_H


/*
 **********************************************************************************************************************
 * Import headers
 **********************************************************************************************************************
 */

/* Memlay is required to alocate the routines in SPRAM or make them INLINE */
#include "memlay.h"

/* Extended services may call basic services */
#include "srvb.h"


/*
 **********************************************************************************************************************
 * Configuration of package
 **********************************************************************************************************************
 */

/* Memlay is required to alocate the routines in SPRAM or make them INLINE */
#include "srvx_conf.h"


/*
 **********************************************************************************************************************
 * Public definitions and types of package
 **********************************************************************************************************************
 */

#include "srvx_pub.h"
#include "srvx_controller.h"
/* Adapter DGS --> AUTOSAR */
#include "srvx_autosar.h"

/*
 **********************************************************************************************************************
 * Adapters of package
 **********************************************************************************************************************
 */


#include "srvx_ipo.h"
#include "srvx_ipocurve_inl.h"
#include "srvx_ipomap_inl.h"
/* Adapter DS/GS --> DGS, and DS/GS specific implementations */
#include "srvx_adapter.h"
#include "srvx_adapter_inl.h"


/*
 **********************************************************************************************************************
 * Public headers package with DGS services
 **********************************************************************************************************************
 */

#include "srvx_exp.h"
#include "srvx_exp_inl.h"
#include "srvx_control.h"
#include "srvx_control_inl.h"
#include "srvx_controller_inl.h"
#include "srvx_filter.h"
#include "srvx_filter_inl.h"



/*  _SRVX_H */
#endif
