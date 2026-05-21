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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoExtCy327.h"


#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoExtCy327_Prv.h"

#include "rba_MemLay.h"

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------




/*----------------------------------------------------------------------------------*/
/*   SPI related Unified Cmd stuff of Device:0                               */
/*----------------------------------------------------------------------------------*/

/*----Device:0--Sequence:ASWSet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_ASWSet_00_Tx_auo[RBA_IOEXTCY327_ASWSET_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_ASWSET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_ASWSet_00_Rx_auo[RBA_IOEXTCY327_ASWSET_LEN]);  

/*----Device:0--Sequence:DIAGet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType,  rba_IoExtCy327_0_DIAGet_00_Tx_cauo[RBA_IOEXTCY327_DIAGET_LEN]) =     
{                                                                      
    RBA_IOEXTCY327_DIAGET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_DIAGet_00_Rx_auo[RBA_IOEXTCY327_DIAGET_LEN]);  

/*----Device:0--Sequence:INISet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_INISet_00_Tx_auo[RBA_IOEXTCY327_INISET_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_INISET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_INISet_00_Rx_auo[RBA_IOEXTCY327_INISET_LEN]);  

/*----Device:0--Sequence:MRSet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_MRSet_00_Tx_auo[RBA_IOEXTCY327_MRSET_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_MRSET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_MRSet_00_Rx_auo[RBA_IOEXTCY327_MRSET_LEN]);  

/*----Device:0--Sequence:NVRrd[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_NVRrd_00_Tx_auo[RBA_IOEXTCY327_NVRRD_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_NVRRD_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_NVRrd_00_Rx_auo[RBA_IOEXTCY327_NVRRD_LEN]);  

/*----Device:0--Sequence:NVRwr[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_NVRwr_00_Tx_auo[RBA_IOEXTCY327_NVRWR_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_NVRWR_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_NVRwr_00_Rx_auo[RBA_IOEXTCY327_NVRWR_LEN]);  

/*----Device:0--Sequence:PSOFSet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_PSOFSet_00_Tx_auo[RBA_IOEXTCY327_PSOFSET_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_PSOFSET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_PSOFSet_00_Rx_auo[RBA_IOEXTCY327_PSOFSET_LEN]);  

/*----Device:0--Sequence:PWRGet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType,  rba_IoExtCy327_0_PWRGet_00_Tx_cauo[RBA_IOEXTCY327_PWRGET_LEN]) =     
{                                                                      
    RBA_IOEXTCY327_PWRGET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_PWRGet_00_Rx_auo[RBA_IOEXTCY327_PWRGET_LEN]);  

/*----Device:0--Sequence:QERGet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType,  rba_IoExtCy327_0_QERGet_00_Tx_cauo[RBA_IOEXTCY327_QERGET_LEN]) =     
{                                                                      
    RBA_IOEXTCY327_QERGET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_QERGet_00_Rx_auo[RBA_IOEXTCY327_QERGET_LEN]);  

/*----Device:0--Sequence:RdInit[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType,  rba_IoExtCy327_0_RdInit_00_Tx_cauo[RBA_IOEXTCY327_RDINIT_LEN]) =     
{                                                                      
    RBA_IOEXTCY327_RDINIT_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_RdInit_00_Rx_auo[RBA_IOEXTCY327_RDINIT_LEN]);  

/*----Device:0--Sequence:STCGet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType,  rba_IoExtCy327_0_STCGet_00_Tx_cauo[RBA_IOEXTCY327_STCGET_LEN]) =     
{                                                                      
    RBA_IOEXTCY327_STCGET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_STCGet_00_Rx_auo[RBA_IOEXTCY327_STCGET_LEN]);  

/*----Device:0--Sequence:STCSet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_STCSet_00_Tx_auo[RBA_IOEXTCY327_STCSET_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_STCSET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_STCSet_00_Rx_auo[RBA_IOEXTCY327_STCSET_LEN]);  

/*----Device:0--Sequence:SWRst[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_SWRst_00_Tx_auo[RBA_IOEXTCY327_SWRST_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_SWRST_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_SWRst_00_Rx_auo[RBA_IOEXTCY327_SWRST_LEN]);  

/*----Device:0--Sequence:StcConSet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_StcConSet_00_Tx_auo[RBA_IOEXTCY327_STCCONSET_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_STCCONSET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_StcConSet_00_Rx_auo[RBA_IOEXTCY327_STCCONSET_LEN]);  

/*----Device:0--Sequence:TI0Set[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_TI0Set_00_Tx_auo[RBA_IOEXTCY327_TI0SET_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_TI0SET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_TI0Set_00_Rx_auo[RBA_IOEXTCY327_TI0SET_LEN]);  

/*----Device:0--Sequence:TIMSet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_TIMSet_00_Tx_auo[RBA_IOEXTCY327_TIMSET_LEN]) =      
{                                                                      
    RBA_IOEXTCY327_TIMSET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_TIMSet_00_Rx_auo[RBA_IOEXTCY327_TIMSET_LEN]);  

/*----Device:0--Sequence:WDAGet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST(const Spi_DataType,  rba_IoExtCy327_0_WDAGet_00_Tx_cauo[RBA_IOEXTCY327_WDAGET_LEN]) =     
{                                                                      
    RBA_IOEXTCY327_WDAGET_SEQ,
};                                                               
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_WDAGet_00_Rx_auo[RBA_IOEXTCY327_WDAGET_LEN]);  

#define RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_ASWSet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_ASWSet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_ASWSET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_ASWSet_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_ASWSet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RomCh_t  rba_IoExtCy327_0_DIAGet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_DIAGet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_DIAGET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_DIAGet_00_Tx_cauo[0],           /* TX-ROM data pointer */ 
   &rba_IoExtCy327_0_DIAGet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_INISet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_INISet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_INISET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_INISet_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_INISet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_MRSet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_MRSet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_MRSET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_MRSet_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_MRSet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_NVRrd_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_NVRrd_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_NVRRD_LEN,              /* data length  */       
   &rba_IoExtCy327_0_NVRrd_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_NVRrd_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_NVRwr_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_NVRwr_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_NVRWR_LEN,              /* data length  */       
   &rba_IoExtCy327_0_NVRwr_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_NVRwr_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_PSOFSet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_PSOFSet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_PSOFSET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_PSOFSet_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_PSOFSet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RomCh_t  rba_IoExtCy327_0_PWRGet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_PWRGet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_PWRGET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_PWRGet_00_Tx_cauo[0],           /* TX-ROM data pointer */ 
   &rba_IoExtCy327_0_PWRGet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RomCh_t  rba_IoExtCy327_0_QERGet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_QERGet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_QERGET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_QERGet_00_Tx_cauo[0],           /* TX-ROM data pointer */ 
   &rba_IoExtCy327_0_QERGet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RomCh_t  rba_IoExtCy327_0_RdInit_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_RdInit_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_RDINIT_LEN,              /* data length  */       
   &rba_IoExtCy327_0_RdInit_00_Tx_cauo[0],           /* TX-ROM data pointer */ 
   &rba_IoExtCy327_0_RdInit_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RomCh_t  rba_IoExtCy327_0_STCGet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_STCGet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_STCGET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_STCGet_00_Tx_cauo[0],           /* TX-ROM data pointer */ 
   &rba_IoExtCy327_0_STCGet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_STCSet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_STCSet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_STCSET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_STCSet_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_STCSet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_SWRst_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_SWRst_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_SWRST_LEN,              /* data length  */       
   &rba_IoExtCy327_0_SWRst_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_SWRst_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_StcConSet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_StcConSet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_STCCONSET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_StcConSet_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_StcConSet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_TI0Set_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_TI0Set_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_TI0SET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_TI0Set_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_TI0Set_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_TIMSet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_TIMSet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_TIMSET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_TIMSet_00_Tx_auo[0],            /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_TIMSet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RomCh_t  rba_IoExtCy327_0_WDAGet_00_cs =                  
{                                                                 
   SpiConf_SpiChannel_rba_IoExtCy327_0_WDAGet_Seq_00_Cha,        /* Channel ID   */      
   RBA_IOEXTCY327_WDAGET_LEN,              /* data length  */       
   &rba_IoExtCy327_0_WDAGet_00_Tx_cauo[0],           /* TX-ROM data pointer */ 
   &rba_IoExtCy327_0_WDAGet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                

#define RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
/******************************************************************************
 * rba_IoExtCy327_0_Spi_Ini                               
 *                                                                             
 * Initialise the Spi TX/RX buffer pointer                                     
 *                                                                             
 *****************************************************************************/
void rba_IoExtCy327_0_Spi_Ini(void)                       
{                                                                              
    Std_ReturnType                        xStatus_uo = E_OK;                           
    /* -------------------------------------------------------------------- */ 
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_ASWSet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_ASWSet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_ASWSet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_ASWSet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_DIAGet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_DIAGet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_DIAGet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_DIAGet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_INISet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_INISet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_INISet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_INISet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_MRSet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_MRSet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_MRSet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_MRSet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_NVRrd_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_NVRrd_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_NVRrd_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_NVRrd_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_NVRwr_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_NVRwr_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_NVRwr_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_NVRwr_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_PSOFSet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_PSOFSet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_PSOFSet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_PSOFSet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_PWRGet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_PWRGet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_PWRGet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_PWRGet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_QERGet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_QERGet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_QERGet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_QERGet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_RdInit_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_RdInit_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_RdInit_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_RdInit_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_STCGet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_STCGet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_STCGet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_STCGet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_STCSet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_STCSet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_STCSet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_STCSet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_SWRst_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_SWRst_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_SWRst_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_SWRst_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_StcConSet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_StcConSet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_StcConSet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_StcConSet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_TI0Set_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_TI0Set_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_TI0Set_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_TI0Set_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_TIMSet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_TIMSet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_TIMSet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_TIMSet_00_cs.NumData_u16 );        
    }                                                                
    if (xStatus_uo == E_OK)                                           
    {                                                                
      xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_WDAGet_00_cs.Id_cu8,            
                  rba_IoExtCy327_0_WDAGet_00_cs.Tx_puo,            
                  rba_IoExtCy327_0_WDAGet_00_cs.Rx_puo,            
                  rba_IoExtCy327_0_WDAGet_00_cs.NumData_u16 );        
    }                                                                
} 

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#define RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
                                                                                           
/*--------------------------------------------------------------------*/                   
const rba_IoExtCy327_Device_ct  rba_IoExtCy327_DataSetCmd_Device_cast[RBA_IOEXTCY327_NUM_CHIPS]= 
{                                                                                          
    { /*DEV0 */                                                                      
       {                                                                                    
           &rba_IoExtCy327_0_ASWSet_00_cs,         /* ptr to first ASWSet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_ASWSet_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_DIAGet_00_cs,         /* ptr to first DIAGet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_DIAGet_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_INISet_00_cs,         /* ptr to first INISet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_INISet_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_NVRrd_00_cs,           /* ptr to first NVRrd channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_NVRrd_Seq          /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_NVRwr_00_cs,           /* ptr to first NVRwr channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_NVRwr_Seq          /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_PWRGet_00_cs,         /* ptr to first PWRGet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_PWRGet_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_QERGet_00_cs,         /* ptr to first QERGet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_QERGet_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_RdInit_00_cs,         /* ptr to first RdInit channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_RdInit_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_STCGet_00_cs,         /* ptr to first STCGet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_STCGet_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_STCSet_00_cs,         /* ptr to first STCSet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_STCSet_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_StcConSet_00_cs,      /*ptr to first StcConSet channel */
           SpiConf_SpiSequence_rba_IoExtCy327_0_StcConSet_Seq    /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_SWRst_00_cs,           /* ptr to first SWRst channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_SWRst_Seq          /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_TI0Set_00_cs,         /* ptr to first TI0Set channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_TI0Set_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_TIMSet_00_cs,         /* ptr to first TIMSet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_TIMSet_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_WDAGet_00_cs,         /* ptr to first WDAGet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_WDAGet_Seq         /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_MRSet_00_cs,           /* ptr to first MRSet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_MRSet_Seq          /* sequence id */ 
       },                                                                                   
       {                                                                                    
           &rba_IoExtCy327_0_PSOFSet_00_cs,         /* ptr to first MRSet channel */ 
           SpiConf_SpiSequence_rba_IoExtCy327_0_PSOFSet_Seq        /* sequence id */ 
       },                                                                                   
       &rba_IoExtCy327_0_Spi_Ini                /* ptr to setup spi stuff         */ 
    },                                                                                      
}; 
#define RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H




/*------------------------------------------------------------------------------*/
/*  SPI related stuff of CfgIdx:0                                   */
/*------------------------------------------------------------------------------*/

/*--CfgIdx:0--Device:0--Sequence:PWRSet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_0_PWRSet_00_Tx_auo[RBA_IOEXTCY327_PWRSET_0_LEN]) =      
{                                                                      
RBA_IOEXTCY327_PWRSET_0_SEQ                                    
};                                                                      
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_0_PWRSet_00_Rx_auo[RBA_IOEXTCY327_PWRSET_0_LEN]);  

/*--CfgIdx:0--Device:0--Sequence:PWRSetInitReg[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_0_PWRSetInitReg_00_Tx_auo[RBA_IOEXTCY327_PWRSETINITREG_0_LEN]) =      
{                                                                      
RBA_IOEXTCY327_PWRSETINITREG_0_SEQ                                    
};                                                                      
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_0_PWRSetInitReg_00_Rx_auo[RBA_IOEXTCY327_PWRSETINITREG_0_LEN]);  

/*--CfgIdx:0--Device:0--Sequence:STCRegSet[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_0_STCRegSet_00_Tx_auo[RBA_IOEXTCY327_STCREGSET_0_LEN]) =      
{                                                                      
RBA_IOEXTCY327_STCREGSET_0_SEQ                                    
};                                                                      
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_0_STCRegSet_00_Rx_auo[RBA_IOEXTCY327_STCREGSET_0_LEN]);  

/*--CfgIdx:0--Device:0--Sequence:TI1Set[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_0_TI1Set_00_Tx_auo[RBA_IOEXTCY327_TI1SET_0_LEN]) =      
{                                                                      
RBA_IOEXTCY327_TI1SET_0_SEQ                                    
};                                                                      
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_0_TI1Set_00_Rx_auo[RBA_IOEXTCY327_TI1SET_0_LEN]);  

/*--CfgIdx:0--Device:0--Sequence:TI2Set[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER(Spi_DataType,        rba_IoExtCy327_0_0_TI2Set_00_Tx_auo[RBA_IOEXTCY327_TI2SET_0_LEN]) =      
{                                                                      
RBA_IOEXTCY327_TI2SET_0_SEQ                                    
};                                                                      
RBA_MEMLAY_USE_RAM_DMA_BUFFER(Spi_DataType,        rba_IoExtCy327_0_0_TI2Set_00_Rx_auo[RBA_IOEXTCY327_TI2SET_0_LEN]);  

#define RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_0_PWRSet_00_cs =                      
{                                                                     
   SpiConf_SpiChannel_rba_IoExtCy327_0_PWRSet_Seq_00_Cha,            /* Channel ID   */      
   RBA_IOEXTCY327_PWRSET_0_LEN,           /* data length  */
   &rba_IoExtCy327_0_0_PWRSet_00_Tx_auo[0],                /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_0_PWRSet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_0_PWRSetInitReg_00_cs =                      
{                                                                     
   SpiConf_SpiChannel_rba_IoExtCy327_0_PWRSetInitReg_Seq_00_Cha,            /* Channel ID   */      
   RBA_IOEXTCY327_PWRSETINITREG_0_LEN,           /* data length  */
   &rba_IoExtCy327_0_0_PWRSetInitReg_00_Tx_auo[0],                /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_0_PWRSetInitReg_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_0_STCRegSet_00_cs =                      
{                                                                     
   SpiConf_SpiChannel_rba_IoExtCy327_0_STCRegSet_Seq_00_Cha,            /* Channel ID   */      
   RBA_IOEXTCY327_STCREGSET_0_LEN,           /* data length  */
   &rba_IoExtCy327_0_0_STCRegSet_00_Tx_auo[0],                /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_0_STCRegSet_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_0_TI1Set_00_cs =                      
{                                                                     
   SpiConf_SpiChannel_rba_IoExtCy327_0_TI1Set_Seq_00_Cha,            /* Channel ID   */      
   RBA_IOEXTCY327_TI1SET_0_LEN,           /* data length  */
   &rba_IoExtCy327_0_0_TI1Set_00_Tx_auo[0],                /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_0_TI1Set_00_Rx_auo[0],             /* RX data pointer */    
};                                                                
const rba_IoExtCy327_RamCh_t  rba_IoExtCy327_0_0_TI2Set_00_cs =                      
{                                                                     
   SpiConf_SpiChannel_rba_IoExtCy327_0_TI2Set_Seq_00_Cha,            /* Channel ID   */      
   RBA_IOEXTCY327_TI2SET_0_LEN,           /* data length  */
   &rba_IoExtCy327_0_0_TI2Set_00_Tx_auo[0],                /* TX-RAM data pointer */ 
   &rba_IoExtCy327_0_0_TI2Set_00_Rx_auo[0],             /* RX data pointer */    
};                                                                

#define RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

/*******************************************************************************  
 * rba_IoExtCy327_0_0_PbSpi_Ini                                
 *                                                                                
 * Initialise the Spi TX/RX buffer pointer                                        
 *                                                                                
 ******************************************************************************/  
void rba_IoExtCy327_0_0_PbSpi_Ini(void)                        
{                                                                                 
    Std_ReturnType                        xStatus_uo = E_OK;                              
    /* ---------------------------------------------------------------------- */  
 if (xStatus_uo == E_OK)                                                    
 {                                                                         
   xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_0_PWRSet_00_cs.Id_cu8,                     
               rba_IoExtCy327_0_0_PWRSet_00_cs.Tx_puo,        
               rba_IoExtCy327_0_0_PWRSet_00_cs.Rx_puo,     
               rba_IoExtCy327_0_0_PWRSet_00_cs.NumData_u16 ); 
 }                                                                         
 if (xStatus_uo == E_OK)                                                    
 {                                                                         
   xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_0_PWRSetInitReg_00_cs.Id_cu8,                     
               rba_IoExtCy327_0_0_PWRSetInitReg_00_cs.Tx_puo,        
               rba_IoExtCy327_0_0_PWRSetInitReg_00_cs.Rx_puo,     
               rba_IoExtCy327_0_0_PWRSetInitReg_00_cs.NumData_u16 ); 
 }                                                                         
 if (xStatus_uo == E_OK)                                                    
 {                                                                         
   xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_0_STCRegSet_00_cs.Id_cu8,                     
               rba_IoExtCy327_0_0_STCRegSet_00_cs.Tx_puo,        
               rba_IoExtCy327_0_0_STCRegSet_00_cs.Rx_puo,     
               rba_IoExtCy327_0_0_STCRegSet_00_cs.NumData_u16 ); 
 }                                                                         
 if (xStatus_uo == E_OK)                                                    
 {                                                                         
   xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_0_TI1Set_00_cs.Id_cu8,                     
               rba_IoExtCy327_0_0_TI1Set_00_cs.Tx_puo,        
               rba_IoExtCy327_0_0_TI1Set_00_cs.Rx_puo,     
               rba_IoExtCy327_0_0_TI1Set_00_cs.NumData_u16 ); 
 }                                                                         
 if (xStatus_uo == E_OK)                                                    
 {                                                                         
   xStatus_uo = Spi_SetupEB(rba_IoExtCy327_0_0_TI2Set_00_cs.Id_cu8,                     
               rba_IoExtCy327_0_0_TI2Set_00_cs.Tx_puo,        
               rba_IoExtCy327_0_0_TI2Set_00_cs.Rx_puo,     
               rba_IoExtCy327_0_0_TI2Set_00_cs.NumData_u16 ); 
 }                                                                         
} 

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#define RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H
                                                                                       
/*--------------------------------------------------------------------*/               
const rba_IoExtCy327_PbDevice_ct  rba_IoExtCy327_DataSetCmd_4Cyl_PbDevice_ct[RBA_IOEXTCY327_NUM_CHIPS]=                                               
{                                                                                      
   { /*DEV0 */                                                                          
     {                                                                                         
       &rba_IoExtCy327_0_0_PWRSet_00_cs, /* ptr to first PWRSet channel */  
       SpiConf_SpiSequence_rba_IoExtCy327_0_PWRSet_Seq         /* sequence id */   
     },                                                                                        
     {                                                                                         
       &rba_IoExtCy327_0_0_PWRSetInitReg_00_cs, /* ptr to first PWRSetInitReg channel */  
       SpiConf_SpiSequence_rba_IoExtCy327_0_PWRSetInitReg_Seq  /* sequence id */   
     },                                                                                        
     {                                                                                         
       &rba_IoExtCy327_0_0_STCRegSet_00_cs, /* ptr to first STCRegSet channel */  
       SpiConf_SpiSequence_rba_IoExtCy327_0_STCRegSet_Seq  /* sequence id */   
     },                                                                                        
     {                                                                                         
       &rba_IoExtCy327_0_0_TI1Set_00_cs, /* ptr to first TI1Set channel */  
       SpiConf_SpiSequence_rba_IoExtCy327_0_TI1Set_Seq          /* sequence id */  
     },                                                                                        
     {                                                                                         
        &rba_IoExtCy327_0_0_TI2Set_00_cs, /* ptr to first TI2Set channel */ 
        SpiConf_SpiSequence_rba_IoExtCy327_0_TI2Set_Seq      /* sequence id     */ 
     },                                                                                        
       &rba_IoExtCy327_0_0_PbSpi_Ini     /* ptr to setup spi stuff       */ 
   }                                                                                           
}; 
#define RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

const rba_IoExtCy327_ConfigType rba_IoExtCy327_ConfigSet_4Cyl =0;

#define  RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

#define RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

const rba_IoExtCy327_DeviceConfig_tst rba_IoExtCy327_4Cyl_DeviceConfig_cast[1] =
{
  {
    FALSE, /* MRLY OLSCG detection disenabled */ 
    FALSE, /* Non Permanently supplied system */ 
        0, /* Num of Test pulses for EVT */ 
        0, /*period for recover time of EVT */
        0, /*period for the activation of EVT*/ 
    FALSE, /* Powerfailure bit reset disabled */ 
     TRUE, /* Condition: stop-counter is enabled in postbuild dataset*/ 
     TRUE, /*Sensor supply 1 enabled*/ 
     TRUE, /*Sensor supply 2 enabled*/ 
     TRUE, /*Sensor supply 3 enabled*/ 
    FALSE, /*Port pin inversion  disabled*/ 
      255, /*McuDio signal ID for contronlling port pin*/ 
   FALSE,  /* FALSE if value from chip must be initialised  */ 
     TRUE  /* Can Wakup configuration is allowed */ 
   }
};
const rba_IoExtCy327_SignalConfig_tst rba_IoExtCy327_4Cyl_SignalConfig_cast[RBA_IOEXTCY327_MAXNO_MRLY_VLTSPLY_EVT_SIGNALS] = 
{
    {0},               /*Signal ID for rba_IoSigPwr_SignalMrly*/ 
    {1},              /*Signal ID for rba_IoExtCy327_SignalVltSply_GS1*/ 
    {2},              /*Signal ID for rba_IoExtCy327_SignalVltSply_GS2*/ 
     {3}             /*Signal ID for rba_IoExtCy327_SignalVltSply_GS3*/ 
 }; 

const rba_IoExtCy327_VarChipInfo_t rba_IoExtCy327_4Cyl_VarChipInfo_ct[1] = 
{                                                                                               
   {                                                                                              
    0,                                                                                            
    0,                     /* MR diagnosis status                                      */         
    0,                     /* last debounce time of DSM call for SPI errors            */         
    0,                     /* last debounce time of DSM call for SS  errors            */         
    0,                     /* last debounce time of DSM call for SPI errors (RBA_IOEXTCY327_2)*/  
    0,                     /* last debounce time of DSM call for SS  errors (RBA_IOEXTCY327_2) */ 
    0,                     /* process-call counter for cyclic sending diagnosis        */         
    0,                     /* process-call counter for cyclic sending power_get seq.   */         
    RBA_IOEXTCY327_REQ_POWERSET,    /* flag for sending PWRSet soon as possible                 */
    RBA_IOEXTCY327_REQ_POWERSETINITREG, /*flag to indicate transmission of PWRSetInitReg,STCCONREG seq*/
    0                                                                
   }                                                                       
};
                                                                        

const rba_IoExtCy327_PbConfig_tst rba_IoExtCy327_PbConfigSet_4Cyl = 
    {
        &rba_IoExtCy327_4Cyl_DeviceConfig_cast[0],                       // Pointer to device array
        &rba_IoExtCy327_DataSetCmd_4Cyl_PbDevice_ct[0],           // Pointer to Postbuild Spi array
        &rba_IoExtCy327_4Cyl_VarChipInfo_ct[0],                   // Pointer to Postbuild Spi array
        &rba_IoExtCy327_DataSetCmd_Device_cast[0],                // Pointer to Postbuild Spi array
        &rba_IoExtCy327_4Cyl_SignalConfig_cast[0],                       // Pointer to Signal array
         NULL_PTR                                          //No Dio signal configured, STM signals not configured

    };

#define RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

#endif /** #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)**/



