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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtSmp480_Prv.h"

#if (RBA_IOEXTSMP480_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------

// A SMP480 SPI-Tx-data-frame is 32 bits long, but for calculating CRC4-Checksum the 4 CRC4-bits shall be omitted
#define RBA_IOEXTSMP480_CRC_TX_FRAME_LEN 28u

// A SMP480 SPI-Rx-data-frame is 32 bits long, but bit 31 and 30 shall be omitted because their values are 'z'
#define RBA_IOEXTSMP480_CRC_RX_FRAME_LEN 30u

// CRC-4 polynom = x^4 + x + 1 => 0b10011
#define RBA_IOEXTSMP480_CRC4_POLYNOM 0x13u

// CRC-4 start value (custom value provided by AE)
#define RBA_IOEXTSMP480_CRC4_START_VALUE 0x02u

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
//! \brief Checks received SPI data
//
//! \param [in]  xRxData_u32             received 32-bit SPI-Frame
//! \param [in]  evalDiag_b
//!                                    - TRUE  evaluate DIAG bits
//!                                    - FALSE suppress check of DIAG bits
//! \param [in]  isBondBroken_b
//!                                    - TRUE  bond break detected -> set the corresponding error bits
//!                                    - FALSE no bond break
//! \param [out] triggerRetest_pb
//!                                    - TRUE  trigger a retest (write to SMP480's status register)
//!                                    - FALSE retest is not needed
//! \param [out] isSensValOk_b
//!                                    - TRUE  current sensor value is OK
//!                                    - FALSE current sensor value cannot be trusted
//! \return      error status bitfield (format defined by rba_IoSigObs)
//---------------------------------------------------------------------------------------------------------------------
rba_IoSigObs_stErrResult_tu32 rba_IoExtSmp480_CheckRxData( uint32   xRxData_u32,
                                                           boolean  evalDiag_b,
                                                           boolean  isBondBroken_b,
                                                           boolean *triggerRetest_pb,
                                                           boolean *isSensValOk_b )
{
    rba_IoSigObs_stErrResult_tu32 stErr_u32 = 0;
    uint8                         xDiagBits_u8;

    // Assume we will no need to trigger a retest
    *triggerRetest_pb = FALSE;
    // Assume that the sensor value is erroneous
    *isSensValOk_b = FALSE;

    // Error check: CRC4, short to ground, short to battery voltage
    if( FALSE == rba_IoExtSmp480_CheckCrc4(xRxData_u32) )
    {
        if( xRxData_u32 == 0xFFFFFFFFUL )
        {
            // SPI MISO line has a short circuit to battery voltage
            stErr_u32 |= (  RBA_IOSIGOBS_DIAG_E_MASK_SPI_SHORT_TO_SUPPLY
                          | RBA_IOSIGOBS_DIAG_E_MASK_UPDATED);
        }
        else if( xRxData_u32 == 0u )
        {
            // SPI MISO line has a short circuit to ground
            stErr_u32 |= (  RBA_IOSIGOBS_DIAG_E_MASK_SPI_SHORT_TO_GROUND
                          | RBA_IOSIGOBS_DIAG_E_MASK_UPDATED);
        }
        else
        {
            // SPI transmission error
            stErr_u32 |= (  RBA_IOSIGOBS_DIAG_E_MASK_SPI_CRC_ERROR
                          | RBA_IOSIGOBS_DIAG_E_MASK_UPDATED);
        }
    }
    else // no CRC error => We can trust the received data.
    {
        // Check if the DIAG bits shall be evaluated
        if( evalDiag_b )
        {
            // Extract the DIAG-bits from the received SPI data
            xDiagBits_u8 = rba_IoExtSmp480_GetDiagData(xRxData_u32);

            switch( xDiagBits_u8 )
            {
                case RBA_IOEXTSMP480_DIAG_NO_ERROR:
                {
                    // Perform the range check on the received sensor data
                    if ( TRUE == rba_IoExtSmp480_CheckRange(xRxData_u32) )
                    {
                        stErr_u32 |= RBA_IOSIGOBS_DIAG_E_MASK_UPDATED;
                        // Checks revealed no errors. Report that current sensor value is OK.
                        *isSensValOk_b = TRUE;
                    }
                    else
                    {
                        stErr_u32 |= (  RBA_IOSIGOBS_DIAG_E_MASK_VALUE_TOO_HIGH
                                      | RBA_IOSIGOBS_DIAG_E_MASK_UPDATED);
                    }
                }
                break;

                case RBA_IOEXTSMP480_DIAG_GENERAL_ERROR:
                case RBA_IOEXTSMP480_DIAG_BOOT_ERROR:
                case RBA_IOEXTSMP480_DIAG_SENSOR_MEMORY_ERROR:
                case RBA_IOEXTSMP480_DIAG_ACQUISITION_CHAIN_FAILURE:
                case RBA_IOEXTSMP480_DIAG_SENSOR_ELEMENT_FAILURE:
                {
                    stErr_u32 |= (  RBA_IOSIGOBS_DIAG_E_MASK_SENSOR_DEFECT
                                  | RBA_IOSIGOBS_DIAG_E_MASK_UPDATED);

                    *triggerRetest_pb = TRUE;
                }
                break;

                case RBA_IOEXTSMP480_DIAG_PRESSURE_TOO_HIGH:
                case RBA_IOEXTSMP480_DIAG_SIGNAL_INPUT_TOO_HIGH:
                {
                    stErr_u32 |= (  RBA_IOSIGOBS_DIAG_E_MASK_VALUE_TOO_HIGH
                                  | RBA_IOSIGOBS_DIAG_E_MASK_UPDATED);

                    *triggerRetest_pb = TRUE;
                }
                break;

                case RBA_IOEXTSMP480_DIAG_PRESSURE_TOO_LOW:
                case RBA_IOEXTSMP480_DIAG_SIGNAL_INPUT_TOO_LOW:
                {
                    stErr_u32 |= (  RBA_IOSIGOBS_DIAG_E_MASK_VALUE_TOO_LOW
                                  | RBA_IOSIGOBS_DIAG_E_MASK_UPDATED);

                    *triggerRetest_pb = TRUE;
                }
                break;

                default: // undefined error case, should never happen
                {
                    stErr_u32 |= (  RBA_IOSIGOBS_DIAG_E_MASK_SENSOR_DEFECT
                                  | RBA_IOSIGOBS_DIAG_E_MASK_UPDATED);

                    *triggerRetest_pb = TRUE;
                }
                break;
            }
        }
        else // Ignore the DIAG bits and perform minimal checks
        {
            // Perform the range check on the received sensor data
            if( TRUE == rba_IoExtSmp480_CheckRange(xRxData_u32) )
            {
                stErr_u32 |= RBA_IOSIGOBS_DIAG_E_MASK_UPDATED;
                // Report that current sensor value is OK.
                *isSensValOk_b = TRUE;
            }
            else
            {
                stErr_u32 |= (  RBA_IOSIGOBS_DIAG_E_MASK_VALUE_TOO_HIGH
                              | RBA_IOSIGOBS_DIAG_E_MASK_UPDATED);
            }
        }
    }

    // Check if a bond break was detected
    if( isBondBroken_b )
    {
        // Always report the bond break error but don't request a retest
        stErr_u32 |= (  RBA_IOSIGOBS_DIAG_E_MASK_SENSOR_DEFECT
                      | RBA_IOSIGOBS_DIAG_E_MASK_UPDATED);
    }

    return stErr_u32;
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Checks the CRC4 code of received SPI data
//
//! \param [in]  xRxData_u32 received 32-bit SPI-Frame
//
//! \retval TRUE  correct CRC-4, transmission ok
//! \retval FALSE wrong CRC-4, transmission error
//---------------------------------------------------------------------------------------------------------------------
boolean rba_IoExtSmp480_CheckCrc4(uint32 xRxData_u32)
{
    uint8 i;
    uint8 crc_u8 = RBA_IOEXTSMP480_CRC4_START_VALUE; // Start value for CRC check

    // Iterate over all payload bits
    for( i = 0; i < RBA_IOEXTSMP480_CRC_RX_FRAME_LEN; i++ )
    {
        // Compare the most significant bit of the current CRC value
        // with the selected payload bit (starting with the most significant one)
        if (    Bfx_GetBit_u8u8_u8( crc_u8, 3 )
             != Bfx_GetBit_u32u8_u8( xRxData_u32, (uint8)(RBA_IOEXTSMP480_CRC_RX_FRAME_LEN -1u - i) ) )
        {
            crc_u8 = (uint8)(((uint16) ((uint16)crc_u8 << 1u)) ^ RBA_IOEXTSMP480_CRC4_POLYNOM);
        }
        else
        {
            crc_u8 = (uint8)((uint16)crc_u8 << 1u);
        }
    }

    // The CRC-4 check is passed if the lowest 4 bits of the CRC value are zero
    return( 0 == Bfx_GetBits_u8u8u8_u8(crc_u8, 0, 4) );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Checks whether the received SPI data is above valid range.
//
//! \param [in]  xRxData_u32             received 32-bit SPI-Frame
//
//! \retval TRUE  value is within valid range
//! \retval FALSE value is above valid range
//---------------------------------------------------------------------------------------------------------------------
boolean rba_IoExtSmp480_CheckRange(uint32 xRxData_u32)
{
    uint16 dataRxRaw_u16;

    // Extract the raw data from the received SPI data
    dataRxRaw_u16 = rba_IoExtSmp480_GetRawData( xRxData_u32 );
    // Check if value is inside valid range
    return( (boolean)( dataRxRaw_u16 <= RBA_IOEXTSMP480_SPI_RAW_DATA_MAX ) );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Checks the Chip ID in the received SPI data.
//
//! \param [in]  xRxData_u32             received 32-bit SPI-Frame
//
//! \retval TRUE  chip ID matches with expectations
//! \retval FALSE unsupported device ID was found
//---------------------------------------------------------------------------------------------------------------------
boolean rba_IoExtSmp480_CheckChipId( uint8 xChipId_u8 )
{
    boolean ret_b = FALSE;
    if( ( RBA_IOEXTSMP480_CHIP_ID ==  xChipId_u8 ) || ( RBA_IOEXTSMP580_CHIP_ID ==  xChipId_u8 ) )
    {
        ret_b = TRUE;
    }

    return( ret_b );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Checks for bond break information in the received status register content.
//
//! \param [in]  xRxData_u32             received 32-bit SPI-Frame
//
//! \retval TRUE  bond break detected
//! \retval FALSE no bond break detected
//---------------------------------------------------------------------------------------------------------------------
boolean rba_IoExtSmp480_CheckBondBreak(uint32 xRxData_u32)
{
    uint16 dataRxRaw_u16;

    // Extract the 16 bit raw data from the received SPI data
    dataRxRaw_u16 = rba_IoExtSmp480_GetRawData( xRxData_u32 );
    // Check received status register content
    return( Bfx_TstBitMask_u16u16_u8( dataRxRaw_u16, RBA_IOXTSMP480_STATUS_REG_P_CM_ERROR ) );
}

#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif

//! @}
