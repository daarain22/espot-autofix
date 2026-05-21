/*<RBHead>                                                                                           
 *************************************************************************************************** 
 * COPYRIGHT RESERVED, Robert Bosch GmbH. All rights reserved.                                       
 * The reproduction, distribution and utilization of this document as well as the communication of   
 * its contents to others without explicit authorization is prohibited.                              
 * Offenders will be held liable for the payment of damages.                                         
 *                                                                                                   
 * All rights reserved in the event of the grant of a patent, utility model or design.               
 *                                                                                                   
 *************************************************************************************************** 
 </RBHead>*/                                                                                         
                                                                                                     
/*                                                                                                   
 *************************************************************************************************** 
 * Includes                                                                                          
 *************************************************************************************************** 
 */                                                                                                  
                                                                                                     
#include "rba_IoExtFscSrv.h"                                                                       
#include "rba_IoExtFscSrv_Prv.h"                                                                   
                                                                                                     
                                                                                                     
/*                                                                                                   
 *************************************************************************************************** 
 * Variables                                                                                         
 *************************************************************************************************** 
 */                                                                                                  
                                                                                                     
/*-------------------------------------------------------------------------*/ 
/* GLOBAL STUFF                                                            */ 
/*-------------------------------------------------------------------------*/ 
/*---------------------------------------------------------------------------*/
/* post build index                                                          */
/*---------------------------------------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                            
#include "rba_IoExtFscSrv_MemMap.h"                                          
const rba_IoExtFscSrv_ConfigType rba_IoExtFscSrv_ConfigSet_4Cyl = RBA_IOEXTFSCSRV_CFGID_rba_IoExtFscSrv_ConfigSet_4Cyl; 
/* duplicate configsets */
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED        
#include "rba_IoExtFscSrv_MemMap.h"                   

/*---------------------------------------------------------------------------*/
/* post build data                                                           */
/*---------------------------------------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                            
#include "rba_IoExtFscSrv_MemMap.h"                                          
const rba_IoExtFscSrv_PbC_tst  rba_IoExtFscSrv_Pb_cast[RBA_IOEXTFSCSRV_NUM_PB]=
{                                                                              
    { /* [P0] rba_IoExtFscSrv_ConfigSet_4Cyl */                  
       &rba_IoExtFscSrv_P0_Device_cast[0], /* ptr to device FLASH data  */ 
       &rba_IoExtFscSrv_Device_ast[0],     /* ptr to device RAM   data  */ 
       &rba_IoExtFscSrv_P0_Method_cast[0], /* ptr to method FLASH data  */ 
       &rba_IoExtFscSrv_Method_ast[0],     /* ptr to method RAM   data  */ 
       &rba_IoExtFscSrv_P0_Diag_cast[0],   /* ptr to diag   FLASH data  */ 
       &rba_IoExtFscSrv_P0_RegMon_cast[0], /* ptr to RegMon FLASH data  */ 
        RBA_IOEXTFSCSRV_P0_NUM_DEV,        /* number of devices         */ 
        RBA_IOEXTFSCSRV_P0_NUM_METHOD,     /* number of methods         */ 
        RBA_IOEXTFSCSRV_P0_NUM_DIAG,       /* number of diag inst       */ 
        RBA_IOEXTFSCSRV_P0_NUM_REGMON      /* number of RegMon          */ 
    }                                                                                  
};                                                        
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED        
#include "rba_IoExtFscSrv_MemMap.h"                     
/*------------------------------------------------------------------------------------------------*/ 
/* DIAG stuff                                                                                     */ 
/*------------------------------------------------------------------------------------------------*/ 
                                                                                                     
#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED                             
#include "rba_IoExtFscSrv_MemMap.h"                                                 
rba_IoExtFscSrv_Diag_tst  rba_IoExtFscSrv_Diag_ast[RBA_IOEXTFSCSRV_ALL_NUM_DIAG];     
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED                              
#include "rba_IoExtFscSrv_MemMap.h"                                               

#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED        
#include "rba_IoExtFscSrv_MemMap.h"                      
const rba_IoExtFscSrv_DiagC_tst  rba_IoExtFscSrv_P0_Diag_cast[RBA_IOEXTFSCSRV_P0_NUM_DIAG]= 
{                                                                                                                  
    { 0x0001u }, /* [0] C_0_ERR  */  
    { 0x0001u }, /* [1] DCDC0_CERR  */  
    { 0x0001u }, /* [2] INJS_0_CERR  */  
    { 0x0001u }  /* [3] QCV0_DIAG  */  
};                                                                                                               
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED    
#include "rba_IoExtFscSrv_MemMap.h"               

                                                                               
                                                                                                     






                                                                           
                                                                                                     

                                                                                 
                                                                                                     

                                                                            
                                                                                                     
                                                                                                                          
/*---------------------------------------------------------------------------------*/                                     
/* Register Monitoring                                                             */                                     
/*    ConfigSet         = [0] rba_IoExtFscSrv_ConfigSet_4Cyl */                                     
/*    Number of devices = 1          */                                     
/*---------------------------------------------------------------------------------*/                                     
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                       
#include "rba_IoExtFscSrv_MemMap.h"                                                                                     
const rba_IoExtFscSrv_RegMonC_tst  rba_IoExtFscSrv_P0_RegMon_cast[RBA_IOEXTFSCSRV_P0_NUM_REGMON]= 
{                                                                                                                         
    { 0 , 0x00, 0x001A , 0x005A },   /*[  0] [0x100] flash_enable_ch1                    */ 
    { 0 , 0x07, 0x02A2 , 0xFFFF },   /*[  1] [0x107] code_width_ch1                      */ 
    { 0 , 0x08, 0xAD45 , 0xFFFF },   /*[  2] [0x108] checksum_h_ch1                      */ 
    { 0 , 0x09, 0xCCCE , 0xFFFF },   /*[  3] [0x109] checksum_l_ch1                      */ 
    { 0 , 0x0A, 0x0035 , 0xFFFF },   /*[  4] [0x10A] seq0_entry_point_ch1                */ 
    { 0 , 0x0B, 0x0035 , 0xFFFF },   /*[  5] [0x10B] seq1_entry_point_ch1                */ 
    { 0 , 0x0C, 0x069A , 0xFFFF },   /*[  6] [0x10C] diag_routine_addr_ch1               */ 
    { 0 , 0x0D, 0x0000 , 0xFFFF },   /*[  7] [0x10D] driver_disable_routine_addr_ch1     */ 
    { 0 , 0x0E, 0xA041 , 0xFFFF },   /*[  8] [0x10E] sw_interrupt_routine_addr_ch1       */ 
    { 0 , 0x11, 0x0F0F , 0xFFFF },   /*[  9] [0x111] counter34_prescaler_ch1             */ 
    { 0 , 0x12, 0x0003 , 0xFFFF },   /*[ 10] [0x112] control_register_split_ch1          */ 
    { 0 , 0x20, 0x001A , 0x005A },   /*[ 11] [0x120] flash_enable_ch2                    */ 
    { 0 , 0x27, 0x01B1 , 0xFFFF },   /*[ 12] [0x127] code_width_ch2                      */ 
    { 0 , 0x28, 0x1BE6 , 0xFFFF },   /*[ 13] [0x128] checksum_h_ch2                      */ 
    { 0 , 0x29, 0x38D0 , 0xFFFF },   /*[ 14] [0x129] checksum_l_ch2                      */ 
    { 0 , 0x2A, 0x0011 , 0xFFFF },   /*[ 15] [0x12A] seq0_entry_point_ch2                */ 
    { 0 , 0x2B, 0x0145 , 0xFFFF },   /*[ 16] [0x12B] seq1_entry_point_ch2                */ 
    { 0 , 0x2C, 0x0006 , 0xFFFF },   /*[ 17] [0x12C] diag_routine_addr_ch2               */ 
    { 0 , 0x2D, 0x0043 , 0xFFFF },   /*[ 18] [0x12D] driver_disable_routine_addr_ch2     */ 
    { 0 , 0x2E, 0x0084 , 0xFFFF },   /*[ 19] [0x12E] sw_interrupt_routine_addr_ch2       */ 
    { 0 , 0x31, 0x0F00 , 0xFFFF },   /*[ 20] [0x131] counter34_prescaler_ch2             */ 
    { 0 , 0x32, 0x0003 , 0xFFFF },   /*[ 21] [0x132] control_register_split_ch2          */ 
    { 0 , 0x40, 0x212C , 0xFFFF },   /*[ 22] [0x140] ls1_diag_config1                    */ 
    { 0 , 0x41, 0x0008 , 0xFFFF },   /*[ 23] [0x141] ls1_diag_config2                    */ 
    { 0 , 0x42, 0x001E , 0xFFFF },   /*[ 24] [0x142] ls1_output_config                   */ 
    { 0 , 0x43, 0x212C , 0xFFFF },   /*[ 25] [0x143] ls2_diag_config1                    */ 
    { 0 , 0x44, 0x0008 , 0xFFFF },   /*[ 26] [0x144] ls2_diag_config2                    */ 
    { 0 , 0x45, 0x001E , 0xFFFF },   /*[ 27] [0x145] ls2_output_config                   */ 
    { 0 , 0x46, 0x212C , 0xFFFF },   /*[ 28] [0x146] ls3_diag_config1                    */ 
    { 0 , 0x47, 0x0008 , 0xFFFF },   /*[ 29] [0x147] ls3_diag_config2                    */ 
    { 0 , 0x48, 0x001E , 0xFFFF },   /*[ 30] [0x148] ls3_output_config                   */ 
    { 0 , 0x49, 0x212C , 0xFFFF },   /*[ 31] [0x149] ls4_diag_config1                    */ 
    { 0 , 0x4A, 0x0008 , 0xFFFF },   /*[ 32] [0x14A] ls4_diag_config2                    */ 
    { 0 , 0x4B, 0x001E , 0xFFFF },   /*[ 33] [0x14B] ls4_output_config                   */ 
    { 0 , 0x4C, 0x212C , 0xFFFF },   /*[ 34] [0x14C] ls5_diag_config1                    */ 
    { 0 , 0x4D, 0x0008 , 0xFFFF },   /*[ 35] [0x14D] ls5_diag_config2                    */ 
    { 0 , 0x4E, 0x001E , 0xFFFF },   /*[ 36] [0x14E] ls5_output_config                   */ 
    { 0 , 0x4F, 0x0000 , 0xFFFF },   /*[ 37] [0x14F] ls6_diag_config1                    */ 
    { 0 , 0x50, 0x0000 , 0xFFFF },   /*[ 38] [0x150] ls6_diag_config2                    */ 
    { 0 , 0x51, 0x001E , 0xFFFF },   /*[ 39] [0x151] ls6_output_config                   */ 
    { 0 , 0x52, 0x001E , 0x001F },   /*[ 40] [0x152] ls7_output_config                   */ 
    { 0 , 0x53, 0x2120 , 0xFFFF },   /*[ 41] [0x153] hs1_diag_config1                    */ 
    { 0 , 0x54, 0x0008 , 0xFFFF },   /*[ 42] [0x154] hs1_diag_config2                    */ 
    { 0 , 0x55, 0x001E , 0xFFFF },   /*[ 43] [0x155] hs1_output_config                   */ 
    { 0 , 0x56, 0x212A , 0xFFFF },   /*[ 44] [0x156] hs2_diag_config1                    */ 
    { 0 , 0x57, 0x0000 , 0xFFFF },   /*[ 45] [0x157] hs2_diag_config2                    */ 
    { 0 , 0x58, 0x001E , 0xFFFF },   /*[ 46] [0x158] hs2_output_config                   */ 
    { 0 , 0x59, 0x2120 , 0xFFFF },   /*[ 47] [0x159] hs3_diag_config1                    */ 
    { 0 , 0x5A, 0x0008 , 0xFFFF },   /*[ 48] [0x15A] hs3_diag_config2                    */ 
    { 0 , 0x5B, 0x001E , 0xFFFF },   /*[ 49] [0x15B] hs3_output_config                   */ 
    { 0 , 0x5C, 0x212A , 0xFFFF },   /*[ 50] [0x15C] hs4_diag_config1                    */ 
    { 0 , 0x5D, 0x0000 , 0xFFFF },   /*[ 51] [0x15D] hs4_diag_config2                    */ 
    { 0 , 0x5E, 0x001E , 0xFFFF },   /*[ 52] [0x15E] hs4_output_config                   */ 
    { 0 , 0x5F, 0x2120 , 0xFFFF },   /*[ 53] [0x15F] hs5_diag_config1                    */ 
    { 0 , 0x60, 0x0008 , 0xFFFF },   /*[ 54] [0x160] hs5_diag_config2                    */ 
    { 0 , 0x61, 0x001E , 0xFFFF },   /*[ 55] [0x161] hs5_output_config                   */ 
    { 0 , 0x6A, 0x0000 , 0xFFFF },   /*[ 56] [0x16A] fw_ext_req                          */ 
    { 0 , 0x6B, 0x0001 , 0xFFFF },   /*[ 57] [0x16B] diagnosis_option                    */ 
    { 0 , 0x80, 0x0C0F , 0xFFFF },   /*[ 58] [0x180] fbk_sens_seq0_ch1                   */ 
    { 0 , 0x81, 0x60F0 , 0xFFFF },   /*[ 59] [0x181] fbk_sens_seq1_ch1                   */ 
    { 0 , 0x82, 0x1300 , 0xFFFF },   /*[ 60] [0x182] fbk_sens_seq0_ch2                   */ 
    { 0 , 0x83, 0x0000 , 0xFFFF },   /*[ 61] [0x183] fbk_sens_seq1_ch2                   */ 
    { 0 , 0x84, 0x0063 , 0xFFFF },   /*[ 62] [0x184] out_acc_seq0_ch1                    */ 
    { 0 , 0x85, 0x030C , 0xFFFF },   /*[ 63] [0x185] out_acc_seq1_ch1                    */ 
    { 0 , 0x86, 0x0090 , 0xFFFF },   /*[ 64] [0x186] out_acc_seq0_ch2                    */ 
    { 0 , 0x87, 0x0800 , 0xFFFF },   /*[ 65] [0x187] out_acc_seq1_ch2                    */ 
    { 0 , 0x88, 0x0359 , 0xFFFF },   /*[ 66] [0x188] cur_block_access_part1              */ 
    { 0 , 0x89, 0x0304 , 0xFFFF },   /*[ 67] [0x189] cur_block_access_part2              */ 
    { 0 , 0x8E, 0x03BB , 0xFFFF },   /*[ 68] [0x18E] hs_slewrate                         */ 
    { 0 , 0x8F, 0x4FFF , 0xFFFF },   /*[ 69] [0x18F] ls_slewrate                         */ 
    { 0 , 0x98, 0x0965 , 0xFFFF },   /*[ 70] [0x198] current_filter12                    */ 
    { 0 , 0x99, 0x0965 , 0xFFFF },   /*[ 71] [0x199] current_filter34l                   */ 
    { 0 , 0x9A, 0x0965 , 0xFFFF },   /*[ 72] [0x19A] current_filter4h4neg                */ 
    { 0 , 0x9C, 0x0008 , 0xFFFF },   /*[ 73] [0x19C] boost_dac_access                    */ 
    { 0 , 0x9D, 0x112B , 0xFFFF },   /*[ 74] [0x19D] boost_filter                        */ 
    { 0 , 0xA6, 0x0303 , 0xFFFF },   /*[ 75] [0x1A6] hs12_ls_act                         */ 
    { 0 , 0xA7, 0x1818 , 0xFFFF },   /*[ 76] [0x1A7] hs34_ls_act                         */ 
    { 0 , 0xA8, 0x0004 , 0xFFFF },   /*[ 77] [0x1A8] hs5_ls_act                          */ 
    { 0 , 0xA9, 0x000A , 0xFFFF },   /*[ 78] [0x1A9] dac_settling_time                   */ 
    { 0 , 0xC0, 0x0003 , 0xFFFF },   /*[ 79] [0x1C0] Clock_Prescaler                     */ 
    { 0 , 0xC1, 0x1FFF , 0xFFFF },   /*[ 80] [0x1C1] Flags_Direction                     */ 
    { 0 , 0xC2, 0x00F8 , 0xFFFF },   /*[ 81] [0x1C2] Flags_Polarity                      */ 
    { 0 , 0xC3, 0x1007 , 0xFFFF },   /*[ 82] [0x1C3] Flags_source                        */ 
    { 0 , 0xC4, 0x0047 , 0xFFFF },   /*[ 83] [0x1C4] Offset_compensation_prescaler       */ 
    { 0 , 0xC5, 0x2601 , 0xFFFF },   /*[ 84] [0x1C5] Driver_Config                       */ 
    { 0 , 0xC6, 0x0003 , 0xFFFF },   /*[ 85] [0x1C6] PLL_config                          */ 
    { 0 , 0xC7, 0x0084 , 0x00FC },   /*[ 86] [0x1C7] Backup_Clock_Status                 */ 
    { 0 , 0xC8, 0x0061 , 0xFFFF },   /*[ 87] [0x1C8] SPI_config                          */ 
    { 0 , 0xCE, 0x01EF , 0xFFFF }    /*[ 88] [0x1CE] Reset_behaviour                     */ 
};                                                       
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED       
#include "rba_IoExtFscSrv_MemMap.h"                    
                                                                             
                                                                                                     
/*-------------------------------------------------------------------------------------*/
/* additional include files placed here ( not needed before )                          */
/*-------------------------------------------------------------------------------------*/
/* 8 times needed */
#include "rba_IoExtFscDcdc.h"
/* 19 times needed */
#include "rba_IoExtFscInjS.h"
/* 11 times needed */
#include "rba_IoExtFscQcv.h"

/*-----------------------------------------------------------------------------------------*/
/*  SPI Ram buffer                                                                         */
/*-----------------------------------------------------------------------------------------*/
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Clk_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Co1_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Co2_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Dve_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Dve_00_Rx_auo[rba_IoExtFscSrv_D0_Dve_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Exe_00_Rx_auo[rba_IoExtFscSrv_D0_Exe_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Exe_01_Rx_auo[rba_IoExtFscSrv_D0_Exe_01_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Exe_02_Rx_auo[rba_IoExtFscSrv_D0_Exe_02_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_03 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Exe_03_Rx_auo[rba_IoExtFscSrv_D0_Exe_03_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_04 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Exe_04_Rx_auo[rba_IoExtFscSrv_D0_Exe_04_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_05 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Exe_05_Rx_auo[rba_IoExtFscSrv_D0_Exe_05_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Isr_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Isr_00_Rx_auo[rba_IoExtFscSrv_D0_Isr_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Isr_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Isr_01_Rx_auo[rba_IoExtFscSrv_D0_Isr_01_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Isr_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Isr_02_Rx_auo[rba_IoExtFscSrv_D0_Isr_02_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Isr_03 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Isr_03_Rx_auo[rba_IoExtFscSrv_D0_Isr_03_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_RegMon_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_RegMon_00_Rx_auo[rba_IoExtFscSrv_D0_RegMon_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_RegMon_00_Tx_auo[rba_IoExtFscSrv_D0_RegMon_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Reg_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Reg_00_Rx_auo[rba_IoExtFscSrv_D0_Reg_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Reg_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Reg_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Reg_03 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Reg_04 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St1_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_St1_00_Tx_auo[rba_IoExtFscSrv_D0_St1_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St1_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_St1_01_Rx_auo[rba_IoExtFscSrv_D0_St1_01_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_St1_01_Tx_auo[rba_IoExtFscSrv_D0_St1_01_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St1_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_St1_02_Tx_auo[rba_IoExtFscSrv_D0_St1_02_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St2_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_St2_00_Tx_auo[rba_IoExtFscSrv_D0_St2_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St2_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_St2_01_Rx_auo[rba_IoExtFscSrv_D0_St2_01_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_St2_01_Tx_auo[rba_IoExtFscSrv_D0_St2_01_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St2_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_St2_02_Tx_auo[rba_IoExtFscSrv_D0_St2_02_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Sta_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Sta_00_Rx_auo[rba_IoExtFscSrv_D0_Sta_00_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Sta_00_Tx_auo[rba_IoExtFscSrv_D0_Sta_00_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Sta_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Sta_01_Rx_auo[rba_IoExtFscSrv_D0_Sta_01_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Sta_01_Tx_auo[rba_IoExtFscSrv_D0_Sta_01_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Sta_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Sta_02_Rx_auo[rba_IoExtFscSrv_D0_Sta_02_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Sta_02_Tx_auo[rba_IoExtFscSrv_D0_Sta_02_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Sta_03 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Sta_03_Rx_auo[rba_IoExtFscSrv_D0_Sta_03_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Sta_03_Tx_auo[rba_IoExtFscSrv_D0_Sta_03_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Sta_04 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Sta_04_Rx_auo[rba_IoExtFscSrv_D0_Sta_04_MaxLen] );        
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Sta_04_Tx_auo[rba_IoExtFscSrv_D0_Sta_04_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
RBA_MEMLAY_USE_RAM_DMA_BUFFER( Spi_DataType,        rba_IoExtFscSrv_D0_Ver_01_Rx_auo[rba_IoExtFscSrv_D0_Ver_01_MaxLen] );        
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_03 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_04 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_05 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */

/* -------------------------------------------------------------------------------------- */ 
/* Method stuff                                                                           */ 
/* ---------------------------------------------------------------------------------------*/ 
#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED                              
#include "rba_IoExtFscSrv_MemMap.h"                                                  
rba_IoExtFscSrv_Method_tst  rba_IoExtFscSrv_Method_ast[RBA_IOEXTFSCSRV_ALL_NUM_METHOD];
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED                               
#include "rba_IoExtFscSrv_MemMap.h"                                                

#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                          
#include "rba_IoExtFscSrv_MemMap.h"                                                                                        
const rba_IoExtFscSrv_MethodC_tst  rba_IoExtFscSrv_P0_Method_cast[RBA_IOEXTFSCSRV_P0_NUM_METHOD]=       
{                                                                                                                            
    {  /* [0] DCDC_D0_READ_DIAG */                                      
         &rba_IoExtFscDcdc_Unit_ast[0].xDiag_st.regVal_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_DIAG_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [1] DCDC_D0_READ_GET */                                      
         &rba_IoExtFscDcdc_MethodGetBuf_ast[0].regVal_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_GET_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_READ_GET         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [2] DCDC_D0_WRITE_INIT_ACT */                                      
         &rba_IoExtFscDcdc_MethodInitBuf_ast[0][RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX].regVal_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_ACT_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [3] DCDC_D0_WRITE_INIT_CHRGCURR */                                      
         &rba_IoExtFscDcdc_MethodInitBuf_ast[0][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURR_IDX].regVal_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [4] DCDC_D0_WRITE_INIT_PWMCHRGTMACT */                                      
         &rba_IoExtFscDcdc_MethodInitBuf_ast[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX].regVal_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [5] DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT */                                      
         &rba_IoExtFscDcdc_MethodInitBuf_ast[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX].regVal_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [6] DCDC_D0_WRITE_INIT_SETPNTVOLT */                                      
         &rba_IoExtFscDcdc_MethodInitBuf_ast[0][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX].regVal_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [7] DCDC_D0_WRITE_SET */                                      
         &rba_IoExtFscDcdc_MethodSetBuf_ast[0].regVal_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_SET_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [8] FSCINJS_DEV0CH1SEQ0_GETBANKPARA */                                      
         &rba_IoExtFscInjS_xComBufGetBankPara_au16[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [9] FSCINJS_DEV0CH1SEQ0_GETDIAGDATA */                                      
         &rba_IoExtFscInjS_xComBufGetDiagData_st,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [10] FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0 */                                      
         &rba_IoExtFscInjS_xComBufGetGlobDSet_ast[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [11] FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0 */                                      
         &rba_IoExtFscInjS_xComBufGetGlobPara_au16[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [12] FSCINJS_DEV0CH1SEQ0_GETSTATUSREG */                                      
         &rba_IoExtFscInjS_xComBufGetStatusReg_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [13] FSCINJS_DEV0CH1SEQ0_GETTICOUNTER */                                      
         &rba_IoExtFscInjS_xComBufGetTiCounter_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [14] FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0 */                                      
         &rba_IoExtFscInjS_xComBufDRamInit_au16[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [15] FSCINJS_DEV0CH1SEQ0_SETBANKPARA */                                      
         &rba_IoExtFscInjS_xComBufSetBankPara_au16[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [16] FSCINJS_DEV0CH1SEQ0_SETCTRLREG */                                      
         &rba_IoExtFscInjS_xComBufSetCtrlReg_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [17] FSCINJS_DEV0CH1SEQ0_SETDIAGDATA */                                      
         &rba_IoExtFscInjS_xComBufSetDiagData_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [18] FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0 */                                      
         &rba_IoExtFscInjS_xComBufSetGlobDSet_st,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [19] FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0 */                                      
         &rba_IoExtFscInjS_xComBufSetGlobPara_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [20] FSCINJS_DEV0CH1SEQ1_GETBANKPARA */                                      
         &rba_IoExtFscInjS_xComBufGetBankPara_au16[1],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [21] FSCINJS_DEV0CH1SEQ1_GETDIAGDATA */                                      
         &rba_IoExtFscInjS_xComBufGetDiagData_st,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [22] FSCINJS_DEV0CH1SEQ1_GETSTATUSREG */                                      
         &rba_IoExtFscInjS_xComBufGetStatusReg_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [23] FSCINJS_DEV0CH1SEQ1_GETTICOUNTER */                                      
         &rba_IoExtFscInjS_xComBufGetTiCounter_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [24] FSCINJS_DEV0CH1SEQ1_SETBANKPARA */                                      
         &rba_IoExtFscInjS_xComBufSetBankPara_au16[1],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [25] FSCINJS_DEV0CH1SEQ1_SETCTRLREG */                                      
         &rba_IoExtFscInjS_xComBufSetCtrlReg_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [26] FSCINJS_DEV0CH1SEQ1_SETDIAGDATA */                                      
         &rba_IoExtFscInjS_xComBufSetDiagData_u16,   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [27] QCV0_SPIINITHEX */                                      
         &rba_IoExtFscQcv_SpiInitHex_aun[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIINITHEX_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIINITHEX         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [28] QCV0_SPIRDDIAG */                                      
         &rba_IoExtFscQcv_SpiRdDiag_ast[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDIAG_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [29] QCV0_SPIRDDSETN */                                      
         &rba_IoExtFscQcv_SpiRdDSetN_ast[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETN_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [30] QCV0_SPIRDDSETR */                                      
         &rba_IoExtFscQcv_SpiRdDSetR_aun[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETR_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [31] QCV0_SPIRDPARA */                                      
         &rba_IoExtFscQcv_SpiRdPara_ast[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIRDPARA_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDPARA         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [32] QCV0_SPIRDRAM */                                      
         &rba_IoExtFscQcv_SpiInitHex_aun[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIRDRAM_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDRAM         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [33] QCV0_SPIRDSTATUSREG */                                      
         &rba_IoExtFscQcv_SpiRdStatusReg_ast[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIRDSTATUSREG_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [34] QCV0_SPIWRDIAG */                                      
         &rba_IoExtFscQcv_SpiWrDiag_ast[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDIAG_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [35] QCV0_SPIWRDSETN */                                      
         &rba_IoExtFscQcv_SpiWrDSetN_ast[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETN_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [36] QCV0_SPIWRDSETR */                                      
         &rba_IoExtFscQcv_SpiWrDSetR_aun[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETR_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR         /* sequence id  */               
         }                                                                             
    },                                                                                 
    {  /* [37] QCV0_SPIWRPARA */                                      
         &rba_IoExtFscQcv_SpiWrPara_ast[0],   /* ptr to user buffer */ 
         {                                                                             
             &rba_IoExtFscSrv_P0_D0_QCV0_SPIWRPARA_00_cs,  /* ptr to SPI sequence */        
             SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIWRPARA         /* sequence id  */               
         }                                                                             
    }                                                                                  
};                                                                              
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                              
#include "rba_IoExtFscSrv_MemMap.h"                                         

#define  RBA_IOEXTFSCSRV_START_SEC_CODE              
#include "rba_IoExtFscSrv_MemMap.h"                
/********************************************************************************* 
* rba_IoExtFscSrv_P0_D0_SetupSpiEb                            
*                                                                                  
*            Initialise the Spi TX/RX buffer pointer                               
*            This interface is called during rba_IoExtFscSrv_ProcIni               
*                                                                                  
* return      Std_ReturnType                                                       
* retval      E_OK     = no error                                                  
* retval      E_NOT_OK = error during execution                                    
*********************************************************************************/ 
Std_ReturnType rba_IoExtFscSrv_P0_D0_SetupSpiEb(void)         
{                                                                                  
    uint32          i;                                                             
    Std_ReturnType  staExec_en = E_OK;                                           

    /*---------------------------------------------------------------------* 
     * ..Clk_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Clk_00,          
                                  &rba_IoExtFscSrv_P0_D0_Clk_00_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Clk_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Co1_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Co1_00,          
                                  &rba_IoExtFscSrv_P0_D0_Co1_00_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Co1_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Co2_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Co2_00,          
                                  &rba_IoExtFscSrv_P0_D0_Co2_00_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Co2_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..DCDC_D0_READ_DIAG_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00,          
                                  &rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_DIAG_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..DCDC_D0_READ_GET_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00,          
                                  &rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_GET_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..DCDC_D0_WRITE_INIT_ACT_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00,          
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_ACT_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..DCDC_D0_WRITE_INIT_CHRGCURR_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00,          
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00,          
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00,          
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..DCDC_D0_WRITE_INIT_SETPNTVOLT_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00,          
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..DCDC_D0_WRITE_SET_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00,          
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_SET_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Dve_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Dve_00,          
                                  &rba_IoExtFscSrv_P0_D0_Dve_00_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Dve_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Dve_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Exe_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_00,          
                                  &rba_IoExtFscSrv_P0_D0_Exe_00_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Exe_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Exe_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Exe_01                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_01,          
                                  &rba_IoExtFscSrv_P0_D0_Exe_01_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Exe_01_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Exe_01_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Exe_02                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_02,          
                                  &rba_IoExtFscSrv_P0_D0_Exe_02_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Exe_02_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Exe_02_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Exe_03                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_03,          
                                  &rba_IoExtFscSrv_P0_D0_Exe_03_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Exe_03_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Exe_03_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Exe_04                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_04,          
                                  &rba_IoExtFscSrv_P0_D0_Exe_04_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Exe_04_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Exe_04_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Exe_05                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_05,          
                                  &rba_IoExtFscSrv_P0_D0_Exe_05_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Exe_05_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Exe_05_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0004u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0006u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x001Fu);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0010u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0006u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0004u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00,          
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Isr_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_00,          
                                  &rba_IoExtFscSrv_P0_D0_Isr_00_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Isr_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Isr_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Isr_01                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_01,          
                                  &rba_IoExtFscSrv_P0_D0_Isr_01_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Isr_01_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Isr_01_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Isr_02                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_02,          
                                  &rba_IoExtFscSrv_P0_D0_Isr_02_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Isr_02_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Isr_02_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Isr_03                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_03,          
                                  &rba_IoExtFscSrv_P0_D0_Isr_03_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Isr_03_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Isr_03_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIINITHEX_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x000Fu);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIINITHEX_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIRDDIAG_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0004u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDIAG_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIRDDSETN_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0002u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETN_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIRDDSETR_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0004u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETR_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIRDPARA_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDPARA_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIRDRAM_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x000Fu);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDRAM_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIRDSTATUSREG_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_RD_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDSTATUSREG_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIWRDIAG_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0004u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDIAG_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIWRDSETN_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0002u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETN_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIWRDSETR_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0004u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETR_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..QCV0_SPIWRPARA_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise only first TX RAM entry because the other one are always written during runtime */
        rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_Tx_auo[0] = (RBA_IOEXTFSCSRV_WR_DRAM | 0x0001u);              
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00,          
                                  &rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_QCV0_SPIWRPARA_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Reg_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_00,          
                                  &rba_IoExtFscSrv_P0_D0_Reg_00_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Reg_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Reg_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Reg_01                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_01,          
                                  &rba_IoExtFscSrv_P0_D0_Reg_01_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Reg_01_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Reg_02                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_02,          
                                  &rba_IoExtFscSrv_P0_D0_Reg_02_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Reg_02_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Reg_03                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_03,          
                                  &rba_IoExtFscSrv_P0_D0_Reg_03_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Reg_03_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Reg_04                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_04,          
                                  &rba_IoExtFscSrv_P0_D0_Reg_04_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Reg_04_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..RegMon_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_RegMon_00_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_RegMon_00_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_RegMon_00_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_RegMon_00,          
                                  &rba_IoExtFscSrv_D0_RegMon_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_RegMon_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_RegMon_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..St1_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_St1_00_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_St1_00_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_St1_00_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St1_00,          
                                  &rba_IoExtFscSrv_D0_St1_00_Tx_auo[0],              
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_St1_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..St1_01                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_St1_01_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_St1_01_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_St1_01_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St1_01,          
                                  &rba_IoExtFscSrv_D0_St1_01_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_St1_01_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_St1_01_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..St1_02                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_St1_02_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_St1_02_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_St1_02_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St1_02,          
                                  &rba_IoExtFscSrv_D0_St1_02_Tx_auo[0],              
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_St1_02_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..St2_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_St2_00_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_St2_00_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_St2_00_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St2_00,          
                                  &rba_IoExtFscSrv_D0_St2_00_Tx_auo[0],              
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_St2_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..St2_01                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_St2_01_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_St2_01_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_St2_01_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St2_01,          
                                  &rba_IoExtFscSrv_D0_St2_01_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_St2_01_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_St2_01_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..St2_02                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_St2_02_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_St2_02_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_St2_02_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St2_02,          
                                  &rba_IoExtFscSrv_D0_St2_02_Tx_auo[0],              
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_St2_02_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Sta_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_Sta_00_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_Sta_00_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_Sta_00_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_00,          
                                  &rba_IoExtFscSrv_D0_Sta_00_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_Sta_00_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Sta_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Sta_01                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_Sta_01_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_Sta_01_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_Sta_01_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_01,          
                                  &rba_IoExtFscSrv_D0_Sta_01_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_Sta_01_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Sta_01_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Sta_02                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_Sta_02_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_Sta_02_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_Sta_02_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_02,          
                                  &rba_IoExtFscSrv_D0_Sta_02_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_Sta_02_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Sta_02_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Sta_03                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_Sta_03_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_Sta_03_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_Sta_03_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_03,          
                                  &rba_IoExtFscSrv_D0_Sta_03_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_Sta_03_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Sta_03_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Sta_04                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* initialise complete TX RAM from flash */                      
        for ( i = 0 ; i < rba_IoExtFscSrv_P0_D0_Sta_04_Len ; i++ )                    
        {                                                                
            rba_IoExtFscSrv_D0_Sta_04_Tx_auo[i] = rba_IoExtFscSrv_P0_D0_Sta_04_Tx_cauo[i];        
        }                                                                
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_04,          
                                  &rba_IoExtFscSrv_D0_Sta_04_Tx_auo[0],              
                                  &rba_IoExtFscSrv_D0_Sta_04_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Sta_04_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Ver_00                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_00,          
                                  &rba_IoExtFscSrv_P0_D0_Ver_00_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Ver_00_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Ver_01                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_01,          
                                  &rba_IoExtFscSrv_P0_D0_Ver_01_Tx_cauo[0],           
                                  &rba_IoExtFscSrv_D0_Ver_01_Rx_auo[0],              
                                  rba_IoExtFscSrv_P0_D0_Ver_01_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Ver_02                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_02,          
                                  &rba_IoExtFscSrv_P0_D0_Ver_02_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Ver_02_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Ver_03                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_03,          
                                  &rba_IoExtFscSrv_P0_D0_Ver_03_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Ver_03_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Ver_04                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_04,          
                                  &rba_IoExtFscSrv_P0_D0_Ver_04_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Ver_04_Len                        
                                );                                           
    }                                                                      

    /*---------------------------------------------------------------------* 
     * ..Ver_05                             
     *---------------------------------------------------------------------*/
    if (staExec_en == E_OK)                                                  
    {                                                                        
        /* TX ROM used directly */                                       
        /* setup SPI buffer */                                               
        staExec_en = Spi_SetupEB( SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_05,          
                                  &rba_IoExtFscSrv_P0_D0_Ver_05_Tx_cauo[0],           
                                  NULL_PTR,                              
                                  rba_IoExtFscSrv_P0_D0_Ver_05_Len                        
                                );                                           
    }                                                                      

    return(staExec_en);                    
}                                          
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE             
#include "rba_IoExtFscSrv_MemMap.h"            

/*-----------------------------------------------------------------------------------------*/
/*  SPI related stuff of Cfg: [0]rba_IoExtFscSrv_ConfigSet_4Cyl      */
/*-----------------------------------------------------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Clk[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Clk_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Clk_00_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_SELECTION,RBA_IOEXTFSCSRV_T0_SELECTION_COMM,RBA_IOEXTFSCSRV_T0_WR_CLOCK_BACKUP,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_BACKUP_CLOCK_STATUS 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Co1[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Co1_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Co1_00_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_SELECTION,RBA_IOEXTFSCSRV_T0_SELECTION_CRAM_CH1,RBA_IOEXTFSCSRV_WR_CRAM,0x7B50,
    0xF07C,0xFB7F,0x8D0B,0xE138,0x3585,0xF47F,0x714B,0xCC40,0xE07C,0x013F,0x461B,0x2EC9,0x50F6,0x56C8,
    0x490A,0xEB68,0x8928,0x3D1A,0xCE5E,0x0CB8,0xD2C5,0xEA3B,0x8293,0xFA8F,0xDE9F,0xCA5F,0x8A9C,0xADCE,
    0x4F8B,0xCDC9,0xD6D3,0x41BB,0x63AF,0xBA6F,0x31D7,0xB77A,0xE0CD,0xF4DC,0xA5F2,0x59AB,0x85C0,0x64FA,
    0xE8BE,0xFD38,0x0CC2,0xA2EC,0x0E26,0xDE67,0xEA90,0x0541,0xAC26,0x9B44,0xB2EA,0xB37C,0xB358,0xD038,
    0x77F5,0xBF24,0x242F,0x4DE4,0xCE57,0x0FDE,0xE36E,0xE830,0x528B,0xB1FD,0x46D8,0xF609,0x426E,0xB5BB,
    0x97B1,0xDFB6,0x185A,0xC03A,0x244F,0x6A26,0x8355,0xF104,0x6FA0,0xC290,0x9D1A,0x69E9,0x55DF,0x573B,
    0x8D5B,0x3A5C,0xEDD0,0x1B17,0xC6C1,0x8AC2,0xA32F,0x6F15,0xFF8D,0x0BAC,0x675C,0xAC26,0x7BFD,0xC454,
    0x11CA,0x8B42,0x9F51,0x7AC9,0x3772,0xA47A,0x6392,0xDC92,0x0A42,0x6CAE,0x432F,0x7BC5,0xC711,0xE1C3,
    0x52FB,0x5E8B,0xDDF7,0xEA67,0xF31C,0x97AB,0x8B25,0x5599,0xCFD3,0x774E,0x95D2,0x38F2,0x3B08,0x4790,
    0x6001,0xA52F,0xACEF,0xA194,0x6919,0xB1A1,0x91E4,0x90D9,0x9CAE,0xF789,0xC679,0x0F91,0x9C5C,0x3A74,
    0xC0A9,0x3A98,0x23EB,0x52A3,0x2E2A,0x0D3A,0xC460,0x6FBD,0xFD59,0xF0A1,0xA2FB,0x4596,0xB593,0xE69A,
    0x62DF,0x411D,0xD94E,0x0ADE,0x53A1,0xF6EF,0x1EE7,0x40E1,0x41AB,0xA691,0x8E21,0x1239,0xBF0E,0x7B24,
    0xFE00,0xE596,0x87CF,0x8EBE,0xB501,0x4A57,0x825D,0xE411,0x66AC,0xDBA2,0x4F75,0x284A,0x9D72,0xC037,
    0xC57B,0xACC5,0xD167,0x8CC6,0xF0CA,0xD97E,0xAAEB,0x582D,0x8A0A,0x34D9,0x1473,0x0D6E,0xC9DB,0xEE69,
    0x5423,0x5E5F,0xD213,0x3A18,0xBDEC,0x2675,0x9E75,0x51B4,0xD044,0x6A2F,0x3101,0x3E4D,0x0D0B,0x1F4C,
    0x500A,0xDE37,0x270A,0xBA15,0x7344,0x35D9,0xC260,0xCE9C,0x5D96,0x7A46,0xF29C,0x08B3,0x4385,0x5401,
    0xA9FF,0xB8CD,0xD6B8,0x25C8,0x3FAD,0xC55E,0x17E2,0x7FB6,0x8290,0xE231,0x1216,0xF157,0xCB0E,0xA0FC,
    0x849E,0x4991,0x4911,0xD281,0xC67F,0x649E,0x7075,0xD972,0xD4EF,0xFB4F,0x5FBB,0xA45D,0xF4CF,0xE871,
    0x9021,0x6F23,0x0235,0xAF8E,0xECDC,0x07F5,0x8AAA,0xBB5C,0xD3C8,0x5879,0xF153,0x3664,0x128D,0x5D9D,
    0x4863,0x9016,0x9E2D,0x38DC,0x1ED5,0x6C9C,0x9109,0x3987,0x45C3,0xC80C,0x6F24,0x97F8,0xBAFE,0xE22D,
    0x356B,0x2258,0xB511,0x9071,0xD3FF,0xD280,0x5CBD,0xF126,0x0C7D,0xE8DF,0x1CB5,0x7F5D,0xE4D5,0x7F73,
    0xF622,0xF879,0xFEFF,0xD100,0x201F,0x7378,0xA26A,0xA0D2,0xDEE3,0x66B0,0x184B,0x0A00,0x04F1,0x761A,
    0xF92D,0x13F3,0xE87A,0x4FD2,0x5E20,0x9AF3,0xBF7A,0xF56C,0x666E,0xCB85,0x45EE,0x17A1,0x302A,0x11D7,
    0x416F,0x5A7D,0xFBD4,0x55AC,0x31F4,0x09FE,0x047A,0x0F1C,0x2C31,0x133B,0x028B,0x6340,0xB335,0x4349,
    0xD1F0,0xD205,0x7163,0x2F82,0x95A8,0xF810,0xAE2E,0x48D4,0xBC79,0xE966,0x9E38,0x6FAE,0xEB31,0x81FA,
    0xFD79,0x16A8,0x233A,0xDE2B,0x6067,0xD50E,0xDDD9,0x0A86,0x8BAB,0x207A,0x6C14,0x201B,0xB8DF,0xCAB4,
    0x86DC,0x08BE,0x68CF,0x1A5A,0x6FC6,0x1ABC,0xD991,0x81CB,0x8622,0xEC6F,0x1C74,0x2153,0x95CB,0x7574,
    0x639C,0x90A5,0x8DCD,0x5D4F,0x82B4,0xFFC2,0x4877,0x816C,0x3C36,0xD8C1,0x00EB,0x7164,0x8C77,0x76A6,
    0x95C0,0x3536,0xCD62,0xCBDC,0xC798,0xCC04,0x887C,0x6971,0x0524,0x9F2D,0x2EF2,0xB31F,0x5A26,0x379B,
    0xA407,0x88A4,0x2DA5,0xA2F2,0x853F,0x5DDF,0x2137,0xCF33,0x087F,0xDB7B,0x6555,0xB385,0xF247,0x4C2F,
    0xE4DF,0x6D90,0xD614,0x75A8,0x0B92,0xF17E,0xF1EE,0x7BF3,0x2F95,0x1E08,0x967F,0xB1B3,0xADEB,0x6DE2,
    0xB864,0x00D3,0x9DD5,0xC834,0xC7B5,0x65A1,0x37D2,0x33CF,0x86F8,0x0CE3,0x07C4,0x6235,0x80C5,0x70B6,
    0xA657,0x0F0E,0x7753,0x88D4,0xBFCC,0x62E8,0xED90,0x34A9,0x2150,0xB2D3,0x7671,0x681E,0xD994,0x6D55,
    0x627A,0xA080,0x398E,0xA3A3,0xF65C,0x51AA,0x2689,0xDFB1,0x7BA6,0xB189,0xB98A,0xAACD,0x0F42,0x68A1,
    0x0A22,0x4374,0xFC6F,0x371D,0xB218,0x2E7A,0x511C,0xD546,0x94BC,0x69EF,0xAFE4,0x5FDD,0x2498,0x07AF,
    0x2961,0x9CBE,0x9657,0x2B21,0x2B2E,0x981B,0xAD19,0x082A,0x4927,0x3462,0x17D2,0x6D66,0x8B3B,0xDD10,
    0x0187,0xA66B,0x1D03,0xF75B,0xE780,0xB88B,0x75D2,0x7DA3,0x7C69,0x4F81,0x9673,0x6BE3,0x94D5,0x3E83,
    0x0533,0x0C11,0x9845,0xA76C,0xDFDA,0x9F11,0x84D2,0x83C7,0xB32B,0x24A5,0x48D3,0x7F31,0xEC74,0x585D,
    0xCF8F,0xB71E,0xF21C,0xBC5B,0xC3E0,0x40D2,0xA285,0x3CFF,0xFA27,0x2B63,0xE3F6,0xE08E,0xECC9,0xDBDD,
    0xC551,0x748A,0xB4E4,0x1814,0x3B43,0x8332,0x2EFD,0x1932,0x6E54,0x18AD,0x2F82,0x31DA,0x6B30,0xF0CA,
    0x5ADD,0x2629,0xD541,0xAE59,0x73AA,0xFD6E,0x7676,0x225F,0x0385,0xFBB3,0x84EA,0xB6EC,0xBF98,0xCBB0,
    0x2366,0x227B,0x0350,0xB46C,0x53C7,0x3D45,0x1F52,0xE46A,0x27EB,0xBFD5,0xDDEA,0xBFBF,0xC8B3,0x75E8,
    0xBD3F,0xE2B5,0x59BA,0x4B7E,0x7924,0x18FB,0x5BAA,0x90A2,0x210E,0x51AA,0x46BF,0xD016,0x16B4,0xDFB7,
    0x095C,0xC4D3,0x48AA,0x6BE1,0x42A3,0xCE6E,0x93C0,0x9107,0x18A1,0x2E8F,0xB42C,0x89F1,0x8CC5,0x15CD,
    0x13A0,0x68C2,0xF1B6,0xF4D8,0x9AE4,0xFD49,0x135C,0x99A8,0xB234,0x1596,0xC905,0xDA3E,0x45F0,0xE054,
    0xF57C,0xED52,0x2855,0x2168,0xCB23,0x5402,0xD789,0xF0EB,0x52EC,0xF3C8,0x959A,0x7F14,0x9681,0xA663,
    0x6D91,0x570E,0x360D,0xFBDA,0x190B,0x850C,0xADE0,0x9A11,0xAA0D,0xD0AB,0xE762,0x3BA0,0x4AD6,0x07EB,
    0xEC9F,0xA2A3,0xDA3D,0xF905,0x6EDC,0x4FCC,0xB8FD,0x3EFC,0x3BBB,0x809F,0xF26F,0x8048,0x56C5,0x4C13,
    0xCA20 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Co2[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Co2_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Co2_00_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_SELECTION,RBA_IOEXTFSCSRV_T0_SELECTION_CRAM_CH2,RBA_IOEXTFSCSRV_WR_CRAM,0x7B50,
    0xF10A,0xFA0B,0x8CC6,0xAA48,0x3026,0x7006,0xC948,0xE01D,0x46E3,0x08FD,0x7B5F,0x2B1F,0xFD26,0xD450,
    0x5882,0xE296,0x85B6,0xBBC1,0xDACD,0x80E2,0xD158,0xF553,0x0741,0x4008,0xDD80,0x4EE6,0x8395,0xB6EF,
    0x5485,0xDEB7,0xCC36,0xECF8,0x4CE5,0x0F3A,0x2B85,0x21F8,0xCFD1,0xE751,0x9C3B,0xDC9A,0x7DA7,0xD733,
    0xE44B,0x4D5D,0x2E60,0x9231,0xFD17,0xDC27,0x6F9E,0x98E0,0xB80A,0x869D,0xB161,0x83F7,0xB0E4,0xC903,
    0x7DE4,0x0A5F,0x28F4,0x7F2E,0xFDF7,0x1540,0xD3D1,0xF123,0x5164,0xABDF,0x469D,0xF669,0x5AC7,0xAF94,
    0x3D70,0xC5EC,0xB2CB,0xDA29,0xA949,0x798D,0x94BD,0x6BDB,0x3D2C,0xE4B6,0x9F30,0x6998,0x5776,0x42E7,
    0x856D,0x2D34,0x95C1,0xEA36,0x7220,0x20CB,0x17D6,0x6561,0xFD1A,0x1082,0x5869,0x4747,0x61EF,0xD6D7,
    0x0560,0x0D2A,0x2A1C,0x92EB,0xD407,0x4FC1,0x8241,0x5153,0x3665,0x5197,0xCDEF,0xEA9D,0x725B,0xF55C,
    0x5EDC,0xC214,0xC4E4,0xEE36,0xE53E,0x6A3A,0x76D4,0xC109,0xCE03,0xE34E,0x1813,0x2393,0x2118,0x5F88,
    0xCC3C,0x835F,0xEAD3,0xA885,0x7BFA,0xA6DB,0x0EC9,0x88C9,0x0755,0xED2B,0x2D3B,0x9F8A,0x23A5,0x9EF9,
    0x711E,0xAB0F,0x895B,0xE5E2,0x3583,0x1CD2,0x3DCB,0x95FF,0xCF95,0xFC16,0x1E93,0x5F86,0x9ACE,0xFE86,
    0x599E,0x7CD2,0xDE0C,0xC1BC,0xB4D4,0x7EE1,0x9CA3,0xE733,0xD6D6,0xBC25,0x9D3C,0x3F63,0x8051,0xE0C5,
    0x038D,0xFF4A,0x0B46,0x655B,0xAF8D,0x5AFC,0xB355,0xE3A1,0x0D4A,0x4463,0xB2F8,0x29B6,0x63BD,0x28DD,
    0x2A3D,0x3853,0xC191,0x0CC2,0xEAD5,0xB978,0x4BCC,0x41B6,0x98FA,0x348F,0x8B44,0xFD5C,0xD3DB,0x121C,
    0x5F2C,0xD264,0xDDA8,0xBFC0,0xA7CD,0x897D,0x8416,0xEDD6,0x754C,0x6B78,0xC374,0x2464,0x9D0A,0x140D,
    0xDCAD,0x8BF3,0x2E52,0xA0DA,0x26E6,0x5A64,0xC01D,0xDA60,0xAE4B,0xFFEB,0x40C1,0x1BBF,0x7E67,0xE0C5,
    0x98B4,0x17D0,0xE7FB,0xA136,0x2F77,0x74CE,0x26E0,0xDF08,0x9AC4,0xE001,0x2D2A,0xBD8F,0xDD44,0xAADA,
    0x954B,0x6B2A,0xF083,0xF95F,0xA73C,0xF4C8,0xCB3C,0x64D3,0xC4AF,0x6A60,0xCA69,0xE816,0xBEE8,0xC57E,
    0x1110,0xD0EA,0xBFF0,0x1C22,0xF790,0x07C5,0xA371,0x0A17,0xF7C2,0xE919,0xD465,0x8746,0x1A72,0x7C4B,
    0x5242,0xF9F6,0x7632,0x304F,0x6BC7,0x9BE2,0x983D,0x2A6B,0x5EAB,0xC807,0xF74F,0x1A3A,0x39BE,0xE37E,
    0xA5EB,0x0BC4,0xA58A,0x93CD,0xDA2B,0xD3F1,0x5443,0xF138,0xBB5F,0xE020,0x3B63,0x86E9,0x8A75,0xC71D,
    0xDE1E,0x7F54,0xFF13,0x496B,0x284C,0x7AD7,0x27DA,0x58E8,0xD3E5,0xF7D5,0x02D6,0x1065,0xBA69,0x7B98,
    0xB7DB,0xE81E,0x9B96,0xB073,0xC80D,0xFFD0,0x36F1,0xF43D,0xE52E,0xAEAA,0x2DF3,0x16F5,0x0ACF,0x101E,
    0x526C,0x40E0,0x190B,0x8CB4,0x31A1,0x01BB,0xF8CE,0x744E,0x2DD3,0x857A,0x12C8,0xF35A,0x0441,0xCB55,
    0xDA53,0x4421,0xE979,0xA36C,0x1BCE,0x41C7,0x328B,0x4839,0xA95D,0x7AF4,0x23B7,0xF30B,0x4140,0x8D3C,
    0xF581,0x8482,0x383F,0x7772,0x0B45,0x5BAA,0x68D5,0x1318,0x9B19,0x8FBB,0xD136,0x994C,0xA1D0,0xDAD0,
    0x093F,0xA265,0x6439,0x14BF,0x4846,0x81FE,0xD8AA,0xA81F,0x307E,0xE9DA,0xB9A6,0x1E59,0x1B83,0xF627,
    0x7B07,0x7847,0x9790,0x4756,0x2147,0x5B16,0xE4D3,0x3D5C,0xA3F9,0xC2AF,0x1A99,0xCD06,0xA9D0,0x3224,
    0x9542,0xB007,0x3210,0x3263,0x346E,0x3B28,0x38B7,0x98AF,0xFE56,0x036D,0x3F91,0xA9EA,0x5227,0xDD7C,
    0xA416,0x881C,0xBD11,0x2787,0xE11E,0xECD9,0x0BBD,0xDDC5,0x13E5,0x3B87,0x6754,0x2EC0,0x7528,0xB2AB,
    0xFD45,0x5883,0xD409,0xFC59,0xF6AC,0xFDCA,0x6CCC,0xACFC,0x2606,0x8ABD,0x5A8D,0xA208 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_READ_DIAG[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_READ_GET[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_INIT_ACT[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_INIT_CHRGCURR[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_INIT_PWMCHRGTMACT[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_INIT_SETPNTVOLT[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_SET[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Dve[1/1]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Dve_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Dve_00_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_RD_DRIVER_STATUS,RBA_IOEXTFSCSRV_SPI_CMD_SPARE 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[1/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Exe_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_00_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_SELECTION,RBA_IOEXTFSCSRV_T0_SELECTION_COMM 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[2/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Exe_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_01_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_PLL_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_PLL_CONFIG 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[3/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Exe_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_02_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_FLASH_ENABLE_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_FLASH_ENABLE_CH1 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[4/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Exe_03_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_03_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_FLASH_ENABLE_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_FLASH_ENABLE_CH2 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[5/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Exe_04_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_04_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_SPI,RBA_IOEXTFSCSRV_REGINI_P0_D0_SPI_CONFIG 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[6/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Exe_05_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_05_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_DEVICE_LOCK,RBA_IOEXTFSCSRV_REGINI_P0_D0_DEVICE_LOCK 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETBANKPARA[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETDIAGDATA[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETSTATUSREG[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETTICOUNTER[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0[1/2]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0[2/2]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_SETBANKPARA[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_SETCTRLREG[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_SETDIAGDATA[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_GETBANKPARA[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_GETDIAGDATA[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_GETSTATUSREG[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_GETTICOUNTER[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_SETBANKPARA[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_SETCTRLREG[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_SETDIAGDATA[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Isr[1/4]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Isr_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Isr_00_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_SELECTION,RBA_IOEXTFSCSRV_T0_SELECTION_COMM 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Isr[2/4]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Isr_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_Isr_01_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_RD_SPI_ERROR,0x0000u 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Isr[3/4]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Isr_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_Isr_02_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_RD_MAIN_ERR,0x0000u,0x0000u,0x0000u,0x0000u,0x0000u 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Isr[4/4]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Isr_03_Tx_cauo[rba_IoExtFscSrv_P0_D0_Isr_03_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_RD_VIP_ERR,0x0000u,0x0000u,0x0000u 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIINITHEX[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDDIAG[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDDSETN[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDDSETR[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDPARA[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDRAM[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDSTATUSREG[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIWRDIAG[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIWRDSETN[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIWRDSETR[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIWRPARA[1/1]---------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Reg[1/5]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Reg_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Reg_00_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_SELECTION,RBA_IOEXTFSCSRV_T0_SELECTION_COMM,RBA_IOEXTFSCSRV_T0_RD_MAIN_ERR,
    0x0000u,0x0000u,0x0000u,0x0000u,0x0000u,RBA_IOEXTFSCSRV_T0_RD_CLOCK_BACKUP,0x0000u 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Reg[2/5]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Reg_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_Reg_01_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_VIP,RBA_IOEXTFSCSRV_REGINI_P0_D0_CLOCK_PRESCALER,RBA_IOEXTFSCSRV_REGINI_P0_D0_FLAGS_DIRECTION,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_FLAGS_POLARITY,RBA_IOEXTFSCSRV_REGINI_P0_D0_FLAGS_SOURCE ,RBA_IOEXTFSCSRV_REGINI_P0_D0_OFFSET_COMPENSATION_PRESCALER,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_DRIVER_CONFIG,(RBA_IOEXTFSCSRV_REGINI_P0_D0_PLL_CONFIG & 0xFFFEu) 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Reg[3/5]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Reg_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_Reg_02_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_VIP2,0x000Au,RBA_IOEXTFSCSRV_REGINI_P0_D0_CIPHER_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_TRACE_START,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_TRACE_STOP,RBA_IOEXTFSCSRV_REGINI_P0_D0_TRACE_CONFIG 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Reg[4/5]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Reg_03_Tx_cauo[rba_IoExtFscSrv_P0_D0_Reg_03_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_VIP3,RBA_IOEXTFSCSRV_REGINI_P0_D0_RESET_BEHAVIOUR,0x0000u 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Reg[5/5]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Reg_04_Tx_cauo[rba_IoExtFscSrv_P0_D0_Reg_04_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_CH1,0x0000u,RBA_IOEXTFSCSRV_REGINI_P0_D0_CTRL_REG_SEQ0_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_CTRL_REG_SEQ1_CH1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_UNLOCK_REG_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_START_CONFIG_REG_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_STATUS_REG_SEQ0_CH1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_STATUS_REG_SEQ1_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_CODE_WIDTH_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_CHECKSUM_H_CH1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_CHECKSUM_L_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ0_ENTRY_POINT_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ1_ENTRY_POINT_CH1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_DIAG_ROUTINE_ADDR_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_DRIVER_DISABLE_ROUTINE_ADDR_CH1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_SW_INTERRUPT_ROUTINE_ADDR_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ0_IRQ_STATUS_CH1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ1_IRQ_STATUS_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_COUNTER34_PRESCALER_CH1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_CONTROL_REGISTER_SPLIT_CH1,RBA_IOEXTFSCSRV_T0_WR_CH2,0x0000u,RBA_IOEXTFSCSRV_REGINI_P0_D0_CTRL_REG_SEQ0_CH2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_CTRL_REG_SEQ1_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_UNLOCK_REG_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_START_CONFIG_REG_CH2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_STATUS_REG_SEQ0_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_STATUS_REG_SEQ1_CH2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_CODE_WIDTH_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_CHECKSUM_H_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_CHECKSUM_L_CH2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ0_ENTRY_POINT_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ1_ENTRY_POINT_CH2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_DIAG_ROUTINE_ADDR_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_DRIVER_DISABLE_ROUTINE_ADDR_CH2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_SW_INTERRUPT_ROUTINE_ADDR_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ0_IRQ_STATUS_CH2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ1_IRQ_STATUS_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_COUNTER34_PRESCALER_CH2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_CONTROL_REGISTER_SPLIT_CH2,RBA_IOEXTFSCSRV_T0_WR_LS,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS1_DIAG_CONFIG1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_LS1_DIAG_CONFIG2,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS1_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS2_DIAG_CONFIG1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_LS2_DIAG_CONFIG2,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS2_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS3_DIAG_CONFIG1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_LS3_DIAG_CONFIG2,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS3_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS4_DIAG_CONFIG1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_LS4_DIAG_CONFIG2,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS4_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS5_DIAG_CONFIG1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_LS5_DIAG_CONFIG2,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS5_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS6_DIAG_CONFIG1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_LS6_DIAG_CONFIG2,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS6_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS7_OUTPUT_CONFIG,
    RBA_IOEXTFSCSRV_T0_WR_HS,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS1_DIAG_CONFIG1,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS1_DIAG_CONFIG2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_HS1_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS2_DIAG_CONFIG1,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS2_DIAG_CONFIG2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_HS2_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS3_DIAG_CONFIG1,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS3_DIAG_CONFIG2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_HS3_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS4_DIAG_CONFIG1,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS4_DIAG_CONFIG2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_HS4_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS5_DIAG_CONFIG1,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS5_DIAG_CONFIG2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_HS5_OUTPUT_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ0CH1_PART1,RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ0CH1_PART2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ1CH1_PART1,RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ1CH1_PART2,RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ0CH2_PART1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ0CH2_PART2,RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ1CH2_PART1,RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ1CH2_PART2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_FW_EXT_REQ,RBA_IOEXTFSCSRV_REGINI_P0_D0_DIAGNOSIS_OPTION,RBA_IOEXTFSCSRV_T0_WR_IO,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_FBK_SENS_SEQ0_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_FBK_SENS_SEQ1_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_FBK_SENS_SEQ0_CH2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_FBK_SENS_SEQ1_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_OUT_ACC_SEQ0_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_OUT_ACC_SEQ1_CH1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_OUT_ACC_SEQ0_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_OUT_ACC_SEQ1_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_CUR_BLOCK_ACCESS_PART1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_CUR_BLOCK_ACCESS_PART2,RBA_IOEXTFSCSRV_REGINI_P0_D0_VDS_THRESHOLD_HS,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_VSRC_THRESHOLD_HS,RBA_IOEXTFSCSRV_REGINI_P0_D0_VDS_THRESHOLD_LS_PART1,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_VDS_THRESHOLD_LS_PART2,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS_SLEWRATE,RBA_IOEXTFSCSRV_REGINI_P0_D0_LS_SLEWRATE,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_OFFSET_COMPENSATION1,RBA_IOEXTFSCSRV_REGINI_P0_D0_OFFSET_COMPENSATION2,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_OFFSET_COMPENSATION3,RBA_IOEXTFSCSRV_REGINI_P0_D0_OFFSET_COMPENSATION4,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_ADC1_RESULT,RBA_IOEXTFSCSRV_REGINI_P0_D0_ADC2_RESULT,RBA_IOEXTFSCSRV_REGINI_P0_D0_ADC3_RESULT,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_ADC4_RESULT,RBA_IOEXTFSCSRV_REGINI_P0_D0_CURRENT_FILTER12,RBA_IOEXTFSCSRV_REGINI_P0_D0_CURRENT_FILTER34L,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_CURRENT_FILTER4H4NEG,RBA_IOEXTFSCSRV_T0_WR_HSLS_ACT,0xFFFFu,0xFFFFu,
    0xFFFFu,RBA_IOEXTFSCSRV_T0_WR_IO_DAC,RBA_IOEXTFSCSRV_REGINI_P0_D0_BOOST_DAC,RBA_IOEXTFSCSRV_REGINI_P0_D0_BOOST_DAC_ACCESS,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_BOOST_FILTER,RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC1_VALUE,RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC2_VALUE,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC3_VALUE,RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC4L_VALUE,RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC4H_VALUE,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC4NEG_VALUE,RBA_IOEXTFSCSRV_REGINI_P0_D0_BIAS_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_BOOTSTRAP_CHARGED,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_HS12_LS_ACT,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS34_LS_ACT,RBA_IOEXTFSCSRV_REGINI_P0_D0_HS5_LS_ACT,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC_SETTLING_TIME,RBA_IOEXTFSCSRV_REGINI_P0_D0_OA_OUT1_CONFIG,RBA_IOEXTFSCSRV_REGINI_P0_D0_OA_OUT2_CONFIG,
    RBA_IOEXTFSCSRV_REGINI_P0_D0_MEAS_FUNC1,RBA_IOEXTFSCSRV_REGINI_P0_D0_MEAS_FUNC2 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:RegMon[1/1]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_RegMon_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_RegMon_00_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_SPI_CMD_SPARE,RBA_IOEXTFSCSRV_SPI_CMD_SPARE 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St1[1/3]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_St1_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_St1_00_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_WR_DEVICE_UNLOCK,RBA_IOEXTFSCSRV_T0_UNLOCK_DEVICE_WORD 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St1[2/3]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_St1_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_St1_01_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_WR_START_CONFIG_CH1,RBA_IOEXTFSCSRV_REGINI_P0_D0_START_CONFIG_REG_CH1 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St1[3/3]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_St1_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_St1_02_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_WR_DEVICE_LOCK,RBA_IOEXTFSCSRV_REGINI_P0_D0_DEVICE_LOCK 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St2[1/3]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_St2_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_St2_00_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_WR_DEVICE_UNLOCK,RBA_IOEXTFSCSRV_T0_UNLOCK_DEVICE_WORD 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St2[2/3]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_St2_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_St2_01_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_WR_START_CONFIG_CH2,RBA_IOEXTFSCSRV_REGINI_P0_D0_START_CONFIG_REG_CH2 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St2[3/3]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_St2_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_St2_02_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_WR_DEVICE_LOCK,RBA_IOEXTFSCSRV_REGINI_P0_D0_DEVICE_LOCK 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Sta[1/5]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_Sta_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Sta_00_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_RD_DRIVER_STATUS,RBA_IOEXTFSCSRV_SPI_CMD_SPARE 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Sta[2/5]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_Sta_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_Sta_01_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_RD_SPI_CONFIG,RBA_IOEXTFSCSRV_SPI_CMD_SPARE 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Sta[3/5]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_Sta_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_Sta_02_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_RD_CLOCK_BACKUP,RBA_IOEXTFSCSRV_SPI_CMD_SPARE 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Sta[4/5]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_Sta_03_Tx_cauo[rba_IoExtFscSrv_P0_D0_Sta_03_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_RD_FLASH_ENABLE_CH1,RBA_IOEXTFSCSRV_SPI_CMD_SPARE 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Sta[5/5]---------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
const Spi_DataType rba_IoExtFscSrv_P0_D0_Sta_04_Tx_cauo[rba_IoExtFscSrv_P0_D0_Sta_04_Len] =       
{                                                                       
    RBA_IOEXTFSCSRV_T0_RD_FLASH_ENABLE_CH2,RBA_IOEXTFSCSRV_SPI_CMD_SPARE 
};
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[1/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Ver_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_00_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_SELECTION,RBA_IOEXTFSCSRV_T0_SELECTION_COMM 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[2/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Ver_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_01_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_RD_ID,0x0000u 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[3/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Ver_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_02_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_DEVICE_UNLOCK,RBA_IOEXTFSCSRV_T0_UNLOCK_DEVICE_WORD 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[4/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Ver_03_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_03_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_UNLOCK_WORD_CH1,RBA_IOEXTFSCSRV_T0_UNLOCK_CH_WORD 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[5/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Ver_04_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_04_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_UNLOCK_WORD_CH2,RBA_IOEXTFSCSRV_T0_UNLOCK_CH_WORD 
};

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[6/6]---------------------------------------------*/
RBA_MEMLAY_USE_RAM_DMA_CONST( const Spi_DataType,  rba_IoExtFscSrv_P0_D0_Ver_05_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_05_Len] ) =     
{
    RBA_IOEXTFSCSRV_T0_WR_SPI,0x000Au 
};

/*-----------------------------------------------------------------------------------------*/
/*  Channel control structs                                                                */
/*-----------------------------------------------------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                 
#include "rba_IoExtFscSrv_MemMap.h"                               
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Clk_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Clk_00_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Clk_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Clk_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Co1_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Co1_00_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Co1_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Co1_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Co2_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Co2_00_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Co2_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Co2_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_DIAG_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_Tx_auo[0]                                , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_Rx_auo[0]                                , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00                        , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_DIAG_00_Len                                      /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_GET_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_Tx_auo[0]                                 , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_Rx_auo[0]                                 , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00                         , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_GET_00_Len                                       /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_ACT_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_Tx_auo[0]                           , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_Rx_auo[0]                           , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00                   , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_ACT_00_Len                                 /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Tx_auo[0]                      , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Rx_auo[0]                      , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00              , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Len                            /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Tx_auo[0]                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Rx_auo[0]                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Len                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Tx_auo[0]                , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Rx_auo[0]                , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00        , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Len                      /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Tx_auo[0]                    , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Rx_auo[0]                    , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00            , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Len                          /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_SET_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_Tx_auo[0]                                , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_Rx_auo[0]                                , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00                        , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_SET_00_Len                                      /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Dve_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Dve_00_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Dve_00_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Dve_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Dve_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Exe_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Exe_00_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Exe_00_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Exe_01_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Exe_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Exe_01_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Exe_01_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Exe_01_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Exe_02_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_01                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Exe_01_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Exe_02_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Exe_02_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Exe_02_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Exe_03_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_02                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Exe_02_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Exe_03_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Exe_03_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Exe_03_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Exe_04_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_03                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Exe_03_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Exe_04_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Exe_04_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Exe_04_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Exe_05_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_04                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Exe_04_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Exe_05_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Exe_05_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Exe_05_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_05                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Exe_05_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Tx_auo[0]                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Rx_auo[0]                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Len                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Tx_auo[0]                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Rx_auo[0]                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Len                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Tx_auo[0]        , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Rx_auo[0]        , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00, /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Len              /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Tx_auo[0]        , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Rx_auo[0]        , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00, /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Len              /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Tx_auo[0]                 , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Rx_auo[0]                 , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00         , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Len                       /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Tx_auo[0]                 , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Rx_auo[0]                 , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00         , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Len                       /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Tx_auo[0]               , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Rx_auo[0]               , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_cs                   , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00       , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Len                     /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Tx_auo[0]               , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Rx_auo[0]               , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01       , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Len                     /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Tx_auo[0]                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Rx_auo[0]                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Len                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Tx_auo[0]                   , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Rx_auo[0]                   , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00           , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Len                         /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Tx_auo[0]                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Rx_auo[0]                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Len                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Tx_auo[0]        , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Rx_auo[0]        , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00, /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Len              /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Tx_auo[0]        , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Rx_auo[0]        , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00, /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Len              /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Tx_auo[0]                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Rx_auo[0]                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Len                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Tx_auo[0]                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Rx_auo[0]                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Len                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Tx_auo[0]                 , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Rx_auo[0]                 , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00         , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Len                       /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Tx_auo[0]                 , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Rx_auo[0]                 , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00         , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Len                       /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Tx_auo[0]                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Rx_auo[0]                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Len                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Tx_auo[0]                   , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Rx_auo[0]                   , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00           , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Len                         /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Tx_auo[0]                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Rx_auo[0]                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Len                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Isr_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Isr_00_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Isr_00_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Isr_01_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Isr_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Isr_01_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Isr_01_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Isr_01_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Isr_02_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_01                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Isr_01_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Isr_02_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Isr_02_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Isr_02_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Isr_03_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_02                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Isr_02_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Isr_03_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Isr_03_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Isr_03_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_03                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Isr_03_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIINITHEX_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_Tx_auo[0]                                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_Rx_auo[0]                                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00                          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIINITHEX_00_Len                                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDIAG_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_Tx_auo[0]                                   , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_Rx_auo[0]                                   , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00                           , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDIAG_00_Len                                         /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETN_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_Tx_auo[0]                                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_Rx_auo[0]                                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00                          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETN_00_Len                                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETR_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_Tx_auo[0]                                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_Rx_auo[0]                                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00                          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETR_00_Len                                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDPARA_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_Tx_auo[0]                                   , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_Rx_auo[0]                                   , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00                           , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIRDPARA_00_Len                                         /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDRAM_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_Tx_auo[0]                                    , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_Rx_auo[0]                                    , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00                            , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIRDRAM_00_Len                                          /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIRDSTATUSREG_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_Tx_auo[0]                              , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_Rx_auo[0]                              , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIRDSTATUSREG_00_Len                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDIAG_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_Tx_auo[0]                                   , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_Rx_auo[0]                                   , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00                           , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDIAG_00_Len                                         /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETN_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_Tx_auo[0]                                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_Rx_auo[0]                                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00                          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETN_00_Len                                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETR_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_Tx_auo[0]                                  , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_Rx_auo[0]                                  , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00                          , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETR_00_Len                                        /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_QCV0_SPIWRPARA_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_Tx_auo[0]                                   , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_Rx_auo[0]                                   , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00                           , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_QCV0_SPIWRPARA_00_Len                                         /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Reg_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Reg_00_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Reg_00_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Reg_01_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Reg_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Reg_01_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Reg_01_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Reg_02_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_01                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Reg_01_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Reg_02_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Reg_02_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Reg_03_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_02                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Reg_02_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Reg_03_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Reg_03_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Reg_04_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_03                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Reg_03_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Reg_04_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Reg_04_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_04                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Reg_04_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_RegMon_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_RegMon_00_Tx_auo[0]                                           , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_RegMon_00_Rx_auo[0]                                           , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_RegMon_00                                   , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_RegMon_00_Len                                                 /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_St1_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_St1_00_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_St1_01_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St1_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_St1_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_St1_01_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_St1_01_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_St1_01_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_St1_02_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St1_01                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_St1_01_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_St1_02_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_St1_02_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St1_02                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_St1_02_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_St2_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_St2_00_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_St2_01_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St2_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_St2_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_St2_01_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_St2_01_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_St2_01_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_St2_02_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St2_01                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_St2_01_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_St2_02_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_St2_02_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St2_02                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_St2_02_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_Sta_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_Sta_00_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_Sta_00_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Sta_01_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Sta_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_Sta_01_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_Sta_01_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_Sta_01_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Sta_02_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_01                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Sta_01_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_Sta_02_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_Sta_02_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_Sta_02_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Sta_03_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_02                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Sta_02_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_Sta_03_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_Sta_03_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_Sta_03_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Sta_04_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_03                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Sta_03_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RamCh_tst  rba_IoExtFscSrv_P0_D0_Sta_04_cs =               
{                                                                   
    &rba_IoExtFscSrv_D0_Sta_04_Tx_auo[0]                                              , /* TX-RAM data pointer */ 
    &rba_IoExtFscSrv_D0_Sta_04_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_04                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Sta_04_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Ver_00_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Ver_00_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Ver_01_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_00                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Ver_00_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Ver_01_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Ver_01_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    &rba_IoExtFscSrv_D0_Ver_01_Rx_auo[0]                                              , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Ver_02_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_01                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Ver_01_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Ver_02_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Ver_02_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Ver_03_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_02                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Ver_02_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Ver_03_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Ver_03_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Ver_04_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_03                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Ver_03_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Ver_04_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Ver_04_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    &rba_IoExtFscSrv_P0_D0_Ver_05_cs                                                  , /* ptr to next channel of the sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_04                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Ver_04_Len                                                    /* Spi transfer length                 */ 
};                                                                  
const rba_IoExtFscSrv_RomCh_tst  rba_IoExtFscSrv_P0_D0_Ver_05_cs =               
{                                                                   
    &rba_IoExtFscSrv_P0_D0_Ver_05_Tx_cauo[0]                                          , /* TX-ROM data pointer */ 
    NULL_PTR                                                                          , /* RX-RAM data pointer */ 
    NULL_PTR                                                                          , /* last channel of this sequence */ 
    SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_05                                      , /* Channel ID                          */ 
    rba_IoExtFscSrv_P0_D0_Ver_05_Len                                                    /* Spi transfer length                 */ 
};                                                                  
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED 
#include "rba_IoExtFscSrv_MemMap.h"            

                                                                                                         
/*------------------------------------------------------------------------------------------*/           
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                      
#include "rba_IoExtFscSrv_MemMap.h"                                                                    
const rba_IoExtFscSrv_IsrCallbackC_tst  rba_IoExtFscSrv_P0_D0_IsrCallback_cs=       
{                                                                                                        
    NULL_PTR,                              /*  [DIAG10] */                   
    NULL_PTR,                              /*  [DIAG11] */                   
    NULL_PTR,                              /*  [DIAG20] */                   
    NULL_PTR,                              /*  [DIAG21] */                   
    NULL_PTR,                              /*  [DIAG30] */                   
    NULL_PTR,                              /*  [DIAG31] */                   
    NULL_PTR,                              /*  [CODE10] */                   
    NULL_PTR,                              /*  [CODE11] */                   
    NULL_PTR,                              /*  [CODE20] */                   
    NULL_PTR,                              /*  [CODE21] */                   
    NULL_PTR,                              /*  [CODE30] */                   
    NULL_PTR,                              /*  [CODE31] */                   
    NULL_PTR,                              /*  [CRC1] */                   
    NULL_PTR,                              /*  [CRC2] */                   
    NULL_PTR,                              /*  [CRC3] */                   
    NULL_PTR,                              /*  [DRVEN] */                   
    NULL_PTR,                              /*  [SPI] */                   
    NULL_PTR,                              /*  [CLOCK] */                   
};                                                   
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED   
#include "rba_IoExtFscSrv_MemMap.h"              

                                                                                                                            
/*--------------------------------------------------------------------*/                                                    
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                         
#include "rba_IoExtFscSrv_MemMap.h"                                                                                       
const rba_IoExtFscSrv_ChannelC_tst  rba_IoExtFscSrv_P0_D0_Channel_cast[RBA_IOEXTFSCSRV_P0_D0_NUM_CHA]=       
{                                                                                                                           
    { /*DEV0 CHA1   */ 
        {                                                                                                 
            &rba_IoExtFscSrv_P0_D0_Co1_00_cs,  /* ptr to first Co channel */ 
            SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Co1     /* sequence id             */ 
        },                                                                                                
        {                                                                                                 
            &rba_IoExtFscSrv_P0_D0_Co1_00_cs,  /* ptr to first Co channel */ 
            SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Co1     /* sequence id             */ 
        },                                                                                                
        {                                                                                                 
            &rba_IoExtFscSrv_P0_D0_St1_00_cs,  /* ptr to first St channel */ 
            SpiConf_SpiSequence_rba_IoExtFscSrv_D0_St1     /* sequence id             */ 
        },                                                                                                
        {                                                                                                 
            RBA_IOEXTFSCSRV_STARTREGC_TST_T0        
        },                                                                                                
    },                                                                                                    
    { /*DEV0 CHA2   */ 
        {                                                                                                 
            &rba_IoExtFscSrv_P0_D0_Co2_00_cs,  /* ptr to first Co channel */ 
            SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Co2     /* sequence id             */ 
        },                                                                                                
        {                                                                                                 
            &rba_IoExtFscSrv_P0_D0_Co2_00_cs,  /* ptr to first Co channel */ 
            SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Co2     /* sequence id             */ 
        },                                                                                                
        {                                                                                                 
            &rba_IoExtFscSrv_P0_D0_St2_00_cs,  /* ptr to first St channel */ 
            SpiConf_SpiSequence_rba_IoExtFscSrv_D0_St2     /* sequence id             */ 
        },                                                                                                
        {                                                                                                 
            RBA_IOEXTFSCSRV_STARTREGC_TST_T0        
        },                                                                                                
    }                                                                                                     
};                                                                                                         
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                         
#include "rba_IoExtFscSrv_MemMap.h"                                                                    

                                                                                                                             
/*--------------------------------------------------------------------*/                                                     
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                          
#include "rba_IoExtFscSrv_MemMap.h"                                                                                        
const rba_IoExtFscSrv_DeviceC_tst  rba_IoExtFscSrv_P0_Device_cast[RBA_IOEXTFSCSRV_P0_NUM_DEV]=       
{                                                                                                                            
    { /*DEV0 */                                                                                  
       {                                                                                                  
           &rba_IoExtFscSrv_P0_D0_Ver_00_cs,    /* ptr to first Ver channel  */      
           SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Ver       /* sequence id               */      
       },                                                                                                 
       {                                                                                                  
           &rba_IoExtFscSrv_P0_D0_Reg_00_cs,    /* ptr to first Reg channel  */      
           SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Reg       /* sequence id               */      
       },                                                                                                 
       {                                                                                                  
           &rba_IoExtFscSrv_P0_D0_Reg_00_cs,    /* ptr to first Reg channel  */      
           SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Reg       /* sequence id               */      
       },                                                                                                 
       {                                                                                                  
           &rba_IoExtFscSrv_P0_D0_Clk_00_cs,    /* ptr to first Clk channel  */      
           SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Clk       /* sequence id               */      
       },                                                                                                 
       {                                                                                                  
           &rba_IoExtFscSrv_P0_D0_Exe_00_cs,    /* ptr to first Exe channel  */      
           SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Exe       /* sequence id               */      
       },                                                                                                 
       {                                                                                                  
           &rba_IoExtFscSrv_P0_D0_Sta_00_cs,    /* ptr to first Sta channel  */      
           SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Sta       /* sequence id               */      
       },                                                                                                 
       {                                                                                                  
           &rba_IoExtFscSrv_P0_D0_Isr_00_cs,    /* ptr to first Isr channel  */      
           SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Isr       /* sequence id               */      
       },                                                                                                 
       {                                                                                                  
           &rba_IoExtFscSrv_P0_D0_Dve_00_cs,    /* ptr to first Dve channel  */      
           SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Dve       /* sequence id               */      
       },                                                                                                 
       {                                                                                                  
           &rba_IoExtFscSrv_P0_D0_RegMon_00_cs, /* ptr to first RegMon channel */    
           SpiConf_SpiSequence_rba_IoExtFscSrv_D0_RegMon    /* sequence id                 */    
       },                                                                                                 
       &rba_IoExtFscSrv_P0_D0_SetupSpiEb,       /* itf-ptr to setup spi stuff   */   
       &rba_IoExtFscSrv_D0_Isr_Ini,             /* itf-ptr to setup irq stuff   */   
       &rba_IoExtFscSrv_P0_D0_IsrCallback_cs,   /* pointer to the ISR callbacks */   
       &rba_IoExtFscSrv_P0_D0_Channel_cast[0],  /* pointer to the Channel Const */   
       &rba_IoExtFscSrv_D0_Channel_ast[0],      /* pointer to the Channel Var   */   
       RBA_IOEXTFSCSRV_P0_D0_NUM_CHA,           /* number of channels           */   
       RBA_IOEXTFSCSRV_REGINI_P0_D0_SPI_CONFIG, /* expected value for SPIconfig reg - used for PeriMon */   
     ( RBA_IOEXTFSCSRV_T0_IDENT | RBA_IOEXTFSCSRV_T0_REVISION ), /* expected value for ident reg - used during INI */   
     ( RBA_IOEXTFSCSRV_T0_IDENT | RBA_IOEXTFSCSRV_T0_REVISION ) /* expected value for ident reg - used during INI */   
    }                                                                                                     
};                                                                                                        
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                        
#include "rba_IoExtFscSrv_MemMap.h"                                                                   

#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED                               
#include "rba_IoExtFscSrv_MemMap.h"                                                   
rba_IoExtFscSrv_Channel_tst  rba_IoExtFscSrv_D0_Channel_ast[RBA_IOEXTFSCSRV_D0_ALL_NUM_CHA];     
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED                                
#include "rba_IoExtFscSrv_MemMap.h"                                                 

#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED                               
#include "rba_IoExtFscSrv_MemMap.h"                                                   
rba_IoExtFscSrv_Device_tst  rba_IoExtFscSrv_Device_ast[RBA_IOEXTFSCSRV_ALL_NUM_DEV];    
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED                                
#include "rba_IoExtFscSrv_MemMap.h"                                                   
/*-----------------------------------------------------------------------------------------*/
/*  Callbacks                                                                              */
/*  called by spi after finished transmission                                              */
/*  must be void void to be context undependent                                            */
/*-----------------------------------------------------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                                  
#include "rba_IoExtFscSrv_MemMap.h"                                                        
void rba_IoExtFscSrv_Clb0_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_DCDC_D0_READ_DIAG );                                     
}                                                              
void rba_IoExtFscSrv_Clb1_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_DCDC_D0_READ_GET );                                     
}                                                              
void rba_IoExtFscSrv_Clb2_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_ACT );                                     
}                                                              
void rba_IoExtFscSrv_Clb3_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_CHRGCURR );                                     
}                                                              
void rba_IoExtFscSrv_Clb4_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_PWMCHRGTMACT );                                     
}                                                              
void rba_IoExtFscSrv_Clb5_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT );                                     
}                                                              
void rba_IoExtFscSrv_Clb6_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_SETPNTVOLT );                                     
}                                                              
void rba_IoExtFscSrv_Clb7_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_SET );                                     
}                                                              
void rba_IoExtFscSrv_Clb8_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_Dve_Callback( 0u );                                     
}                                                              
void rba_IoExtFscSrv_Clb9_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETBANKPARA );                                     
}                                                              
void rba_IoExtFscSrv_Clb10_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA );                                     
}                                                              
void rba_IoExtFscSrv_Clb11_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0 );                                     
}                                                              
void rba_IoExtFscSrv_Clb12_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0 );                                     
}                                                              
void rba_IoExtFscSrv_Clb13_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG );                                     
}                                                              
void rba_IoExtFscSrv_Clb14_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER );                                     
}                                                              
void rba_IoExtFscSrv_Clb15_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0 );                                     
}                                                              
void rba_IoExtFscSrv_Clb16_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETBANKPARA );                                     
}                                                              
void rba_IoExtFscSrv_Clb17_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETCTRLREG );                                     
}                                                              
void rba_IoExtFscSrv_Clb18_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA );                                     
}                                                              
void rba_IoExtFscSrv_Clb19_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0 );                                     
}                                                              
void rba_IoExtFscSrv_Clb20_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0 );                                     
}                                                              
void rba_IoExtFscSrv_Clb21_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETBANKPARA );                                     
}                                                              
void rba_IoExtFscSrv_Clb22_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA );                                     
}                                                              
void rba_IoExtFscSrv_Clb23_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG );                                     
}                                                              
void rba_IoExtFscSrv_Clb24_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER );                                     
}                                                              
void rba_IoExtFscSrv_Clb25_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_SETBANKPARA );                                     
}                                                              
void rba_IoExtFscSrv_Clb26_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_SETCTRLREG );                                     
}                                                              
void rba_IoExtFscSrv_Clb27_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA );                                     
}                                                              
void rba_IoExtFscSrv_Clb28_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_Isr_T0_Callback ( 0u );                                     
}                                                              
void rba_IoExtFscSrv_Clb29_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIINITHEX );                                     
}                                                              
void rba_IoExtFscSrv_Clb30_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDIAG );                                     
}                                                              
void rba_IoExtFscSrv_Clb31_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDSETN );                                     
}                                                              
void rba_IoExtFscSrv_Clb32_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDSETR );                                     
}                                                              
void rba_IoExtFscSrv_Clb33_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDPARA );                                     
}                                                              
void rba_IoExtFscSrv_Clb34_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDRAM );                                     
}                                                              
void rba_IoExtFscSrv_Clb35_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDSTATUSREG );                                     
}                                                              
void rba_IoExtFscSrv_Clb36_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDIAG );                                     
}                                                              
void rba_IoExtFscSrv_Clb37_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDSETN );                                     
}                                                              
void rba_IoExtFscSrv_Clb38_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDSETR );                                     
}                                                              
void rba_IoExtFscSrv_Clb39_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_ActvMethod_Callback( RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRPARA );                                     
}                                                              
void rba_IoExtFscSrv_Clb40_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_Str_Callback ( 0u , 1u );                                     
}                                                              
void rba_IoExtFscSrv_Clb41_wrapper(void)                                
{                                                              
    rba_IoExtFscSrv_Str_Callback ( 0u , 2u );                                     
}                                                              
#define RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST         
#include "rba_IoExtFscSrv_MemMap.h"            

#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                        
#include "rba_IoExtFscSrv_MemMap.h"                                               
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST          
#include "rba_IoExtFscSrv_MemMap.h"              

/*********************************************************************************   
 * rba_IoExtFscSrv_D0_Isr_Ini                                                                   
 *                                                                                   
 * This routine will be called during rba_IoExtFscSrv_Proc_IniEnd()                  
 * if configured - Activate the Interrupt                                            
 *                                                                                   
 * \return      Std_ReturnType                                                      
 * \retval      E_OK     = no error                                                 
 * \retval      E_NOT_OK = error during execution                                   
 *                                                                                   
 ********************************************************************************/   
#define  RBA_IOEXTFSCSRV_START_SEC_CODE                                              
#include "rba_IoExtFscSrv_MemMap.h"                                                
Std_ReturnType rba_IoExtFscSrv_D0_Isr_Ini(void)                                                 
{                                                                                    
     Std_ReturnType   staExec_en;                                                    
                                                                                     
     /* clear interrupt request */                                                   
     staExec_en = rba_Gtm_PinIntr_ClrIrq(rba_Gtm_PinIntr_Fsc0_PinInt);      
                                                                                     
     /* activate interrupt reguest */                                                
     if (staExec_en == E_OK)                                                         
     {                                                                               
         staExec_en |= rba_Gtm_PinIntr_EnblIrq(rba_Gtm_PinIntr_Fsc0_PinInt);
     }                                                                               
                                                                                     
      return(staExec_en);                                                            
}                                                                                    
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE                                               
#include "rba_IoExtFscSrv_MemMap.h"                                              

/********************************************************************************* 
 * rba_IoExtFscSrv_D0_Isr_Proc                                                                
 *                                                                                 
 * Interrupt handler witch is located in the interrupt task                        
 * rba_Gtm_Fsc0_PinInt_ISR                                                
 * Start SPI transmission to evaluate Interrupt reason                             
 *                                                                                 
 ********************************************************************************/ 
#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                       
#include "rba_IoExtFscSrv_MemMap.h"                                              
void rba_IoExtFscSrv_D0_Isr_Proc(void)                                                        
{   /* return value is not relevant error will be checked in other way */          
    (void)Spi_RbTransmit(rba_IoExtFscSrv_Pb_pcst->Dev_pca[0].SeqIsr_st.Id_cu8);
}                                                                                  
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST                                        
#include "rba_IoExtFscSrv_MemMap.h"                                            

                                                                                  
                                                                                                     
