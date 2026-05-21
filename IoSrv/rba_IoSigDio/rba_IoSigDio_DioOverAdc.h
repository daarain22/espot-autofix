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

#ifndef RBA_IOSIGDIO_DIOOVERADC_H
#define RBA_IOSIGDIO_DIOOVERADC_H

// These AUTOSAR version defines are necessary, because DioOverAdc feature uses a virtual device
#define RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_REVISION_VERSION (2)

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigAdc.h"
#if (!defined(RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_DIOOVERADC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigDio.h"

#if (RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoSigDio_Cfg_SchM.h"

/*
 **********************************************************************************************************************
 * Constants
 **********************************************************************************************************************
 */

#define  RBA_IOSIGDIO_START_SEC_CONST_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H

// Device interface of virtual DIO-over-ADC device
extern const rba_IoSigDio_DeviceInterface_tst rba_IoSigDio_DioOverAdcInterface_cst;

#define  RBA_IOSIGDIO_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H


/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

#define  RBA_IOSIGDIO_START_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

// DIO-over-ADC device interface functions
Std_ReturnType rba_IoSigDio_GetAdc(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stSignal_ten *stSignal_pen);
Std_ReturnType rba_IoSigDio_SetAdc(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stSignal_ten stSignal_en);
Std_ReturnType rba_IoSigDio_SwitchOffAdc(rba_IoSigDio_idSignal_tu16 idSignal_u16);
Std_ReturnType rba_IoSigDio_SetDirAdc(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                      rba_IoSigDio_stDirection_ten stDirection_en);

#define  RBA_IOSIGDIO_STOP_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

#endif //(RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)

#endif
