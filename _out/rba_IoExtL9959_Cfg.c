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

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "rba_IoExtL9959.h"

#include "Spi.h"
#if (!defined(SPI_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (SPI_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SPI_AR_RELEASE_MINOR_VERSION) ||                                        \
             (SPI_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_MemLay.h"
// No version check since rba_MemLay doesn't provide version info.

#include "rba_IoExtL9959_Prv.h"
#include "rba_IoExtL9959_PBcfg_Prv.h"
/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/
//Runtime structures
#define  RBA_IOEXTL9959_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTL9959_MEMMAP_H
rba_IoExtL9959_PwmData_tst   rba_IoExtL9959_PwmData_ast[RBA_IOEXTL9959_MAX_DEVICES];
rba_IoExtL9959_Device_tst    rba_IoExtL9959_Device_ast[RBA_IOEXTL9959_MAX_DEVICES];
rba_IoExtL9959_Diag_tst      rba_IoExtL9959_Diag_ast[RBA_IOEXTL9959_MAX_DEVICES];
rba_IoExtL9959_DiagOL_tst    rba_IoExtL9959_DiagOL_ast[RBA_IOEXTL9959_MAX_DEVICES];
rba_IoExtL9959_DiagAlive_tst rba_IoExtL9959_DiagAlive_ast[RBA_IOEXTL9959_MAX_DEVICES];
rba_IoExtL9959_TestPulse_tst rba_IoExtL9959_TestPulse_ast[RBA_IOEXTL9959_MAX_DEVICES];
rba_IoExtL9959_SpiMirror_tst rba_IoExtL9959_SpiMirror_ast[RBA_IOEXTL9959_MAX_DEVICES];
#define  RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTL9959_MEMMAP_H

#define  RBA_IOEXTL9959_START_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTL9959_MEMMAP_H
uint8 rba_IoExtL9959_idxTestPulsePrio[RBA_IOEXTL9959_MAXNUM_HBRSIGS];
uint8 rba_IoExtL9959_idxEndisrPrio[RBA_IOEXTL9959_MAXNUM_HBRSIGS];
uint8 rba_IoExtL9959_idxDevTestPulse_u8;
uint8 rba_IoExtL9959_idxDevOLSwOff_u8;
#define  RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTL9959_MEMMAP_H

#define  RBA_IOEXTL9959_START_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTL9959_MEMMAP_H
boolean rba_IoExtL9959_isTimerEngaged_b;
boolean rba_IoExtL9959_isTimerEngaged_OL_b;
#define  RBA_IOEXTL9959_STOP_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTL9959_MEMMAP_H

// Spi Tx channel buffer 
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtL9959_dMonReadDiaTx_acst[2]) = 
{
    0x1000,
    0x0C00
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dMonWrStatconTx_ast[1]) = 
{
    0x2C00
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dMonWrStatconTx_ast[1]) = 
{
    0x2C00
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dMonWrStatconBugTx_ast[5]) = 
{
    0x2C00,
    0x2C00,
    0x2C00,
    0x2C00,
    0x0C00
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dMonWrStatconBugTx_ast[5]) = 
{
    0x2C00,
    0x2C00,
    0x2C00,
    0x2C00,
    0x0C00
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtL9959_dReadConfTx_acst[1]) = 
{
    0x0800
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtL9959_dReadDiaTx_acst[3]) = 
{
    0x1000,
    0x1800,
    0x0C00
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtL9959_dReadIdTx_acst[1]) = 
{
    0x0400
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtL9959_dReadRevTx_acst[1]) = 
{
    0x0600
};
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType, rba_IoExtL9959_dReadSpecTx_acst[1]) = 
{
    0x0E00
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dTogConfTx_ast[2]) = 
{
    0x2800,
    0x2800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dTogConfTx_ast[2]) = 
{
    0x2800,
    0x2800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dTogConfBugTx_ast[8]) = 
{
    0x2800,
    0x2800,
    0x2800,
    0x2800,
    0x2800,
    0x2800,
    0x2800,
    0x2800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dTogConfBugTx_ast[8]) = 
{
    0x2800,
    0x2800,
    0x2800,
    0x2800,
    0x2800,
    0x2800,
    0x2800,
    0x2800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteConfTx_ast[1]) = 
{
    0x2800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteConfTx_ast[1]) = 
{
    0x2800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteConfBugTx_ast[4]) = 
{
    0x2800,
    0x2800,
    0x2800,
    0x2800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteConfBugTx_ast[4]) = 
{
    0x2800,
    0x2800,
    0x2800,
    0x2800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteDiaTx_ast[2]) = 
{
    0x3000,
    0x3800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteDiaTx_ast[2]) = 
{
    0x3000,
    0x3800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteDiaBugTx_ast[8]) = 
{
    0x3000,
    0x3000,
    0x3000,
    0x3000,
    0x3800,
    0x3800,
    0x3800,
    0x3800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteDiaBugTx_ast[8]) = 
{
    0x3000,
    0x3000,
    0x3000,
    0x3000,
    0x3800,
    0x3800,
    0x3800,
    0x3800
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteSpecTx_ast[1]) = 
{
    0x2E00
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteSpecTx_ast[1]) = 
{
    0x2E00
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteSpecBugTx_ast[4]) = 
{
    0x2E00,
    0x2E00,
    0x2E00,
    0x2E00
};
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteSpecBugTx_ast[4]) = 
{
    0x2E00,
    0x2E00,
    0x2E00,
    0x2E00
};

// Spi Rx channel buffer 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dMonReadDiaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dMonReadDiaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dMonWrStatconRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dMonWrStatconRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dMonWrStatconBugRx_ast[5]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dMonWrStatconBugRx_ast[5]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dReadConfRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dReadConfRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dReadDiaRx_ast[3]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dReadDiaRx_ast[3]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dReadIdRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dReadIdRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dReadRevRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dReadRevRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dReadSpecRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dReadSpecRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dTogConfRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dTogConfRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dTogConfBugRx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dTogConfBugRx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteConfRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteConfRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteConfBugRx_ast[4]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteConfBugRx_ast[4]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteDiaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteDiaRx_ast[2]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteDiaBugRx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteDiaBugRx_ast[8]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteSpecRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteSpecRx_ast[1]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_1_1_dWriteSpecBugRx_ast[4]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType, rba_IoExtL9959_2_1_dWriteSpecBugRx_ast[4]);


#define  RBA_IOEXTL9959_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTL9959_MEMMAP_H
// Array of spi channels used in all data set
const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_MonReadDia_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// MonReadDia for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_MonReadDia_Ch,
        SpiConf_SpiSequence_L9959_1_1_MonReadDia_Seq,
       &rba_IoExtL9959_dMonReadDiaTx_acst[0],
       &rba_IoExtL9959_1_1_dMonReadDiaRx_ast[0],
        2
    },
    {// MonReadDia for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_MonReadDia_Ch,
        SpiConf_SpiSequence_L9959_2_1_MonReadDia_Seq,
       &rba_IoExtL9959_dMonReadDiaTx_acst[0],
       &rba_IoExtL9959_2_1_dMonReadDiaRx_ast[0],
        2
    }
};
const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_MonWrStatcon_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// MonWrStatcon for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_MonWrStatcon_Ch,
        SpiConf_SpiSequence_L9959_1_1_MonWrStatcon_Seq,
       &rba_IoExtL9959_1_1_dMonWrStatconTx_ast[0],
       &rba_IoExtL9959_1_1_dMonWrStatconRx_ast[0],
        1
    },
    {// MonWrStatcon for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_MonWrStatcon_Ch,
        SpiConf_SpiSequence_L9959_2_1_MonWrStatcon_Seq,
       &rba_IoExtL9959_2_1_dMonWrStatconTx_ast[0],
       &rba_IoExtL9959_2_1_dMonWrStatconRx_ast[0],
        1
    }
};
const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_MonWrStatconBug_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// MonWrStatconBug for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_MonWrStatconBug_Ch,
        SpiConf_SpiSequence_L9959_1_1_MonWrStatconBug_Seq,
       &rba_IoExtL9959_1_1_dMonWrStatconBugTx_ast[0],
       &rba_IoExtL9959_1_1_dMonWrStatconBugRx_ast[0],
        5
    },
    {// MonWrStatconBug for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_MonWrStatconBug_Ch,
        SpiConf_SpiSequence_L9959_2_1_MonWrStatconBug_Seq,
       &rba_IoExtL9959_2_1_dMonWrStatconBugTx_ast[0],
       &rba_IoExtL9959_2_1_dMonWrStatconBugRx_ast[0],
        5
    }
};
const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_ReadConf_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// ReadConf for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_ReadConf_Ch,
        SpiConf_SpiSequence_L9959_1_1_ReadConf_Seq,
       &rba_IoExtL9959_dReadConfTx_acst[0],
       &rba_IoExtL9959_1_1_dReadConfRx_ast[0],
        1
    },
    {// ReadConf for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_ReadConf_Ch,
        SpiConf_SpiSequence_L9959_2_1_ReadConf_Seq,
       &rba_IoExtL9959_dReadConfTx_acst[0],
       &rba_IoExtL9959_2_1_dReadConfRx_ast[0],
        1
    }
};
const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_ReadDia_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// ReadDia for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_ReadDia_Ch,
        SpiConf_SpiSequence_L9959_1_1_ReadDia_Seq,
       &rba_IoExtL9959_dReadDiaTx_acst[0],
       &rba_IoExtL9959_1_1_dReadDiaRx_ast[0],
        3
    },
    {// ReadDia for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_ReadDia_Ch,
        SpiConf_SpiSequence_L9959_2_1_ReadDia_Seq,
       &rba_IoExtL9959_dReadDiaTx_acst[0],
       &rba_IoExtL9959_2_1_dReadDiaRx_ast[0],
        3
    }
};
const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_ReadId_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// ReadId for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_ReadId_Ch,
        SpiConf_SpiSequence_L9959_1_1_ReadId_Seq,
       &rba_IoExtL9959_dReadIdTx_acst[0],
       &rba_IoExtL9959_1_1_dReadIdRx_ast[0],
        1
    },
    {// ReadId for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_ReadId_Ch,
        SpiConf_SpiSequence_L9959_2_1_ReadId_Seq,
       &rba_IoExtL9959_dReadIdTx_acst[0],
       &rba_IoExtL9959_2_1_dReadIdRx_ast[0],
        1
    }
};
const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_ReadRev_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// ReadRev for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_ReadRev_Ch,
        SpiConf_SpiSequence_L9959_1_1_ReadRev_Seq,
       &rba_IoExtL9959_dReadRevTx_acst[0],
       &rba_IoExtL9959_1_1_dReadRevRx_ast[0],
        1
    },
    {// ReadRev for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_ReadRev_Ch,
        SpiConf_SpiSequence_L9959_2_1_ReadRev_Seq,
       &rba_IoExtL9959_dReadRevTx_acst[0],
       &rba_IoExtL9959_2_1_dReadRevRx_ast[0],
        1
    }
};
const rba_IoExtL9959_RomSpiCha_tst rba_IoExtL9959_ReadSpec_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// ReadSpec for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_ReadSpec_Ch,
        SpiConf_SpiSequence_L9959_1_1_ReadSpec_Seq,
       &rba_IoExtL9959_dReadSpecTx_acst[0],
       &rba_IoExtL9959_1_1_dReadSpecRx_ast[0],
        1
    },
    {// ReadSpec for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_ReadSpec_Ch,
        SpiConf_SpiSequence_L9959_2_1_ReadSpec_Seq,
       &rba_IoExtL9959_dReadSpecTx_acst[0],
       &rba_IoExtL9959_2_1_dReadSpecRx_ast[0],
        1
    }
};
const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_TogConf_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// TogConf for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_TogConf_Ch,
        SpiConf_SpiSequence_L9959_1_1_TogConf_Seq,
       &rba_IoExtL9959_1_1_dTogConfTx_ast[0],
       &rba_IoExtL9959_1_1_dTogConfRx_ast[0],
        2
    },
    {// TogConf for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_TogConf_Ch,
        SpiConf_SpiSequence_L9959_2_1_TogConf_Seq,
       &rba_IoExtL9959_2_1_dTogConfTx_ast[0],
       &rba_IoExtL9959_2_1_dTogConfRx_ast[0],
        2
    }
};
const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_TogConfBug_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// TogConfBug for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_TogConfBug_Ch,
        SpiConf_SpiSequence_L9959_1_1_TogConfBug_Seq,
       &rba_IoExtL9959_1_1_dTogConfBugTx_ast[0],
       &rba_IoExtL9959_1_1_dTogConfBugRx_ast[0],
        8
    },
    {// TogConfBug for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_TogConfBug_Ch,
        SpiConf_SpiSequence_L9959_2_1_TogConfBug_Seq,
       &rba_IoExtL9959_2_1_dTogConfBugTx_ast[0],
       &rba_IoExtL9959_2_1_dTogConfBugRx_ast[0],
        8
    }
};
const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteConf_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// WriteConf for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_WriteConf_Ch,
        SpiConf_SpiSequence_L9959_1_1_WriteConf_Seq,
       &rba_IoExtL9959_1_1_dWriteConfTx_ast[0],
       &rba_IoExtL9959_1_1_dWriteConfRx_ast[0],
        1
    },
    {// WriteConf for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_WriteConf_Ch,
        SpiConf_SpiSequence_L9959_2_1_WriteConf_Seq,
       &rba_IoExtL9959_2_1_dWriteConfTx_ast[0],
       &rba_IoExtL9959_2_1_dWriteConfRx_ast[0],
        1
    }
};
const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteConfBug_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// WriteConfBug for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_WriteConfBug_Ch,
        SpiConf_SpiSequence_L9959_1_1_WriteConfBug_Seq,
       &rba_IoExtL9959_1_1_dWriteConfBugTx_ast[0],
       &rba_IoExtL9959_1_1_dWriteConfBugRx_ast[0],
        4
    },
    {// WriteConfBug for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_WriteConfBug_Ch,
        SpiConf_SpiSequence_L9959_2_1_WriteConfBug_Seq,
       &rba_IoExtL9959_2_1_dWriteConfBugTx_ast[0],
       &rba_IoExtL9959_2_1_dWriteConfBugRx_ast[0],
        4
    }
};
const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteDia_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// WriteDia for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_WriteDia_Ch,
        SpiConf_SpiSequence_L9959_1_1_WriteDia_Seq,
       &rba_IoExtL9959_1_1_dWriteDiaTx_ast[0],
       &rba_IoExtL9959_1_1_dWriteDiaRx_ast[0],
        2
    },
    {// WriteDia for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_WriteDia_Ch,
        SpiConf_SpiSequence_L9959_2_1_WriteDia_Seq,
       &rba_IoExtL9959_2_1_dWriteDiaTx_ast[0],
       &rba_IoExtL9959_2_1_dWriteDiaRx_ast[0],
        2
    }
};
const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteDiaBug_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// WriteDiaBug for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_WriteDiaBug_Ch,
        SpiConf_SpiSequence_L9959_1_1_WriteDiaBug_Seq,
       &rba_IoExtL9959_1_1_dWriteDiaBugTx_ast[0],
       &rba_IoExtL9959_1_1_dWriteDiaBugRx_ast[0],
        8
    },
    {// WriteDiaBug for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_WriteDiaBug_Ch,
        SpiConf_SpiSequence_L9959_2_1_WriteDiaBug_Seq,
       &rba_IoExtL9959_2_1_dWriteDiaBugTx_ast[0],
       &rba_IoExtL9959_2_1_dWriteDiaBugRx_ast[0],
        8
    }
};
const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteSpec_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// WriteSpec for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_WriteSpec_Ch,
        SpiConf_SpiSequence_L9959_1_1_WriteSpec_Seq,
       &rba_IoExtL9959_1_1_dWriteSpecTx_ast[0],
       &rba_IoExtL9959_1_1_dWriteSpecRx_ast[0],
        1
    },
    {// WriteSpec for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_WriteSpec_Ch,
        SpiConf_SpiSequence_L9959_2_1_WriteSpec_Seq,
       &rba_IoExtL9959_2_1_dWriteSpecTx_ast[0],
       &rba_IoExtL9959_2_1_dWriteSpecRx_ast[0],
        1
    }
};
const rba_IoExtL9959_RamSpiCha_tst rba_IoExtL9959_WriteSpecBug_pcst[RBA_IOEXTL9959_MAX_DEVICES] =
{
    {// WriteSpecBug for L9959_1_1
        SpiConf_SpiChannel_L9959_1_1_WriteSpecBug_Ch,
        SpiConf_SpiSequence_L9959_1_1_WriteSpecBug_Seq,
       &rba_IoExtL9959_1_1_dWriteSpecBugTx_ast[0],
       &rba_IoExtL9959_1_1_dWriteSpecBugRx_ast[0],
        4
    },
    {// WriteSpecBug for L9959_2_1
        SpiConf_SpiChannel_L9959_2_1_WriteSpecBug_Ch,
        SpiConf_SpiSequence_L9959_2_1_WriteSpecBug_Seq,
       &rba_IoExtL9959_2_1_dWriteSpecBugTx_ast[0],
       &rba_IoExtL9959_2_1_dWriteSpecBugRx_ast[0],
        4
    }
};

// List of spi channels 
const rba_IoExtL9959_Spi_tst rba_IoExtL9959_Spi_pcst =
{
        &rba_IoExtL9959_MonReadDia_pcst[0],
        &rba_IoExtL9959_MonWrStatcon_pcst[0],
        &rba_IoExtL9959_MonWrStatconBug_pcst[0],
        &rba_IoExtL9959_ReadConf_pcst[0],
        &rba_IoExtL9959_ReadDia_pcst[0],
        &rba_IoExtL9959_ReadId_pcst[0],
        &rba_IoExtL9959_ReadRev_pcst[0],
        &rba_IoExtL9959_ReadSpec_pcst[0],
        &rba_IoExtL9959_TogConf_pcst[0],
        &rba_IoExtL9959_TogConfBug_pcst[0],
        &rba_IoExtL9959_WriteConf_pcst[0],
        &rba_IoExtL9959_WriteConfBug_pcst[0],
        &rba_IoExtL9959_WriteDia_pcst[0],
        &rba_IoExtL9959_WriteDiaBug_pcst[0],
        &rba_IoExtL9959_WriteSpec_pcst[0],
        &rba_IoExtL9959_WriteSpecBug_pcst[0]
};

#define  RBA_IOEXTL9959_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTL9959_MEMMAP_H

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTL9959_START_SEC_CODE_FAST
#include RBA_IOEXTL9959_MEMMAP_H
/* Spi call back function definitions for all devices */
void rba_IoExtL9959_1_1_ReadDia_Seq_SpiCallBack(void)
{
    rba_IoExtL9959_ReadDia_SpiSeqCallBack(rba_IoExtL9959_1_1);
}
void rba_IoExtL9959_2_1_ReadDia_Seq_SpiCallBack(void)
{
    rba_IoExtL9959_ReadDia_SpiSeqCallBack(rba_IoExtL9959_2_1);
}

void rba_IoExtL9959_1_1_MonWrStatconBug_Seq_SpiCallBack(void)
{
    rba_IoExtL9959_MonWrStatconBug_SpiSeqCallBack(rba_IoExtL9959_1_1);
}
void rba_IoExtL9959_2_1_MonWrStatconBug_Seq_SpiCallBack(void)
{
    rba_IoExtL9959_MonWrStatconBug_SpiSeqCallBack(rba_IoExtL9959_2_1);
}

#define  RBA_IOEXTL9959_STOP_SEC_CODE_FAST
#include RBA_IOEXTL9959_MEMMAP_H

