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
#if (RBA_IOEXTSMP480_CFG_NUM_DEVICES > 0)
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
//! \brief Reads the sensor values
//
//! \note This function must only being called from the cyclic process! Otherwise semaphores or global locks would
//         be necessary to synchronize SPI transmission with the other SPI transmission commands in the cyclic process.
//
//! \rba_service_id none
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idxDevPb_u8      Post-build dependent device index
//! \param [in]  idxDevPreComp_u8 Post-build independent (pre-compile) device index
//! \param [in]  evalDiag_b       see rba_IoExtSmp480_CheckRxData for details
//! \param [in]  isBondBroken_b   see rba_IoExtSmp480_CheckRxData for details
//
//! \return      Reset inhibition status
//!              - TRUE  no reset needed
//!              - FALSE reset is requested
//---------------------------------------------------------------------------------------------------------------------
boolean rba_IoExtSmp480_ReadSensorValues( uint8   idxDevPb_u8,
                                          uint8   idxDevPreComp_u8,
                                          boolean evalDiag_b,
                                          boolean isBondBroken_b )
{
    Spi_SequenceType idSeqSensorData_u16;

    boolean isSeqPresOk_b;
    boolean isSeqTempOk_b;
    boolean triggerRetestPres_b = FALSE;
    boolean triggerRetestTemp_b = FALSE;
    boolean inhibitReset_b      = TRUE;
    boolean isPresValOk_b       = FALSE;
    boolean isTempValOk_b       = FALSE;

    Spi_DataType* dataRx_pau16;
    uint32        dataRxPres_u32 = 0;
    uint32        dataRxTemp_u32 = 0;

    rba_IoSigObs_stErrResult_tu32 stErrPres_u32 = 0;  // error bits for pressure values
    rba_IoSigObs_stErrResult_tu32 stErrTemp_u32 = 0;  // error bits for temperature values

    //-----------------------------------------------------------------------------------------------------
    // First step: extract the received SPI data from the previous cycle.
    idSeqSensorData_u16 = rba_IoExtSmp480_ReadSensorData_acst[idxDevPreComp_u8].idxSeq_cu16;

    dataRx_pau16 = rba_IoExtSmp480_ReadPresData_cha_acst[idxDevPb_u8].dataRx_cpu16;
    isSeqPresOk_b = rba_IoExtSmp480_ProcRxHandler( idSeqSensorData_u16,
                                                   dataRx_pau16,
                                                   &dataRxPres_u32 );

    dataRx_pau16 = rba_IoExtSmp480_ReadTempData_cha_acst[idxDevPb_u8].dataRx_cpu16;
    isSeqTempOk_b = rba_IoExtSmp480_ProcRxHandler( idSeqSensorData_u16,
                                                   dataRx_pau16,
                                                   &dataRxTemp_u32 );

    if ( TRUE == isSeqPresOk_b )
    {
        // Perform checks of the received data. This must be done now because rba_IoExtSmp480 must be aware
        // of communication errors independently of the ASW's get requests.
        stErrPres_u32 = rba_IoExtSmp480_CheckRxData( dataRxPres_u32,
                                                     evalDiag_b,
                                                     isBondBroken_b,
                                                     &triggerRetestPres_b,
                                                     &isPresValOk_b );
    }

    if ( TRUE == isSeqTempOk_b )
    {
        // Perform checks of the received data. This must be done now because rba_IoExtSmp480 must be aware
        // of communication errors independently of the ASW's get requests.
        stErrTemp_u32 = rba_IoExtSmp480_CheckRxData( dataRxTemp_u32,
                                                     evalDiag_b,
                                                     isBondBroken_b,
                                                     &triggerRetestTemp_b,
                                                     &isTempValOk_b );
    }

    //-----------------------------------------------------------------------------------------------------
    // Second step: Handle the internal buffer variables.
    // Note: Since these buffers are also accessed by rba_IoExtSmp480's API functions
    //       we need to set a global lock. Otherwise data coherence could not be guaranteed!
    //       Unfortunately this global lock must be set and released for every device.
    //       But this was accepted because alternative designs where way more complicated and thus
    //       prone to error when future maintenance will be necessary.
    SchM_Enter_rba_IoExtSmp480_GlobalVariables();

    // Decide whether to update the raw pressure buffer for this device
    if ( TRUE == isSeqPresOk_b )
    {
        rba_IoExtSmp480_Device_ast[idxDevPb_u8].rawPres_u16    = rba_IoExtSmp480_GetRawData( dataRxPres_u32 );
        rba_IoExtSmp480_Device_ast[idxDevPb_u8].stErrPres_u32 |= stErrPres_u32;
        rba_IoExtSmp480_Device_ast[idxDevPb_u8].isPresValOk_b  = isPresValOk_b;
    }
    //else: Keep the old values

    // Decide whether to update the raw temperature buffer for this device
    if ( TRUE == isSeqTempOk_b )
    {
        rba_IoExtSmp480_Device_ast[idxDevPb_u8].rawTemp_u16    = rba_IoExtSmp480_GetRawData( dataRxTemp_u32 );
        rba_IoExtSmp480_Device_ast[idxDevPb_u8].stErrTemp_u32 |= stErrTemp_u32;
        rba_IoExtSmp480_Device_ast[idxDevPb_u8].isTempValOk_b  = isTempValOk_b;
    }
    //else: Keep the old values

    // Also check if a reset request is present
    if ( rba_IoExtSmp480_Device_ast[idxDevPb_u8].stResetRequest_b )
    {
        // Always delete the reset request
        rba_IoExtSmp480_Device_ast[idxDevPb_u8].stResetRequest_b = FALSE;
        // Reset the return value so that the state machine will react with a reset of this SMP480
        inhibitReset_b = FALSE;
    }

    SchM_Exit_rba_IoExtSmp480_GlobalVariables();

    //-----------------------------------------------------------------------------------------------------
    // Last step: Transmission of the SPI sequences.
    // Note: It is a design goal of the rba_IoExtSmp480 to have all SPI calls being triggered by the cyclic process.
    //       This function here is only being called by the cyclic process (and never by the API).
    //       Therefore we can do SPI handling without global lock(s).

    // Check if either the check of the pressure or temperature data lead to a retest request for the device
    if ( ( TRUE == triggerRetestPres_b ) || ( TRUE == triggerRetestTemp_b ) )
    {
        // Trigger transmission of SPI write status sequence to reset the status register.
        // Note: Bits 15-13 of the SMP480's status register cannot be reset via SPI commands!
        //       Therefore the following errors will persist (if currently active):
        //       bit 15: BIST FAIL
        //       bit 14: MNVM CRC Error
        //       bit 13: Init. Active
        (void)Spi_RbTransmit( rba_IoExtSmp480_WriteStatReg_acst[idxDevPreComp_u8].idxSeq_cu16 );
    }

    // Trigger transmission of SPI read sequences for pressure and temperature
    (void)Spi_RbTransmit( idSeqSensorData_u16 );

    return ( inhibitReset_b );
}

#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif
#endif

//! @}

