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
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

const rba_IoSigObs_DeviceInterface_tst rba_IoExtSmp480_Interface_cst =
{
    &rba_IoExtSmp480_Get,
    &rba_IoExtSmp480_GetRaw,
    &rba_IoExtSmp480_GetErrorInfo,
    &rba_IoExtSmp480_Reset
};

#define  RBA_IOEXTSMP480_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

// Pointer to the selected post-build configuration data set
const rba_IoExtSmp480_PbConfig_tst *rba_IoExtSmp480_Prv_PbConfig_pcst;

#define  RBA_IOEXTSMP480_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#define  RBA_IOEXTSMP480_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

// Device information structure
#if (RBA_IOEXTSMP480_CFG_NUM_DEVICES > 0)
rba_IoExtSmp480_DeviceInfo_tst rba_IoExtSmp480_Device_ast[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
#endif

#define  RBA_IOEXTSMP480_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
//! \brief Cyclic process of rba_IoExtSmp480
//
//! \ingroup grp_Proc_Cycl
//
//! \rba_sched_before Spi_Proc
//---------------------------------------------------------------------------------------------------------------------
void rba_IoExtSmp480_Proc(void)
{
#if (RBA_IOEXTSMP480_CFG_NUM_DEVICES == 0)
    // Do nothing. rba_IoExtSmp480 has been configured to have no devices.
#else
    uint8   nrDevs_u8;        // Number of devices in this post-build configuration
    uint8   idxDevPb_u8;      // Post-build dependent device index
    uint8   idxDevPreComp_u8; // Post-build independent (pre-compile) device index

    uint32          dataRx_u32 = 0;
    Std_ReturnType  retVal_u8  = E_OK;
    boolean         retVal_b   = TRUE;

    // Check the pointer to the post-build configuration
    if (NULL_PTR == rba_IoExtSmp480_Prv_PbConfig_pcst)
    {
        // A nulled post-build pointer makes any useful actions impossible
        nrDevs_u8 = 0; // This shortcuts the central for loop -> suppresses any actions
    }
    else
    {
        // Get the number of devices in this post-build configuration
        nrDevs_u8 = rba_IoExtSmp480_Prv_PbConfig_pcst->nrDevices_cu8;
    }

    // Loop over all configured devices in this post-build configuration
    for (idxDevPb_u8 = 0; idxDevPb_u8 < nrDevs_u8; idxDevPb_u8++)
    {
        // Get this device's pre-compile device index based on its post-build device index
        idxDevPreComp_u8 = rba_IoExtSmp480_Prv_PbConfig_pcst->Devices_acst[idxDevPb_u8].idxDevicePreComp_u8;

        // What to do depends on the current operation mode of the particular device
        // Note: We can savely read and write the operation mode variable.
        //       It is only accessed in the Ini function and in this cyclic process.
        //       rba_IoExtSmp480's API functions must not read from or write to the operation mode variable!
        switch (rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en)
        {
            case rba_IoExtSmp480_stIni_e:
            {
                // Do nothing. This device was not properly initialised!
            }
            break;

            case rba_IoExtSmp480_stIniEnd_e:
            {
                // The counter's start value is set during Ini or ResetStart.
                if (1 < rba_IoExtSmp480_Device_ast[idxDevPb_u8].cntr_u8)
                {
                    // The counter has not yet elapsed, bring it down one more step at a time
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].cntr_u8--;
                }
                else
                {
                    // Reset the counter
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].cntr_u8 = 0;
                    // Trigger transmission of SPI write status sequence to reset the status register.
                    // Note: Bits 15-13 of the SMP480's status register cannot be reset via SPI commands!
                    //       Therefore the following errors will persist (if currently active):
                    //       bit 15: BIST FAIL
                    //       bit 14: MNVM CRC Error
                    //       bit 13: Init. Active
                    (void) Spi_RbTransmit(rba_IoExtSmp480_WriteStatReg_acst[idxDevPreComp_u8].idxSeq_cu16);
                    // Disable the displaying of the Internal Bus Error in the status register via SPI commands
                    (void) Spi_RbTransmit(rba_IoExtSmp480_SupIntBusErr_acst[idxDevPreComp_u8].idxSeq_cu16);
                    // Switch this device's operation mode to normal operation
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stNormalOperation_e;
                }
                // Retrieve the sensor values
                // Note: - Suppress the evaluation of the DIAG bits in the received SPI data
                //       - Assume that the bonds in the chip are OK
                if ( FALSE == rba_IoExtSmp480_ReadSensorValues( idxDevPb_u8, idxDevPreComp_u8, FALSE, FALSE ) )
                {
                    // Set the operation state so that the reset commands will be send in the next time slice
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stResetStart_e;
                }
            }
            break;

            case rba_IoExtSmp480_stBondBreak_e:
            {
                // Retrieve the sensor values
                // Note: - Suppress the evaluation of the DIAG bits in the received SPI data
                //       - Tell the sensor retrieval function that a bond break was detected
                if ( FALSE == rba_IoExtSmp480_ReadSensorValues( idxDevPb_u8, idxDevPreComp_u8, FALSE, TRUE ) )
                {
                    // Set the operation state so that the reset commands will be send in the next time slice
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stResetStart_e;
                }
            }
            break;

            case rba_IoExtSmp480_stNormalOperation_e:
            {
                // First step: Retrieve the sensor values
                // Note: - Enable the evaluation of the DIAG bits in the received SPI data
                //       - Assume that the bonds in the chip are OK
                if ( FALSE == rba_IoExtSmp480_ReadSensorValues( idxDevPb_u8, idxDevPreComp_u8, TRUE, FALSE ) )
                {
                    // Set the operation state so that the reset commands will be send in the next time slice
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stResetStart_e;
                }
            }
            break;

            case rba_IoExtSmp480_stResetStart_e:
            {
                // Trigger transmission of the SPI reset sequence
                if (E_OK == Spi_RbTransmit(rba_IoExtSmp480_Reset_acst[idxDevPreComp_u8].idxSeq_cu16))
                {
                    // Wait some time before continuing after the reset
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].cntr_u8 = RBA_IOEXTSMP480_CFG_RESET_WAIT_CNT;
                    // Go to the next operation state
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stResetPending_e;
                }
            }
            break;

            case rba_IoExtSmp480_stResetPending_e:
            {
                // Check if wait timer has already elapsed.
                if (0 < rba_IoExtSmp480_Device_ast[idxDevPb_u8].cntr_u8)
                {
                    // The counter has not yet elapsed, bring it down one more step at a time
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].cntr_u8--;
                }
                else // The counter has elapsed
                {
                    // Request status register
                    // Request the device ID
                    retVal_u8 = Spi_RbTransmit(rba_IoExtSmp480_ReadStatReg_acst[idxDevPreComp_u8].idxSeq_cu16);
                    if (E_OK == retVal_u8)
                    {
                        retVal_u8 = Spi_RbTransmit(rba_IoExtSmp480_ReadDevId_acst[idxDevPreComp_u8].idxSeq_cu16);
                    }

                    if (E_OK == retVal_u8)
                    {
                        // Go to the next operation state
                        rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stResetEnd_e;
                    }
                }
            }
            break;

            case rba_IoExtSmp480_stResetEnd_e:
            {
                // Check the device ID requested in the previous operation state
                retVal_b = rba_IoExtSmp480_ProcRxHandler(
                                                 rba_IoExtSmp480_ReadDevId_acst[idxDevPreComp_u8].idxSeq_cu16,
                                                 rba_IoExtSmp480_ReadDevId_cha_acst[idxDevPb_u8].dataRx_cpu16,
                                                &dataRx_u32);
                if (TRUE == retVal_b)
                {
                    retVal_b = rba_IoExtSmp480_CheckCrc4(dataRx_u32);
                }

                if (TRUE == retVal_b)
                {
                    // Check received chip ID (ignore chip revision)
                    // Check received chip ID
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].chipId_u8      = rba_IoExtSmp480_GetDataHighByte( dataRx_u32 );
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].devRevision_u8 = rba_IoExtSmp480_GetDataLowByte( dataRx_u32 );
                    if( rba_IoExtSmp480_CheckChipId( rba_IoExtSmp480_Device_ast[idxDevPb_u8].chipId_u8 ) == FALSE )
                    {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
                        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                                               RBA_IOEXTSMP480_INSTANCE_ID,
                                               RBA_IOEXTSMP480_SERVICE_ID_PROC,
                                               RBA_IOEXTSMP480_E_CHIP_ID_UNSUP);
# endif
                    }
                }
                else
                {
                    // Request the device ID once more
                    (void) Spi_RbTransmit(rba_IoExtSmp480_ReadDevId_acst[idxDevPreComp_u8].idxSeq_cu16);
                }

                // ToDo Query content of "Status Mask Register" (0x0010) for value 0x0088 (NTC and Internal Bus Error)

                // Check the status register content requested in the previous operation state
                retVal_b = rba_IoExtSmp480_ProcRxHandler(
                                                 rba_IoExtSmp480_ReadStatReg_acst[idxDevPreComp_u8].idxSeq_cu16,
                                                 rba_IoExtSmp480_ReadStatReg_cha_acst[idxDevPb_u8].dataRx_cpu16,
                                                &dataRx_u32);
                if (TRUE == retVal_b)
                {
                    retVal_b = rba_IoExtSmp480_CheckCrc4(dataRx_u32);
                }

                if (TRUE == retVal_b)
                {
                    // Check received status register content
                    if (rba_IoExtSmp480_CheckBondBreak(dataRx_u32))
                    {
                        // Go to the next operation state
                        rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stBondBreak_e;
                    }
                    else
                    {
                        // Go to the next operation state
                        rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stNormalOperation_e;
                        // Trigger transmission of SPI write status sequence to reset the status register.
                        // Note: Bits 15-13 of the SMP480's status register cannot be reset via SPI commands!
                        //       Therefore the following errors will persist (if currently active):
                        //       bit 15: BIST FAIL
                        //       bit 14: MNVM CRC Error
                        //       bit 13: Init. Active
                        (void) Spi_RbTransmit(rba_IoExtSmp480_WriteStatReg_acst[idxDevPreComp_u8].idxSeq_cu16);
                        // Disable the displaying of the Internal Bus Error in the status register
                        (void) Spi_RbTransmit(rba_IoExtSmp480_SupIntBusErr_acst[idxDevPreComp_u8].idxSeq_cu16); //add comment later!!!!!
                    }
                }
                else
                {
                    // Request status register once more
                    (void) Spi_RbTransmit(rba_IoExtSmp480_ReadStatReg_acst[idxDevPreComp_u8].idxSeq_cu16);
                }

                // Retrieve the sensor values
                // Note: - Suppress the evaluation of the DIAG bits in the received SPI data
                //       - Assume that the bonds in the chip are OK
                //       - This will also trigger transmission of SPI read sequence for pressure and temperature
                //         This way we have fresh data in the next time slice
                (void) rba_IoExtSmp480_ReadSensorValues( idxDevPb_u8, idxDevPreComp_u8, FALSE, FALSE );
            }
            break;

            default:
            {
                // Retrieve the sensor values
                // Note: - Suppress the evaluation of the DIAG bits in the received SPI data
                //       - Assume that the bonds in the chip are OK
                (void)rba_IoExtSmp480_ReadSensorValues( idxDevPb_u8, idxDevPreComp_u8, FALSE, FALSE );
                // Set the operation mode back to normal operation
                rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stNormalOperation_e;
            }
            break;
        } // End of switch-case handling the device operation states
    } // End of for loop over all devices
#endif
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Handles access to SPI receive data.
//
//! \note This function must only being called from the cyclic process!
//
//! \rba_service_id none
//! \rba_reentrant
//! \rba_sync
//
//! \param [in]  idxSeq_u16   SPI sequence index
//! \param [in]  dataRx_pau16 Pointer to the external SPI buffer for the particular SPI channel
//! \param [out] dataRx_pu32  Pointer to the variable that receives the payload data from the SPI channel
//
//! \return      SPI sequence status
//!              - TRUE  SPI sequence was received successful
//!              - FALSE SPI sequence failed
//---------------------------------------------------------------------------------------------------------------------
boolean rba_IoExtSmp480_ProcRxHandler(Spi_SequenceType    idxSeq_u16,
                                      const Spi_DataType* dataRx_pau16,
                                      uint32*             dataRx_pu32)
{
    boolean isSeqOk_b = FALSE;

    // Check the status of the SPI sequence in the SPI queue
    if (SPI_SEQ_OK == Spi_GetSequenceResult(idxSeq_u16))
    {
        isSeqOk_b = TRUE;
        // Extract the 32 bit SPI frame from the SPI buffers
        *dataRx_pu32 = rba_IoExtSmp480_GetSpiFrame(dataRx_pau16);
    }
    // else: SPI sequence was not transmitted

    return (isSeqOk_b);
}

#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif

//! @}

