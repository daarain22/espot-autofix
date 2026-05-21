 /*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *  Hint:
 *  -----
 *  This header contains includes only. The relationship of header files to the section order for
 *  the sections 1 to 3 might be violated in some exceptional cases.
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/


#ifndef _OILPCTL_H                                        /* protect multiple includes             */
#define _OILPCTL_H                                        /* obsolete when consolidation is ready  */

/*
 ***************************************************************************************************
 * Re-Export Section: include structural comp header if necessary (this should be an exception)
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * STC Section: include public header of the structural component ECl
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */

#ifndef OILPMP_CTL_SY
    #error >>>> 'OILPMP_CTL_SY' not defined!
#endif

#if (OILPMP_CTL_SY == 1)
// #include "oilpctl_gov_pub.h"
   #include "oilpctl_sthss_pub.h"
#endif

#if (OILPMP_CTL_SY == 0)
  #include "oilpctl_swtvlv_pub.h"
  #include "oilpctl_dd_pub.h"
#endif


/*
 ***************************************************************************************************
 * INL Section: include all inline functions of the atomic components
 ***************************************************************************************************
 */

#endif                                                  /* _OILPCTL_H                              */
