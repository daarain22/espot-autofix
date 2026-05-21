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
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoSigDio.h"

#include "rba_IoSigDio_DioOverAdc.h"
#if (!defined(RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_MAJOR_VERSION) || (RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_MINOR_VERSION) || (RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtCj950.h"
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoMcuDio.h"
#if (!defined(RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtNull_Dio.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif



/*
 **********************************************************************************************************************
 * Configuration data
 **********************************************************************************************************************
*/
#define RBA_IOSIGDIO_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGDIO_CFG_MEMMAP_H
// Index of data set "rba_IoSigDio_ConfigSet_4Cyl"
const rba_IoSigDio_ConfigType rba_IoSigDio_ConfigSet_4Cyl = 0;
#define RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGDIO_CFG_MEMMAP_H

#define  RBA_IOSIGDIO_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H
// Array of descriptors of all signals used in data set "rba_IoSigDio_ConfigSet_4Cyl"
static const rba_IoSigDio_SignalConfig_tst rba_IoSigDio_ConfigSet_4CylSignalDescs_acst[RBA_IOSIGDIO_CFG_NUM_SIGNALS] =
{
    {
        // Signal "APP1HWTyp_O_D"
        rba_IoExtNullConf_rba_IoExtNull_SignalDio_APP1HWTyp_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL,
        FALSE
    },
    {
        // Signal "APP2HWTyp_O_D"
        rba_IoExtNullConf_rba_IoExtNull_SignalDio_APP2HWTyp_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL,
        FALSE
    },
    {
        // Signal "APPKD_I_D"
        rba_IoExtNullConf_rba_IoExtNull_SignalDio_APPKD_I_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL,
        FALSE
    },
    {
        // Signal "A_S_EKPR"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_A_S_EKPR,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "A_S_LDP"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_A_S_LDP,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "AirCCmprRedTrq_O_D"
        rba_IoExtNullConf_rba_IoExtNull_SignalDio_AirCCmprRedTrq_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL,
        FALSE
    },
    {
        // Signal "AirCCmpr_O_D"
        rba_IoExtNullConf_rba_IoExtNull_SignalDio_AirCCmpr_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL,
        FALSE
    },
    {
        // Signal "AirCSwt_I_D"
        rba_IoExtNullConf_rba_IoExtNull_SignalDio_AirCSwt_I_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL,
        FALSE
    },
    {
        // Signal "AltIO_O_D"
        rba_IoExtNullConf_rba_IoExtNull_SignalDio_AltIO_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL,
        FALSE
    },
    {
        // Signal "CRCMNSWT_I_D"
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_CRCMNSWT_I_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_DIO,
        FALSE
    },
    {
        // Signal "ClthIntrLck_I_D"
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_ClthIntrLck_I_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_DIO,
        FALSE
    },
    {
        // Signal "Clth_I_D"
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_Clth_I_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_DIO,
        TRUE
    },
    {
        // Signal "DUMMY_A_P_AVSA_1A"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_1A,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "DUMMY_A_P_AVSA_1B"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_1B,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "DUMMY_A_P_AVSA_2A"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_2A,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "DUMMY_A_P_AVSA_2B"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_2B,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "DUMMY_A_P_AVSA_3A"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_3A,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "DUMMY_A_P_AVSA_3B"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_3B,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "DUMMY_A_P_AVSA_4A"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_4A,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "DUMMY_A_P_AVSA_4B"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_A_P_AVSA_4B,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "DUMMY_ColdStartValve_PS"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_ColdStartValve_PS,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "DUMMY_HFM_PS"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_HFM_PS,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "DUMMY_P_WGV"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_DUMMY_P_WGV,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "EMDmp0_O_D"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_EMDmp0_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "EMDmp1_O_D"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_EMDmp1_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "EMDmp2_O_D"
        rba_IoExtNullConf_rba_IoExtNull_SignalDio_EMDmp2_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL,
        FALSE
    },
    {
        // Signal "EMDmp3_O_D"
        rba_IoExtNullConf_rba_IoExtNull_SignalDio_EMDmp3_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL,
        FALSE
    },
    {
        // Signal "EpmCaSI1_I_D"
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_EpmCaSI1_I_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_DIO,
        FALSE
    },
    {
        // Signal "HEGO_adS2B1BiDirRi"
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_HEGO_adS2B1BiDirRi,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_DIO,
        TRUE
    },
    {
        // Signal "HEGO_adS2B1HtrPs"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_HEGO_adS2B1HtrPs,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "OILPCTL_O_D"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_OILPCTL_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "OilP1_I_D"
        rba_IoExtNullConf_rba_IoExtNull_SignalDio_OilP1_I_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_NULL,
        FALSE
    },
    {
        // Signal "OilP2_I_D"
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_OilP2_I_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_DIO,
        TRUE
    },
    {
        // Signal "P_LBK"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_P_LBK,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "P_SUV"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_P_SUV,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "SCtPmp2_O_D"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_SCtPmp2_O_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        TRUE
    },
    {
        // Signal "Stm_LockSignal"
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_Stm_LockSignal,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_DIO,
        FALSE
    },
    {
        // Signal "Stm_PwrStg1"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_Stm_PwrStg1,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "Stm_PwrStg2"
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_Stm_PwrStg2,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_CJ950,
        FALSE
    },
    {
        // Signal "Stm_StartSignal"
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_Stm_StartSignal,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_DIO,
        FALSE
    },
    {
        // Signal "T50Rx_I_D"
        rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_T50Rx_I_D,
        RBA_IOSIGDIO_CFG_DEVICE_TYPE_DIO,
        FALSE
    }
};

// Array with all configured post build data sets
const rba_IoSigDio_PbConfig_tst rba_IoSigDio_PbConfigTable_ast[RBA_IOSIGDIO_NUM_CONFIGSETS] =
{
    {
        rba_IoSigDio_ConfigSet_4CylSignalDescs_acst
    }
};

#define  RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H
