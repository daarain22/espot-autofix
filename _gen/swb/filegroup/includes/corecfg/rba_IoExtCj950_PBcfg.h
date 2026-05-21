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

#ifndef RBA_IOEXTCJ950_PBCFG_H
#define RBA_IOEXTCJ950_PBCFG_H
/*
**********************************************************************************************************************
* Defines/Marcos
**********************************************************************************************************************
*/
#define RBA_IOEXTCJ950_NUM_DATASETS         0x1u

#define RBA_IOEXTCJ950_4CYL_NUM_DEV         0x3u

// Index mapping for duplicate config-sets
// --> no duplicate config-sets

#define rba_IoExtCj950_Config               rba_IoExtCj950_ConfigSet_4Cyl

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define  RBA_IOEXTCJ950_START_SEC_CONST_32
#include RBA_IOEXTCJ950_MEMMAP_H
extern const uint32 rba_IoExtCj950_ConfigSet_4Cyl;

#define  RBA_IOEXTCJ950_STOP_SEC_CONST_32
#include RBA_IOEXTCJ950_MEMMAP_H
#endif

