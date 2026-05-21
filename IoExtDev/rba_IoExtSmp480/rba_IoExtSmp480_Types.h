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


//---------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtSmp480
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOEXTSMP480_TYPES_H
#define RBA_IOEXTSMP480_TYPES_H

typedef uint8 rba_IoExtSmp480_idxDevice_tu8; //!< Type for the index of a SMP480 device

//! \brief Type for describing a signal's configuration
typedef struct
{
    rba_IoSigObs_idxSigType_ten   idxSigType_en;  //!< Type of the signal
    rba_IoExtSmp480_idxDevice_tu8 idxDevicePb_u8; //!< Index of the SMP480 device for this signal
}rba_IoExtSmp480_SignalConfig_tst;

//! Type for describing a device's configuration
typedef struct
{
    //! Post-build configuration independent (pre-compile) device index of this SMP480 device
    rba_IoExtSmp480_idxDevice_tu8 idxDevicePreComp_u8;
}rba_IoExtSmp480_DeviceConfig_tst;

// --- Post-build configuration -------------------------------------------------------------------

//! Type for collecting configuration data of one post-build dataset
typedef struct
{
    const rba_IoExtSmp480_SignalConfig_tst *Signals_acst;  //!< Array of signal descriptors
    const rba_IoExtSmp480_DeviceConfig_tst *Devices_acst;  //!< Array of device descriptors
    const uint8                             nrDevices_cu8; //!< Number of devices
} rba_IoExtSmp480_PbConfig_tst;

// Type for defining ID of post build data set
typedef uint16 rba_IoExtSmp480_ConfigType;

#endif

//! @}

