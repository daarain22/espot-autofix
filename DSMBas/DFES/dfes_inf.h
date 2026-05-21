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
 *          Interface header file for DFES
 * \scope   API
 *********************************************************************
 */

#ifndef _DFES_INF_H
#define _DFES_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "srvb.h"             /* include service lib, because the dsm headers use its macros      */
#include "signals.h"
#include "memlay.h"
#include "os.h"               /* ActivateTask, OS_DSM_Clear_Task                                  */
#include "dsm.h"              /* Interface Type definitions, equates and prototypes               */

#ifndef _LIBRARYABILITY_H
#include "eep.h"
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
#include "dfc_confprot.h"   /* mask and access macros to configurable control,disable mask        */
#endif

#include "dfc_prot.h"          /* Status array prototype                                          */
/* prototypes, access macros and definitions for fcm handling */
#include "ddrc_prot.h"         /* access to debounce counters at clear */
#include "dsmdur_prot.h"       /* exchange function for dsmdur counters as prototype              */
#include "dfes_prot.h"         /* Mask and access macros for the status words from the lib        */
#include "dinh_prot.h"         /* Mask and access macros for the status words from the lib        */
#include "dinh_inlfct.h"       /* handle number of active inhibit updates via inline function     */

#include "dfes_dia_prot.h"
#include "dsmrdy_prot.h"   /* prototype for readiness clear */
#include "dfp_prot.h"      /* prototype to clear mode 7 visibility in FIds */
#include "dsm_confprot.h"
#include "dsmaux_prot.h"
#include "diumpr_prot.h"   /* make DIUMPR_stEnaPDTC visible (unconditional! exists if(IUMPR_SY)   */

#ifndef _LIBRARYABILITY_H
#include "dfes_dat.h"
#include "dsm2autosar_dem_dcm_conf.h"
#include "dsmaux_auto_confprot.h"
#include "dfc_dat.h"
#include "dfes_auto_pub.h"
#else
#include "dsmaux_priv.h"
#endif

#ifndef _LIBRARYABILITY_H
#include "dsm_conf_dat.h"
#include "dsmconf_auto_confprot.h"

#if (DSM_DISBLGRPSIZE_SY > 0)
#include "dsmappl_disblgrp_prot.h"
#endif

#if ((DFES_CNF_NUM_ENV_DID > 0) || (DFES_CNF_NUM_FRZFR_DID > 0))
#include "dcm.h"
#endif

#include "dfes_inl.h"
#include "dfc_inl.h"

/* "dfes_decouple_inlfct.h" depends on
    "dfc_dat.h", "dfc_confprot.h", "dfc_prot.h", "dfc_inl.h",
    "dsm2autosar_dem_dcm_conf.h", "dfes_prot.h", "dsm_confprot.h"
    which must be listed before in this file
*/

#include "dfes_decouple_inlfct.h"

#include "dfes_priv.h"

#endif

#endif
