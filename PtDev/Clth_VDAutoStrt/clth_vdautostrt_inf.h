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

#ifndef _CLTH_VDAUTOSTRT_INF_H
#define _CLTH_VDAUTOSTRT_INF_H

/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "dsm.h"              /* DSM header */
/* clearcase 450 test integration */
/* stm module only required for clth_vd_autostrt and not available in NON-B8 PST */
#if(TRA_INTERLOCK_SY > 0)
#include "stm.h"             /* stm Configuration file                                        */
#endif

#include "srvx.h"            /* extended service library header file                          */
#include "eep.h"
#include "syc.h"
#include "clth.h"
#include "clth_vdautostrt_pub.h"



/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */
#include "clth_prot.h"
#include "clth_vdautostrt_dat.h"       /* DAMOS generated header */
#include "clth_dd_dat.h"               /* needed due to reference to Clth_swtSig_C until the
                                          correct export import meachnism is found */
#include "clth_msg.h"
/*
 ***************************************************************************************************
 * Inline Functions
 ***************************************************************************************************
 */

#include "clth_vdautostrt_inl.h"
#include "clth_vdautostrt_inl1.h"

#endif                                                  /* _CLTH_VD_INF_H                  */
