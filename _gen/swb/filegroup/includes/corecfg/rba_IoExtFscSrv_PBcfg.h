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
                                                                                                     
#ifndef RBA_IOEXTFSCSRV_PBCFG_H                                                                      
#define RBA_IOEXTFSCSRV_PBCFG_H                                                                      
                                                                                                     
/*-------------------------------------------------------------------------*/ 
/* GLOBAL STUFF                                                            */ 
/*-------------------------------------------------------------------------*/ 
#define RBA_IOEXTFSCSRV_NUM_PB  1u 

#define RBA_IOEXTFSCSRV_P0_NUM_DEV  1 
#define RBA_IOEXTFSCSRV_ALL_NUM_DEV  1u 


#define RBA_IOEXTFSCSRV_T0_USED_IN_SYSTEM
#define RBA_IOEXTFSCSRV_P0_D0_T0

#define RBA_IOEXTFSCSRV_P0_D0_NUM_CHA  2u
#define RBA_IOEXTFSCSRV_D0_ALL_NUM_CHA  2u
/*---------------------------------------------------------------------------*/
#define RBA_IOEXTFSCSRV_CFGID_rba_IoExtFscSrv_ConfigSet_4Cyl 0
/*---------------------------------------------------------------------   */
/* redefines for AR4.1.1-AR4.2.1                                          */
/* setup always redefine which is used in case we have only on config set */
#define rba_IoExtFscSrv_Config rba_IoExtFscSrv_ConfigSet_4Cyl
/* setup redefines which are used in case we have many config set         */
#define rba_IoExtFscSrv_Config_4Cyl rba_IoExtFscSrv_ConfigSet_4Cyl
/* duplicate configsets */
/*---------------------------------------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                            
#include "rba_IoExtFscSrv_MemMap.h"                                          
extern const rba_IoExtFscSrv_ConfigType rba_IoExtFscSrv_ConfigSet_4Cyl;
/* duplicate configsets */
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED        
#include "rba_IoExtFscSrv_MemMap.h"                   

/*------------------------------------------------------------------------------------------------*/ 
/* rba_IoExtFscSrv_GetVar      (SIGNAL, DST_PTR)       each device support this set of signals    */ 
/*                              |                                                                 */ 
/*                              C_0_VER_SW                                                        */ 
/*                              C_0_VER_HW                                                        */ 
/*                              C_0_DRVEN                                                         */ 
/*                                                                                                */ 
/*------------------------------------------------------------------------------------------------*/ 
#define rba_IoExtFscSrv_GetVar(SIGNAL, DST_PTR)       RBA_IOEXTFSCSRV_GETVAR_##SIGNAL(DST_PTR)       
/*------------------------------------------------------------------------------------------------*/ 
/* Getvar interfaces for device 0 of 0 */
#define RBA_IOEXTFSCSRV_GETVAR_C_0_VER_SW(DST_PTR)     rba_IoExtFscSrv_GetSWVersionInfo((DST_PTR))                      
#define RBA_IOEXTFSCSRV_GETVAR_C_0_VER_HW(DST_PTR)     rba_IoExtFscSrv_GetHWVersionInfo(0u,(DST_PTR))          
#define RBA_IOEXTFSCSRV_GETVAR_C_0_DRVEN(DST_PTR)      rba_IoExtFscSrv_RDDrven         (0u,(DST_PTR),NULL_PTR) 

/*------------------------------------------------------------------------------------------------*/ 
/* DIAG stuff                                                                                     */ 
/*------------------------------------------------------------------------------------------------*/ 
                                                                                                     
/* -------------------------------------------------------------------------------------- */ 
/* Diag enum used for all config sets                                                     */ 
/* ---------------------------------------------------------------------------------------*/ 
typedef enum                                                                                 
{                                                                                            
    RBA_IOEXTFSCSRV_DIAGID_C_0_ERR                                  =   0,
    RBA_IOEXTFSCSRV_DIAGID_DCDC0_CERR                               =   1,
    RBA_IOEXTFSCSRV_DIAGID_INJS_0_CERR                              =   2,
    RBA_IOEXTFSCSRV_DIAGID_QCV0_DIAG                                =   3 
}rba_IoExtFscSrv_DiagId_ten;  

/*---------------------------------------------------------------------------------*/ 
/* rba_IoExtFscSrv_GetDiag (SIGNAL, PTR)                                           */ 
/*                          |                                                      */ 
/*                          C_0_ERR                                                */ 
/*                          C_1_ERR                                                */ 
/*                          ..                                                     */ 
/*---------------------------------------------------------------------------------*/ 
#define rba_IoExtFscSrv_GetDiag(SIGNAL, PTR)   RBA_IOEXTFSCSRV_GETDIAG_##SIGNAL(PTR)  
                                                                                      
#define RBA_IOEXTFSCSRV_GETDIAG_C_0_ERR(PTR)         rba_IoExtFscSrv_GetDiagInfo(RBA_IOEXTFSCSRV_DIAGID_C_0_ERR             , PTR) 
#define RBA_IOEXTFSCSRV_GETDIAG_DCDC0_CERR(PTR)      rba_IoExtFscSrv_GetDiagInfo(RBA_IOEXTFSCSRV_DIAGID_DCDC0_CERR          , PTR) 
#define RBA_IOEXTFSCSRV_GETDIAG_INJS_0_CERR(PTR)     rba_IoExtFscSrv_GetDiagInfo(RBA_IOEXTFSCSRV_DIAGID_INJS_0_CERR         , PTR) 
#define RBA_IOEXTFSCSRV_GETDIAG_QCV0_DIAG(PTR)       rba_IoExtFscSrv_GetDiagInfo(RBA_IOEXTFSCSRV_DIAGID_QCV0_DIAG           , PTR) 

#define RBA_IOEXTFSCSRV_P0_MAX_DIAG   3u
#define RBA_IOEXTFSCSRV_P0_NUM_DIAG   4u

#define RBA_IOEXTFSCSRV_ALL_MAX_DIAG 3u
#define RBA_IOEXTFSCSRV_ALL_NUM_DIAG 4u

#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED        
#include "rba_IoExtFscSrv_MemMap.h"                      
extern const rba_IoExtFscSrv_DiagC_tst  rba_IoExtFscSrv_P0_Diag_cast[RBA_IOEXTFSCSRV_P0_NUM_DIAG];
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED     
#include "rba_IoExtFscSrv_MemMap.h"               

                                                                                   
                                                                                                     


/* BOOST DAC register address defines */ 
#define  RBA_IOEXTFSCSRV_REGADDR_BOOST_DAC_DEV0CH2SEQ1_4Cyl  ( RBA_IOEXTFSCSRV_REGADDR_BOOST_DAC_T0 )





                                                                               
                                                                                                     
/*---------------------------------------------------------------------------------*/ 
/* Register offsets for the used device type T0                             */ 
/*---------------------------------------------------------------------------------*/ 
#define RBA_IOEXTFSCSRV_T0_REGADDR_FLASH_ENABLE_CH1                  0x100u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CTRL_REG_SEQ0_CH1                 0x101u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CTRL_REG_SEQ1_CH1                 0x102u
#define RBA_IOEXTFSCSRV_T0_REGADDR_UNLOCK_REG_CH1                    0x103u
#define RBA_IOEXTFSCSRV_T0_REGADDR_START_CONFIG_REG_CH1              0x104u
#define RBA_IOEXTFSCSRV_T0_REGADDR_STATUS_REG_SEQ0_CH1               0x105u
#define RBA_IOEXTFSCSRV_T0_REGADDR_STATUS_REG_SEQ1_CH1               0x106u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CODE_WIDTH_CH1                    0x107u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CHECKSUM_H_CH1                    0x108u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CHECKSUM_L_CH1                    0x109u
#define RBA_IOEXTFSCSRV_T0_REGADDR_SEQ0_ENTRY_POINT_CH1              0x10Au
#define RBA_IOEXTFSCSRV_T0_REGADDR_SEQ1_ENTRY_POINT_CH1              0x10Bu
#define RBA_IOEXTFSCSRV_T0_REGADDR_DIAG_ROUTINE_ADDR_CH1             0x10Cu
#define RBA_IOEXTFSCSRV_T0_REGADDR_DRIVER_DISABLE_ROUTINE_ADDR_CH1   0x10Du
#define RBA_IOEXTFSCSRV_T0_REGADDR_SW_INTERRUPT_ROUTINE_ADDR_CH1     0x10Eu
#define RBA_IOEXTFSCSRV_T0_REGADDR_SEQ0_IRQ_STATUS_CH1               0x10Fu
#define RBA_IOEXTFSCSRV_T0_REGADDR_SEQ1_IRQ_STATUS_CH1               0x110u
#define RBA_IOEXTFSCSRV_T0_REGADDR_COUNTER34_PRESCALER_CH1           0x111u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CONTROL_REGISTER_SPLIT_CH1        0x112u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FLASH_ENABLE_CH2                  0x120u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CTRL_REG_SEQ0_CH2                 0x121u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CTRL_REG_SEQ1_CH2                 0x122u
#define RBA_IOEXTFSCSRV_T0_REGADDR_UNLOCK_REG_CH2                    0x123u
#define RBA_IOEXTFSCSRV_T0_REGADDR_START_CONFIG_REG_CH2              0x124u
#define RBA_IOEXTFSCSRV_T0_REGADDR_STATUS_REG_SEQ0_CH2               0x125u
#define RBA_IOEXTFSCSRV_T0_REGADDR_STATUS_REG_SEQ1_CH2               0x126u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CODE_WIDTH_CH2                    0x127u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CHECKSUM_H_CH2                    0x128u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CHECKSUM_L_CH2                    0x129u
#define RBA_IOEXTFSCSRV_T0_REGADDR_SEQ0_ENTRY_POINT_CH2              0x12Au
#define RBA_IOEXTFSCSRV_T0_REGADDR_SEQ1_ENTRY_POINT_CH2              0x12Bu
#define RBA_IOEXTFSCSRV_T0_REGADDR_DIAG_ROUTINE_ADDR_CH2             0x12Cu
#define RBA_IOEXTFSCSRV_T0_REGADDR_DRIVER_DISABLE_ROUTINE_ADDR_CH2   0x12Du
#define RBA_IOEXTFSCSRV_T0_REGADDR_SW_INTERRUPT_ROUTINE_ADDR_CH2     0x12Eu
#define RBA_IOEXTFSCSRV_T0_REGADDR_SEQ0_IRQ_STATUS_CH2               0x12Fu
#define RBA_IOEXTFSCSRV_T0_REGADDR_SEQ1_IRQ_STATUS_CH2               0x130u
#define RBA_IOEXTFSCSRV_T0_REGADDR_COUNTER34_PRESCALER_CH2           0x131u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CONTROL_REGISTER_SPLIT_CH2        0x132u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS1_DIAG_CONFIG1                  0x140u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS1_DIAG_CONFIG2                  0x141u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS1_OUTPUT_CONFIG                 0x142u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS2_DIAG_CONFIG1                  0x143u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS2_DIAG_CONFIG2                  0x144u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS2_OUTPUT_CONFIG                 0x145u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS3_DIAG_CONFIG1                  0x146u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS3_DIAG_CONFIG2                  0x147u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS3_OUTPUT_CONFIG                 0x148u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS4_DIAG_CONFIG1                  0x149u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS4_DIAG_CONFIG2                  0x14Au
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS4_OUTPUT_CONFIG                 0x14Bu
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS5_DIAG_CONFIG1                  0x14Cu
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS5_DIAG_CONFIG2                  0x14Du
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS5_OUTPUT_CONFIG                 0x14Eu
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS6_DIAG_CONFIG1                  0x14Fu
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS6_DIAG_CONFIG2                  0x150u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS6_OUTPUT_CONFIG                 0x151u
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS7_OUTPUT_CONFIG                 0x152u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS1_DIAG_CONFIG1                  0x153u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS1_DIAG_CONFIG2                  0x154u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS1_OUTPUT_CONFIG                 0x155u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS2_DIAG_CONFIG1                  0x156u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS2_DIAG_CONFIG2                  0x157u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS2_OUTPUT_CONFIG                 0x158u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS3_DIAG_CONFIG1                  0x159u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS3_DIAG_CONFIG2                  0x15Au
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS3_OUTPUT_CONFIG                 0x15Bu
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS4_DIAG_CONFIG1                  0x15Cu
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS4_DIAG_CONFIG2                  0x15Du
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS4_OUTPUT_CONFIG                 0x15Eu
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS5_DIAG_CONFIG1                  0x15Fu
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS5_DIAG_CONFIG2                  0x160u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS5_OUTPUT_CONFIG                 0x161u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ERR_SEQ0CH1_PART1                 0x162u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ERR_SEQ0CH1_PART2                 0x163u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ERR_SEQ1CH1_PART1                 0x164u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ERR_SEQ1CH1_PART2                 0x165u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ERR_SEQ0CH2_PART1                 0x166u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ERR_SEQ0CH2_PART2                 0x167u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ERR_SEQ1CH2_PART1                 0x168u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ERR_SEQ1CH2_PART2                 0x169u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FW_EXT_REQ                        0x16Au
#define RBA_IOEXTFSCSRV_T0_REGADDR_DIAGNOSIS_OPTION                  0x16Bu
#define RBA_IOEXTFSCSRV_T0_REGADDR_FBK_SENS_SEQ0_CH1                 0x180u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FBK_SENS_SEQ1_CH1                 0x181u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FBK_SENS_SEQ0_CH2                 0x182u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FBK_SENS_SEQ1_CH2                 0x183u
#define RBA_IOEXTFSCSRV_T0_REGADDR_OUT_ACC_SEQ0_CH1                  0x184u
#define RBA_IOEXTFSCSRV_T0_REGADDR_OUT_ACC_SEQ1_CH1                  0x185u
#define RBA_IOEXTFSCSRV_T0_REGADDR_OUT_ACC_SEQ0_CH2                  0x186u
#define RBA_IOEXTFSCSRV_T0_REGADDR_OUT_ACC_SEQ1_CH2                  0x187u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CUR_BLOCK_ACCESS_PART1            0x188u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CUR_BLOCK_ACCESS_PART2            0x189u
#define RBA_IOEXTFSCSRV_T0_REGADDR_VDS_THRESHOLD_HS                  0x18Au
#define RBA_IOEXTFSCSRV_T0_REGADDR_VSRC_THRESHOLD_HS                 0x18Bu
#define RBA_IOEXTFSCSRV_T0_REGADDR_VDS_THRESHOLD_LS_PART1            0x18Cu
#define RBA_IOEXTFSCSRV_T0_REGADDR_VDS_THRESHOLD_LS_PART2            0x18Du
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS_SLEWRATE                       0x18Eu
#define RBA_IOEXTFSCSRV_T0_REGADDR_LS_SLEWRATE                       0x18Fu
#define RBA_IOEXTFSCSRV_T0_REGADDR_OFFSET_COMPENSATION1              0x190u
#define RBA_IOEXTFSCSRV_T0_REGADDR_OFFSET_COMPENSATION2              0x191u
#define RBA_IOEXTFSCSRV_T0_REGADDR_OFFSET_COMPENSATION3              0x192u
#define RBA_IOEXTFSCSRV_T0_REGADDR_OFFSET_COMPENSATION4              0x193u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ADC1_RESULT                       0x194u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ADC2_RESULT                       0x195u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ADC3_RESULT                       0x196u
#define RBA_IOEXTFSCSRV_T0_REGADDR_ADC4_RESULT                       0x197u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CURRENT_FILTER12                  0x198u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CURRENT_FILTER34L                 0x199u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CURRENT_FILTER4H4NEG              0x19Au
#define RBA_IOEXTFSCSRV_T0_REGADDR_BOOST_DAC                         0x19Bu
#define RBA_IOEXTFSCSRV_T0_REGADDR_BOOST_DAC_ACCESS                  0x19Cu
#define RBA_IOEXTFSCSRV_T0_REGADDR_BOOST_FILTER                      0x19Du
#define RBA_IOEXTFSCSRV_T0_REGADDR_DAC1_VALUE                        0x19Eu
#define RBA_IOEXTFSCSRV_T0_REGADDR_DAC2_VALUE                        0x19Fu
#define RBA_IOEXTFSCSRV_T0_REGADDR_DAC3_VALUE                        0x1A0u
#define RBA_IOEXTFSCSRV_T0_REGADDR_DAC4L_VALUE                       0x1A1u
#define RBA_IOEXTFSCSRV_T0_REGADDR_DAC4H_VALUE                       0x1A2u
#define RBA_IOEXTFSCSRV_T0_REGADDR_DAC4NEG_VALUE                     0x1A3u
#define RBA_IOEXTFSCSRV_T0_REGADDR_BIAS_CONFIG                       0x1A4u
#define RBA_IOEXTFSCSRV_T0_REGADDR_BOOTSTRAP_CHARGED                 0x1A5u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS12_LS_ACT                       0x1A6u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS34_LS_ACT                       0x1A7u
#define RBA_IOEXTFSCSRV_T0_REGADDR_HS5_LS_ACT                        0x1A8u
#define RBA_IOEXTFSCSRV_T0_REGADDR_DAC_SETTLING_TIME                 0x1A9u
#define RBA_IOEXTFSCSRV_T0_REGADDR_OA_OUT1_CONFIG                    0x1AAu
#define RBA_IOEXTFSCSRV_T0_REGADDR_OA_OUT2_CONFIG                    0x1ABu
#define RBA_IOEXTFSCSRV_T0_REGADDR_MEAS_FUNC1                        0x1ACu
#define RBA_IOEXTFSCSRV_T0_REGADDR_MEAS_FUNC2                        0x1ADu
#define RBA_IOEXTFSCSRV_T0_REGADDR_CLOCK_PRESCALER                   0x1C0u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FLAGS_DIRECTION                   0x1C1u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FLAGS_POLARITY                    0x1C2u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FLAGS_SOURCE                      0x1C3u
#define RBA_IOEXTFSCSRV_T0_REGADDR_OFFSET_COMPENSATION_PRESCALER     0x1C4u
#define RBA_IOEXTFSCSRV_T0_REGADDR_DRIVER_CONFIG                     0x1C5u
#define RBA_IOEXTFSCSRV_T0_REGADDR_PLL_CONFIG                        0x1C6u
#define RBA_IOEXTFSCSRV_T0_REGADDR_BACKUP_CLOCK_STATUS               0x1C7u
#define RBA_IOEXTFSCSRV_T0_REGADDR_SPI_CONFIG                        0x1C8u
#define RBA_IOEXTFSCSRV_T0_REGADDR_CIPHER_CONFIG                     0x1C9u
#define RBA_IOEXTFSCSRV_T0_REGADDR_TRACE_START                       0x1CAu
#define RBA_IOEXTFSCSRV_T0_REGADDR_TRACE_STOP                        0x1CBu
#define RBA_IOEXTFSCSRV_T0_REGADDR_TRACE_CONFIG                      0x1CCu
#define RBA_IOEXTFSCSRV_T0_REGADDR_DEVICE_LOCK                       0x1CDu
#define RBA_IOEXTFSCSRV_T0_REGADDR_RESET_BEHAVIOUR                   0x1CEu
#define RBA_IOEXTFSCSRV_T0_REGADDR_DEVICE_UNLOCK                     0x1CFu
#define RBA_IOEXTFSCSRV_T0_REGADDR_GLOBAL_RESET_CODE_PART_1          0x1D0u
#define RBA_IOEXTFSCSRV_T0_REGADDR_GLOBAL_RESET_CODE_PART_2          0x1D1u
#define RBA_IOEXTFSCSRV_T0_REGADDR_DRIVER_STATUS                     0x1D2u
#define RBA_IOEXTFSCSRV_T0_REGADDR_SPI_ERROR_CODE                    0x1D3u
#define RBA_IOEXTFSCSRV_T0_REGADDR_INTERRUPT_REGISTER                0x1D4u
#define RBA_IOEXTFSCSRV_T0_REGADDR_IDENTIFIER_REVISION               0x1D5u
#define RBA_IOEXTFSCSRV_T0_REGADDR_RESET_SOURCE                      0x1D6u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FUSE_STATE                        0x1D7u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FUSE_ADDRESS                      0x1D8u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FUSE_MIRROR_ADDRESS               0x1D9u
#define RBA_IOEXTFSCSRV_T0_REGADDR_FUSE_DATA                         0x1DAu
#define RBA_IOEXTFSCSRV_T0_REGADDR_FUSE_CELL_PARAM                   0x1DBu
#define RBA_IOEXTFSCSRV_T0_REGADDR_BIST_INTERFACE                    0x1DCu
#define RBA_IOEXTFSCSRV_T0_REGADDR_TEST_REG1                         0x1DDu
#define RBA_IOEXTFSCSRV_T0_REGADDR_TEST_REG2                         0x1DEu

#define RBA_IOEXTFSCSRV_P0_NUM_REGMON  89                                                            
                                                                                                                               
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                            
#include "rba_IoExtFscSrv_MemMap.h"                                                                                          
extern const rba_IoExtFscSrv_RegMonC_tst  rba_IoExtFscSrv_P0_RegMon_cast[RBA_IOEXTFSCSRV_P0_NUM_REGMON];
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                                             
#include "rba_IoExtFscSrv_MemMap.h"                                                                                          
                                                                                                                               
/*------------------------------------------------------------------------------*/
/* Register Init Values for                                                     */
/* Config Set  [P0][rba_IoExtFscSrv_ConfigSet_4Cyl]       */
/* Device      [D0]                                                    */
/* Device Type [T0]       */
/*------------------------------------------------------------------------------*/
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FLASH_ENABLE_CH1                      0x001Au
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CTRL_REG_SEQ0_CH1                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CTRL_REG_SEQ1_CH1                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_UNLOCK_REG_CH1                        0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_START_CONFIG_REG_CH1                  0x3303u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_STATUS_REG_SEQ0_CH1                   0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_STATUS_REG_SEQ1_CH1                   0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CODE_WIDTH_CH1                        0x02A2u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CHECKSUM_H_CH1                        0xAD45u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CHECKSUM_L_CH1                        0xCCCEu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ0_ENTRY_POINT_CH1                  0x0035u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ1_ENTRY_POINT_CH1                  0x0035u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DIAG_ROUTINE_ADDR_CH1                 0x069Au
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DRIVER_DISABLE_ROUTINE_ADDR_CH1       0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SW_INTERRUPT_ROUTINE_ADDR_CH1         0xA041u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ0_IRQ_STATUS_CH1                   0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ1_IRQ_STATUS_CH1                   0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_COUNTER34_PRESCALER_CH1               0x0F0Fu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CONTROL_REGISTER_SPLIT_CH1            0x0003u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FLASH_ENABLE_CH2                      0x001Au
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CTRL_REG_SEQ0_CH2                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CTRL_REG_SEQ1_CH2                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_UNLOCK_REG_CH2                        0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_START_CONFIG_REG_CH2                  0x1010u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_STATUS_REG_SEQ0_CH2                   0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_STATUS_REG_SEQ1_CH2                   0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CODE_WIDTH_CH2                        0x01B1u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CHECKSUM_H_CH2                        0x1BE6u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CHECKSUM_L_CH2                        0x38D0u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ0_ENTRY_POINT_CH2                  0x0011u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ1_ENTRY_POINT_CH2                  0x0145u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DIAG_ROUTINE_ADDR_CH2                 0x0006u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DRIVER_DISABLE_ROUTINE_ADDR_CH2       0x0043u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SW_INTERRUPT_ROUTINE_ADDR_CH2         0x0084u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ0_IRQ_STATUS_CH2                   0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SEQ1_IRQ_STATUS_CH2                   0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_COUNTER34_PRESCALER_CH2               0x0F00u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CONTROL_REGISTER_SPLIT_CH2            0x0003u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS1_DIAG_CONFIG1                      0x212Cu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS1_DIAG_CONFIG2                      0x0008u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS1_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS2_DIAG_CONFIG1                      0x212Cu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS2_DIAG_CONFIG2                      0x0008u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS2_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS3_DIAG_CONFIG1                      0x212Cu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS3_DIAG_CONFIG2                      0x0008u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS3_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS4_DIAG_CONFIG1                      0x212Cu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS4_DIAG_CONFIG2                      0x0008u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS4_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS5_DIAG_CONFIG1                      0x212Cu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS5_DIAG_CONFIG2                      0x0008u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS5_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS6_DIAG_CONFIG1                      0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS6_DIAG_CONFIG2                      0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS6_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS7_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS1_DIAG_CONFIG1                      0x2120u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS1_DIAG_CONFIG2                      0x0008u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS1_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS2_DIAG_CONFIG1                      0x212Au
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS2_DIAG_CONFIG2                      0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS2_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS3_DIAG_CONFIG1                      0x2120u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS3_DIAG_CONFIG2                      0x0008u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS3_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS4_DIAG_CONFIG1                      0x212Au
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS4_DIAG_CONFIG2                      0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS4_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS5_DIAG_CONFIG1                      0x2120u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS5_DIAG_CONFIG2                      0x0008u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS5_OUTPUT_CONFIG                     0x001Eu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ0CH1_PART1                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ0CH1_PART2                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ1CH1_PART1                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ1CH1_PART2                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ0CH2_PART1                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ0CH2_PART2                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ1CH2_PART1                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ERR_SEQ1CH2_PART2                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FW_EXT_REQ                            0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DIAGNOSIS_OPTION                      0x0001u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FBK_SENS_SEQ0_CH1                     0x0C0Fu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FBK_SENS_SEQ1_CH1                     0x60F0u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FBK_SENS_SEQ0_CH2                     0x1300u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FBK_SENS_SEQ1_CH2                     0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OUT_ACC_SEQ0_CH1                      0x0063u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OUT_ACC_SEQ1_CH1                      0x030Cu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OUT_ACC_SEQ0_CH2                      0x0090u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OUT_ACC_SEQ1_CH2                      0x0800u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CUR_BLOCK_ACCESS_PART1                0x0359u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CUR_BLOCK_ACCESS_PART2                0x0304u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_VDS_THRESHOLD_HS                      0x375Du
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_VSRC_THRESHOLD_HS                     0x6D75u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_VDS_THRESHOLD_LS_PART1                0x36DBu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_VDS_THRESHOLD_LS_PART2                0x0005u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS_SLEWRATE                           0x03BBu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_LS_SLEWRATE                           0x4FFFu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OFFSET_COMPENSATION1                  0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OFFSET_COMPENSATION2                  0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OFFSET_COMPENSATION3                  0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OFFSET_COMPENSATION4                  0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ADC1_RESULT                           0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ADC2_RESULT                           0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ADC3_RESULT                           0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_ADC4_RESULT                           0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CURRENT_FILTER12                      0x0965u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CURRENT_FILTER34L                     0x0965u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CURRENT_FILTER4H4NEG                  0x0965u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_BOOST_DAC                             0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_BOOST_DAC_ACCESS                      0x0008u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_BOOST_FILTER                          0x112Bu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC1_VALUE                            0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC2_VALUE                            0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC3_VALUE                            0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC4L_VALUE                           0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC4H_VALUE                           0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC4NEG_VALUE                         0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_BIAS_CONFIG                           0x0090u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_BOOTSTRAP_CHARGED                     0x001Fu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS12_LS_ACT                           0x0303u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS34_LS_ACT                           0x1818u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_HS5_LS_ACT                            0x0004u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DAC_SETTLING_TIME                     0x000Au
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OA_OUT1_CONFIG                        0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OA_OUT2_CONFIG                        0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_MEAS_FUNC1                            0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_MEAS_FUNC2                            0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CLOCK_PRESCALER                       0x0003u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FLAGS_DIRECTION                       0x1FFFu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FLAGS_POLARITY                        0x00F8u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FLAGS_SOURCE                          0x1007u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_OFFSET_COMPENSATION_PRESCALER         0x0047u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DRIVER_CONFIG                         0x2601u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_PLL_CONFIG                            0x0003u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_BACKUP_CLOCK_STATUS                   0x0086u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SPI_CONFIG                            0x0061u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_CIPHER_CONFIG                         0x0001u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_TRACE_START                           0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_TRACE_STOP                            0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_TRACE_CONFIG                          0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DEVICE_LOCK                           0x0001u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_RESET_BEHAVIOUR                       0x01EFu
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DEVICE_UNLOCK                         0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_GLOBAL_RESET_CODE_PART_1              0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_GLOBAL_RESET_CODE_PART_2              0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_DRIVER_STATUS                         0x0020u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_SPI_ERROR_CODE                        0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_INTERRUPT_REGISTER                    0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_IDENTIFIER_REVISION                   0x9D00u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_RESET_SOURCE                          0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FUSE_STATE                            0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FUSE_ADDRESS                          0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FUSE_MIRROR_ADDRESS                   0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FUSE_DATA                             0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_FUSE_CELL_PARAM                       0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_BIST_INTERFACE                        0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_TEST_REG1                             0x0000u
#define  RBA_IOEXTFSCSRV_REGINI_P0_D0_TEST_REG2                             0x0000u

                                                                                 
                                                                                                     

                                                                                
                                                                                                     
/*-----------------------------------------------------------------------------------------*/
/*  SPI Ram buffer                                                                         */
/*-----------------------------------------------------------------------------------------*/
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Clk_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Clk_00_MaxLen 4u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Co1_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Co1_00_MaxLen 677u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Co2_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Co2_00_MaxLen 436u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_Rx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_Tx_auo[rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Dve_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Dve_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Dve_00_Rx_auo[rba_IoExtFscSrv_D0_Dve_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Exe_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Exe_00_Rx_auo[rba_IoExtFscSrv_D0_Exe_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Exe_01_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Exe_01_Rx_auo[rba_IoExtFscSrv_D0_Exe_01_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Exe_02_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Exe_02_Rx_auo[rba_IoExtFscSrv_D0_Exe_02_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_03 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Exe_03_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Exe_03_Rx_auo[rba_IoExtFscSrv_D0_Exe_03_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_04 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Exe_04_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Exe_04_Rx_auo[rba_IoExtFscSrv_D0_Exe_04_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Exe_05 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Exe_05_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Exe_05_Rx_auo[rba_IoExtFscSrv_D0_Exe_05_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_MaxLen 5u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_MaxLen 7u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_MaxLen 32u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_MaxLen 17u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_MaxLen 7u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_MaxLen 5u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Rx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Tx_auo[rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Isr_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Isr_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Isr_00_Rx_auo[rba_IoExtFscSrv_D0_Isr_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Isr_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Isr_01_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Isr_01_Rx_auo[rba_IoExtFscSrv_D0_Isr_01_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Isr_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Isr_02_MaxLen 6u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Isr_02_Rx_auo[rba_IoExtFscSrv_D0_Isr_02_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Isr_03 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Isr_03_MaxLen 4u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Isr_03_Rx_auo[rba_IoExtFscSrv_D0_Isr_03_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_MaxLen 16u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_MaxLen 5u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_MaxLen 3u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_MaxLen 5u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_MaxLen 16u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_MaxLen 5u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_MaxLen 3u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_MaxLen 5u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_Rx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_Tx_auo[rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_RegMon_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_RegMon_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_RegMon_00_Rx_auo[rba_IoExtFscSrv_D0_RegMon_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_RegMon_00_Tx_auo[rba_IoExtFscSrv_D0_RegMon_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Reg_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Reg_00_MaxLen 10u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Reg_00_Rx_auo[rba_IoExtFscSrv_D0_Reg_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Reg_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Reg_01_MaxLen 8u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Reg_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Reg_02_MaxLen 6u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Reg_03 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Reg_03_MaxLen 3u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Reg_04 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Reg_04_MaxLen 138u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St1_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_St1_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_St1_00_Tx_auo[rba_IoExtFscSrv_D0_St1_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St1_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_St1_01_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_St1_01_Rx_auo[rba_IoExtFscSrv_D0_St1_01_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_St1_01_Tx_auo[rba_IoExtFscSrv_D0_St1_01_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St1_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_St1_02_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_St1_02_Tx_auo[rba_IoExtFscSrv_D0_St1_02_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St2_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_St2_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_St2_00_Tx_auo[rba_IoExtFscSrv_D0_St2_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St2_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_St2_01_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_St2_01_Rx_auo[rba_IoExtFscSrv_D0_St2_01_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_St2_01_Tx_auo[rba_IoExtFscSrv_D0_St2_01_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_St2_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_St2_02_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_St2_02_Tx_auo[rba_IoExtFscSrv_D0_St2_02_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Sta_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Sta_00_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Sta_00_Rx_auo[rba_IoExtFscSrv_D0_Sta_00_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Sta_00_Tx_auo[rba_IoExtFscSrv_D0_Sta_00_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Sta_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Sta_01_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Sta_01_Rx_auo[rba_IoExtFscSrv_D0_Sta_01_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Sta_01_Tx_auo[rba_IoExtFscSrv_D0_Sta_01_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Sta_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Sta_02_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Sta_02_Rx_auo[rba_IoExtFscSrv_D0_Sta_02_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Sta_02_Tx_auo[rba_IoExtFscSrv_D0_Sta_02_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Sta_03 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Sta_03_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Sta_03_Rx_auo[rba_IoExtFscSrv_D0_Sta_03_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Sta_03_Tx_auo[rba_IoExtFscSrv_D0_Sta_03_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Sta_04 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Sta_04_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Sta_04_Rx_auo[rba_IoExtFscSrv_D0_Sta_04_MaxLen] );  
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Sta_04_Tx_auo[rba_IoExtFscSrv_D0_Sta_04_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_00 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Ver_00_MaxLen 2u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_01 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Ver_01_MaxLen 2u
RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern       Spi_DataType, rba_IoExtFscSrv_D0_Ver_01_Rx_auo[rba_IoExtFscSrv_D0_Ver_01_MaxLen] );  
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_02 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Ver_02_MaxLen 2u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_03 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Ver_03_MaxLen 2u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_04 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Ver_04_MaxLen 2u
/*--- used by Spi Channel:rba_IoExtFscSrv_D0_Ver_05 for config set Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl */
#define rba_IoExtFscSrv_D0_Ver_05_MaxLen 2u

/* -------------------------------------------------------------------------------------- */ 
/* Method enum used for all config sets                                                   */ 
/* ---------------------------------------------------------------------------------------*/ 
typedef enum                                                                                 
{                                                                                            
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_READ_DIAG                             =   0, 
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_READ_GET                              =   1, 
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_ACT                        =   2, 
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_CHRGCURR                   =   3, 
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_PWMCHRGTMACT               =   4, 
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT             =   5, 
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_INIT_SETPNTVOLT                 =   6, 
    RBA_IOEXTFSCSRV_METHODID_DCDC_D0_WRITE_SET                             =   7, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETBANKPARA               =   8, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA               =   9, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0     =  10, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0     =  11, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG              =  12, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER              =  13, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0            =  14, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETBANKPARA               =  15, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETCTRLREG                =  16, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA               =  17, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0     =  18, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0     =  19, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETBANKPARA               =  20, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA               =  21, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG              =  22, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER              =  23, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_SETBANKPARA               =  24, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_SETCTRLREG                =  25, 
    RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA               =  26, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIINITHEX                               =  27, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDIAG                                =  28, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDSETN                               =  29, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDSETR                               =  30, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDPARA                                =  31, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDRAM                                 =  32, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDSTATUSREG                           =  33, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDIAG                                =  34, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDSETN                               =  35, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDSETR                               =  36, 
    RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRPARA                                =  37, 
    RBA_IOEXTFSCSRV_METHODID_INVALID                                       =  38  
} rba_IoExtFscSrv_MethodId_ten;  

#define RBA_IOEXTFSCSRV_ALL_MAX_METHOD 37   
#define RBA_IOEXTFSCSRV_ALL_NUM_METHOD 38   
#define RBA_IOEXTFSCSRV_P0_MAX_METHOD 37
#define RBA_IOEXTFSCSRV_P0_NUM_METHOD 38

#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                            
#include "rba_IoExtFscSrv_MemMap.h"                                                                                          
extern const rba_IoExtFscSrv_MethodC_tst  rba_IoExtFscSrv_P0_Method_cast[RBA_IOEXTFSCSRV_P0_NUM_METHOD];
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                                             
#include "rba_IoExtFscSrv_MemMap.h"                                                                                        

#define  RBA_IOEXTFSCSRV_START_SEC_CODE              
#include "rba_IoExtFscSrv_MemMap.h"                
extern Std_ReturnType rba_IoExtFscSrv_P0_D0_SetupSpiEb(void); 
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE             
#include "rba_IoExtFscSrv_MemMap.h"            

/*-----------------------------------------------------------------------------------------*/
/*  SPI related stuff of Cfg: [0]rba_IoExtFscSrv_ConfigSet_4Cyl      */
/*-----------------------------------------------------------------------------------------*/

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Clk[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Clk_00_Len 4u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Clk_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Clk_00_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Co1[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Co1_00_Len 677u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Co1_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Co1_00_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Co2[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Co2_00_Len 436u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Co2_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Co2_00_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_READ_DIAG[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_DIAG_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_READ_GET[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_GET_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_INIT_ACT[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_ACT_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_INIT_CHRGCURR[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_INIT_PWMCHRGTMACT[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_INIT_SETPNTVOLT[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:DCDC_D0_WRITE_SET[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_SET_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Dve[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Dve_00_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Dve_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Dve_00_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[1/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Exe_00_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Exe_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_00_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[2/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Exe_01_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Exe_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_01_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[3/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Exe_02_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Exe_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_02_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[4/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Exe_03_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Exe_03_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_03_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[5/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Exe_04_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Exe_04_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_04_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Exe[6/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Exe_05_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Exe_05_Tx_cauo[rba_IoExtFscSrv_P0_D0_Exe_05_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETBANKPARA[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETDIAGDATA[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_Len 5u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_Len 7u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETSTATUSREG[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_GETTICOUNTER[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0[1/2]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_Len 32u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0[2/2]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_Len 17u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_SETBANKPARA[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_SETCTRLREG[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_SETDIAGDATA[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_Len 7u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_GETBANKPARA[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_GETDIAGDATA[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_Len 5u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_GETSTATUSREG[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_GETTICOUNTER[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_SETBANKPARA[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_SETCTRLREG[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:FSCINJS_DEV0CH1SEQ1_SETDIAGDATA[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Isr[1/4]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Isr_00_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Isr_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Isr_00_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Isr[2/4]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Isr_01_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Isr_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_Isr_01_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Isr[3/4]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Isr_02_Len 6u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Isr_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_Isr_02_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Isr[4/4]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Isr_03_Len 4u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Isr_03_Tx_cauo[rba_IoExtFscSrv_P0_D0_Isr_03_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIINITHEX[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIINITHEX_00_Len 16u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDDIAG[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDIAG_00_Len 5u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDDSETN[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETN_00_Len 3u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDDSETR[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETR_00_Len 5u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDPARA[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIRDPARA_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDRAM[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIRDRAM_00_Len 16u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIRDSTATUSREG[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIRDSTATUSREG_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIWRDIAG[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDIAG_00_Len 5u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIWRDSETN[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETN_00_Len 3u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIWRDSETR[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETR_00_Len 5u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:QCV0_SPIWRPARA[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_QCV0_SPIWRPARA_00_Len 2u

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Reg[1/5]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Reg_00_Len 10u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Reg_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Reg_00_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Reg[2/5]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Reg_01_Len 8u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Reg_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_Reg_01_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Reg[3/5]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Reg_02_Len 6u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Reg_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_Reg_02_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Reg[4/5]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Reg_03_Len 3u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Reg_03_Tx_cauo[rba_IoExtFscSrv_P0_D0_Reg_03_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Reg[5/5]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Reg_04_Len 138u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Reg_04_Tx_cauo[rba_IoExtFscSrv_P0_D0_Reg_04_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:RegMon[1/1]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_RegMon_00_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_RegMon_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_RegMon_00_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St1[1/3]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_St1_00_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_St1_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_St1_00_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St1[2/3]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_St1_01_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_St1_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_St1_01_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St1[3/3]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_St1_02_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_St1_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_St1_02_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St2[1/3]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_St2_00_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_St2_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_St2_00_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St2[2/3]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_St2_01_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_St2_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_St2_01_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:St2[3/3]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_St2_02_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_St2_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_St2_02_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Sta[1/5]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Sta_00_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_Sta_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Sta_00_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Sta[2/5]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Sta_01_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_Sta_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_Sta_01_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Sta[3/5]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Sta_02_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_Sta_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_Sta_02_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Sta[4/5]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Sta_03_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_Sta_03_Tx_cauo[rba_IoExtFscSrv_P0_D0_Sta_03_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Sta[5/5]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Sta_04_Len 2u
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                     
#include "rba_IoExtFscSrv_MemMap.h"                                   
extern const Spi_DataType rba_IoExtFscSrv_P0_D0_Sta_04_Tx_cauo[rba_IoExtFscSrv_P0_D0_Sta_04_Len]; 
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                      
#include "rba_IoExtFscSrv_MemMap.h"                                   

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[1/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Ver_00_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Ver_00_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_00_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[2/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Ver_01_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Ver_01_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_01_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[3/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Ver_02_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Ver_02_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_02_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[4/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Ver_03_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Ver_03_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_03_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[5/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Ver_04_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Ver_04_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_04_Len] );

/*---Cfg:[0]rba_IoExtFscSrv_ConfigSet_4Cyl---Device:0---Sequence:Ver[6/6]---------------------------------------------*/
#define rba_IoExtFscSrv_P0_D0_Ver_05_Len 2u
RBA_MEMLAY_USE_RAM_DMA_CONST( extern const Spi_DataType, rba_IoExtFscSrv_P0_D0_Ver_05_Tx_cauo[rba_IoExtFscSrv_P0_D0_Ver_05_Len] );

/*-----------------------------------------------------------------------------------------*/
/*  Channel control structs                                                                */
/*-----------------------------------------------------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                 
#include "rba_IoExtFscSrv_MemMap.h"                               
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Clk_00_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Co1_00_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Co2_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_DIAG_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_DCDC_D0_READ_GET_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_ACT_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_DCDC_D0_WRITE_SET_00_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Dve_00_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Exe_00_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Exe_01_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Exe_02_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Exe_03_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Exe_04_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Exe_05_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Isr_00_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Isr_01_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Isr_02_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Isr_03_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIINITHEX_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDIAG_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETN_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIRDDSETR_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIRDPARA_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIRDRAM_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIRDSTATUSREG_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDIAG_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETN_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIWRDSETR_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_QCV0_SPIWRPARA_00_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Reg_00_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Reg_01_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Reg_02_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Reg_03_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Reg_04_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_RegMon_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_St1_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_St1_01_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_St1_02_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_St2_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_St2_01_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_St2_02_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_Sta_00_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_Sta_01_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_Sta_02_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_Sta_03_cs;          
extern const rba_IoExtFscSrv_RamCh_tst rba_IoExtFscSrv_P0_D0_Sta_04_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Ver_00_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Ver_01_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Ver_02_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Ver_03_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Ver_04_cs;          
extern const rba_IoExtFscSrv_RomCh_tst rba_IoExtFscSrv_P0_D0_Ver_05_cs;          
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED 
#include "rba_IoExtFscSrv_MemMap.h"            

#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                         
#include "rba_IoExtFscSrv_MemMap.h"                                                                                       
extern const rba_IoExtFscSrv_ChannelC_tst  rba_IoExtFscSrv_P0_D0_Channel_cast[RBA_IOEXTFSCSRV_P0_D0_NUM_CHA];
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                                          
#include "rba_IoExtFscSrv_MemMap.h"                                                                                     

#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                                          
#include "rba_IoExtFscSrv_MemMap.h"                                                                                        
extern const rba_IoExtFscSrv_DeviceC_tst  rba_IoExtFscSrv_P0_Device_cast[RBA_IOEXTFSCSRV_P0_NUM_DEV];
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                                           
#include "rba_IoExtFscSrv_MemMap.h"                                                                                      

#define RBA_IOEXTFSCSRV_START_SEC_VAR_CLEARED_UNSPECIFIED                               
#include "rba_IoExtFscSrv_MemMap.h"                                                   
extern rba_IoExtFscSrv_Channel_tst  rba_IoExtFscSrv_D0_Channel_ast[];          
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED                                
#include "rba_IoExtFscSrv_MemMap.h"                                                 

/*-----------------------------------------------------------------------------------------*/
/*  Callbacks                                                                              */
/*-----------------------------------------------------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                                  
#include "rba_IoExtFscSrv_MemMap.h"                                                        
extern void rba_IoExtFscSrv_Clb0_wrapper(void); 
extern void rba_IoExtFscSrv_Clb1_wrapper(void); 
extern void rba_IoExtFscSrv_Clb2_wrapper(void); 
extern void rba_IoExtFscSrv_Clb3_wrapper(void); 
extern void rba_IoExtFscSrv_Clb4_wrapper(void); 
extern void rba_IoExtFscSrv_Clb5_wrapper(void); 
extern void rba_IoExtFscSrv_Clb6_wrapper(void); 
extern void rba_IoExtFscSrv_Clb7_wrapper(void); 
extern void rba_IoExtFscSrv_Clb8_wrapper(void); 
extern void rba_IoExtFscSrv_Clb9_wrapper(void); 
extern void rba_IoExtFscSrv_Clb10_wrapper(void); 
extern void rba_IoExtFscSrv_Clb11_wrapper(void); 
extern void rba_IoExtFscSrv_Clb12_wrapper(void); 
extern void rba_IoExtFscSrv_Clb13_wrapper(void); 
extern void rba_IoExtFscSrv_Clb14_wrapper(void); 
extern void rba_IoExtFscSrv_Clb15_wrapper(void); 
extern void rba_IoExtFscSrv_Clb16_wrapper(void); 
extern void rba_IoExtFscSrv_Clb17_wrapper(void); 
extern void rba_IoExtFscSrv_Clb18_wrapper(void); 
extern void rba_IoExtFscSrv_Clb19_wrapper(void); 
extern void rba_IoExtFscSrv_Clb20_wrapper(void); 
extern void rba_IoExtFscSrv_Clb21_wrapper(void); 
extern void rba_IoExtFscSrv_Clb22_wrapper(void); 
extern void rba_IoExtFscSrv_Clb23_wrapper(void); 
extern void rba_IoExtFscSrv_Clb24_wrapper(void); 
extern void rba_IoExtFscSrv_Clb25_wrapper(void); 
extern void rba_IoExtFscSrv_Clb26_wrapper(void); 
extern void rba_IoExtFscSrv_Clb27_wrapper(void); 
extern void rba_IoExtFscSrv_Clb28_wrapper(void); 
extern void rba_IoExtFscSrv_Clb29_wrapper(void); 
extern void rba_IoExtFscSrv_Clb30_wrapper(void); 
extern void rba_IoExtFscSrv_Clb31_wrapper(void); 
extern void rba_IoExtFscSrv_Clb32_wrapper(void); 
extern void rba_IoExtFscSrv_Clb33_wrapper(void); 
extern void rba_IoExtFscSrv_Clb34_wrapper(void); 
extern void rba_IoExtFscSrv_Clb35_wrapper(void); 
extern void rba_IoExtFscSrv_Clb36_wrapper(void); 
extern void rba_IoExtFscSrv_Clb37_wrapper(void); 
extern void rba_IoExtFscSrv_Clb38_wrapper(void); 
extern void rba_IoExtFscSrv_Clb39_wrapper(void); 
extern void rba_IoExtFscSrv_Clb40_wrapper(void); 
extern void rba_IoExtFscSrv_Clb41_wrapper(void); 
#define RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST         
#include "rba_IoExtFscSrv_MemMap.h"            

/*-----------------------------------------------------------------------------------------*/
/*  Interrupt related routines                                                             */
/*-----------------------------------------------------------------------------------------*/
#define RBA_IOEXTFSCSRV_START_SEC_CONST_UNSPECIFIED                                                      
#include "rba_IoExtFscSrv_MemMap.h"                                                                    
extern const rba_IoExtFscSrv_IsrCallbackC_tst  rba_IoExtFscSrv_P0_D0_IsrCallback_cs;
#define RBA_IOEXTFSCSRV_STOP_SEC_CONST_UNSPECIFIED                                                       
#include "rba_IoExtFscSrv_MemMap.h"                                                                  

#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                        
#include "rba_IoExtFscSrv_MemMap.h"                                               
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST          
#include "rba_IoExtFscSrv_MemMap.h"              

#define  RBA_IOEXTFSCSRV_START_SEC_CODE                                              
#include "rba_IoExtFscSrv_MemMap.h"                                                
Std_ReturnType rba_IoExtFscSrv_D0_Isr_Ini(void);                                                
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE                                               
#include "rba_IoExtFscSrv_MemMap.h"                                              

#define  RBA_IOEXTFSCSRV_START_SEC_CODE_FAST                                       
#include "rba_IoExtFscSrv_MemMap.h"                                              
extern void rba_IoExtFscSrv_D0_Isr_Proc(void);                                                
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE_FAST                                        
#include "rba_IoExtFscSrv_MemMap.h"                                            

                                                                                      
                                                                                                     
/* RBA_IOEXTFSCSRV_PBCFG_H */                                                                        
#endif                                                                                               
