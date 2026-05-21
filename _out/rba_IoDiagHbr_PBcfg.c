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
#include "rba_IoDiagHbr.h"

#include "rba_IoExtL9959.h"
#if (!defined(RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_IoDiagHbr.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif


/*
**********************************************************************************************************************
* Configuration data (constants)
**********************************************************************************************************************
*/

#define RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGHBR_MEMMAP_H
CONST(rba_IoDiagHbr_ConfigType, RBA_IODIAGHBR_CONST_8) rba_IoDiagHbr_ConfigSet_4Cyl = 0;
#define RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGHBR_MEMMAP_H

#define RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_16
#include RBA_IODIAGHBR_MEMMAP_H
static CONST(uint16, RBA_IODIAGHBR_CONST_16) signalTableHbr_4Cyl_cau16[RBA_IODIAGHBR_NUM_SIGNALS] =
{
    1, /* ThrVlv_O_T_B1 */
    2  /* TrbCh_O_T_B1 */
};
#define RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_16
#include RBA_IODIAGHBR_MEMMAP_H

#define RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H
CONST(rba_IoDiagHbr_PbConfig_tst, RBA_IODIAGHBR_CONST_UNSPECIFIED)
rba_IoDiagHbr_ConfigSet_cast [RBA_IODIAGHBR_CONFIGSETCOUNT] =
{
    {
        signalTableHbr_4Cyl_cau16
    }
};
#define RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H

