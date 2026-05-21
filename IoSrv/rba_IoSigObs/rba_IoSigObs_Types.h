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
//! \file
//! \rba_comp rba_IoSigObs
//! \brief rba_IoSigObs public type definitions
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Type definitions
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOSIGOBS_TYPES_H
#define RBA_IOSIGOBS_TYPES_H

typedef sint32 rba_IoSigObs_xPhysResult_ts32; //!< Type for the physical value of an Obs signal
typedef uint32 rba_IoSigObs_xRawResult_tu32;  //!< Type for the raw value of an Obs signal
typedef uint32 rba_IoSigObs_stErrResult_tu32; //!< Type for the error information of an Obs signal

typedef uint8 rba_IoSigObs_idSignal_tu8; //!< Type for the signal ID of an Obs signal

//! Enumeration of Obs signal types
typedef enum
{
    rba_IoSigObs_Temp_e = 0, //!< Temperature signal
    rba_IoSigObs_Pres_e      //!< Pressure signal
}rba_IoSigObs_idxSigType_ten;

//! \brief Enumeration of Obs signal quantization formulas
typedef enum
{
    rba_IoSigObs_OneToOne_e = 0
    // ToDo add further quantization types
}rba_IoSigObs_idxQuantization_ten;

//! \brief Type for collecting all relevant interface functions of a on-board-sensor device driver
typedef struct
{
    //! Pointer to the device-specific function for getting the value of an Obs signal
    Std_ReturnType (*Get_pfct)(rba_IoSigObs_idSignal_tu8 idSignal_u8,
                               rba_IoSigObs_xPhysResult_ts32 *result_ps32);
    //! Pointer to the device-specific function for getting the RAW-value of an Obs signal
    Std_ReturnType (*GetRaw_pfct)(rba_IoSigObs_idSignal_tu8 idSignal_u8,
                                  rba_IoSigObs_xRawResult_tu32 *result_pu32);
    //! Pointer to the device-specific function for getting the Obs-device error information
    Std_ReturnType (*GetErrorInfo_pfct)(rba_IoSigObs_idSignal_tu8 idSignal_u8,
                                        rba_IoSigObs_stErrResult_tu32 *result_pu32);
    //! Pointer to the device-specific function for resetting the Obs-device
    Std_ReturnType (*Reset_pfct)(rba_IoSigObs_idSignal_tu8 idSignal_u8);
} rba_IoSigObs_DeviceInterface_tst;

//! \brief Type for describing a signal's configuration
typedef struct
{
    const rba_IoSigObs_DeviceInterface_tst *DeviceInterface_pcst; //!< Pointer to device interface for this signal
    rba_IoSigObs_idxSigType_ten             idxSigType_en;        //!< Type of the signal
    rba_IoSigObs_idxQuantization_ten        idxQuantization_en;   //!< Quantization of the signal
    rba_IoSigObs_idSignal_tu8               idSignal_u8;          //!< ID of the signal
}rba_IoSigObs_SignalConfig_tst;

// --- Post-build configuration -------------------------------------------------------------------

//! \brief Type for collecting configuration data of one post-build dataset
typedef struct
{
    const rba_IoSigObs_SignalConfig_tst *Signals_acst; //!< Array of signal descriptors
} rba_IoSigObs_ConfigType;

#endif

//! @}
