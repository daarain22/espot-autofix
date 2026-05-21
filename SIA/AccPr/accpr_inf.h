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

#ifndef ACCPR_INF_H_
#define ACCPR_INF_H_


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "sia.h"
#include "accpr_dat.h"

#include "accpr_prot.h"
#ifdef ACCPRAPPL_PUB_H_       // include only when FC AccPrAppl exists in BC SIA
#include "accprappl_prot.h"   // include external function prototype
#endif

#include "rba_EcuSecu.h"      // necessary for interaction with package EcuSecu
#include "rba_MemLay.h"       // necessary for interaction with package MemLay

#include "accpr_auto_conf.h"  // necessary for NUM_STAT_SECTIONS and NUM_DYN_SECTIONS


#endif /* ACCPR_INF_H_ */
