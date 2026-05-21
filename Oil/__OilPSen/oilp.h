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

#ifndef _OILP_H                             /* protect multiple includes             */
#define _OILP_H



/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */

#ifndef OILPMP_CTL_SY
    #error >>>> 'OILPMP_CTL_SY' not defined!
#endif

#ifndef OILPMPTYP_SC
    #error >>>> 'OILPMPTYP_SC' not defined!
#endif

#ifndef OILPSEN_SY
    #error >>>> 'OILPSEN_SY' not defined!
#endif

#ifndef OILPSEN_DRQREQ_SC
    #error >>>> 'OILPSEN_DRQREQ_SC' not defined!
#endif

#ifndef OILPSNSRTYP_SC
    #error >>>> 'OILPSNSRTYP_SC' not defined!
#endif

#if ( OILPSEN_SY == 1 ) && ((OILPSNSRTYP_SC == 2) || ((OILPSNSRTYP_SC == 0) &&(( OILPSEN_DRQREQ_SC == 1 ) || ( OILPMP_CTL_SY == 1 ) || (OILPMPTYP_SC == 255) || (OILPMPTYP_SC == 1))))
  #include "oilp_dd_pub.h"
//  #include "oilp_vd_pub.h"
#endif

#endif                                                  /* _OILP_H                       */
