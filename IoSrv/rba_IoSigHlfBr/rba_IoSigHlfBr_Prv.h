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

#ifndef RBA_IOSIGHLFBR_PRV_H
#define RBA_IOSIGHLFBR_PRV_H

# if (RBA_IOSIGHLFBR_CFG_MODULE_ACTIVE == STD_ON)
// Type of signal configuration (routing form signal to device driver layer)
typedef struct
{
    uint8                        idxDeviceType_u8; // Index of the device type
    rba_IoSigHlfBr_idSignal_tu16 idHlfBrSignal_u16;
} rba_IoSigHlfBr_SignalConfig_tst;

// Type for defining one complete data set of post-build configuration
typedef struct
{
    const rba_IoSigHlfBr_SignalConfig_tst *SignalConfig_acst; // Array of signal descriptors
} rba_IoSigHlfBr_PbConfig_tst;

#  define  RBA_IOSIGHLFBR_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#  include RBA_IOSIGHLFBR_MEMMAP_H
extern const rba_IoSigHlfBr_PbConfig_tst rba_IoSigHlfBr_ConfigSets_cast[RBA_IOSIGHLFBR_NUM_DATASETS];
#  define  RBA_IOSIGHLFBR_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#  include RBA_IOSIGHLFBR_MEMMAP_H

#  define  RBA_IOSIGHLFBR_START_SEC_PBS_CLEARED_UNSPECIFIED
#  include RBA_IOSIGHLFBR_MEMMAP_H
// Pointer to the selected post-build configuration data set
extern const rba_IoSigHlfBr_PbConfig_tst *rba_IoSigHlfBr_Prv_PbConfig_pcst;
#  define  RBA_IOSIGHLFBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#  include RBA_IOSIGHLFBR_MEMMAP_H

# endif
#endif

