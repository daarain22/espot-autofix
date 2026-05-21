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
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

LOCAL_INLINE boolean rba_IoExtSmp480_IniTxHandler(Spi_SequenceType idxSeq_u16);
LOCAL_INLINE boolean rba_IoExtSmp480_IniRxHandler(const Spi_DataType* dataRx_pau16,
                                                  uint32*             dataRx_pu32);

//---------------------------------------------------------------------------------------------------------------------
//! \brief Initializes the SMP480 hardware and internal variables
//
//! \ingroup grp_Proc_Init
//
//! \rba_sched_after Spi_Init, rba_IoExtSmp480_Init
//
//! \rba_service_id RBA_IOEXTSMP480_SERVICE_ID_INI
//! \rba_notreentrant
//! \rba_sync
//---------------------------------------------------------------------------------------------------------------------
void rba_IoExtSmp480_Ini(void)
{
#if (RBA_IOEXTSMP480_CFG_NUM_DEVICES == 0)
    // Do nothing. rba_IoExtSmp480 has been configured to have no devices.
#else
    Spi_SequenceType idxSeq_u16;
    Spi_DataType*    dataRx_pau16;
    uint32           dataRx_u32;
    uint8            idxDevPb_u8;      // Post-build dependent device index
    uint8            idxDevPreComp_u8; // Post-build independent (pre-compile) device index
    uint8            cntrRetries_u8;
    boolean          startIni_b     = TRUE;
    boolean          isBondBroken_b;
    boolean          evalDiag_b;
    boolean          unused_b;
    boolean          isPresValOk_b;
    boolean          isTempValOk_b;

    if (NULL_PTR == rba_IoExtSmp480_Prv_PbConfig_pcst)
    {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        // Pointer to selected post-build configuration data set not initialized -> illegal init scheduling
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_INI,
                               RBA_IOEXTSMP480_E_SEQ_NO_INIT);
# endif
        startIni_b = FALSE;
    }

    if (startIni_b)
    {
        //-------------------------------------------------------------------------------------------------------------
        // Initialize all devices of this PostBuild configuration
        for(idxDevPb_u8 = 0; idxDevPb_u8 < rba_IoExtSmp480_Prv_PbConfig_pcst->nrDevices_cu8; idxDevPb_u8++)
        {
            // Set this device's operation mode to Ini.
            rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stIni_e;

            // Get this device's pre-compile device index based on its post-build device index
            idxDevPreComp_u8 = rba_IoExtSmp480_Prv_PbConfig_pcst->Devices_acst[idxDevPb_u8].idxDevicePreComp_u8;

            // Initialize this device's RAM buffers for SPI communication
            if (rba_IoExtSmp480_IniSetupEB(idxDevPreComp_u8))
            {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                                       RBA_IOEXTSMP480_INSTANCE_ID,
                                       RBA_IOEXTSMP480_SERVICE_ID_INI,
                                       RBA_IOEXTSMP480_E_SPI_BUFFER_SETUP);
# endif
                // Do nothing. This device's state is still set to Ini. Just keep that state.
                // The cyclic process will do nothing on this device...
            }
            else
            {
                // Always initialy assume that no spi timeout was detected
                rba_IoExtSmp480_Device_ast[idxDevPb_u8].spiTimeoutIni_b = FALSE;

                // Always initialy assume that no bond break was detected.
                isBondBroken_b = FALSE;

                //-----------------------------------------------------------------------------------------------------
                // On PowerOnReset this device shall dwell a while in the IniEnd state before transitioning to
                // normal operation mode.
                rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stIniEnd_e;
                // Also set the counter value accordingly
                // Note: Since we cannot guarantee that at least 10 ms pass between now and the first call of the
                //       cyclic process we add another 10 ms of safety to the wait time.
                rba_IoExtSmp480_Device_ast[idxDevPb_u8].cntr_u8 = RBA_IOEXTSMP480_CFG_INIEND_WAIT_CNT + 1u;
                // Both, the microcontroller and this device are powering up.
                // Therefore suppress the evaluation of the DIAG bits. We simply can't trust them in this phase.
                evalDiag_b = FALSE;

                // Read the status register for bond break detection
                // Note: A bond break is only detectable with the first status register read command after
                //       powering the SMP480 on. The PowerOnReset of the uC is the indirect indicator for this.
                idxSeq_u16     = rba_IoExtSmp480_ReadStatReg_acst[idxDevPreComp_u8].idxSeq_cu16;
                dataRx_pau16   = rba_IoExtSmp480_ReadStatReg_cha_acst[idxDevPreComp_u8].dataRx_cpu16;
                cntrRetries_u8 = RBA_IOEXTSMP480_SPI_RETRIES_IN_INI;
                while (0 < cntrRetries_u8)
                {
                    if (rba_IoExtSmp480_IniTxHandler(idxSeq_u16))
                    {
                        // Check the received data
                        if (rba_IoExtSmp480_IniRxHandler(dataRx_pau16, &dataRx_u32))
                        {
                            // Check received status register content
                            if (rba_IoExtSmp480_CheckBondBreak(dataRx_u32))
                            {
                                // Due to the detected bond break this device's operation mode must be BondBreak.
                                rba_IoExtSmp480_Device_ast[idxDevPb_u8].stOperation_en = rba_IoExtSmp480_stBondBreak_e;
                                // Also force the counter value to zero so that the state BondBreak can't be left
                                rba_IoExtSmp480_Device_ast[idxDevPb_u8].cntr_u8 = 0;
                                // Let the check function know that a bond break was detected during Ini
                                isBondBroken_b = TRUE;
                            }
                            break; /* exit while-loop */
                        }
                    }
                    cntrRetries_u8--;
                }

                // Check the success
                if (0 == cntrRetries_u8)
                {
                    // Retry counter has elapsed -> Transmission failed
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].spiTimeoutIni_b = TRUE;
#if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                                           RBA_IOEXTSMP480_INSTANCE_ID,
                                           RBA_IOEXTSMP480_SERVICE_ID_INI,
                                           RBA_IOEXTSMP480_E_SPI_TX);
#endif
                }

                //-----------------------------------------------------------------------------------------------------
                // Read the device ID and revision of this device
                idxSeq_u16     = rba_IoExtSmp480_ReadDevId_acst[idxDevPreComp_u8].idxSeq_cu16;
                dataRx_pau16   = rba_IoExtSmp480_ReadDevId_cha_acst[idxDevPreComp_u8].dataRx_cpu16;
                cntrRetries_u8 = RBA_IOEXTSMP480_SPI_RETRIES_IN_INI;
                while (0 < cntrRetries_u8)
                {
                    if (rba_IoExtSmp480_IniTxHandler(idxSeq_u16))
                    {
                        // Check the received data
                        if (rba_IoExtSmp480_IniRxHandler(dataRx_pau16, &dataRx_u32))
                        {
                            // Check received chip ID
                            rba_IoExtSmp480_Device_ast[idxDevPb_u8].chipId_u8
                            = rba_IoExtSmp480_GetDataHighByte( dataRx_u32 );
                            rba_IoExtSmp480_Device_ast[idxDevPb_u8].devRevision_u8
                            = rba_IoExtSmp480_GetDataLowByte( dataRx_u32 );
                            if( rba_IoExtSmp480_CheckChipId( rba_IoExtSmp480_Device_ast[idxDevPb_u8].chipId_u8 ) == FALSE )
                            {
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
                                (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                                                       RBA_IOEXTSMP480_INSTANCE_ID,
                                                       RBA_IOEXTSMP480_SERVICE_ID_INI,
                                                       RBA_IOEXTSMP480_E_CHIP_ID_UNSUP);
# endif
                            }
                            break; /* exit while-loop */
                        }
                    }
                    cntrRetries_u8--;
                }

                // Check the success
                if (0 == cntrRetries_u8)
                {
                    // Retry counter has elapsed -> Transmission failed
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].spiTimeoutIni_b = TRUE;
#if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                                           RBA_IOEXTSMP480_INSTANCE_ID,
                                           RBA_IOEXTSMP480_SERVICE_ID_INI,
                                           RBA_IOEXTSMP480_E_SPI_TX);
#endif
                }

                //-----------------------------------------------------------------------------------------------------
                // Initialize this device's reset request
                rba_IoExtSmp480_Device_ast[idxDevPb_u8].stResetRequest_b = FALSE;

                //-----------------------------------------------------------------------------------------------------
                // Read this device's sensor values
                // This ensures that we have valid values in the SPI Rx buffers after Ini
                if (rba_IoExtSmp480_IniTxHandler(rba_IoExtSmp480_ReadSensorData_acst[idxDevPreComp_u8].idxSeq_cu16))
                {
                    // Extract the 32 bit SPI frame containing the pressure sensor data from the SPI buffers
                    dataRx_u32 = rba_IoExtSmp480_GetSpiFrame(
                                                  rba_IoExtSmp480_ReadPresData_cha_acst[idxDevPreComp_u8].dataRx_cpu16);
                    // Now it is time to update the internal buffer.
                    // Note: Since we are in Ini phase there is no need to set a global lock.
                    //       The ASW is not running yet.
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].rawPres_u16   = rba_IoExtSmp480_GetRawData(dataRx_u32);
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].stErrPres_u32 = rba_IoExtSmp480_CheckRxData(dataRx_u32,
                                                                                                        evalDiag_b,
                                                                                                        isBondBroken_b,
                                                                                                        &unused_b,
                                                                                                        &isPresValOk_b);
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].isPresValOk_b = isPresValOk_b;

                    // Extract the 32 bit SPI frame containing the temperature sensor data from the SPI buffers
                    dataRx_u32 = rba_IoExtSmp480_GetSpiFrame(
                                                  rba_IoExtSmp480_ReadTempData_cha_acst[idxDevPreComp_u8].dataRx_cpu16);
                    // Now it is time to update the internal buffer.
                    // Note: Since we are in Ini phase there is no need to set a global lock.
                    //       The ASW is not running yet.
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].rawTemp_u16   = rba_IoExtSmp480_GetRawData(dataRx_u32);
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].stErrTemp_u32 = rba_IoExtSmp480_CheckRxData(dataRx_u32,
                                                                                                        evalDiag_b,
                                                                                                        isBondBroken_b,
                                                                                                        &unused_b,
                                                                                                        &isTempValOk_b);
                    rba_IoExtSmp480_Device_ast[idxDevPb_u8].isTempValOk_b = isTempValOk_b;
                }
            } // End of initialisation after successful setup of external SPI buffers
        } // End of for-loop over all configured devices
    } // if (startIni_b)
#endif
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Handles transmission of SPI sequences in Ini.
//
//! \note This function must only being called from the Ini function!
//
//! \rba_service_id #RBA_IOEXTSMP480_SERVICE_ID_INI
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idxSeq_u16     SPI sequence index
//
//! \return      SPI sequence status
//!              - TRUE  Transmission of SPI sequence was successful
//!              - FALSE Transmission of SPI sequence failed
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE boolean rba_IoExtSmp480_IniTxHandler(Spi_SequenceType idxSeq_u16)
{
    boolean isSeqOk_b = FALSE; // Assume the worst

    // Trigger the transmission of the SPI command(s) in the given sequence
    if (E_OK == Spi_RbTransmit(idxSeq_u16))
    {
        while(SPI_SEQ_PENDING == Spi_GetSequenceResult(idxSeq_u16))
        {
            ; // wait for transmission has been finished
        }
        if(SPI_SEQ_OK == Spi_GetSequenceResult(idxSeq_u16))
        {
            isSeqOk_b = TRUE;
        }
    }

    return (isSeqOk_b);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Handles access to received SPI channels in Ini.
//
//! \note This function must only being called from the Ini function!
//
//! \rba_service_id #RBA_IOEXTSMP480_SERVICE_ID_INI
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  dataRx_pau16 Pointer to the received SPI data (SPI channel)
//! \param [in]  dataRx_pu32  Pointer to the variable that shall receive the complete 32 bits of the SPI channel
//
//! \return      SPI data integrity status
//!              - TRUE  CRC4 is OK
//!              - FALSE CRC4 error detected
//---------------------------------------------------------------------------------------------------------------------
LOCAL_INLINE boolean rba_IoExtSmp480_IniRxHandler(const Spi_DataType* dataRx_pau16,
                                                  uint32*             dataRx_pu32)
{
    boolean isDataOk_b;

    // Extract the 32 bit SPI frame from the SPI buffers
    *dataRx_pu32 = rba_IoExtSmp480_GetSpiFrame(dataRx_pau16);
    // Check the CRC-4 code of the received data
    isDataOk_b = rba_IoExtSmp480_CheckCrc4(*dataRx_pu32);

    return (isDataOk_b);
}

#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif

//! @}


