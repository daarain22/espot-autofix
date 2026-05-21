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

#include "rba_IoSigDio_Prv.h"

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

#define  RBA_IOSIGDIO_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H

const rba_IoSigDio_DeviceInterface_tst * const rba_IoSigDio_Cfg_DeviceInterfaces_acpcst[4] =
{
    &rba_IoSigDio_DioOverAdcInterface_cst,
    &rba_IoExtCj950_DioInterface_cst,
    &rba_IoMcuDio_DeviceInterface_cst,
    &rba_IoExtNull_DioInterface_cst
};



#define  RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H
