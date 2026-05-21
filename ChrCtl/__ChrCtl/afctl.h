/*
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
 *  E D C / M E D - public header of structural component EGRClg
 *
 *  Hint:
 *  -----
 *  This header contains includes only. The relationship of header files to the section order for
 *  the sections 1 to 3 might be violated in some execptional cases.
 *
 ***************************************************************************************************
 */

#ifndef _AFCTL_H                             /* protect multiple includes                        */
#define _AFCTL_H

/*
 ***************************************************************************************************
 * Re-Export Section: include structural comp header if necessary (this should be an exception)
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * STC Section: include public header of the structural component AFCtl
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */

#if (PAIRFLTDSPRS_SY == 1)          /* only necessary if Pressure Sensor after AirFlt is mounted */
#include "afctl_plltndet_pub.h"     /* public header of functional component AFCtl_PlltnDet */
#include "afctl_padj_pub.h"         /* public header of functional component AFCtl_PAdj */
#endif


#if (AFVLV_AVL_SY == 1)             /* only necessary if Air Filter Valve is mounted  */
#include "afctl_ctlvalcalc_pub.h"   /* public header of functional component AFCtl_CtlValCalc */
#endif

/*
 ***************************************************************************************************
 * INL Section: include all inline functions of the atomic components
 ***************************************************************************************************
 */

#endif/* _AFCTL_H */