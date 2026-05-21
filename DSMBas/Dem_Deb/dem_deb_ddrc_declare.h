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

#ifndef DEM_DEB_DDRC_DECLARE_H_
#define DEM_DEB_DDRC_DECLARE_H_

/* Mixing DGS and CDG header hierarchy leads to many problems due to overlapping declarations.
 * So we introduced the *_share.h files
 */

#include "gnu_pragma_conf.h"/* pragma for dsm lock */
#include "memlay.h"         /* memlay pragma for dfc_st */

#include "dsm_demdeb_share.h"
#include "dfc_demdeb_share.h"
#include "ddrc_auto_prot.h" /* access to DDRC_CT_AR*_DEB */
#include "ddrc_demdeb_share.h"


#endif /* DEM_DEB_DDRC_DECLARE_H_ */
