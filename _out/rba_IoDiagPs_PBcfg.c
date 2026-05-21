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

/*
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"
#include "rba_IoDiagPs_Prv.h"
#include "rba_IoExtCj135_HtrStgDiag.h"
/* No AUTOSAR version check for the previous header due to use for Cdrv signals */
#include "rba_IoExtCj950.h"
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_IoDiagPs.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 **********************************************************************************************************************
 * Configuration data (constant)
 **********************************************************************************************************************
*/
#define RBA_IODIAGPS_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGPS_MEMMAP_H
CONST( rba_IoDiagPs_ConfigType, RBA_IODIAGPS_CONST_8 ) rba_IoDiagPs_ConfigSet_4Cyl = 0;
#define RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGPS_MEMMAP_H

#define RBA_IODIAGPS_START_SEC_CONFIG_DATA_POSTBUILD_16
#include RBA_IODIAGPS_MEMMAP_H
static CONST(uint16, RBA_IODIAGPS_CONST_16) signalTableDio_4Cyl_cau16[RBA_IODIAGPS_NUM_SIGNALS_DIO] =
{
    0, /* APP1HWTyp_O_D */
    0, /* APP2HWTyp_O_D */
    0, /* APPKD_I_D */
    1, /* A_S_EKPR */
    2, /* A_S_LDP */
    0, /* AirCCmprRedTrq_O_D */
    0, /* AirCCmpr_O_D */
    0, /* AirCSwt_I_D */
    0, /* AltIO_O_D */
    0, /* CRCMNSWT_I_D */
    0, /* ClthIntrLck_I_D */
    0, /* Clth_I_D */
    0, /* DUMMY_A_P_AVSA_1A */
    0, /* DUMMY_A_P_AVSA_1B */
    0, /* DUMMY_A_P_AVSA_2A */
    0, /* DUMMY_A_P_AVSA_2B */
    0, /* DUMMY_A_P_AVSA_3A */
    0, /* DUMMY_A_P_AVSA_3B */
    0, /* DUMMY_A_P_AVSA_4A */
    0, /* DUMMY_A_P_AVSA_4B */
    0, /* DUMMY_ColdStartValve_PS */
    0, /* DUMMY_HFM_PS */
    0, /* DUMMY_P_WGV */
    3, /* EMDmp0_O_D */
    4, /* EMDmp1_O_D */
    0, /* EMDmp2_O_D */
    0, /* EMDmp3_O_D */
    0, /* EpmCaSI1_I_D */
    0, /* HEGO_adS2B1BiDirRi */
    5, /* HEGO_adS2B1HtrPs */
    6, /* OILPCTL_O_D */
    0, /* OilP1_I_D */
    0, /* OilP2_I_D */
    7, /* P_LBK */
    8, /* P_SUV */
    9, /* SCtPmp2_O_D */
    0, /* Stm_LockSignal */
    10, /* Stm_PwrStg1 */
    11, /* Stm_PwrStg2 */
    0, /* Stm_StartSignal */
    0  /* T50Rx_I_D */
};
static CONST(uint16, RBA_IODIAGPS_CONST_16) signalTablePwm_4Cyl_cau16[RBA_IODIAGPS_NUM_SIGNALS_PWM] =
{
    1, /* EngSpd_O_P */
    2, /* Fan0_O_P */
    3, /* KPE_O_P */
    4, /* P_TEV */
    5, /* PortPhaIntkB1 */
    0  /* PortPhaOutlB1 */
};
static CONST(uint16, RBA_IODIAGPS_CONST_16) signalTableCdrv_4Cyl_cau16[RBA_IODIAGPS_NUM_SIGNALS_CDRV] =
{
    1  /* rba_IoExtCj135_HtrCtrl0 */
};
#define RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_16
#include RBA_IODIAGPS_MEMMAP_H

CONST(rba_IoDiagPs_xPbConfig_tst, RBA_IODIAGPS_CONST_UNSPECIFIED)rba_IoDiagPs_ConfigSet_cast[ RBA_IODIAGPS_NUM_CONFIGSETS ] =
{
    {
        signalTableDio_4Cyl_cau16,
        signalTablePwm_4Cyl_cau16,
        signalTableCdrv_4Cyl_cau16
    }
};
#define RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H

/*
*! @}
*/
