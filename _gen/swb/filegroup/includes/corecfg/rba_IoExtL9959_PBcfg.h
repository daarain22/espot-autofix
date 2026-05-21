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


#ifndef RBA_IOEXTL9959_PBCFG_H
#define RBA_IOEXTL9959_PBCFG_H
/*
**********************************************************************************************************************
* Defines/Marcos
**********************************************************************************************************************
*/
// Definition of number of post-build data sets
#define RBA_IOEXTL9959_NUM_DATASETS                                                      0x01

/* index mapping for duplicate config-sets */
// --> no duplicate config-sets

/* generate defines for changed postbuild dataset names */
#define rba_IoExtL9959_Config rba_IoExtL9959_ConfigSet_4Cyl

// Definition of max number of HBR signals over all post-build data sets
#define RBA_IOEXTL9959_MAXNUM_HBRSIGS                                                    0x02
// Definition of max number of PVMT signals over all post-build data sets
#define RBA_IOEXTL9959_MAXNUM_PVMTSIGS                                                   0x01

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define  RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_32BIT
#include RBA_IOEXTL9959_MEMMAP_H
// Declaration of pointer to index of post-build data sets
extern const uint32 rba_IoExtL9959_ConfigSet_4Cyl;
#define  RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_32BIT
#include RBA_IOEXTL9959_MEMMAP_H
#endif



