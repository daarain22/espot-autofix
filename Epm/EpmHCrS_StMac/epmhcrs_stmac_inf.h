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
 *    Administrative Information (automatically filled in by [N]estor)   *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *************************************************************************
 *
 * $FDEF______:$
 *
 *************************************************************************
 * Points to be taken into consideration when/if the H-file is modified:
 *
 * $LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef     _EPMHCRS_STMAC_INF_H
#define     _EPMHCRS_STMAC_INF_H                /* module identifier */



/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "epm_pub.h"
#include "cpu.h"
#include "mcu.h"
#include "bfx.h"
#include "mfx.h"


/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "epm_prot.h"


#ifndef _LIBRARYABILITY_H
#include "epmhcrs_stmac_dat.h"
#include "epmhcrs_msg.h"
#endif

/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */

#include "epmhcrs_sigbuf_inf.h"
#include "epmhcrs_dynplaus_inf.h"
#include "epmhcrs_inctcntr_inf.h"

#include "epmhcrs_stmac_inl.h"


#endif
