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

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtL9959.h"

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

# include "rba_IoExtL9959_Prv.h"
# include "rba_IoExtL9959_Cfg_SchM.h"

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

/*
 * \brief Initialization of spi channels, device, and private all variables of this module.
 *
 * Initialization schedule:
 * Connection of Spi channels with corresponding TxRx buffer.
 * Device configuration via Spi
 * Setup of  all global data owned by this module.
 *
 */

void rba_IoExtL9959_Ini(void)
{
/*
 *  Locals
 */
    uint32 WrConf_u32;
    uint32 RdConf_u32;
    uint32 WrDia1_u32;
    uint32 RdDia1_u32;
    uint32 WrDia2_u32;
    uint32 RdDia2_u32;
    uint32 RdStat_u32;
    uint32 WrStat_u32;
    uint32 RdId_u32;
    uint32 RdRev_u32;
    uint32 RdSpec_u32 = 0;
    uint32 WrSpec_u32 = 0;

    uint8_least cntrSig_qu8;                // loop counter
    uint8_least idxDevPreComp_qu8;          // unique Precompile device idx
    uint8_least idxDevice_qu8;

    uint32 tiPeriod_u32;
    sint16 ratDuty_s16;
    uint16                    ratAbsDuty_u16;
    rba_IoSigDio_stSignal_ten levelDis_en;

    rba_IoSigDio_stSignal_ten stDir_en;

    uint8 stDis_u8;

    Std_ReturnType stPeriod_u8 = E_NOT_OK;
    Std_ReturnType stDuty_u8   = E_NOT_OK;

    const rba_IoExtL9959_DeviceConfig_tst* Device_acst;
    const rba_IoExtL9959_Spi_tst*            xSpi_pcst;

    uint8 cntrIniRepeat_u8;

    boolean isLocalSpiHwBug_b = FALSE;
    boolean isSlewValid_b = TRUE;

    if(rba_IoExtL9959_Prv_PbConfig_pcst == NULL_PTR)
    {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
        // Pointer to selected post-build configuration data set not initialized -> illegal init scheduling
        (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                               RBA_IOEXTL9959_INSTANCE_ID,
                               RBA_IOEXTL9959_SERVICE_ID_DEVICE_INI,
                               RBA_IOEXTL9959_E_NO_INIT);
# endif
    }
    else
    {
        Device_acst  = rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst;
        xSpi_pcst  = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst;
        // Loop over all signals
        for (cntrSig_qu8 = 0; cntrSig_qu8 < (uint8_least)RBA_IOEXTL9959_MAXNUM_HBRSIGS; cntrSig_qu8++)
        {
            // Runtime device RAM idx and post build device idx are treated as the same.
            // So all content of runtime variables for a specific device
            // is sorted with the jumptable idx in rba_IoExtL9959_Device_ast

            idxDevice_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->SignalTable_cpcu8[cntrSig_qu8];
            if(rba_IoExtL9959_DummyDevice != idxDevice_qu8)
            {   // skip rest of current loop and go on with the next loop iterration
                if(rba_IoExtL9959_Ini_Start_e != rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en)
                {
# if(RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                    // Device already initizalied -> illegal re-init
                    (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                           RBA_IOEXTL9959_INSTANCE_ID,
                                           RBA_IOEXTL9959_SERVICE_ID_DEVICE_INI,
                                           RBA_IOEXTL9959_E_SEQ_REINIT);
# endif
                }
                // get unique pre compile device idx for pre compile stuff, especially SPI (contained in Cfg.c)
                idxDevPreComp_qu8 = Device_acst[idxDevice_qu8].idxDevPreComp_cu8;

                /* MISRA RULE 12.4 VIOLATION: If any one condition fails then device will not be initialised  */
                if((E_OK == Spi_SetupEB(xSpi_pcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->ReadIdSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->ReadIdSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->ReadIdSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->ReadIdSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->ReadRevSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->ReadRevSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->ReadRevSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->ReadRevSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->ReadSpecSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->ReadSpecSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->ReadSpecSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->ReadSpecSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->WriteConfSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->WriteConfSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->WriteConfSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->WriteConfSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->MonWrStatconSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->MonWrStatconSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->MonWrStatconSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->MonWrStatconSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->MonReadDiaSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->TogConfSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->TogConfSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->TogConfSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->TogConfSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->TogConfBugSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->TogConfBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->TogConfBugSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->TogConfBugSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->ReadConfSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->ReadConfSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->ReadConfSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->ReadConfSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->WriteDiaSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->WriteDiaSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->WriteDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->WriteDiaSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->WriteSpecSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->WriteSpecSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->WriteSpecSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->WriteSpecSeq_cacst[idxDevPreComp_qu8].nrData_cuo ))
                && (E_OK == Spi_SetupEB(xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].idChannel_cuo,
                                        xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo,
                                        xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataRx_pauo,
                                        xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].nrData_cuo )))
                {   // Setup of external spi buffer passed
                    rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en = rba_IoExtL9959_Ini_SetupEB_e;

                    //Read HW Id and revision
                    rba_IoExtL9959_IniTxHandler(xSpi_pcst->ReadIdSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
                    rba_IoExtL9959_IniTxHandler(xSpi_pcst->ReadRevSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
                    RdId_u32  = xSpi_pcst->ReadIdSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                    RdRev_u32 = xSpi_pcst->ReadRevSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];

                    rba_IoExtL9959_Device_ast[idxDevice_qu8].isSpiHwBug_b = TRUE;
                    isLocalSpiHwBug_b = TRUE;
                    if(    ((RdId_u32  & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                            (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                        && ((RdRev_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE))
                    {   // check for SPI bugged HW
                        if(((uint8)0xDF == (uint8)RdId_u32 ) && ((uint8)0x03 < (uint8)RdRev_u32 ))
                        {
                            rba_IoExtL9959_Device_ast[idxDevice_qu8].isSpiHwBug_b = FALSE;
                            isLocalSpiHwBug_b = FALSE;
                        }
                        /* SPECIAL_REG present in L9959 chip */
                        if(((uint8)RdId_u32 == (uint8)0xDF ) &&((uint8)RdRev_u32  < (uint8)0x02 ))
                        {
                            /* SPECIAL_REG don't exist */
                             rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].slewSupport_b = FALSE;
                        }
                        else
                        {
                             /* SPECIAL_REG exist*/
                            rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].slewSupport_b = TRUE;
                        }
                    }
                    cntrIniRepeat_u8 = 0;
                    do
                    {   // Ini loop executed at least once
                        cntrIniRepeat_u8 ++;

                        // Prepare and sent Tx buffers
                        // SPI  is precompile stuff => precomplie idx.
                        // Data is post build stuff => post build idx from the jump table is used
                        // Coding style is due to Misra cast warning.
                        if( FALSE == isLocalSpiHwBug_b )
                        {
                            xSpi_pcst->WriteConfSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] =
                                    (Spi_DataType)(   xSpi_pcst->WriteConfSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0]
                                                    | Device_acst[idxDevice_qu8].dataConfig_cu8);
                            xSpi_pcst->MonWrStatconSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] |=
                               ((Spi_DataType)RBA_IOEXTL9959_PVMTLATCH & (Spi_DataType)RBA_IOEXTL9959_CLR_DIAGBITS_MSK);
                            xSpi_pcst->WriteDiaSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] |=
                                    RBA_IOEXTL9959_DIA1_REG_INI;
                            xSpi_pcst->WriteDiaSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[1] |=
                                    RBA_IOEXTL9959_DIA2_REG_INI;

                            /* Slew rate supported by the chip */
                            if (rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].slewSupport_b == TRUE)
                            {
                            /* Update Tx with configured slew rate */
                            xSpi_pcst->WriteSpecSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] =
                                    ((Spi_DataType) xSpi_pcst->WriteSpecSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0]
                                                    | (Spi_DataType) Device_acst[idxDevice_qu8].specialRegister_cu8);
                            }

                            // Send Tx buffers
                            rba_IoExtL9959_IniTxHandler(xSpi_pcst->
                                    WriteConfSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
                            rba_IoExtL9959_IniTxHandler(xSpi_pcst->
                                    MonWrStatconSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
                            rba_IoExtL9959_IniTxHandler(xSpi_pcst->
                                    WriteDiaSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);

                            /* Get content Rx buffers */
                            WrConf_u32 = xSpi_pcst->WriteConfSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                            WrDia1_u32 = xSpi_pcst->WriteDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                            WrDia2_u32 = xSpi_pcst->WriteDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[1];
                            WrStat_u32 = xSpi_pcst->MonWrStatconSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                            /* Slew rate supported by the chip */
                            if (rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].slewSupport_b == TRUE)
                            {
                                rba_IoExtL9959_IniTxHandler(xSpi_pcst->
                                        WriteSpecSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
                               WrSpec_u32 = xSpi_pcst->WriteSpecSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                            }
                        }
                        else
                        {
                            xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] =
                                    (Spi_DataType)(   xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0]
                                                    | Device_acst[idxDevice_qu8].dataConfig_cu8);
                            xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[1] =
                                    (Spi_DataType)(   xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[1]
                                                    | Device_acst[idxDevice_qu8].dataConfig_cu8);
                            xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[2] =
                                    (Spi_DataType)(   xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[2]
                                                    | Device_acst[idxDevice_qu8].dataConfig_cu8);
                            xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[3] =
                                    (Spi_DataType)(   xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[3]
                                                    | Device_acst[idxDevice_qu8].dataConfig_cu8);

                            xSpi_pcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] |=
                              ((Spi_DataType)RBA_IOEXTL9959_PVMTLATCH & (Spi_DataType)RBA_IOEXTL9959_CLR_DIAGBITS_MSK);
                            xSpi_pcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[1] |=
                              ((Spi_DataType)RBA_IOEXTL9959_PVMTLATCH & (Spi_DataType)RBA_IOEXTL9959_CLR_DIAGBITS_MSK);
                            xSpi_pcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[2] |=
                              ((Spi_DataType)RBA_IOEXTL9959_PVMTLATCH & (Spi_DataType)RBA_IOEXTL9959_CLR_DIAGBITS_MSK);
                            xSpi_pcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[3] |=
                              ((Spi_DataType)RBA_IOEXTL9959_PVMTLATCH & (Spi_DataType)RBA_IOEXTL9959_CLR_DIAGBITS_MSK);

                            xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] |=
                                    RBA_IOEXTL9959_DIA1_REG_INI;
                            xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[1] |=
                                    RBA_IOEXTL9959_DIA1_REG_INI;
                            xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[2] |=
                                    RBA_IOEXTL9959_DIA1_REG_INI;
                            xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[3] |=
                                    RBA_IOEXTL9959_DIA1_REG_INI;
                            xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[4] |=
                                    RBA_IOEXTL9959_DIA2_REG_INI;
                            xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[5] |=
                                    RBA_IOEXTL9959_DIA2_REG_INI;
                            xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[6] |=
                                    RBA_IOEXTL9959_DIA2_REG_INI;
                            xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[7] |=
                                    RBA_IOEXTL9959_DIA2_REG_INI;

                            /* Slew rate supported by the chip */
                            if (rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].slewSupport_b == TRUE)
                            {
                            /* Update Tx with configured slew rate */
                            xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0] =
                                    (Spi_DataType)( xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[0]
                                                           | Device_acst[idxDevice_qu8].specialRegister_cu8);
                            xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[1] =
                                    (Spi_DataType)( xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[1]
                                                           | Device_acst[idxDevice_qu8].specialRegister_cu8);
                            xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[2] =
                                    (Spi_DataType)( xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[2]
                                                           | Device_acst[idxDevice_qu8].specialRegister_cu8);
                            xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[3] =
                                    (Spi_DataType)( xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataTx_pauo[3]
                                                           | Device_acst[idxDevice_qu8].specialRegister_cu8);
                            }

                            // Send Tx buffers
                            rba_IoExtL9959_IniTxHandler(xSpi_pcst->
                                    WriteConfBugSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
                            rba_IoExtL9959_IniTxHandler(xSpi_pcst->
                                    MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
                            rba_IoExtL9959_IniTxHandler(xSpi_pcst->
                                    WriteDiaBugSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);

                            /* Get content of Rx buffers */
                            WrConf_u32 = xSpi_pcst->WriteConfBugSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                            WrDia1_u32 = xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                            WrDia2_u32 = xSpi_pcst->WriteDiaBugSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[4];
                            WrStat_u32 = xSpi_pcst->MonWrStatconBugSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                            /* Slew rate supported by the chip */
                            if (rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].slewSupport_b == TRUE)
                            {
                                rba_IoExtL9959_IniTxHandler(xSpi_pcst->
                                        WriteSpecBugSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
                                WrSpec_u32 = xSpi_pcst->WriteSpecBugSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                            }
                        }

                        // Read back written content
                        rba_IoExtL9959_IniTxHandler(xSpi_pcst->ReadConfSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
                        rba_IoExtL9959_IniTxHandler(xSpi_pcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);

                        RdConf_u32 = xSpi_pcst->ReadConfSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                        RdDia1_u32 = xSpi_pcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                        RdDia2_u32 = xSpi_pcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[1];
                        RdStat_u32 = xSpi_pcst->ReadDiaSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[2];
                        /* Slew rate supported by the chip */
                        if (rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].slewSupport_b == TRUE)
                        {
                            rba_IoExtL9959_IniTxHandler(xSpi_pcst->ReadSpecSeq_cacst[idxDevPreComp_qu8].idSequence_cuo);
                            /* Read slew rate */
                            RdSpec_u32 = xSpi_pcst->ReadSpecSeq_cacst[idxDevPreComp_qu8].dataRx_pauo[0];
                        }

                        /* Check of communication */
                        if( ((WrConf_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                           (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                            && ((RdConf_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                           (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                            && ((WrDia1_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                           (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                            && ((WrStat_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                           (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                            && ((RdDia1_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                           (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                            && ((WrDia2_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                           (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                            && ((RdDia2_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                           (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                            && ((RdStat_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                           (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE))
                        {/* Successful communication */
                            rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].isDia1MirrorValid_b    = TRUE;
                            rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].isDia2MirrorValid_b    = TRUE;
                            rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].isStatconMirrorValid_b = TRUE;
                            rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].regDia1_u8             = (uint8)RdDia1_u32;
                            rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].regDia2_u8             = (uint8)RdDia2_u32;
                            rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].regStatcon_u8          = (uint8)RdStat_u32;

                            isSlewValid_b = TRUE;
                            if (rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].slewSupport_b == TRUE)
                            {
                                 if (((WrSpec_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                              (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                                     && ((RdSpec_u32 & (uint32)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                              (uint32)RBA_IOEXTL9959_CHECK_BYTE_VALUE))
                                 {
                                     if ((RdSpec_u32 & (uint32)RBA_IOEXTL9959_SPECREG_SLEW_MSK) ==
                                             (uint32)(Device_acst[idxDevice_qu8].specialRegister_cu8 &
                                                     (uint8)RBA_IOEXTL9959_SPECREG_SLEW_MSK))
                                     {
                                         isSlewValid_b = TRUE;
                                         rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].stSlewRateSet_b = TRUE;
                                     }
                                     else
                                     {
                                         isSlewValid_b = FALSE;
                                         rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].stSlewRateSet_b = FALSE;
                                     }
                                 }
                                 else
                                 {
                                     isSlewValid_b = FALSE;
                                     rba_IoExtL9959_SpiMirror_ast[idxDevice_qu8].stSlewRateSet_b = FALSE;
                                 }
                            }

                            if(((uint8)RdConf_u32 == Device_acst[idxDevice_qu8].dataConfig_cu8)
                                && (RBA_IOEXTL9959_DIA1_ALIVE_VAL == (RdDia1_u32 & RBA_IOEXTL9959_DIA1_ALIVE_MSK))
                                && (RBA_IOEXTL9959_DIA2_ALIVE_VAL == (RdDia2_u32 & RBA_IOEXTL9959_DIA2_ALIVE_MSK))
                                && (isSlewValid_b == TRUE))
                            {/* Written and read back data match */

                                rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en = rba_IoExtL9959_Ini_Dev_Conf_e;

                                ratDuty_s16 = Device_acst[idxDevice_qu8].ratDutyInit_cs16;
                                tiPeriod_u32 = Device_acst[idxDevice_qu8].tiPeriodInit_cu32;
                                levelDis_en = Device_acst[idxDevice_qu8].IdleState_cen;

                                rba_IoExtL9959_PwmData_ast[idxDevice_qu8].ratDuty_s16  = ratDuty_s16;
                                rba_IoExtL9959_PwmData_ast[idxDevice_qu8].tiPeriod_u32 = tiPeriod_u32;

                                // Convert IoSigHbr value range into AR PWM range
                                // Positive range
                                // 0000..3fff => ABS 0000..3fff => PWM = 0000..3fff
                                //            => DIR = 0
                                // 4000..7fff => ABS 4000..7fff => PWM = 4001..8000
                                //            => DIR = 0

                                // Negative range
                                // FFFF..C001 => ABS 0001..3fff => PWM = 0001..3fff
                                //            => DIR = 1
                                // C000..8001 => ABS 4000..7fff => PWM = 4001..8000
                                //            => DIR = 1
                                // 8000       => ABS 0x7fff     => PWM 8000
                                //            => DIR = 1
                                if(0 <= ratDuty_s16)
                                {/* Forward direction */
                                    stDir_en = rba_IoSigDio_stIdle_e;
                                }
                                else
                                {/* Reverse direction */
                                    stDir_en = rba_IoSigDio_stActive_e;
                                }
                                // Port Setting: DIR PWM DIS
                                stDuty_u8   = rba_IoMcuDio_Set(Device_acst[idxDevice_qu8].idDirSignal_cu16 , stDir_en);
                                ratAbsDuty_u16 = Mfx_Abs_s16_u16(ratDuty_s16);

                                if((0x3FFFu < ratAbsDuty_u16) && (ratAbsDuty_u16 != 0x8000u))
                                {
                                    ratAbsDuty_u16++;
                                }

                                stPeriod_u8 = rba_IoMcuPwm_SetPeriodAndDuty(Device_acst[idxDevice_qu8].idPwmSignal_cu16,
                                                                            tiPeriod_u32,
                                                                            ratAbsDuty_u16);
                                stDis_u8    = rba_IoMcuDio_Set(Device_acst[idxDevice_qu8].idDisSignal_cu16 ,
                                                                            levelDis_en);
                                if(    (E_OK == stPeriod_u8)
                                    && (E_OK == stDuty_u8)
                                    && (E_OK == stDis_u8))
                                {
                                    /* every thing is fine:
                                    Configuration written and confirmed.
                                    Special function bits in DIA1 and DIA2 set
                                    Direction port set.
                                    Period and duty of pwm set          */
                                    if(rba_IoSigDio_stIdle_e == levelDis_en)
                                    {
                                        rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en = rba_IoExtL9959_Switch_On_e;
                                    }
                                    else
                                    {
                                        rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en = rba_IoExtL9959_Switch_Off_e;
                                    }
                                    /*Global variables to be initialized only once (not for monitoring reset)*/
                                    rba_IoExtL9959_DiagAlive_ast[idxDevice_qu8].isComErrorHealing_b         = FALSE;
                                    rba_IoExtL9959_DiagAlive_ast[idxDevice_qu8].cntrComError_u8              = 0;
                                    /*Global variables to be initialized once during ini and before monitoring starts */
                                    rba_IoExtL9959_MonReset((uint32)idxDevice_qu8);
                                }
                            } // end of check "Written and read back data match"
                        } // end of check "successful communication"
                    }while(    (rba_IoExtL9959_Ini_SetupEB_e == rba_IoExtL9959_Device_ast[idxDevice_qu8].state_en)
                            && (cntrIniRepeat_u8 < 4 )
                            && (TRUE == isLocalSpiHwBug_b));
                }
                else
                {   // Setup of external spi buffer failed
                    // Do nothing state remain in rba_IoExtL9959_Ini_Start_en
                }
            }
            else
            {
                // Do nothing for a DummyDevice
            }
        }
    }
}

/*Global variables to be initialized once during ini and before monitoring starts */
void rba_IoExtL9959_MonReset(uint32 idxDev_u32)
{
    uint8  temp_u8;
    uint8  cntr_u8;

    SchM_Enter_rba_IoExtL9959_GlobalVariables();
    rba_IoExtL9959_Device_ast[idxDev_u32].stateSaved_en = rba_IoExtL9959_Device_ast[idxDev_u32].state_en;
    for(cntr_u8 = 0; cntr_u8 < RBA_IOEXTL9959_STATEQ_LENGTH; cntr_u8++)
    {
        rba_IoExtL9959_Device_ast[idxDev_u32].stEventQueue_aen[cntr_u8]      = rba_IoExtL9959_QueueEntry_Default_e;
    }
    rba_IoExtL9959_Device_ast[idxDev_u32].idxReadQueue_u8                  = 0;
    rba_IoExtL9959_Device_ast[idxDev_u32].idxWriteQueue_u8                 = 0;
    rba_IoExtL9959_Device_ast[idxDev_u32].isBusy_b                         = FALSE;

    rba_IoExtL9959_Diag_ast[idxDev_u32].cntrCurrRed_u8          = 0;

    /* New tested flag concept */
    rba_IoExtL9959_Diag_ast[idxDev_u32].TestedFlags_u8          = 0;
    rba_IoExtL9959_Diag_ast[idxDev_u32].ErrorFlags_u16          = 0;

    /*take care for tested flags*/
    temp_u8 = rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8;
    rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 = 0;
    if((temp_u8 & RBA_IOEXTL9959_DIAGFLAG_RESET_MSK) != 0)
    {/* tested flags are not empty so take care */
        if((temp_u8 & RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ) == RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_REQ)
        {
            rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 |= (RBA_IOEXTL9959_DIAGFLAG_SWOFFDIAG_ABB);
        }
        if((temp_u8 & RBA_IOEXTL9959_DIAGFLAG_TSTREQ) == RBA_IOEXTL9959_DIAGFLAG_TSTREQ)
        {
            rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 |= (RBA_IOEXTL9959_DIAGFLAG_TSTABORTED);
        }
        rba_IoExtL9959_Diag_ast[idxDev_u32].TestPulseFlags_u8 |= RBA_IOEXTL9959_DIAGFLAG_NEW;
    }
    rba_IoExtL9959_DiagOL_ast[idxDev_u32].cntrSwOffTask_u16           = 0;
    rba_IoExtL9959_DiagOL_ast[idxDev_u32].isSwOffTaskCounterEnabled_b = FALSE;
    rba_IoExtL9959_DiagOL_ast[idxDev_u32].hasSwOffErrorDetected_b     = FALSE;
    rba_IoExtL9959_DiagOL_ast[idxDev_u32].hasSwOffPermError_b         = FALSE;
    if (NULL_PTR != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        rba_IoExtL9959_DiagOL_ast[idxDev_u32].nrMaxSwOffTask_u16 =
                                                      rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst->tiSwOffDelay_cu16;
    }
    else
    {
        rba_IoExtL9959_DiagOL_ast[idxDev_u32].nrMaxSwOffTask_u16 = 24; /* no PbConfig available use default */
    }

    rba_IoExtL9959_idxDevTestPulse_u8   = 0;
    rba_IoExtL9959_idxDevOLSwOff_u8 = 0;
    rba_IoExtL9959_isTimerEngaged_b        = FALSE;

    rba_IoExtL9959_TestPulse_ast[idxDev_u32].dataTestPulseResult_u32  = 0;
    rba_IoExtL9959_TestPulse_ast[idxDev_u32].regDia1_u16              = 0;
    SchM_Exit_rba_IoExtL9959_GlobalVariables();
}

void rba_IoExtL9959_IniTxHandler (Spi_SequenceType idxSeq_uo)
{
    // Trigger the transmission of the SPI command(s) of the given sequence
    if (E_OK == Spi_RbTransmit(idxSeq_uo))
    {
        // Wait until the SPI sequence has been send
        while (Spi_GetSequenceResult(idxSeq_uo) == SPI_SEQ_PENDING)
        {
            // Do nothing
        }
    }
}

# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

#endif


