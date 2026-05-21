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

#ifndef _EPMCRS_DIAG_INF_H
#define _EPMCRS_DIAG_INF_H


/**
 ***************************************************************************************************
 * \moduledescription
 * interface header for epmcrs_diag
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "epm.h"
#include "esc.h"
#include "srvb.h"
#include "srvx.h"
#include "dsm.h"
#include "coeng.h"
#include "cpu.h"

/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "epm_prot.h"


#ifndef _LIBRARYABILITY_H
#include "epmcrs_diag_dat.h"
#include "epmcrs_msg.h"
#if ((EPM_DIAGSPC_SY == 1) || (EPM_DIAGSPC_SY == 3))
#include "epmhspc_check_auto_conf.h"
#endif
#endif

#ifndef CMBTYP_SY
    #error >>>> 'CMBTYP_SY' not defined!
#endif
#ifndef CMBTYP_DS
    #error >>>> 'CMBTYP_DS' not defined!
#endif
#ifndef EPM_SYNCSLV_SY
    #error >>>> 'SYNCSLV_SY' not defined!
#endif

#if ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))
#include "can.h"                /* needed for master/slave CAN communication */
#endif  // ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))

/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Library functions with inline/no-inline implementation (always include the code)
 ***************************************************************************************************
 */


/* _EPMCRS_DIAG_INF_H                                                                             */
#endif
