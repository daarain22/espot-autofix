/*<RBHead>
*************************************************************************
* *
* ROBERT BOSCH GMBH *
* STUTTGART *
* *
* Alle Rechte vorbehalten - All rights reserved *
* *
*************************************************************************
*************************************************************************
* Administrative Information (automatically filled in by eASEE) *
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

#ifndef _DEDIA_H                                        /* protect multiple includes             */
#define _DEDIA_H


/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */

/* Includes for diesel systems or all FCs are selected */
#if (( DEDIA_VRNTCONF_SY == 0 ) || ( DEDIA_VRNTCONF_SY == 1 ))
#include "devlib.h"                             /* Include DevLib Header */
#endif

/* New DGS selectable FCs which are additional selectable */
#if (DIAACTR_ELECPSDIAGCMPNENA_SC == 1)
#include "diaactr_elecpsdiag_pub.h"             /* Include component specific public header */
#endif

#if (DIAACTR_ELECCTRLLINEDIAGCPTENA_SC == 1)    /* Is FC:DiaActr_ElecCtrlLineDiag enabled? */
#include "diaactr_elecctrllinediag_pub.h"       /* Include public header for the FC */
#endif

#if (DIAACTR_ELECHBRDGDIAGENA_SC == 1)          /* Is FC:DiaActr_ElecHBrdgDiag enabled? */
#include "diaactr_elechbrdgdiag_pub.h"          /*Include public header of FC:DiaActr_ElecHBrdgDiag*/
#endif

#endif /* _DEDIA_H */
