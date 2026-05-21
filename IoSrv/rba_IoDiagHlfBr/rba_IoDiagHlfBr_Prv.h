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

#ifndef RBA_IODIAGHLFBR_PRV_H
#define RBA_IODIAGHLFBR_PRV_H


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagHlfBr.h"

#if( RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagHlfBr_Det.h"

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

#if defined DEM_EVENTID_INVALID
# define RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT               DEM_EVENTID_INVALID
#else
# define RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT               0x0u
#endif

/* Macro to check HlfBr signal ID */
#if ( RBA_IODIAGHLFBR_NUM_SIGNALS == 0 )
# define RBA_IODIAGHLFBR_SIG_ID_IS_IN_RANGE( x ) ( FALSE )
#else
# define RBA_IODIAGHLFBR_SIG_ID_IS_IN_RANGE( x ) (( x ) < RBA_IODIAGHLFBR_NUM_SIGNALS )
#endif

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define  RBA_IODIAGHLFBR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGHLFBR_MEMMAP_H
/* Pointer to the selected post-build configuration data set */
extern P2CONST(rba_IoDiagHlfBr_PbConfig_tst, AUTOMATIC, RBA_IODIAGHLFBR_APPL_CONST)
rba_IoDiagHlfBr_Prv_PbConfig_pcst;
#define  RBA_IODIAGHLFBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IODIAGHLFBR_MEMMAP_H

#define RBA_IODIAGHLFBR_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGHLFBR_MEMMAP_H
extern CONST(rba_IoDiagHlfBr_DeviceInterface_tst, RBA_IODIAGHLFBR_CONST_UNSPECIFIED)
rba_IoDiagHlfBr_DummyDeviceInterface_st;
#define RBA_IODIAGHLFBR_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGHLFBR_MEMMAP_H

#endif /* RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE */


#endif /* END RBA_IODIAGHLFBR_PRV_H */

