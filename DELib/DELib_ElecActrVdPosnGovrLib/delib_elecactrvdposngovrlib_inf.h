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
 ***************************************************************************************************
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
 * $FDEF______:$
 *
 ***************************************************************************************************
 </RBHead>*/

#ifndef DELIB_ELECACTRVDPOSNGOVRLIB_INF_H
#define DELIB_ELECACTRVDPOSNGOVRLIB_INF_H


#include "common.h"
#include "srv_ascetservices.h"
#include "dsm_ascetservices.h"
#include "srv.h"
#include "ats.h"
#include "eep.h"
#include "reset.h"
#include "coeng.h"
#include "syc.h"
#include "hesrv.h"
#include "pwm.h"
#include "devlib.h"
#include "dedia.h"
#include "dio.h"
#include "byp.h"
#include "dsm.h"
#include "ddrc_prot.h"
#include "dsmrdy_prot.h"
#include "pwm.h"
#include "pmd.h"
#include "delib.h"
#include "delib_elecactr_auto.h"
#include "elecactr.h"
#include "delib_glbdef.h"
#include "delib_elecactr_dat.h"
#include "delib_elecactrgovrlib_dat.h"
#include "delib_elecactrvdposngovrlib_dat.h"
#include "delib_glbdefac_dat.h"















#if (COL_ELECACTR_FEAT == 1)

#if (COL_SENTCAL_FEAT == 1)
#if(ECU_GENR_SY == 6)
#include "rba_SentAdapt.h" 
#else
#include "pcsi.h"
#endif
#endif
#if(COL_HBR_FEAT == 1)
#include "hbr.h"
#endif


#endif /*COL_ELECACTR_FEAT == 1*/

#endif /*delib_eleactrvdgovrlin_inf_h*/
