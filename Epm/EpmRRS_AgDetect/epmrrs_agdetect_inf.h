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
#ifndef _EPMRRS_AGDETECT_INF_H
#define _EPMRRS_AGDETECT_INF_H

/*
 ***************************************************************************************************
 * \moduledescription
 *  interface atomic header for EpmRRS (engine position management reverse rotation stop)
 *
 * \scope               [INTERN]
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Extern includes for used states and statevariables
 ***************************************************************************************************
 */
#include "epm.h"                    // for Epm_stSync_t
#include "esc.h"                    // for DT
#include "syc.h"                    // for SYC_POSTDRIVE
#include "coeng.h"

#include "epm_prot.h"               // protected epm variables, system- and feature-constants
/*
 ***************************************************************************************************
 * Protected atomic includes
 ***************************************************************************************************
 */
#ifndef _LIBRARYABILITY_H
#include "epmrrs_agdetect_dat.h"               // protected epm variables, system- and feature-constants
#endif // _LIBRARYABILITY_H

/*
 ***************************************************************************************************
 * Extern and owned messages includes
 ***************************************************************************************************
 */
#include "epmrrs_msg.h"             // for all used messages, file is only generated for condition
/*
 ***************************************************************************************************
 * Extern services and functions includes
 ***************************************************************************************************
 */
#include "dsm.h"                    // fault path manager
#include "eep.h"                    // state of envram
#include "memlay.h"                 // use of envram
#include "srvb.h"                   // basic calculation
#include "srvx.h"                   // extended calculation

#if (CMBTYP_SY == CMBTYP_GS)
  #include "igndd.h"                // gs ignition fade out function
#endif // #endif CMBTYP_GS


/* _EPMRRS_AGDETECT_INF_H */
#endif
