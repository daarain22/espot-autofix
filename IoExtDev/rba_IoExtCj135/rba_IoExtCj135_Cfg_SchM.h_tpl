/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTCJ135_CFG_SCHM_H
#define RBA_IOEXTCJ135_CFG_SCHM_H

#include "rba_BswSrv.h"

/*
 **********************************************************************************************************************
 *
 * Note on exclusive area "Set, Read requests":
 * If at least one rba_IoExtCj135 interface function is called from other cores than the rba_IoExtCj135_Proc_10ms
 * and IRQ functions and the IRQ rba_IoExtCj135_ISR (rba_Gtm_rba_IoExtCj135_HtrCtrl_ISR),
 * then this exclusive area must be expanded to a CommonLock (Spinlock + Interrupt Lock).
 * Else this exclusive area can be expanded to a interrupt lock
 *
 **********************************************************************************************************************
 */

/* global interrupt lock */
#define SchM_Enter_rba_IoExtCj135_GlobalVariables() RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtCj135_GlobalVariables()  RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* endif RBA_IOEXTCJ135_CFG_SCHM_H */
#endif
