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


#ifndef RBA_IOEXTSMP480_CFG_PRV_H
#define RBA_IOEXTSMP480_CFG_PRV_H

//---------------------------------------------------------------------------------------------------------------------
// SPI
//---------------------------------------------------------------------------------------------------------------------

// SPI Tx buffers in ROM
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtSmp480_dReadPresDataPre_chaTx_acst[2]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtSmp480_dReadPresData_chaTx_acst[2]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtSmp480_dReadTempDataPre_chaTx_acst[2]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtSmp480_dReadTempData_chaTx_acst[2]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtSmp480_dReadStatReg_chaTx_acst[2]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtSmp480_dResetCmd1_chaTx_acst[2]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtSmp480_dResetCmd2_chaTx_acst[2]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtSmp480_dResetCmd3_chaTx_acst[2]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtSmp480_dWriteStatReg_chaTx_acst[2]);

// SPI Tx buffers in RAM
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dReadDevId_chaTx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dSupIntBusErrCmd1_chaTx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dSupIntBusErrCmd2_chaTx_ast[2]);

// SPI Rx buffer (always in RAM)
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dReadDevId_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dReadPresDataPre_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dReadPresData_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dReadTempDataPre_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dReadTempData_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dReadStatReg_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dResetCmd1_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dResetCmd2_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dResetCmd3_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dSupIntBusErrCmd1_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dSupIntBusErrCmd2_chaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtSMP480_01_dWriteStatReg_chaRx_ast[2]);



#define  RBA_IOEXTSMP480_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H
// Arrays of SPI channels used in all post-build data sets
extern const rba_IoExtSmp480_RamSpiCha_tst rba_IoExtSmp480_ReadDevId_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ReadPresDataPre_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ReadPresData_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ReadTempDataPre_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ReadTempData_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ReadStatReg_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ResetCmd1_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ResetCmd2_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_ResetCmd3_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RamSpiCha_tst rba_IoExtSmp480_SupIntBusErrCmd1_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RamSpiCha_tst rba_IoExtSmp480_SupIntBusErrCmd2_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_RomSpiCha_tst rba_IoExtSmp480_WriteStatReg_cha_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];

// Arrays of SPI sequences used in all post-build data sets
extern const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_ReadDevId_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_ReadSensorData_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_ReadStatReg_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_Reset_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_SupIntBusErr_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];
extern const rba_IoExtSmp480_SpiSeq_tst rba_IoExtSmp480_WriteStatReg_acst[RBA_IOEXTSMP480_CFG_NUM_DEVICES];

#define  RBA_IOEXTSMP480_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif

