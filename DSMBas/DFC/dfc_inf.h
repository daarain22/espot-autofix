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


/*
 *********************************************************************
 * \moduldescription
 *          Interface header file for DFC
 * \scope   API
 *********************************************************************
 */

#ifndef _DFC_INF_H
#define _DFC_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "srvb.h"
#include "memlay.h"
#include "signals.h"
#include "dsm.h"              /* Interface Type definitions, equates and prototypes               */

/* The constants DFES_CNF_NUM_ENV_DID and DFES_CNF_NUM_FRZFR_DID are #defines in dfes_auto_pub.h  */
/* which is included in dsm.h. So it needs to be ensured that dsm.h is included before this #if   */
/* statement                                                                                      */
#if ((DFES_CNF_NUM_ENV_DID > 0) || (DFES_CNF_NUM_FRZFR_DID > 0))
#include "dcm.h"
#endif

#ifndef _LIBRARYABILITY_H
#include "eep.h"              /* non volatile RAM support                                         */
#endif


/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */

/* necessary to get _SY conditions for control/disable bit positions in dfc_confprot.h
libraryability is not longer supported for a library conform implementation
every access to configurable data must be via linkable objects  */
#ifndef _LIBRARYABILITY_H
#include "dfc_dat.h"

 /* include the configuration header */
#include "dsmconf_auto_confprot.h"

#if ((DSM_CONF_SUP_DFC_STCLCTLDF > 0) || (DSMCONF_DFCCTTSTD > 0)) /* msg file exists only in certain configurations */
	#include "dfc_msg.h"
#endif
#include "dfc_confprot.h"   /* mask and access macros to configurable control,disable mask        */
#endif

#include "ddrc_prot.h"      /* defines for debounce method names (necessary for structure defn.)  */
#include "dfc_prot.h"       /* Mask and access macros for the status words from the lib           */
#include "dinh_prot.h"      /* interface definition for inhibit handler                           */
#include "dinh_inlfct.h"    /* handle number of active inhibit updates via inline function        */
#include "dfes_prot.h"      /* interface definition for fault memory  handler                     */
#include "dsmaux_prot.h"    /* interface definition for reinit handling                           */
#include "ddrc_prot.h"      /* to access debounce ram                                             */

#include "dsm_confprot.h"

#if (DSM_DISBLGRPSIZE_SY > 0)
#include "dsmappl_disblgrp_prot.h"
#endif

#ifndef _LIBRARYABILITY_H
#include "dsmaux_auto_confprot.h"
#include "ddrc_auto_prot.h"
#endif

#ifndef _LIBRARYABILITY_H
#include "dfes_dat.h"       /* access to freeze frame frame calibration */
#include "dfes_inl.h"
#include "dfc_inl.h"

#include "dsm2autosar_dem_dcm_conf.h"   /* required by dfes_decouple_inlfct */
#include "dfes_decouple_inlfct.h"
#endif


#endif
