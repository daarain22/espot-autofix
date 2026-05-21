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
***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTCY327_PBCFG_H
#define RBA_IOEXTCY327_PBCFG_H
#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

// --> no duplicate config-sets


#define rba_IoExtCy327_Config                                                  rba_IoExtCy327_ConfigSet_4Cyl





/*----------------------------------------------------------------------------------*/
/*  SPI related Unified Cmd stuff of Device:0                                */
/*----------------------------------------------------------------------------------*/

/*----Device:0--Sequence:ASWSet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_ASWSet_00_Len     RBA_IOEXTCY327_ASWSET_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_ASWSet_00_Tx_auo[RBA_IOEXTCY327_ASWSET_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_ASWSet_00_Rx_auo[RBA_IOEXTCY327_ASWSET_LEN]);  

/*----Device:0--Sequence:DIAGet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_DIAGet_00_Len     RBA_IOEXTCY327_DIAGET_LEN             
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtCy327_0_DIAGet_00_Tx_cauo[RBA_IOEXTCY327_DIAGET_LEN]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_DIAGet_00_Rx_auo[RBA_IOEXTCY327_DIAGET_LEN]);  

/*----Device:0--Sequence:INISet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_INISet_00_Len     RBA_IOEXTCY327_INISET_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_INISet_00_Tx_auo[RBA_IOEXTCY327_INISET_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_INISet_00_Rx_auo[RBA_IOEXTCY327_INISET_LEN]);  

/*----Device:0--Sequence:MRSet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_MRSet_00_Len     RBA_IOEXTCY327_MRSET_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_MRSet_00_Tx_auo[RBA_IOEXTCY327_MRSET_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_MRSet_00_Rx_auo[RBA_IOEXTCY327_MRSET_LEN]);  

/*----Device:0--Sequence:NVRrd[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_NVRrd_00_Len     RBA_IOEXTCY327_NVRRD_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_NVRrd_00_Tx_auo[RBA_IOEXTCY327_NVRRD_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_NVRrd_00_Rx_auo[RBA_IOEXTCY327_NVRRD_LEN]);  

/*----Device:0--Sequence:NVRwr[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_NVRwr_00_Len     RBA_IOEXTCY327_NVRWR_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_NVRwr_00_Tx_auo[RBA_IOEXTCY327_NVRWR_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_NVRwr_00_Rx_auo[RBA_IOEXTCY327_NVRWR_LEN]);  

/*----Device:0--Sequence:PSOFSet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_PSOFSet_00_Len     RBA_IOEXTCY327_PSOFSET_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_PSOFSet_00_Tx_auo[RBA_IOEXTCY327_PSOFSET_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_PSOFSet_00_Rx_auo[RBA_IOEXTCY327_PSOFSET_LEN]);  

/*----Device:0--Sequence:PWRGet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_PWRGet_00_Len     RBA_IOEXTCY327_PWRGET_LEN             
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtCy327_0_PWRGet_00_Tx_cauo[RBA_IOEXTCY327_PWRGET_LEN]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_PWRGet_00_Rx_auo[RBA_IOEXTCY327_PWRGET_LEN]);  

/*----Device:0--Sequence:QERGet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_QERGet_00_Len     RBA_IOEXTCY327_QERGET_LEN             
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtCy327_0_QERGet_00_Tx_cauo[RBA_IOEXTCY327_QERGET_LEN]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_QERGet_00_Rx_auo[RBA_IOEXTCY327_QERGET_LEN]);  

/*----Device:0--Sequence:RdInit[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_RdInit_00_Len     RBA_IOEXTCY327_RDINIT_LEN             
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtCy327_0_RdInit_00_Tx_cauo[RBA_IOEXTCY327_RDINIT_LEN]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_RdInit_00_Rx_auo[RBA_IOEXTCY327_RDINIT_LEN]);  

/*----Device:0--Sequence:STCGet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_STCGet_00_Len     RBA_IOEXTCY327_STCGET_LEN             
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtCy327_0_STCGet_00_Tx_cauo[RBA_IOEXTCY327_STCGET_LEN]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_STCGet_00_Rx_auo[RBA_IOEXTCY327_STCGET_LEN]);  

/*----Device:0--Sequence:STCSet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_STCSet_00_Len     RBA_IOEXTCY327_STCSET_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_STCSet_00_Tx_auo[RBA_IOEXTCY327_STCSET_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_STCSet_00_Rx_auo[RBA_IOEXTCY327_STCSET_LEN]);  

/*----Device:0--Sequence:SWRst[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_SWRst_00_Len     RBA_IOEXTCY327_SWRST_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_SWRst_00_Tx_auo[RBA_IOEXTCY327_SWRST_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_SWRst_00_Rx_auo[RBA_IOEXTCY327_SWRST_LEN]);  

/*----Device:0--Sequence:StcConSet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_StcConSet_00_Len     RBA_IOEXTCY327_STCCONSET_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_StcConSet_00_Tx_auo[RBA_IOEXTCY327_STCCONSET_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_StcConSet_00_Rx_auo[RBA_IOEXTCY327_STCCONSET_LEN]);  

/*----Device:0--Sequence:TI0Set[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_TI0Set_00_Len     RBA_IOEXTCY327_TI0SET_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_TI0Set_00_Tx_auo[RBA_IOEXTCY327_TI0SET_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_TI0Set_00_Rx_auo[RBA_IOEXTCY327_TI0SET_LEN]);  

/*----Device:0--Sequence:TIMSet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_TIMSet_00_Len     RBA_IOEXTCY327_TIMSET_LEN             
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_TIMSet_00_Tx_auo[RBA_IOEXTCY327_TIMSET_LEN] ); 
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_TIMSet_00_Rx_auo[RBA_IOEXTCY327_TIMSET_LEN]);  

/*----Device:0--Sequence:WDAGet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_WDAGet_00_Len     RBA_IOEXTCY327_WDAGET_LEN             
RBA_MEMLAY_USE_RAM_DMA_CONST(extern const Spi_DataType, rba_IoExtCy327_0_WDAGet_00_Tx_cauo[RBA_IOEXTCY327_WDAGET_LEN]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern       Spi_DataType, rba_IoExtCy327_0_WDAGet_00_Rx_auo[RBA_IOEXTCY327_WDAGET_LEN]);  

#define RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_ASWSet_00_cs;             
extern const rba_IoExtCy327_RomCh_t rba_IoExtCy327_0_DIAGet_00_cs;             
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_INISet_00_cs;             
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_MRSet_00_cs;             
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_NVRrd_00_cs;             
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_NVRwr_00_cs;             
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_PSOFSet_00_cs;             
extern const rba_IoExtCy327_RomCh_t rba_IoExtCy327_0_PWRGet_00_cs;             
extern const rba_IoExtCy327_RomCh_t rba_IoExtCy327_0_QERGet_00_cs;             
extern const rba_IoExtCy327_RomCh_t rba_IoExtCy327_0_RdInit_00_cs;             
extern const rba_IoExtCy327_RomCh_t rba_IoExtCy327_0_STCGet_00_cs;             
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_STCSet_00_cs;             
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_SWRst_00_cs;             
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_StcConSet_00_cs;             
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_TI0Set_00_cs;             
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_TIMSet_00_cs;             
extern const rba_IoExtCy327_RomCh_t rba_IoExtCy327_0_WDAGet_00_cs;             

#define RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
extern void rba_IoExtCy327_0_Spi_Ini(void);               

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#define RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
extern const rba_IoExtCy327_Device_ct  rba_IoExtCy327_DataSetCmd_Device_cast[RBA_IOEXTCY327_NUM_CHIPS];
#define RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H




/*-------------------------------------------------------------------------------*/
/*  SPI related stuff of CfgIdx:0                                    */
/*-------------------------------------------------------------------------------*/

/*--CfgIdx:0--Device:0--Sequence:PWRSet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_0_PWRSet_00_Len     RBA_IOEXTCY327_PWRSET_0_LEN       
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtCy327_0_0_PWRSet_00_Tx_auo[RBA_IOEXTCY327_PWRSET_0_LEN]);       
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtCy327_0_0_PWRSet_00_Rx_auo[RBA_IOEXTCY327_PWRSET_0_LEN]);  

/*--CfgIdx:0--Device:0--Sequence:PWRSetInitReg[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_0_PWRSetInitReg_00_Len     RBA_IOEXTCY327_PWRSETINITREG_0_LEN       
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtCy327_0_0_PWRSetInitReg_00_Tx_auo[RBA_IOEXTCY327_PWRSETINITREG_0_LEN]);       
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtCy327_0_0_PWRSetInitReg_00_Rx_auo[RBA_IOEXTCY327_PWRSETINITREG_0_LEN]);  

/*--CfgIdx:0--Device:0--Sequence:STCRegSet[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_0_STCRegSet_00_Len     RBA_IOEXTCY327_STCREGSET_0_LEN       
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtCy327_0_0_STCRegSet_00_Tx_auo[RBA_IOEXTCY327_STCREGSET_0_LEN]);       
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtCy327_0_0_STCRegSet_00_Rx_auo[RBA_IOEXTCY327_STCREGSET_0_LEN]);  

/*--CfgIdx:0--Device:0--Sequence:TI1Set[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_0_TI1Set_00_Len     RBA_IOEXTCY327_TI1SET_0_LEN       
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtCy327_0_0_TI1Set_00_Tx_auo[RBA_IOEXTCY327_TI1SET_0_LEN]);       
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtCy327_0_0_TI1Set_00_Rx_auo[RBA_IOEXTCY327_TI1SET_0_LEN]);  

/*--CfgIdx:0--Device:0--Sequence:TI2Set[1/1]---------------------------------------------*/
#define rba_IoExtCy327_0_0_TI2Set_00_Len     RBA_IOEXTCY327_TI2SET_0_LEN       
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(extern Spi_DataType, rba_IoExtCy327_0_0_TI2Set_00_Tx_auo[RBA_IOEXTCY327_TI2SET_0_LEN]);       
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern Spi_DataType, rba_IoExtCy327_0_0_TI2Set_00_Rx_auo[RBA_IOEXTCY327_TI2SET_0_LEN]);  

#define RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_0_PWRSet_00_cs;                 
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_0_PWRSetInitReg_00_cs;                 
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_0_STCRegSet_00_cs;                 
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_0_TI1Set_00_cs;                 
extern const rba_IoExtCy327_RamCh_t rba_IoExtCy327_0_0_TI2Set_00_cs;                 

#define RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

extern void rba_IoExtCy327_0_0_PbSpi_Ini(void);                

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#define RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
extern const rba_IoExtCy327_PbDevice_ct  rba_IoExtCy327_DataSetCmd_4Cyl_PbDevice_ct[RBA_IOEXTCY327_NUM_CHIPS];
#define RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

extern const rba_IoExtCy327_ConfigType rba_IoExtCy327_ConfigSet_4Cyl;

#define  RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

#define RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

extern const rba_IoExtCy327_VarChipInfo_t    rba_IoExtCy327_4Cyl_VarChipInfo_ct[1]; 
extern const rba_IoExtCy327_DeviceConfig_tst rba_IoExtCy327_4Cyl_DeviceConfig_cast[1]; 
extern const rba_IoExtCy327_SignalConfig_tst rba_IoExtCy327_4Cyl_SignalConfig_cast[RBA_IOEXTCY327_MAXNO_MRLY_VLTSPLY_EVT_SIGNALS]; 
extern const rba_IoExtCy327_PbConfig_tst rba_IoExtCy327_PbConfigSet_4Cyl; 

#define RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
#endif /**End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)**/

#endif



