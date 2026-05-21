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



#ifdef _APP_VD_INF_H
#error "Nested includes of interface headers belonging to an atomic component are not allowed!!!"
#endif

#ifndef _APP_VD_INF_H
#define _APP_VD_INF_H
/*
***************************************************************************************************
* Public Includes
***************************************************************************************************
*/
#include "dsm.h"               /* include of diagnostics */
#include "byp.h"               /* include of diagnostics */
#include "srvb.h"              /* include of libraries */
#include "srvx.h"
#include "signals.h"           /* include of diagnostics */

#include "adc.h"               /* include of ADC */
#include "mocadc.h"            /* include of ADC monitoring */
#include "dio.h"               /* DIO module from HWE                               */
#include "brk.h"               /* include of Brake */
#include "clth.h"              /* include of Clutch */
#include "vehv.h"              /* include of vehicle speed */
#include "epm.h"               /* include of engine speed */
#ifndef _SYC_H
#include "syc.h"               /* include of system control module */
#endif
#ifndef _EEP_H
#include "eep.h"               /* include of eep_auto_conf.h - automatically generated file */
#endif
#ifndef _COENG_H
#include "coeng.h"             /* include of coeng system constants */
#endif
#if (NMTYP_SY == 3)
#include "nmhigh.h"            /* needed for NMHigh_SetPostDrvReas() */
#endif
#include "app.h"               /* include own header */
#include "app_vd_pub.h"        /* include of header file*/

#include "srv_ascetservices.h"
#include "dsm_ascetservices.h"
#include "stddefme.h"           /* Needed for MAXINT16  */

/*
***************************************************************************************************
* Protected Includes (package wide includes)
***************************************************************************************************
*/
#include "app_vd_prot.h"       /* include of Virtual Device */

#include "app_vd_dat.h"        /* include of DAMOS-header Virtual Device */
#include "app_dd1_dat.h"       /* include of DAMOS-header Device Driver 1 */
#include "app_dd2_dat.h"       /* include of DAMOS-header Device Driver 2 */
#include "app_plaus12_dat.h"   /* include of DAMOS-header plausibility check */
#include "app_selsig_dat.h"    /* include of DAMOS-header select signal */
#include "app_plausbrk_dat.h"  /* include of DAMOS-header plausibility with brake */
#include "app_chksig_dat.h"    /* include of DAMOS-header error reaction */
#include "app_kickdown_dat.h"  /* include of DAMOS-header kickdown */


#include "app_msg.h"           /* include of mcop-header */
/*
***************************************************************************************************
* Inline Functions
***************************************************************************************************
*/

#include "app_plaus12_inl.h"   /* include of Inline-header plausibility check */
#include "app_selsig_inl.h"    /* include of Inline-header select signal */
#include "app_plausbrk_inl.h"  /* include of Inline-header plausibility with brake */
#include "app_chksig_inl.h"    /* include of Inline-header error reaction */
#include "app_kickdown_inl.h"  /* include of Inline-header kickdown */

#if APP_ENAADDLPSDPNT_SC

#include "app_actrener_dat.h"

#include "app_actrener_inl.h"
#endif

/*
***************************************************************************************************
* Library functions with inline/no-inline implementation
***************************************************************************************************
*/

#endif
