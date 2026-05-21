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
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtSmp480_Prv.h"

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

// SPI Tx buffers in ROM
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtSmp480_dReadPresDataPre_chaTx_acst[2]) = 
{
    0xACC0,
    0xE10D
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtSmp480_dReadPresData_chaTx_acst[2]) = 
{
    0xACC0,
    0xE10D
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtSmp480_dReadTempDataPre_chaTx_acst[2]) = 
{
    0xACC0,
    0xE11E
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtSmp480_dReadTempData_chaTx_acst[2]) = 
{
    0xACC0,
    0xE11E
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtSmp480_dReadStatReg_chaTx_acst[2]) = 
{
    0xABC0,
    0x000E
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtSmp480_dResetCmd1_chaTx_acst[2]) = 
{
    0xACC0,
    0x02F5
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtSmp480_dResetCmd2_chaTx_acst[2]) = 
{
    0xAD4A,
    0xD0AF
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtSmp480_dResetCmd3_chaTx_acst[2]) = 
{
    0xA800,
    0x000D
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtSmp480_dWriteStatReg_chaTx_acst[2]) = 
{
    0xAFC0,
    0x0000
};


// SPI Tx buffers in RAM
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dReadDevId_chaTx_ast[2]) = 
{
    0xA800,
    0x000D
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dSupIntBusErrCmd1_chaTx_ast[2]) = 
{
    0xACC0,
    0x0108
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dSupIntBusErrCmd2_chaTx_ast[2]) = 
{
    0xAD40,
    0x0887
};


// SPI Rx buffer (always in RAM)
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dReadDevId_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dReadPresDataPre_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dReadPresData_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dReadTempDataPre_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dReadTempData_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dReadStatReg_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dResetCmd1_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dResetCmd2_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dResetCmd3_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dSupIntBusErrCmd1_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dSupIntBusErrCmd2_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtSMP480_01_dWriteStatReg_chaRx_ast[2]);


#define  RBA_IOEXTSMP480_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H
// Arrays of SPI channels used in all post-build data sets
const rba_IoExtSmp480_RamSpiCha_tst rba_IoExtSmp480_ReadDevId_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel ReadDevId_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_ReadDevId_cha,
       &rba_IoExtSMP480_01_dReadDevId_chaTx_ast[0],
       &rba_IoExtSMP480_01_dReadDevId_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ReadPresDataPre_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel ReadPresDataPre_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_ReadPresDataPre_cha,
       &rba_IoExtSmp480_dReadPresDataPre_chaTx_acst[0],
       &rba_IoExtSMP480_01_dReadPresDataPre_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ReadPresData_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel ReadPresData_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_ReadPresData_cha,
       &rba_IoExtSmp480_dReadPresData_chaTx_acst[0],
       &rba_IoExtSMP480_01_dReadPresData_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ReadTempDataPre_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel ReadTempDataPre_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_ReadTempDataPre_cha,
       &rba_IoExtSmp480_dReadTempDataPre_chaTx_acst[0],
       &rba_IoExtSMP480_01_dReadTempDataPre_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ReadTempData_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel ReadTempData_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_ReadTempData_cha,
       &rba_IoExtSmp480_dReadTempData_chaTx_acst[0],
       &rba_IoExtSMP480_01_dReadTempData_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ReadStatReg_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel ReadStatReg_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_ReadStatReg_cha,
       &rba_IoExtSmp480_dReadStatReg_chaTx_acst[0],
       &rba_IoExtSMP480_01_dReadStatReg_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ResetCmd1_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel ResetCmd1_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_ResetCmd1_cha,
       &rba_IoExtSmp480_dResetCmd1_chaTx_acst[0],
       &rba_IoExtSMP480_01_dResetCmd1_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ResetCmd2_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel ResetCmd2_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_ResetCmd2_cha,
       &rba_IoExtSmp480_dResetCmd2_chaTx_acst[0],
       &rba_IoExtSMP480_01_dResetCmd2_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ResetCmd3_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel ResetCmd3_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_ResetCmd3_cha,
       &rba_IoExtSmp480_dResetCmd3_chaTx_acst[0],
       &rba_IoExtSMP480_01_dResetCmd3_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RamSpiCha_tst rba_IoExtSmp480_SupIntBusErrCmd1_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel SupIntBusErrCmd1_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_SupIntBusErrCmd1_cha,
       &rba_IoExtSMP480_01_dSupIntBusErrCmd1_chaTx_ast[0],
       &rba_IoExtSMP480_01_dSupIntBusErrCmd1_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RamSpiCha_tst rba_IoExtSmp480_SupIntBusErrCmd2_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel SupIntBusErrCmd2_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_SupIntBusErrCmd2_cha,
       &rba_IoExtSMP480_01_dSupIntBusErrCmd2_chaTx_ast[0],
       &rba_IoExtSMP480_01_dSupIntBusErrCmd2_chaRx_ast[0],
        2
    }
};
const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_WriteStatReg_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Channel WriteStatReg_cha for SMP480_01
        SpiConf_SpiChannel_SMP480_01_WriteStatReg_cha,
       &rba_IoExtSmp480_dWriteStatReg_chaTx_acst[0],
       &rba_IoExtSMP480_01_dWriteStatReg_chaRx_ast[0],
        2
    }
};

// Arrays of SPI sequences used in all post-build data sets
const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_ReadDevId_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Sequence ReadDevId for SMP480_01
        SpiConf_SpiSequence_SMP480_01_ReadDevId
    }
};
const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_ReadSensorData_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Sequence ReadSensorData for SMP480_01
        SpiConf_SpiSequence_SMP480_01_ReadSensorData
    }
};
const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_ReadStatReg_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Sequence ReadStatReg for SMP480_01
        SpiConf_SpiSequence_SMP480_01_ReadStatReg
    }
};
const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_Reset_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Sequence Reset for SMP480_01
        SpiConf_SpiSequence_SMP480_01_Reset
    }
};
const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_SupIntBusErr_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Sequence SupIntBusErr for SMP480_01
        SpiConf_SpiSequence_SMP480_01_SupIntBusErr
    }
};
const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_WriteStatReg_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES] =
{
    {// Sequence WriteStatReg for SMP480_01
        SpiConf_SpiSequence_SMP480_01_WriteStatReg
    }
};

#define  RBA_IOEXTSMP480_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H
boolean rba_IoExtSmp480_IniSetupEB(uint8 idxDevPreComp_u8)
{
    Std_ReturnType retVal_u8 = E_OK;
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_ReadDevId_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_ReadDevId_cha_acst[idxDevPreComp_u8].dataTx_cpu16,
                                rba_IoExtSmp480_ReadDevId_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_ReadDevId_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_ReadPresDataPre_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_ReadPresDataPre_cha_acst[idxDevPreComp_u8].dataTx_cpcu16,
                                rba_IoExtSmp480_ReadPresDataPre_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_ReadPresDataPre_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_ReadPresData_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_ReadPresData_cha_acst[idxDevPreComp_u8].dataTx_cpcu16,
                                rba_IoExtSmp480_ReadPresData_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_ReadPresData_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_ReadTempDataPre_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_ReadTempDataPre_cha_acst[idxDevPreComp_u8].dataTx_cpcu16,
                                rba_IoExtSmp480_ReadTempDataPre_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_ReadTempDataPre_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_ReadTempData_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_ReadTempData_cha_acst[idxDevPreComp_u8].dataTx_cpcu16,
                                rba_IoExtSmp480_ReadTempData_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_ReadTempData_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_ReadStatReg_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_ReadStatReg_cha_acst[idxDevPreComp_u8].dataTx_cpcu16,
                                rba_IoExtSmp480_ReadStatReg_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_ReadStatReg_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_ResetCmd1_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_ResetCmd1_cha_acst[idxDevPreComp_u8].dataTx_cpcu16,
                                rba_IoExtSmp480_ResetCmd1_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_ResetCmd1_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_ResetCmd2_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_ResetCmd2_cha_acst[idxDevPreComp_u8].dataTx_cpcu16,
                                rba_IoExtSmp480_ResetCmd2_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_ResetCmd2_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_ResetCmd3_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_ResetCmd3_cha_acst[idxDevPreComp_u8].dataTx_cpcu16,
                                rba_IoExtSmp480_ResetCmd3_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_ResetCmd3_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_SupIntBusErrCmd1_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_SupIntBusErrCmd1_cha_acst[idxDevPreComp_u8].dataTx_cpu16,
                                rba_IoExtSmp480_SupIntBusErrCmd1_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_SupIntBusErrCmd1_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_SupIntBusErrCmd2_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_SupIntBusErrCmd2_cha_acst[idxDevPreComp_u8].dataTx_cpu16,
                                rba_IoExtSmp480_SupIntBusErrCmd2_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_SupIntBusErrCmd2_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    if (E_OK == retVal_u8)
    {
        retVal_u8 = Spi_SetupEB(rba_IoExtSmp480_WriteStatReg_cha_acst[idxDevPreComp_u8].idxChannel_cu16,
                                rba_IoExtSmp480_WriteStatReg_cha_acst[idxDevPreComp_u8].dataTx_cpcu16,
                                rba_IoExtSmp480_WriteStatReg_cha_acst[idxDevPreComp_u8].dataRx_cpu16,
                                rba_IoExtSmp480_WriteStatReg_cha_acst[idxDevPreComp_u8].nrData_u16);
    }
    return ((retVal_u8 == E_OK) ? FALSE : TRUE);
}
#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

