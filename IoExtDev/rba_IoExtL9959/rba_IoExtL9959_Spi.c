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
***********************************************************************************************************************
* Extern declarations
***********************************************************************************************************************
*/
#include "rba_IoExtL9959.h"

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

# include "rba_IoExtL9959_Prv.h"
# include "rba_IoExtL9959_Cfg_SchM.h"
/*
***********************************************************************************************************************
* Code
***********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H
/*
 **********************************************************************************************************************
 * L9959_RdDiag_SPICallBk
 *
 * The SPI sequence to read the diagnostic register is configured to call a function when the
 * reception is completed. The configured function inturn calls rba_IoExtL9959_ReadDia_SpiSeqCallBack() and passes
 * the chip number.
 *
 *
 **********************************************************************************************************************
*/
void rba_IoExtL9959_ReadDia_SpiSeqCallBack(uint32 idxDev_u32)
{
    Spi_DataType regRdDia1_uo;
    Spi_DataType regRdDia2_uo;
    Spi_DataType regRdStat_uo;

    uint8_least idxDevPb_qu8;
    uint8_least devNum_qu8;

    Spi_SeqResultType SequenceResult_en;

    if (NULL_PTR != rba_IoExtL9959_Prv_PbConfig_pcst)
    {
        SequenceResult_en = Spi_GetSequenceResult(   rba_IoExtL9959_Prv_PbConfig_pcst
                                                           ->Spi_cpcst
                                                           ->ReadDiaSeq_cacst[idxDev_u32].idSequence_cuo);
        idxDevPb_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->PbIdxTable_cpcu8[idxDev_u32];
        if(SPI_SEQ_OK == SequenceResult_en)
        {
            /* Set receive flag for peripheral monitoring L9959_xValidDataRead_b */
            SchM_Enter_rba_IoExtL9959_SpiValidation();
            regRdDia1_uo = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst->ReadDiaSeq_cacst[idxDev_u32].dataRx_pauo[0];
            regRdDia2_uo = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst->ReadDiaSeq_cacst[idxDev_u32].dataRx_pauo[1];
            regRdStat_uo = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst->ReadDiaSeq_cacst[idxDev_u32].dataRx_pauo[2];

            if ((regRdDia1_uo & (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                          (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
            {
                rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].regDia1_u8 = (uint8)regRdDia1_uo;
                rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].isDia1MirrorValid_b = TRUE;
            }
            else
            {/* Checkbyte received is wrong */
                rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].isDia1MirrorValid_b = FALSE;
            }
            if ((regRdDia2_uo & (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                          (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
            {
                rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].regDia2_u8 = (uint8)regRdDia2_uo;
                rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].isDia2MirrorValid_b = TRUE;
            }
            else
            {/* Checkbyte received is wrong */
                rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].isDia2MirrorValid_b = FALSE;
            }
            if ((regRdStat_uo & (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_MASK) ==
                                                                          (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
            {
                rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].regStatcon_u8 = (uint8)regRdStat_uo;
                rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].isStatconMirrorValid_b = TRUE;
            }
            else
            {/* Checkbyte received is wrong */
                rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].isStatconMirrorValid_b = FALSE;
            }
            SchM_Exit_rba_IoExtL9959_SpiValidation();
            /* New tested flags concept */
            if ( TRUE == rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].isDia1MirrorValid_b )
            {
                /*Extract device number */
                devNum_qu8=rba_IoExtL9959_Prv_PbConfig_pcst->Device_cpcst[idxDevPb_qu8].devNum_cu8;
                /* Start measurement for Tested Flag calculation */
                (void)rba_IoExtLib_TstdFlg_MeasurementStart( rba_IoExtLib_Dev_L9959, (uint16)devNum_qu8 );
            }

            if(rba_IoExtL9959_Tstpls_Analysis_e == rba_IoExtL9959_Device_ast[idxDevPb_qu8].state_en)
            {
                rba_IoExtL9959_TestPulse_ast[idxDevPb_qu8].regDia1_u16 = (uint16)regRdDia1_uo;
            }
        }
        else
        {   // SPI call back without expected SPI_SEQ_OK => Mirror invalid
            rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].isDia1MirrorValid_b    = FALSE;
            rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].isDia2MirrorValid_b    = FALSE;
            rba_IoExtL9959_SpiMirror_ast[idxDevPb_qu8].isStatconMirrorValid_b = FALSE;
        }
    }
}

/*
 **********************************************************************************************************************
 * L9959_MonStatcon_SPICallBk
 *
 * The SPI call back to verify Tx with Rx data
 *
 **********************************************************************************************************************
*/
void rba_IoExtL9959_MonWrStatconBug_SpiSeqCallBack(uint32 idxDev_u32)
{
    Spi_DataType                    regWrStatcon_uo;
    Spi_DataType                    regRdStatcon_uo;

    const rba_IoExtL9959_Spi_tst*   xSpi_cpcst  = rba_IoExtL9959_Prv_PbConfig_pcst->Spi_cpcst;
    uint8_least                     idxDevPb_qu8 = rba_IoExtL9959_Prv_PbConfig_pcst->PbIdxTable_cpcu8[idxDev_u32];

    if(rba_IoExtL9959_Ini_SetupEB_e != rba_IoExtL9959_Device_ast[idxDevPb_qu8].state_en)
    {
        regWrStatcon_uo = xSpi_cpcst->MonWrStatconBugSeq_cacst[idxDev_u32].dataTx_pauo[0];
        regRdStatcon_uo = xSpi_cpcst->MonWrStatconBugSeq_cacst[idxDev_u32].dataRx_pauo[4];
        if(    (    ((regRdStatcon_uo & (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_MASK) !=
                    (Spi_DataType)RBA_IOEXTL9959_CHECK_BYTE_VALUE)
                 || ((regWrStatcon_uo & (Spi_DataType)0xE0) != (regRdStatcon_uo & (Spi_DataType)0xE0)))
            && (rba_IoExtL9959_Device_ast[idxDevPb_qu8].cntrSpiBugTx_u8 < 1 ))
        { /* Tx failed repeat sending exact one time */
            if( E_NOT_OK == Spi_RbTransmit(xSpi_cpcst->MonWrStatconBugSeq_cacst[idxDev_u32].idSequence_cuo) )
            {
# if (RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTL9959_MODULE_ID,
                                       RBA_IOEXTL9959_INSTANCE_ID,
                                       RBA_IOEXTL9959_SERVICE_ID_SPICALLBACK,
                                       RBA_IOEXTL9959_E_SPI_TX);
# endif
            }
            rba_IoExtL9959_Device_ast[idxDevPb_qu8].cntrSpiBugTx_u8 ++;
        }
        else
        {
            rba_IoExtL9959_Device_ast[idxDevPb_qu8].cntrSpiBugTx_u8 = 0;
        }
    }
}

# define  RBA_IOEXTL9959_STOP_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H

#endif


