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

#ifndef _DINH_INF_H
#define _DINH_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "srvb.h"   /* include service lib, because the dsm headers use its macros                */
#include "memlay.h"
#include "dsm.h"    /* Interface Type definitions, equates and prototypes                         */
#include "os.h"     /* For access to ActivateTask() API of EbOS package                           */


/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */

#include "dfc_prot.h"               /* Status array prototype                                     */
#include "dfes_prot.h"              /* Mask and access macros for the status words from the lib   */
#include "dinh_prot.h"              /* Own declarations                                           */
#include "dsq_prot.h"               /* Mask and access macros for the status words from the lib   */
#include "dsched_prot.h"            /* Access to DSCHED_St[], needs CMBTYP_SY and DSCHED_COEOM_SY */
#include "dsmaux_prot.h"            /* Access to DSMAUX_stTranGlbJob                               */
#include "dfes_dia_prot.h"          /* Prototype for DFES_IsVisible                               */


#ifndef _LIBRARYABILITY_H
#include "dsched_auto_confpriv.h"   /* access to DSCHED_FID_MAX_NUM_NO_ACKN                       */
#include "dsm_confprot.h"           /* access to DSM lock macro                                   */
#include "dinh_dat.h"               /* include the damos headerfile                               */
#include "dsmconf_auto_confprot.h"  /* include the configuration header                           */


#endif /* non libraryability */


#endif
