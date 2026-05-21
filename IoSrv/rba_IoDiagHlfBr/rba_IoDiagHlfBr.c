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
 *
 *************************************************************************
 </RBHead>*/

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagHlfBr.h"

#if( RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagHlfBr_Prv.h"

/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/
#define  RBA_IODIAGHLFBR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGHLFBR_MEMMAP_H
/* Pointer to the selected PostBuild ConfigSet */
P2CONST(rba_IoDiagHlfBr_PbConfig_tst, AUTOMATIC, RBA_IODIAGHLFBR_APPL_CONST) rba_IoDiagHlfBr_Prv_PbConfig_pcst;
#define  RBA_IODIAGHLFBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGHLFBR_MEMMAP_H


#endif /* RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE */

