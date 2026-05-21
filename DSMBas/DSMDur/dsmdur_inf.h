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
 *          Interface header file for DSMDUR
 * \scope   API
 *********************************************************************
 */

#ifndef _DSMDUR_INF_H
#define _DSMDUR_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "srvb.h"
#include "memlay.h"
#include "dsm.h"            /* Interface Type definitions, equates and prototypes               */

#ifndef _LIBRARYABILITY_H
#include "eep.h"
#endif

#include "dsmdur_priv.h"    /* access to dsmdur variables is restricted by private header */

/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */
#include "dfc_prot.h"
#include "dfes_prot.h"
#include "dsmdur_prot.h"
#include "dfes_dia_prot.h"    /* prototypes of dia interface configuration variables              */
#include "dsm_confprot.h"
#include "dsmaux_prot.h"


#ifndef _LIBRARYABILITY_H
#include "dsmdur_dat.h"
#endif

#endif
