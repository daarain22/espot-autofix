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
 ***************************************************************************************************
</RBHead>*/

/*
 **********************************************************************************************************************
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"
#include "rba_IoDiagPwr_Prv.h"

/*
 **********************************************************************************************************************
 * Configuration data (constant)
 **********************************************************************************************************************
*/
#define RBA_IODIAGPWR_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGPWR_MEMMAP_H
CONST( rba_IoDiagPwr_ConfigType, RBA_IODIAGPWR_CONST_8 ) rba_IoDiagPwr_ConfigSet_4Cyl = 0;
#define RBA_IODIAGPWR_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGPWR_MEMMAP_H

#define RBA_IODIAGPWR_START_SEC_CONFIG_DATA_POSTBUILD_16
#include RBA_IODIAGPWR_MEMMAP_H
static CONST(uint16, RBA_IODIAGPWR_CONST_16) signalTableMrly_4Cyl_cau16[RBA_IODIAGPWR_NUM_SIGNALS_MRLY] =
{
    1  /* rba_IoSigPwr_SignalMrly */
};
static CONST(uint16, RBA_IODIAGPWR_CONST_16) signalTableVltSply_4Cyl_cau16[RBA_IODIAGPWR_NUM_SIGNALS_VLTSPLY] =
{
    1, /* rba_IoExtCy327_SignalVltSply_GS1 */
    2, /* rba_IoExtCy327_SignalVltSply_GS2 */
    3  /* rba_IoExtCy327_SignalVltSply_GS3 */
};
#define RBA_IODIAGPWR_STOP_SEC_CONFIG_DATA_POSTBUILD_16
#include RBA_IODIAGPWR_MEMMAP_H

#define RBA_IODIAGPWR_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
CONST(rba_IoDiagPwr_xPbConfig_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED)rba_IoDiagPwr_ConfigSet_cast[ RBA_IODIAGPWR_NUM_CONFIGSETS ] =
{
    {
        signalTableMrly_4Cyl_cau16,
        signalTableVltSply_4Cyl_cau16
    }
};
#define RBA_IODIAGPWR_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H

/*
*! @}
*/
