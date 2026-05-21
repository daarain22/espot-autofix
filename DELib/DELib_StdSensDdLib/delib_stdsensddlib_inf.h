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




#ifndef _DELIB_STDSENSDDLIB_INF_H
#define _DELIB_STDSENSDDLIB_INF_H

#include "common.h"
#include "dsm.h"
#include "srvb.h"
#include "srvx.h"
#include "devlib.h"
#include "ats.h"
#include "pwm.h"
#include "delib.h"
#include "delib_glbdef_dat.h"
#include "delib_glbdef.h"
#include "delib_stdsensddlib_dat.h"
#include "delib_stdsens_dat.h"
#include "hesrv.h"

#include "delib_glbdefac_dat.h"
#include "delib_glbdefac_pub.h"
#if(COL_STDSENSPNP_FEAT==1)
    #include "codvar.h"
#endif
#if (COL_SENTSENS_FEAT == 1)
#if(ECU_GENR_SY == 6)
#include "rba_SentAdapt.h" 
#else
  #include "pcsi.h"
#endif
#endif
#endif
