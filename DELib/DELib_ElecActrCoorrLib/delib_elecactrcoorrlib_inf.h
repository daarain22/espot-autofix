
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

#ifndef DELIB_ELECACTRCOLIB_INF_H_
#define DELIB_ELECACTRCOLIB_INF_H_

#include "common.h"
#include "dsm_ascetservices.h"
#include "srv.h"
#include "ats.h"
#include "eep.h"
#include "reset.h"
#include "coeng.h"
#include "syc.h"
#if(SYSDIAG_NRAFTRUNCOORRARRELEM_SC > 0)
#include "sysdiag.h"
#endif
#include "hesrv.h"
#include "dsm.h"
#include "ddrc_prot.h"
#include "dsmrdy_prot.h"
#include "avs.h"
#include "byp.h"
#include "brk.h"
#include "epm.h"
 
	#if (ECU_GENR_SY == 3) /* EDC17 */
		#include "diagcom.h"
		#include "basutil.h" 
	#endif
	#if(ECU_GENR_SY == 6) /* MDGC1 */
		#include "dcm.h"
	#endif
#include "dedia.h"
#include "t15.h"
#include "delib.h"
#include "delib_elecactr_auto.h"
#if(COL_HBR_FEAT == 1)
#include "hbr.h"
#endif/*(COL_HBR_FEAT == 1)*/
#include "elecactr.h"
#include "delib_elecactr_auto.h"
#include "delib_glbdef.h"
#include "delib_elecactr_dat.h"
#include "delib_glbdefac_dat.h"
#include "delib_elecactrcoorrlib_dat.h"
#include "delib_elecactrvdsnsrlib_dat.h"
#endif //DELIB_ELECACTRCOLIB_INF_H_
