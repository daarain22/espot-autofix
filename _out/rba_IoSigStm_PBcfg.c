/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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
#include "rba_IoSigStm.h"

#include "rba_IoSigDio.h"
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGSTM_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION != RBA_IOSIGSTM_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif



/*
 **********************************************************************************************************************
 * Configuration data
 **********************************************************************************************************************
*/
#define RBA_IOSIGSTM_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGSTM_CFG_MEMMAP_H
// Index of data set "rba_IoSigStm_ConfigSet_4Cyl"
const rba_IoSigStm_ConfigType rba_IoSigStm_ConfigSet_4Cyl = 0;
#define RBA_IOSIGSTM_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#define  RBA_IOSIGSTM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGSTM_CFG_MEMMAP_H


// Array of all signals names used
static const rba_IoSigStm_idSignal_tu16 rba_IoSigStm_ConfigSet_SignalNames_au16[RBA_IOSIGSTM_CFG_NUM_SIGNALS] =
{
    rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_PwrStg1,               // Signal "Stm_PwrStg1"
    rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_PwrStg2,               // Signal "Stm_PwrStg2"
    rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_StartSignal,           // Signal "Stm_StartSignal"
    RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED,
    rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_LockSignal,            // Signal "Stm_LockSignal"
    RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED,
    RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED,
    RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED,
    RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED
};


const rba_IoSigStm_PbConfig_tst rba_IoSigStm_PbConfigTable_st =
{
    rba_IoSigStm_ConfigSet_SignalNames_au16
};


#define  RBA_IOSIGSTM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGSTM_CFG_MEMMAP_H
