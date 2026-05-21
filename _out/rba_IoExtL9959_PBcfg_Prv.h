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


#ifndef RBA_IOEXTL9959_PBCFG_PRV_H
#define RBA_IOEXTL9959_PBCFG_PRV_H
/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
/* No version check because rba_Memlay does not support                                                             */
#include "rba_MemLay.h"
/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define  RBA_IOEXTL9959_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTL9959_MEMMAP_H
extern const rba_IoExtL9959_DeviceConfig_tst rba_IoExtL9959_ConfigSet_4Cyl_Devices_acst[2];

#define  RBA_IOEXTL9959_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTL9959_MEMMAP_H

RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtL9959_dMonReadDiaTx_acst[2]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dMonWrStatconTx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dMonWrStatconTx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dMonWrStatconBugTx_ast[5]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dMonWrStatconBugTx_ast[5]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtL9959_dReadConfTx_acst[1]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtL9959_dReadDiaTx_acst[3]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtL9959_dReadIdTx_acst[1]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtL9959_dReadRevTx_acst[1]);
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtL9959_dReadSpecTx_acst[1]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dTogConfTx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dTogConfTx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dTogConfBugTx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dTogConfBugTx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteConfTx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteConfTx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteConfBugTx_ast[4]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteConfBugTx_ast[4]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteDiaTx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteDiaTx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteDiaBugTx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteDiaBugTx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteSpecTx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteSpecTx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteSpecBugTx_ast[4]);
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteSpecBugTx_ast[4]);

RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dMonReadDiaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dMonReadDiaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dMonWrStatconRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dMonWrStatconRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dMonWrStatconBugRx_ast[5]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dMonWrStatconBugRx_ast[5]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dReadConfRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dReadConfRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dReadDiaRx_ast[3]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dReadDiaRx_ast[3]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dReadIdRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dReadIdRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dReadRevRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dReadRevRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dReadSpecRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dReadSpecRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dTogConfRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dTogConfRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dTogConfBugRx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dTogConfBugRx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteConfRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteConfRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteConfBugRx_ast[4]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteConfBugRx_ast[4]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteDiaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteDiaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteDiaBugRx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteDiaBugRx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteSpecRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteSpecRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_1_1_dWriteSpecBugRx_ast[4]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtL9959_2_1_dWriteSpecBugRx_ast[4]);


#define  RBA_IOEXTL9959_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTL9959_MEMMAP_H
extern const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_MonReadDia_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_MonWrStatcon_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_MonWrStatconBug_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_ReadConf_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_ReadDia_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_ReadId_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_ReadRev_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_ReadSpec_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_TogConf_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_TogConfBug_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteConf_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteConfBug_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteDia_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteDiaBug_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteSpec_pcst[RBA_IOEXTL9959_MAX_DEVICES];
extern const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteSpecBug_pcst[RBA_IOEXTL9959_MAX_DEVICES];
#define  RBA_IOEXTL9959_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTL9959_MEMMAP_H
#endif



