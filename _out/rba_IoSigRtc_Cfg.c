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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigRtc_Prv.h"

#include "rba_IoExtCy327.h"
#if (!defined(RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtNull_Rtc.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

// Array of device configurations
const rba_IoSigRtc_DeviceConfig_tst rba_IoSigRtc_DeviceConfig_acst [2] =
{
    {
        // Device interfaces for CY327
        &rba_IoExtCy327_StcInterface_cst
    },
    {
        // Device interfaces for NULL
        &rba_IoExtNull_RtcInterface_cst
    }
};

#define  RBA_IOSIGRTC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H


#define  RBA_IOSIGRTC_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

// Array for counter diagnosis variables
rba_IoSigRtc_CounterDiag_tst rba_IoSigRtc_CounterDiag_ast [RBA_IOSIGRTC_NUM_SIGNALS];
// Defintion of array to store startvalue of stopcounter
rba_IoSigRtc_StcStartValues_tst rba_IoSigRtc_StcStartValues_ast [RBA_IOSIGRTC_NUM_SIGNALS];

#define  RBA_IOSIGRTC_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

