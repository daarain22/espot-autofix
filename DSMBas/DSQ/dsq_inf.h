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
 *          Interface header file for DSQ
 * \scope   API
 *********************************************************************
 */

#ifndef _DSQ_INF_H
#define _DSQ_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "dsm.h"              /* Interface Type definitions, equates and prototypes               */


/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */

#include "dsq_prot.h"       /* Prototype of status array                                          */
#include "dfc_prot.h"       /* limit of dfc numbers, used as lower boundary                       */
#include "dinh_prot.h"      /* interface definition for inhibit handler                           */
#include "dinh_inlfct.h"    /* handle number of active inhibit updates via inline function        */
#include "dsm_confprot.h"   /* access to DSM lock macro */

#ifndef _LIBRARYABILITY_H
 /* include the damos headerfile */
#include "dfc_dat.h"        /* Declaration for DSQ_stClct_mp                                      */
#include "dsq_dat.h"        /* Own DAMOS header                                                   */
#endif

#ifndef _LIBRARYABILITY_H
 /* include the configuration header */
#include "dsmconf_auto_confprot.h"
#endif


#endif
