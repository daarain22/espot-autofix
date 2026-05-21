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
 *          Interface header file for DTR
 * \scope   API
 *********************************************************************
 */

#ifndef _DTR_INF_H
#define _DTR_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "eep.h"
#include "srvb.h"
#include "dsm.h"            /* Interface Type definitions, equates and prototypes                 */
                            /* from DSM point of view - ASW; normal use of DSM service            */
                            /* especially "dtr_auto_pub.h" is included via "dsm.h" !!             */
#include "dsm_confprot.h"   /* DSM Service macro definitions */
/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */

#include "dtr_prot.h"           /*  Declaration of own variables                                  */
#include "dfes_prot.h"          /*  especially extern declaration of DFES_stCtlSetting            */


#ifndef _LIBRARYABILITY_H
#include "dtr_dat.h"

#if (DSMBAS_CENSUPPDTR_SC > 0)
/* necessary to get _SY conditions for control/disable bit positions in dfc_confprot.h
libraryability is no longer supported. For a library conform implementation
every access to configurable data must be via linkable objects  */
#include "dfc_dat.h"
#include "dfc_confprot.h"   /* To access the control/disable mask bit positions of the DFC        */
#include "dfes_inl.h"
#include "dfc_inl.h"        /* Access the DFC disable mask calibration value                      */
#endif  /* DSMBAS_CENSUPPDTR_SC */

#endif /* _LIBRARYABILITY_H */

#endif /* _DTR_INF_H */
