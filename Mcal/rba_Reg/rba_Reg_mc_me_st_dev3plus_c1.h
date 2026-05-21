/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_MC_ME_ST_DEV3PLUS_C1_H
#define RBA_MC_ME_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MC_ME_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MC_ME on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 GS;                                              //[0xF7FB8000] : Global Status Register
    volatile uint32 MCTL;                                            //[0xF7FB8004] : Mode Control Register
    volatile uint32 ME;                                              //[0xF7FB8008] : Mode Enable Register
    volatile uint32 IS;                                              //[0xF7FB800C] : Interrupt Status Register
    volatile uint32 IM;                                              //[0xF7FB8010] : Interrupt Mask Register
    volatile uint32 IMTS;                                            //[0xF7FB8014] : Invalid Mode Transition Status Register
    volatile uint32 DMTS;                                            //[0xF7FB8018] : Debug Mode Transition Status Register
    volatile uint32 RESERVED0[1];                                    //[0xF7FB801C...0xF7FB801F] : reserved space
    volatile uint32 RESET_MC;                                        //[0xF7FB8020] : RESET Mode Configuration Register
    volatile uint32 TEST_MC;                                         //[0xF7FB8024] : TEST Mode Configuration Register
    volatile uint32 SAFE_MC;                                         //[0xF7FB8028] : SAFE Mode Configuration Register
    volatile uint32 DRUN_MC;                                         //[0xF7FB802C] : DRUN Mode Configuration Register
    volatile uint32 RUN_MC[4];                                       //[0xF7FB8030...0xF7FB803C] : RUN Mode Configuration Register
    volatile uint32 HALT_MC;                                         //[0xF7FB8040] : HALT0 Mode Configuration Register
    volatile uint32 RESERVED1[1];                                    //[0xF7FB8044...0xF7FB8047] : reserved space
    volatile uint32 STOP_MC;                                         //[0xF7FB8048] : STOP0 Mode Configuration Register
    volatile uint32 RESERVED2[2];                                    //[0xF7FB804C...0xF7FB805F] : reserved space
    volatile uint32 STANDBY0_MC;                                     //[0xF7FB8054] : STOP0 Mode Configuration Register
    volatile uint32 RESERVED3a[2];                                   //[0xF7FB8058...0xF7FB805F] : reserved space
    volatile uint32 PS[8];                                           //[0xF7FB8060...0xF7FB807C] : Peripheral Status Register 0
    volatile uint32 RUN_PC[8];                                       //[0xF7FB8080...0xF7FB809C] : Run Peripheral Configuration Register
    volatile uint32 LP_PC[8];                                        //[0xF7FB80A0...0xF7FB80BC] : Low-Power Peripheral Configuration Register
    volatile uint8 RESERVED3[9];                                     //[0xF7FB80C0...0xF7FB80C8] : reserved space
    volatile uint8 PCTL9;                                            //[0xF7FB80C9] : LFAST_0 Peripheral Control Register
    volatile uint8 RESERVED4[1];                                     //[0xF7FB80CA...0xF7FB80CA] : reserved space
    volatile uint8 PCTL11;                                           //[0xF7FB80CB] : SIPI_0 Peripheral Control Register
    volatile uint8 RESERVED5[3];                                     //[0xF7FB80CC...0xF7FB80CE] : reserved space
    volatile uint8 PCTL15;                                           //[0xF7FB80CF] : SIUL Peripheral Control Register
    volatile uint8 RESERVED6[14];                                    //[0xF7FB80D0...0xF7FB80DD] : reserved space
    volatile uint8 PCTL30;                                           //[0xF7FB80DE] : PIT_RTC_0 Peripheral Control Register
    volatile uint8 PCTL31;                                           //[0xF7FB80DF] : PIT_RTC_1 Peripheral Control Register
    volatile uint8 RESERVED7[4];                                     //[0xF7FB80E0...0xF7FB80E3] : reserved space
    volatile uint8 PCTL36;                                           //[0xF7FB80E4] : DMAMUX_0 Peripheral Control Register
    volatile uint8 RESERVED8[1];                                     //[0xF7FB80E5...0xF7FB80E5] : reserved space
    volatile uint8 PCTL38;                                           //[0xF7FB80E6] : CRC_0 Peripheral Control Register
    volatile uint8 RESERVED9[19];                                    //[0xF7FB80E7...0xF7FB80F9] : reserved space
    volatile uint8 PCTL58;                                           //[0xF7FB80FA] : ADCSD_4 Peripheral Control Register
    volatile uint8 PCTL59;                                           //[0xF7FB80FB] : ADCSD_2 Peripheral Control Register
    volatile uint8 PCTL60;                                           //[0xF7FB80FC] : ADCSD_0 Peripheral Control Register
    volatile uint8 RESERVED10[6];                                    //[0xFFFB80FD...0xFFFB8103] : reserved space
    volatile uint8 PCTL67;                                           //[0xFFFB8103] : S_CANSUBSYS0_MCAN_3 Peripheral Control Register
    volatile uint8 PCTL68;                                           //[0xF7FB8104] : MCAN_3 Peripheral Control Register
    volatile uint8 PCTL69;                                           //[0xF7FB8105] : MCAN_2 Peripheral Control Register
    volatile uint8 PCTL70;                                           //[0xF7FB8106] : MCAN_1 Peripheral Control Register
    volatile uint8 RESERVED11[1];                                    //[0xF7FB8107...0xF7FB8107] : reserved space
    volatile uint8 PCTL72;                                           //[0xF7FB8108] : TTCAN_A0 Peripheral Control Register
    volatile uint8 RESERVED12[1];                                    //[0xF7FB8109...0xF7FB8109] : reserved space
    volatile uint8 PCTL74;                                           //[0xF7FB810A] : CAN_RAM_CTRL Peripheral Control Register
    volatile uint8 RESERVED13[10];                                   //[0xF7FB810B...0xF7FB8114] : reserved space
    volatile uint8 PCTL85;                                           //[0xFFFB8115] : S_LINFlexD_14 Peripheral Control Register
    volatile uint8 PCTL86;                                           //[0xF7FB8116] : S_LINFlexD_12 Peripheral Control Register
    volatile uint8 PCTL87;                                           //[0xF7FB8117] : S_LINFlexD_10 Peripheral Control Register
    volatile uint8 PCTL88;                                           //[0xF7FB8118] : S_LINFlexD_08 Peripheral Control Register
    volatile uint8 PCTL89;                                           //[0xF7FB8119] : S_LINFlexD_6 Peripheral Control Register
    volatile uint8 PCTL90;                                           //[0xF7FB811A] : LINFlexD_A2 Peripheral Control Register
    volatile uint8 PCTL91;                                           //[0xF7FB811B] : LINFlexD_1 Peripheral Control Register
    volatile uint8 PCTL92;                                           //[0xF7FB811C] : LINFlexD_0 Peripheral Control Register
    volatile uint8 PCTL93;                                           //[0xF7FB811D] : DSPI_12 Peripheral Control Register
    volatile uint8 RESERVED15[3];                                    //[0xF7FB811E...0xF7FB8120] : reserved space
    volatile uint8 PCTL97;                                           //[0xF7FB8121] : DSPI_4 Peripheral Control Register
    volatile uint8 PCTL98;                                           //[0xF7FB8122] : DSPI_1 Peripheral Control Register
    volatile uint8 PCTL99;                                           //[0xF7FB8123] : DSPI_0 Peripheral Control Register
    volatile uint8 RESERVED16[1];                                    //[0xF7FB8124...0xF7FB8124] : reserved space
    volatile uint8 PCTL101;                                          //[0xF7FB8125] : IIC_0 Peripheral Control Register
    volatile uint8 RESERVED17[2];                                    //[0xF7FB8126...0xF7FB8127] : reserved space
    volatile uint8 PCTL104;                                          //[0xF7FB8128] : SENT_0 Peripheral Control Register
    volatile uint8 RESERVED18[2];                                    //[0xF7FB8129...0xF7FB812A] : reserved space
    volatile uint8 PCTL107;                                          //[0xF7FB812B] : FLEXRAY Peripheral Control Register
    volatile uint8 RESERVED19[3];                                    //[0xF7FB812C...0xF7FB812E] : reserved space
    volatile uint8 PCTL111;                                          //[0xF7FB812F] : PSI5_0 Peripheral Control Register
    volatile uint8 PCTL112;                                          //[0xF7FB8130] : ADCSAR_b Peripheral Control Register
    volatile uint8 RESERVED20[10];                                   //[0xF7FB8131...0xF7FB813A] : reserved space
    volatile uint8 PCTL123;                                          //[0xF7FB813B] : ADCSAR_4 Peripheral Control Register
    volatile uint8 RESERVED21[3];                                    //[0xF7FB813C...0xF7FB813E] : reserved space
    volatile uint8 PCTL127;                                          //[0xF7FB813F] : ADCSAR_0 Peripheral Control Register
    volatile uint8 PCTL128;                                          //[0xF7FB8140] : GTMINT Peripheral Control Register
    volatile uint8 RESERVED22[33];                                   //[0xF7FB8141...0xF7FB8161] : reserved space
    volatile uint8 PCTL162;                                          //[0xF7FB8162] : PSI5_S_0 Peripheral Control Register
    volatile uint8 RESERVED23[3];                                    //[0xF7FB8163...0xF7FB8165] : reserved space
    volatile uint8 PCTL166;                                          //[0xF7FB8166] : CRC_1 Peripheral Control Register
    volatile uint8 RESERVED24[19];                                   //[0xF7FB8167...0xF7FB8179] : reserved space
    volatile uint8 PCTL186;                                          //[0xF7FB817A] : ADCSD_5 Peripheral Control Register
    volatile uint8 PCTL187;                                          //[0xF7FB817B] : ADCSD_3 Peripheral Control Register
    volatile uint8 PCTL188;                                          //[0xF7FB817C] : ADCSD_1 Peripheral Control Register
    volatile uint8 RESERVED25[24];                                   //[0xF7FB817D...0xF7FB8194] : reserved space
    volatile uint8 PCTL213;                                          //[0xF7FB8195] : LINFlexD_15 Peripheral Control Register
    volatile uint8 RESERVED26[6];                                    //[0xF7FB8196...0xF7FB819B] : reserved space
    volatile uint8 PCTL220;                                          //[0xF7FB819C] : LINFlexD_2 Peripheral Control Register
    volatile uint8 RESERVED27[4];                                    //[0xF7FB819D...0xF7FB81A0] : reserved space
    volatile uint8 PCTL225;                                          //[0xF7FB81A1] : DSPI_5 Peripheral Control Register
    volatile uint8 PCTL226;                                          //[0xF7FB81A2] : DSPI_3 Peripheral Control Register
    volatile uint8 PCTL227;                                          //[0xF7FB81A3] : DSPI_2 Peripheral Control Register
    volatile uint8 RESERVED28[4];                                    //[0xF7FB81A4...0xF7FB81A7] : reserved space
    volatile uint8 PCTL232;                                          //[0xF7FB81A8] : SENT_1 Peripheral Control Register
    volatile uint8 RESERVED29[6];                                    //[0xF7FB81A9...0xF7FB81AE] : reserved space
    volatile uint8 PCTL239;                                          //[0xF7FB81AF] : PSI5_1 Peripheral Control Register
    volatile uint8 RESERVED30[8];                                    //[0xF7FB81B0...0xF7FB81B7] : reserved space
    volatile uint8 PCTL248;                                          //[0xF7FB81B8] : ADCSAR_7 Peripheral Control Register
    volatile uint8 PCTL249;                                          //[0xF7FB81B9] : ADCSAR_6 Peripheral Control Register
    volatile uint8 RESERVED31[2];                                    //[0xF7FB81BA...0xF7FB81BB] : reserved space
    volatile uint8 PCTL252;                                          //[0xF7FB81BC] : ADCSAR_3 Peripheral Control Register
    volatile uint8 PCTL253;                                          //[0xF7FB81BD] : ADCSAR_2 Peripheral Control Register
    volatile uint8 PCTL254;                                          //[0xF7FB81BE] : ADCSAR_1 Peripheral Control Register
    volatile uint8 RESERVED32[1];                                    //[0xF7FB81BF...0xF7FB81BF] : reserved space
    volatile uint32 CS;                                              //[0xF7FB81C0] : Core Status Register
    volatile uint16 CCTL[5];                                         //[0xF7FB81C4...0xF7FB81CC] : CORE0 Core Control Register
    volatile uint16 RESERVED33[9];                                   //[0xF7FB81CE...0xF7FB81DF] : reserved space
    volatile uint32 CADDR[5];                                        //[0xF7FB81E0...0xF7FB81F0] : CORE Address Register 0
} rba_Reg_MC_ME_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MC_ME_tst MC_ME          RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 0                      |              Bit 31
 *                                  +-- position
 *
 * Access mode flags:  r  - bit(field) can only be read
 *                     w  - bit(field) can only be written
 *                     rw - bit(field) can be read and written
 *                     h  - bit(field) can also be modified by hardware
 *                          (such as a status bit).
 *                          This symbol can be combined with rw or r
 *
 ***************************************************************************************************
 */

/* RBA_REG_MC_ME_GS_S_SYSCLK (RO) */
#define RBA_REG_MC_ME_GS_S_SYSCLK_POS                                      RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_GS_S_SYSCLK_LEN                                      RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_GS_S_IRC (RO) */
#define RBA_REG_MC_ME_GS_S_IRC_POS                                         RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_GS_S_IRC_LEN                                         RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_GS_S_XOSC (RO) */
#define RBA_REG_MC_ME_GS_S_XOSC_POS                                        RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_GS_S_XOSC_LEN                                        RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_GS_S_PLL0 (RO) */
#define RBA_REG_MC_ME_GS_S_PLL0_POS                                        RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_GS_S_PLL0_LEN                                        RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_GS_S_PLL1 (RO) */
#define RBA_REG_MC_ME_GS_S_PLL1_POS                                        RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_GS_S_PLL1_LEN                                        RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_GS_S_FLA (RO) */
#define RBA_REG_MC_ME_GS_S_FLA_POS                                         RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_GS_S_FLA_LEN                                         RBA_REG_MC_ME_UL(2)

/* RBA_REG_MC_ME_GS_S_MVR (RO) */
#define RBA_REG_MC_ME_GS_S_MVR_POS                                         RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_GS_S_MVR_LEN                                         RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_GS_S_PDO (RO) */
#define RBA_REG_MC_ME_GS_S_PDO_POS                                         RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_GS_S_PDO_LEN                                         RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_GS_S_MTRANS (RO) */
#define RBA_REG_MC_ME_GS_S_MTRANS_POS                                      RBA_REG_MC_ME_UL(27)
#define RBA_REG_MC_ME_GS_S_MTRANS_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_GS_S_CURRENT_MODE (RO) */
#define RBA_REG_MC_ME_GS_S_CURRENT_MODE_POS                                RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_GS_S_CURRENT_MODE_LEN                                RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_MCTL_KEY (WO) */
#define RBA_REG_MC_ME_MCTL_KEY_POS                                         RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_MCTL_KEY_LEN                                         RBA_REG_MC_ME_UL(16)

/* RBA_REG_MC_ME_MCTL_TARGET_MODE (RW) */
#define RBA_REG_MC_ME_MCTL_TARGET_MODE_POS                                 RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_MCTL_TARGET_MODE_LEN                                 RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_ME_RESET_FUNC (RO) */
#define RBA_REG_MC_ME_ME_RESET_FUNC_POS                                    RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_ME_RESET_FUNC_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_TEST (RW) */
#define RBA_REG_MC_ME_ME_TEST_POS                                          RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_ME_TEST_LEN                                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_SAFE (RO) */
#define RBA_REG_MC_ME_ME_SAFE_POS                                          RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_ME_SAFE_LEN                                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_DRUN (RO) */
#define RBA_REG_MC_ME_ME_DRUN_POS                                          RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_ME_DRUN_LEN                                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_RUN0 (RO) */
#define RBA_REG_MC_ME_ME_RUN0_POS                                          RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_ME_RUN0_LEN                                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_RUN1 (RW) */
#define RBA_REG_MC_ME_ME_RUN1_POS                                          RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_ME_RUN1_LEN                                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_RUN2 (RW) */
#define RBA_REG_MC_ME_ME_RUN2_POS                                          RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_ME_RUN2_LEN                                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_RUN3 (RW) */
#define RBA_REG_MC_ME_ME_RUN3_POS                                          RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_ME_RUN3_LEN                                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_HALT0 (RW) */
#define RBA_REG_MC_ME_ME_HALT0_POS                                         RBA_REG_MC_ME_UL(8)
#define RBA_REG_MC_ME_ME_HALT0_LEN                                         RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_STOP0 (RW) */
#define RBA_REG_MC_ME_ME_STOP0_POS                                         RBA_REG_MC_ME_UL(10)
#define RBA_REG_MC_ME_ME_STOP0_LEN                                         RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_STANDBY0 (RW) */
#define RBA_REG_MC_ME_ME_STANDBY0_POS                                      RBA_REG_MC_ME_UL(13)
#define RBA_REG_MC_ME_ME_STANDBY0_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_ME_RESET_DEST (RO) */
#define RBA_REG_MC_ME_ME_RESET_DEST_POS                                    RBA_REG_MC_ME_UL(15)
#define RBA_REG_MC_ME_ME_RESET_DEST_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IS_I_MTC (W1C) */
#define RBA_REG_MC_ME_IS_I_MTC_POS                                         RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_IS_I_MTC_LEN                                         RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IS_I_SAFE (W1C) */
#define RBA_REG_MC_ME_IS_I_SAFE_POS                                        RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_IS_I_SAFE_LEN                                        RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IS_I_IMODE (W1C) */
#define RBA_REG_MC_ME_IS_I_IMODE_POS                                       RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_IS_I_IMODE_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IS_I_ICONF (W1C) */
#define RBA_REG_MC_ME_IS_I_ICONF_POS                                       RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_IS_I_ICONF_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IS_I_ICONF_CU (W1C) */
#define RBA_REG_MC_ME_IS_I_ICONF_CU_POS                                    RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_IS_I_ICONF_CU_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IS_I_ICONF_CC (W1C) */
#define RBA_REG_MC_ME_IS_I_ICONF_CC_POS                                    RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_IS_I_ICONF_CC_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IM_M_MTC (RW) */
#define RBA_REG_MC_ME_IM_M_MTC_POS                                         RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_IM_M_MTC_LEN                                         RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IM_M_SAFE (RW) */
#define RBA_REG_MC_ME_IM_M_SAFE_POS                                        RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_IM_M_SAFE_LEN                                        RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IM_M_IMODE (RW) */
#define RBA_REG_MC_ME_IM_M_IMODE_POS                                       RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_IM_M_IMODE_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IM_M_ICONF (RW) */
#define RBA_REG_MC_ME_IM_M_ICONF_POS                                       RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_IM_M_ICONF_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IM_M_ICONF_CU (RW) */
#define RBA_REG_MC_ME_IM_M_ICONF_CU_POS                                    RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_IM_M_ICONF_CU_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IM_M_ICONF_CC (RW) */
#define RBA_REG_MC_ME_IM_M_ICONF_CC_POS                                    RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_IM_M_ICONF_CC_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IMTS_S_SEA (W1C) */
#define RBA_REG_MC_ME_IMTS_S_SEA_POS                                       RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_IMTS_S_SEA_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IMTS_S_NMA (W1C) */
#define RBA_REG_MC_ME_IMTS_S_NMA_POS                                       RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_IMTS_S_NMA_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IMTS_S_DMA (W1C) */
#define RBA_REG_MC_ME_IMTS_S_DMA_POS                                       RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_IMTS_S_DMA_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IMTS_S_MRI (W1C) */
#define RBA_REG_MC_ME_IMTS_S_MRI_POS                                       RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_IMTS_S_MRI_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IMTS_S_MTI (W1C) */
#define RBA_REG_MC_ME_IMTS_S_MTI_POS                                       RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_IMTS_S_MTI_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_IMTS_S_MRIG (W1C) */
#define RBA_REG_MC_ME_IMTS_S_MRIG_POS                                      RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_IMTS_S_MRIG_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CDP_PRPH_0_31 (RO) */
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_0_31_POS                               RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_0_31_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CDP_PRPH_32_63 (RO) */
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_32_63_POS                              RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_32_63_LEN                              RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CDP_PRPH_64_95 (RO) */
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_64_95_POS                              RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_64_95_LEN                              RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CDP_PRPH_96_127 (RO) */
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_96_127_POS                             RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_96_127_LEN                             RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CDP_PRPH_128_159 (RO) */
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_128_159_POS                            RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_128_159_LEN                            RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CDP_PRPH_160_191 (RO) */
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_160_191_POS                            RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_160_191_LEN                            RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CDP_PRPH_192_223 (RO) */
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_192_223_POS                            RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_192_223_LEN                            RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CDP_PRPH_224_255 (RO) */
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_224_255_POS                            RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_224_255_LEN                            RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_FLASH_SC (RO) */
#define RBA_REG_MC_ME_DMTS_FLASH_SC_POS                                    RBA_REG_MC_ME_UL(8)
#define RBA_REG_MC_ME_DMTS_FLASH_SC_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_SYSCLK_SW (RO) */
#define RBA_REG_MC_ME_DMTS_SYSCLK_SW_POS                                   RBA_REG_MC_ME_UL(10)
#define RBA_REG_MC_ME_DMTS_SYSCLK_SW_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_SCSRC_SC (RO) */
#define RBA_REG_MC_ME_DMTS_SCSRC_SC_POS                                    RBA_REG_MC_ME_UL(11)
#define RBA_REG_MC_ME_DMTS_SCSRC_SC_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_IRC_SC (RO) */
#define RBA_REG_MC_ME_DMTS_IRC_SC_POS                                      RBA_REG_MC_ME_UL(12)
#define RBA_REG_MC_ME_DMTS_IRC_SC_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CSRC_CSRC_SC (RO) */
#define RBA_REG_MC_ME_DMTS_CSRC_CSRC_SC_POS                                RBA_REG_MC_ME_UL(13)
#define RBA_REG_MC_ME_DMTS_CSRC_CSRC_SC_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_VREG_CSRC_SC (RO) */
#define RBA_REG_MC_ME_DMTS_VREG_CSRC_SC_POS                                RBA_REG_MC_ME_UL(14)
#define RBA_REG_MC_ME_DMTS_VREG_CSRC_SC_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CDP_PRPH_0_255 (RO) */
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_0_255_POS                              RBA_REG_MC_ME_UL(15)
#define RBA_REG_MC_ME_DMTS_CDP_PRPH_0_255_LEN                              RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_SMR (RO) */
#define RBA_REG_MC_ME_DMTS_SMR_POS                                         RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_DMTS_SMR_LEN                                         RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_PCS_PROG (RO) */
#define RBA_REG_MC_ME_DMTS_PCS_PROG_POS                                    RBA_REG_MC_ME_UL(17)
#define RBA_REG_MC_ME_DMTS_PCS_PROG_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_CCKL_PROG (RO) */
#define RBA_REG_MC_ME_DMTS_CCKL_PROG_POS                                   RBA_REG_MC_ME_UL(18)
#define RBA_REG_MC_ME_DMTS_CCKL_PROG_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_DBG_MODE (RO) */
#define RBA_REG_MC_ME_DMTS_DBG_MODE_POS                                    RBA_REG_MC_ME_UL(19)
#define RBA_REG_MC_ME_DMTS_DBG_MODE_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_PMC_PROG (RO) */
#define RBA_REG_MC_ME_DMTS_PMC_PROG_POS                                    RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_DMTS_PMC_PROG_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_MPH_BUSY (RO) */
#define RBA_REG_MC_ME_DMTS_MPH_BUSY_POS                                    RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_DMTS_MPH_BUSY_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DMTS_PREVIOUS_MODE (RO) */
#define RBA_REG_MC_ME_DMTS_PREVIOUS_MODE_POS                               RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_DMTS_PREVIOUS_MODE_LEN                               RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_RESET_MC_SYSCLK (RO) */
#define RBA_REG_MC_ME_RESET_MC_SYSCLK_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_RESET_MC_SYSCLK_LEN                                  RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_RESET_MC_IRCON (RO) */
#define RBA_REG_MC_ME_RESET_MC_IRCON_POS                                   RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_RESET_MC_IRCON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RESET_MC_XOSCON (RO) */
#define RBA_REG_MC_ME_RESET_MC_XOSCON_POS                                  RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_RESET_MC_XOSCON_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RESET_MC_PLL0ON (RO) */
#define RBA_REG_MC_ME_RESET_MC_PLL0ON_POS                                  RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_RESET_MC_PLL0ON_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RESET_MC_PLL1ON (RO) */
#define RBA_REG_MC_ME_RESET_MC_PLL1ON_POS                                  RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_RESET_MC_PLL1ON_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RESET_MC_FLAON (RO) */
#define RBA_REG_MC_ME_RESET_MC_FLAON_POS                                   RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_RESET_MC_FLAON_LEN                                   RBA_REG_MC_ME_UL(2)

/* RBA_REG_MC_ME_RESET_MC_MVRON (RO) */
#define RBA_REG_MC_ME_RESET_MC_MVRON_POS                                   RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_RESET_MC_MVRON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RESET_MC_PDO (RO) */
#define RBA_REG_MC_ME_RESET_MC_PDO_POS                                     RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_RESET_MC_PDO_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RESET_MC_PWRLVL (RO) */
#define RBA_REG_MC_ME_RESET_MC_PWRLVL_POS                                  RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_RESET_MC_PWRLVL_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_TEST_MC_SYSCLK (RW) */
#define RBA_REG_MC_ME_TEST_MC_SYSCLK_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_TEST_MC_SYSCLK_LEN                                   RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_TEST_MC_IRCON (RW) */
#define RBA_REG_MC_ME_TEST_MC_IRCON_POS                                    RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_TEST_MC_IRCON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_TEST_MC_XOSCON (RW) */
#define RBA_REG_MC_ME_TEST_MC_XOSCON_POS                                   RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_TEST_MC_XOSCON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_TEST_MC_PLL0ON (RW) */
#define RBA_REG_MC_ME_TEST_MC_PLL0ON_POS                                   RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_TEST_MC_PLL0ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_TEST_MC_PLL1ON (RW) */
#define RBA_REG_MC_ME_TEST_MC_PLL1ON_POS                                   RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_TEST_MC_PLL1ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_TEST_MC_FLAON (RW) */
#define RBA_REG_MC_ME_TEST_MC_FLAON_POS                                    RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_TEST_MC_FLAON_LEN                                    RBA_REG_MC_ME_UL(2)

/* RBA_REG_MC_ME_TEST_MC_MVRON (RO) */
#define RBA_REG_MC_ME_TEST_MC_MVRON_POS                                    RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_TEST_MC_MVRON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_TEST_MC_PDO (RW) */
#define RBA_REG_MC_ME_TEST_MC_PDO_POS                                      RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_TEST_MC_PDO_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_TEST_MC_PWRLVL (RW) */
#define RBA_REG_MC_ME_TEST_MC_PWRLVL_POS                                   RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_TEST_MC_PWRLVL_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_SAFE_MC_SYSCLK (RO) */
#define RBA_REG_MC_ME_SAFE_MC_SYSCLK_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_SAFE_MC_SYSCLK_LEN                                   RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_SAFE_MC_IRCON (RO) */
#define RBA_REG_MC_ME_SAFE_MC_IRCON_POS                                    RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_SAFE_MC_IRCON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_SAFE_MC_XOSCON (RO) */
#define RBA_REG_MC_ME_SAFE_MC_XOSCON_POS                                   RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_SAFE_MC_XOSCON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_SAFE_MC_PLL0ON (RO) */
#define RBA_REG_MC_ME_SAFE_MC_PLL0ON_POS                                   RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_SAFE_MC_PLL0ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_SAFE_MC_PLL1ON (RO) */
#define RBA_REG_MC_ME_SAFE_MC_PLL1ON_POS                                   RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_SAFE_MC_PLL1ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_SAFE_MC_FLAON (RO) */
#define RBA_REG_MC_ME_SAFE_MC_FLAON_POS                                    RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_SAFE_MC_FLAON_LEN                                    RBA_REG_MC_ME_UL(2)

/* RBA_REG_MC_ME_SAFE_MC_MVRON (RO) */
#define RBA_REG_MC_ME_SAFE_MC_MVRON_POS                                    RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_SAFE_MC_MVRON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_SAFE_MC_PDO (RW) */
#define RBA_REG_MC_ME_SAFE_MC_PDO_POS                                      RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_SAFE_MC_PDO_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_SAFE_MC_PWRLVL (RO) */
#define RBA_REG_MC_ME_SAFE_MC_PWRLVL_POS                                   RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_SAFE_MC_PWRLVL_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_DRUN_MC_SYSCLK (RW) */
#define RBA_REG_MC_ME_DRUN_MC_SYSCLK_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_DRUN_MC_SYSCLK_LEN                                   RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_DRUN_MC_IRCON (RO) */
#define RBA_REG_MC_ME_DRUN_MC_IRCON_POS                                    RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_DRUN_MC_IRCON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DRUN_MC_XOSCON (RW) */
#define RBA_REG_MC_ME_DRUN_MC_XOSCON_POS                                   RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_DRUN_MC_XOSCON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DRUN_MC_PLL0ON (RW) */
#define RBA_REG_MC_ME_DRUN_MC_PLL0ON_POS                                   RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_DRUN_MC_PLL0ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DRUN_MC_PLL1ON (RW) */
#define RBA_REG_MC_ME_DRUN_MC_PLL1ON_POS                                   RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_DRUN_MC_PLL1ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DRUN_MC_FLAON (RW) */
#define RBA_REG_MC_ME_DRUN_MC_FLAON_POS                                    RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_DRUN_MC_FLAON_LEN                                    RBA_REG_MC_ME_UL(2)

/* RBA_REG_MC_ME_DRUN_MC_MVRON (RO) */
#define RBA_REG_MC_ME_DRUN_MC_MVRON_POS                                    RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_DRUN_MC_MVRON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DRUN_MC_PDO (RO) */
#define RBA_REG_MC_ME_DRUN_MC_PDO_POS                                      RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_DRUN_MC_PDO_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_DRUN_MC_PWRLVL (RW) */
#define RBA_REG_MC_ME_DRUN_MC_PWRLVL_POS                                   RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_DRUN_MC_PWRLVL_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_RUN_MC_SYSCLK (RW) */
#define RBA_REG_MC_ME_RUN_MCx_SYSCLK_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_RUN_MCx_SYSCLK_LEN                                   RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_RUN_MCx_IRCON (RO) */
#define RBA_REG_MC_ME_RUN_MCx_IRCON_POS                                    RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_RUN_MCx_IRCON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_MCx_XOSCON (RW) */
#define RBA_REG_MC_ME_RUN_MCx_XOSCON_POS                                   RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_RUN_MCx_XOSCON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_MCx_PLL0ON (RW) */
#define RBA_REG_MC_ME_RUN_MCx_PLL0ON_POS                                   RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_RUN_MCx_PLL0ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_MCx_PLL1ON (RW) */
#define RBA_REG_MC_ME_RUN_MCx_PLL1ON_POS                                   RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_RUN_MCx_PLL1ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_MCx_FLAON (RW) */
#define RBA_REG_MC_ME_RUN_MCx_FLAON_POS                                    RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_RUN_MCx_FLAON_LEN                                    RBA_REG_MC_ME_UL(2)

/* RBA_REG_MC_ME_RUN_MCx_MVRON (RO) */
#define RBA_REG_MC_ME_RUN_MCx_MVRON_POS                                    RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_RUN_MCx_MVRON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_MCx_PDO (RO) */
#define RBA_REG_MC_ME_RUN_MCx_PDO_POS                                      RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_RUN_MCx_PDO_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_MCx_PWRLVL (RW) */
#define RBA_REG_MC_ME_RUN_MCx_PWRLVL_POS                                   RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_RUN_MCx_PWRLVL_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_HALT_MC_SYSCLK (RW) */
#define RBA_REG_MC_ME_HALT_MC_SYSCLK_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_HALT_MC_SYSCLK_LEN                                   RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_HALT_MC_IRCON (RO) */
#define RBA_REG_MC_ME_HALT_MC_IRCON_POS                                    RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_HALT_MC_IRCON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT_MC_XOSCON (RW) */
#define RBA_REG_MC_ME_HALT_MC_XOSCON_POS                                   RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_HALT_MC_XOSCON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT_MC_PLL0ON (RW) */
#define RBA_REG_MC_ME_HALT_MC_PLL0ON_POS                                   RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_HALT_MC_PLL0ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT_MC_PLL1ON (RW) */
#define RBA_REG_MC_ME_HALT_MC_PLL1ON_POS                                   RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_HALT_MC_PLL1ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT_MC_FLAON (RW) */
#define RBA_REG_MC_ME_HALT_MC_FLAON_POS                                    RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_HALT_MC_FLAON_LEN                                    RBA_REG_MC_ME_UL(2)

/* RBA_REG_MC_ME_HALT_MC_MVRON (RO) */
#define RBA_REG_MC_ME_HALT_MC_MVRON_POS                                    RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_HALT_MC_MVRON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT_MC_PDO (RO) */
#define RBA_REG_MC_ME_HALT_MC_PDO_POS                                      RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_HALT_MC_PDO_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT_MC_PWRLVL (RO) */
#define RBA_REG_MC_ME_HALT_MC_PWRLVL_POS                                   RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_HALT_MC_PWRLVL_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_STOP_MC_SYSCLK (RO) */
#define RBA_REG_MC_ME_STOP_MC_SYSCLK_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_STOP_MC_SYSCLK_LEN                                   RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_STOP_MC_IRCON (RO) */
#define RBA_REG_MC_ME_STOP_MC_IRCON_POS                                    RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_STOP_MC_IRCON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STOP_MC_XOSCON (RW) */
#define RBA_REG_MC_ME_STOP_MC_XOSCON_POS                                   RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_STOP_MC_XOSCON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STOP_MC_PLL0ON (RO) */
#define RBA_REG_MC_ME_STOP_MC_PLL0ON_POS                                   RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_STOP_MC_PLL0ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STOP_MC_PLL1ON (RO) */
#define RBA_REG_MC_ME_STOP_MC_PLL1ON_POS                                   RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_STOP_MC_PLL1ON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STOP_MC_FLAON (RW) */
#define RBA_REG_MC_ME_STOP_MC_FLAON_POS                                    RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_STOP_MC_FLAON_LEN                                    RBA_REG_MC_ME_UL(2)

/* RBA_REG_MC_ME_STOP_MC_MVRON (RO) */
#define RBA_REG_MC_ME_STOP_MC_MVRON_POS                                    RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_STOP_MC_MVRON_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STOP_MC_PDO (RW) */
#define RBA_REG_MC_ME_STOP_MC_PDO_POS                                      RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_STOP_MC_PDO_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STOP_MC_PWRLVL (RO) */
#define RBA_REG_MC_ME_STOP_MC_PWRLVL_POS                                   RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_STOP_MC_PWRLVL_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_STANDBY_MC_SYSCLK (RO) */
#define RBA_REG_MC_ME_STANDBY_MC_SYSCLK_POS                                RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_STANDBY_MC_SYSCLK_LEN                                RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_STANDBY_MC_IRCON (RW) */
#define RBA_REG_MC_ME_STANDBY_MC_IRCON_POS                                 RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_STANDBY_MC_IRCON_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STANDBY_MC_XOSCON (RO) */
#define RBA_REG_MC_ME_STANDBY_MC_XOSCON_POS                                RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_STANDBY_MC_XOSCON_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STANDBY_MC_PLL0ON (RO) */
#define RBA_REG_MC_ME_STANDBY_MC_PLL0ON_POS                                RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_STANDBY_MC_PLL0ON_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STANDBY_MC_PLL1ON (RO) */
#define RBA_REG_MC_ME_STANDBY_MC_PLL1ON_POS                                RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_STANDBY_MC_PLL1ON_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STANDBY_MC_FLAON (RO) */
#define RBA_REG_MC_ME_STANDBY_MC_FLAON_POS                                 RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_STANDBY_MC_FLAON_LEN                                 RBA_REG_MC_ME_UL(2)

/* RBA_REG_MC_ME_STANDBY_MC_MVRON (RO) */
#define RBA_REG_MC_ME_STANDBY_MC_MVRON_POS                                 RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_STANDBY_MC_MVRON_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STANDBY_MC_PDO (RO) */
#define RBA_REG_MC_ME_STANDBY_MC_PDO_POS                                   RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_STANDBY_MC_PDO_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_STANDBY_MC_PWRLVL (RO) */
#define RBA_REG_MC_ME_STANDBY_MC_PWRLVL_POS                                RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_STANDBY_MC_PWRLVL_LEN                                RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PS0_S_LFAST_0 (RO) */
#define RBA_REG_MC_ME_PS0_S_LFAST_0_POS                                    RBA_REG_MC_ME_UL(9)
#define RBA_REG_MC_ME_PS0_S_LFAST_0_LEN                                    RBA_REG_MC_ME_UL(1)

/* Compatibility Macro */
/* RBA_REG_MC_ME_PS0_S_DIGRF_0 (RO) */
#define RBA_REG_MC_ME_PS0_S_DIGRF_0_POS                                    RBA_REG_MC_ME_UL(9)
#define RBA_REG_MC_ME_PS0_S_DIGRF_0_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS0_S_SIPI_0 (RW) */
#define RBA_REG_MC_ME_PS0_S_SIPI_0_POS                                     RBA_REG_MC_ME_UL(11)
#define RBA_REG_MC_ME_PS0_S_SIPI_0_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS0_S_SIUL_0 (RO) */
#define RBA_REG_MC_ME_PS0_S_SIUL_0_POS                                     RBA_REG_MC_ME_UL(15)
#define RBA_REG_MC_ME_PS0_S_SIUL_0_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS0_S_PIT_RTC_0 (RO) */
#define RBA_REG_MC_ME_PS0_S_PIT_RTC_0_POS                                  RBA_REG_MC_ME_UL(30)
#define RBA_REG_MC_ME_PS0_S_PIT_RTC_0_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_PSI5_S_0 (RO) */
#define RBA_REG_MC_ME_PS1_S_PSI5_S_0_POS                                   RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_PS1_S_PSI5_S_0_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_DMAMUX_0 (RO) */
#define RBA_REG_MC_ME_PS1_S_DMAMUX_0_POS                                   RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_PS1_S_DMAMUX_0_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_CRC_0 (RO) */
#define RBA_REG_MC_ME_PS1_S_CRC_0_POS                                      RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PS1_S_CRC_0_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_ADCSD_4 (RO) */
#define RBA_REG_MC_ME_PS1_S_ADCSD_4_POS                                    RBA_REG_MC_ME_UL(26)
#define RBA_REG_MC_ME_PS1_S_ADCSD_4_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_ADCSD_2 (RO) */
#define RBA_REG_MC_ME_PS1_S_ADCSD_2_POS                                    RBA_REG_MC_ME_UL(27)
#define RBA_REG_MC_ME_PS1_S_ADCSD_2_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_ADCSD_0 (RO) */
#define RBA_REG_MC_ME_PS1_S_ADCSD_0_POS                                    RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_PS1_S_ADCSD_0_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_CCCU (RO) */
#define RBA_REG_MC_ME_PS1_S_CCCU_POS                                       RBA_REG_MC_ME_UL(30)
#define RBA_REG_MC_ME_PS1_S_CCCU_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_MCAN_3 (RO) */
#define RBA_REG_MC_ME_PS2_S_MCAN_3_POS                                     RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PS2_S_MCAN_3_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_MCAN_2 (RO) */
#define RBA_REG_MC_ME_PS2_S_MCAN_2_POS                                     RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_PS2_S_MCAN_2_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_MCAN_1 (RO) */
#define RBA_REG_MC_ME_PS2_S_MCAN_1_POS                                     RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_PS2_S_MCAN_1_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_TTCAN (RO) */
#define RBA_REG_MC_ME_PS2_S_TTCAN_POS                                      RBA_REG_MC_ME_UL(8)
#define RBA_REG_MC_ME_PS2_S_TTCAN_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_CAN_RAM_CTRL (RO) */
#define RBA_REG_MC_ME_PS2_S_CAN_RAM_CTRL_POS                               RBA_REG_MC_ME_UL(10)
#define RBA_REG_MC_ME_PS2_S_CAN_RAM_CTRL_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_14 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_14_POS                                RBA_REG_MC_ME_UL(21)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_14_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_12 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_12_POS                                RBA_REG_MC_ME_UL(22)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_12_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_10 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_10_POS                                RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_10_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_8 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_8_POS                                 RBA_REG_MC_ME_UL(24)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_8_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_6 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_6_POS                                 RBA_REG_MC_ME_UL(25)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_6_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_4 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_4_POS                                 RBA_REG_MC_ME_UL(26)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_4_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_2 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_2_POS                                 RBA_REG_MC_ME_UL(27)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_2_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_0 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_0_POS                                 RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_0_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_DSPI_8 (RO) */
#define RBA_REG_MC_ME_PS2_S_DSPI_8_POS                                     RBA_REG_MC_ME_UL(31)
#define RBA_REG_MC_ME_PS2_S_DSPI_8_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_DSPI_6 (RO) */
#define RBA_REG_MC_ME_PS3_S_DSPI_6_POS                                     RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PS3_S_DSPI_6_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_DSPI_4 (RO) */
#define RBA_REG_MC_ME_PS3_S_DSPI_4_POS                                     RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_PS3_S_DSPI_4_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_DSPI_2 (RO) */
#define RBA_REG_MC_ME_PS3_S_DSPI_2_POS                                     RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_PS3_S_DSPI_2_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_DSPI_0 (RO) */
#define RBA_REG_MC_ME_PS3_S_DSPI_0_POS                                     RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PS3_S_DSPI_0_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_IIC_0 (RO) */
#define RBA_REG_MC_ME_PS3_S_IIC_0_POS                                      RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_PS3_S_IIC_0_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_SENT_0 (RO) */
#define RBA_REG_MC_ME_PS3_S_SENT_0_POS                                     RBA_REG_MC_ME_UL(8)
#define RBA_REG_MC_ME_PS3_S_SENT_0_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_FLEXRAY_0 (RO) */
#define RBA_REG_MC_ME_PS3_S_FLEXRAY_0_POS                                  RBA_REG_MC_ME_UL(11)
#define RBA_REG_MC_ME_PS3_S_FLEXRAY_0_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_PSI5_0 (RO) */
#define RBA_REG_MC_ME_PS3_S_PSI5_0_POS                                     RBA_REG_MC_ME_UL(15)
#define RBA_REG_MC_ME_PS3_S_PSI5_0_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_ADCSAR_B (RO) */
#define RBA_REG_MC_ME_PS3_S_ADCSAR_B_POS                                   RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_PS3_S_ADCSAR_B_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_ADCSAR_STDBY (RO) */
#define RBA_REG_MC_ME_PS3_S_ADCSAR_STDBY_POS                               RBA_REG_MC_ME_UL(18)
#define RBA_REG_MC_ME_PS3_S_ADCSAR_STDBY_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_ADCSAR_6 (RO) */
#define RBA_REG_MC_ME_PS3_S_ADCSAR_6_POS                                   RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_PS3_S_ADCSAR_6_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_ADCSAR_2 (RO) */
#define RBA_REG_MC_ME_PS3_S_ADCSAR_2_POS                                   RBA_REG_MC_ME_UL(30)
#define RBA_REG_MC_ME_PS3_S_ADCSAR_2_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_ADCSAR_0 (RO) */
#define RBA_REG_MC_ME_PS3_S_ADCSAR_0_POS                                   RBA_REG_MC_ME_UL(31)
#define RBA_REG_MC_ME_PS3_S_ADCSAR_0_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_GTMINT (RO) */
#define RBA_REG_MC_ME_PS4_S_GTMINT_POS                                     RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PS4_S_GTMINT_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_B (RO) */
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_B_POS                               RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_B_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_STDBY (RO) */
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_STDBY_POS                           RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_STDBY_LEN                           RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_7 (RO) */
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_7_POS                               RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_7_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_6 (RO) */
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_6_POS                               RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_6_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_3 (RO) */
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_3_POS                               RBA_REG_MC_ME_UL(12)
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_3_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_1 (RO) */
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_1_POS                               RBA_REG_MC_ME_UL(13)
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_1_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_2 (RO) */
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_2_POS                               RBA_REG_MC_ME_UL(14)
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_2_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_0 (RO) */
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_0_POS                               RBA_REG_MC_ME_UL(15)
#define RBA_REG_MC_ME_PS4_S_ADCSAR_SEQ_0_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_PIT_RTC_1 (RO) */
#define RBA_REG_MC_ME_PS4_S_PIT_RTC_1_POS                                  RBA_REG_MC_ME_UL(30)
#define RBA_REG_MC_ME_PS4_S_PIT_RTC_1_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_DMAMUX_1 (RO) */
#define RBA_REG_MC_ME_PS5_S_DMAMUX_1_POS                                   RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_PS5_S_DMAMUX_1_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_CRC_1 (RO) */
#define RBA_REG_MC_ME_PS5_S_CRC_1_POS                                      RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PS5_S_CRC_1_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_ADCSD_5 (RO) */
#define RBA_REG_MC_ME_PS5_S_ADCSD_5_POS                                    RBA_REG_MC_ME_UL(26)
#define RBA_REG_MC_ME_PS5_S_ADCSD_5_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_ADCSD_3 (RO) */
#define RBA_REG_MC_ME_PS5_S_ADCSD_3_POS                                    RBA_REG_MC_ME_UL(27)
#define RBA_REG_MC_ME_PS5_S_ADCSD_3_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_ADCSD_1 (RO) */
#define RBA_REG_MC_ME_PS5_S_ADCSD_1_POS                                    RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_PS5_S_ADCSD_1_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_4 (RO) */
#define RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_4_POS                          RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_4_LEN                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_3 (RO) */
#define RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_3_POS                          RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_3_LEN                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_2 (RO) */
#define RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_2_POS                          RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_2_LEN                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_1 (RO) */
#define RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_1_POS                          RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PS6_S_CANSUBSYS1_MCAN_1_LEN                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_CANSUBSYS1_CAN_RAM_CTR (RO) */
#define RBA_REG_MC_ME_PS6_S_CANSUBSYS1_CAN_RAM_CTR_POS                     RBA_REG_MC_ME_UL(10)
#define RBA_REG_MC_ME_PS6_S_CANSUBSYS1_CAN_RAM_CTR_LEN                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_LINFLEXD_15 (RO) */
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_15_POS                                RBA_REG_MC_ME_UL(21)
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_15_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_LINFLEXD_13 (RO) */
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_13_POS                                RBA_REG_MC_ME_UL(22)
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_13_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_LINFLEXD_11 (RO) */
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_11_POS                                RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_11_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_LINFLEXD_9 (RO) */
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_9_POS                                 RBA_REG_MC_ME_UL(24)
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_9_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_LINFLEXD_7 (RO) */
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_7_POS                                 RBA_REG_MC_ME_UL(25)
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_7_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_LINFLEXD_5 (RO) */
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_5_POS                                 RBA_REG_MC_ME_UL(26)
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_5_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_LINFLEXD_3 (RO) */
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_3_POS                                 RBA_REG_MC_ME_UL(27)
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_3_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_LINFLEXD_1 (RO) */
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_1_POS                                 RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_1_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_DSPI_9 (RO) */
#define RBA_REG_MC_ME_PS6_S_DSPI_9_POS                                     RBA_REG_MC_ME_UL(31)
#define RBA_REG_MC_ME_PS6_S_DSPI_9_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_DSPI_7 (RO) */
#define RBA_REG_MC_ME_PS7_S_DSPI_7_POS                                     RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PS7_S_DSPI_7_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_DSPI_5 (RO) */
#define RBA_REG_MC_ME_PS7_S_DSPI_5_POS                                     RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_PS7_S_DSPI_5_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_DSPI_3 (RO) */
#define RBA_REG_MC_ME_PS7_S_DSPI_3_POS                                     RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_PS7_S_DSPI_3_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_DSPI_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_DSPI_1_POS                                     RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PS7_S_DSPI_1_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_SENT_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_SENT_1_POS                                     RBA_REG_MC_ME_UL(8)
#define RBA_REG_MC_ME_PS7_S_SENT_1_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_FLEXRAY_1_CONTROL (RO) */
#define RBA_REG_MC_ME_PS7_S_FLEXRAY_1_CONTROL_POS                          RBA_REG_MC_ME_UL(11)
#define RBA_REG_MC_ME_PS7_S_FLEXRAY_1_CONTROL_LEN                          RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_PSI5_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_PSI5_1_POS                                     RBA_REG_MC_ME_UL(15)
#define RBA_REG_MC_ME_PS7_S_PSI5_1_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_EMIOS_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_EMIOS_1_POS                                    RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_PS7_S_EMIOS_1_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_EMIOS_0 (RO) */
#define RBA_REG_MC_ME_PS7_S_EMIOS_0_POS                                    RBA_REG_MC_ME_UL(17)
#define RBA_REG_MC_ME_PS7_S_EMIOS_0_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_STDBY_CTU_0 (RO) */
#define RBA_REG_MC_ME_PS7_S_STDBY_CTU_0_POS                                RBA_REG_MC_ME_UL(18)
#define RBA_REG_MC_ME_PS7_S_STDBY_CTU_0_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_BODY_CTU_0 (RO) */
#define RBA_REG_MC_ME_PS7_S_BODY_CTU_0_POS                                 RBA_REG_MC_ME_UL(19)
#define RBA_REG_MC_ME_PS7_S_BODY_CTU_0_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ECTU_0 (RO) */
#define RBA_REG_MC_ME_PS7_S_ECTU_0_POS                                     RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_PS7_S_ECTU_0_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ECTU_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_ECTU_1_POS                                     RBA_REG_MC_ME_UL(21)
#define RBA_REG_MC_ME_PS7_S_ECTU_1_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_7 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_7_POS                                   RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_7_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_3 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_3_POS                                   RBA_REG_MC_ME_UL(30)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_3_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_1_POS                                   RBA_REG_MC_ME_UL(31)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_1_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_PCx_RESET (RO) */
#define RBA_REG_MC_ME_RUN_PCx_RESET_POS                                    RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_RUN_PCx_RESET_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_PCx_TEST (RW) */
#define RBA_REG_MC_ME_RUN_PCx_TEST_POS                                     RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_RUN_PCx_TEST_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_PCx_SAFE (RW) */
#define RBA_REG_MC_ME_RUN_PCx_SAFE_POS                                     RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_RUN_PCx_SAFE_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_PCx_DRUN (RW) */
#define RBA_REG_MC_ME_RUN_PCx_DRUN_POS                                     RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_RUN_PCx_DRUN_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_PCx_RUN0 (RW) */
#define RBA_REG_MC_ME_RUN_PCx_RUN0_POS                                     RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_RUN_PCx_RUN0_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_PCx_RUN1 (RW) */
#define RBA_REG_MC_ME_RUN_PCx_RUN1_POS                                     RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_RUN_PCx_RUN1_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_PCx_RUN2 (RW) */
#define RBA_REG_MC_ME_RUN_PCx_RUN2_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_RUN_PCx_RUN2_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_RUN_PCx_RUN3 (RW) */
#define RBA_REG_MC_ME_RUN_PCx_RUN3_POS                                     RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_RUN_PCx_RUN3_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_LP_PCx_HALT0 (RW) */
#define RBA_REG_MC_ME_LP_PCx_HALT0_POS                                     RBA_REG_MC_ME_UL(8)
#define RBA_REG_MC_ME_LP_PCx_HALT0_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_LP_PCx_STOP0 (RW) */
#define RBA_REG_MC_ME_LP_PCx_STOP0_POS                                     RBA_REG_MC_ME_UL(10)
#define RBA_REG_MC_ME_LP_PCx_STOP0_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_LP_PCx_STANDBY0 (RW) */
#define RBA_REG_MC_ME_LP_PCx_STANDBY0_POS                                  RBA_REG_MC_ME_UL(13)
#define RBA_REG_MC_ME_LP_PCx_STANDBY0_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL9_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL9_RUN_CFG_POS                                    RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL9_RUN_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL9_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL9_LP_CFG_POS                                     RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL9_LP_CFG_LEN                                     RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL9_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL9_DBG_F_POS                                      RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL9_DBG_F_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL11_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL11_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL11_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL11_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL11_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL11_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL11_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL11_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL11_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL15_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL15_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL15_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL15_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL15_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL15_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL15_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL15_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL15_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL30_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL30_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL30_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL30_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL30_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL30_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL30_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL30_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL30_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL31_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL31_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL31_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL31_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL31_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL31_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL31_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL31_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL31_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL36_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL36_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL36_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL36_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL36_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL36_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL36_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL36_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL36_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL38_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL38_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL38_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL38_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL38_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL38_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL38_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL38_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL38_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL58_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL58_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL58_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL58_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL58_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL58_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL58_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL58_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL58_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL59_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL59_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL59_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL59_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL59_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL59_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL59_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL59_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL59_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL60_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL60_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL60_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL60_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL60_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL60_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL60_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL60_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL60_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL67_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL67_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL67_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL67_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL67_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL67_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL67_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL67_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL67_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL68_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL68_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL68_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL68_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL68_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL68_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL68_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL68_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL68_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL69_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL69_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL69_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL69_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL69_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL69_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL69_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL69_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL69_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL70_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL70_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL70_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL70_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL70_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL70_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL70_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL70_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL70_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL72_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL72_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL72_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL72_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL72_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL72_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL72_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL72_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL72_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL74_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL74_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL74_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL74_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL74_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL74_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL74_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL74_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL74_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL85_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL85_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL85_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL85_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL85_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL85_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL85_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL85_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL85_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL86_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL86_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL86_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL86_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL86_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL86_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL86_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL86_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL86_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL87_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL87_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL87_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL87_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL87_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL87_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL87_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL87_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL87_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL88_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL88_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL88_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL88_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL88_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL88_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL88_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL88_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL88_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL89_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL89_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL89_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL89_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL89_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL89_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL89_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL89_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL89_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL90_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL90_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL90_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL90_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL90_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL90_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL90_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL90_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL90_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL91_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL91_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL91_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL91_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL91_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL91_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL91_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL91_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL91_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL92_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL92_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL92_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL92_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL92_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL92_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL92_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL92_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL92_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL93_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL93_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL93_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL93_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL93_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL93_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL93_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL93_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL93_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL97_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL97_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL97_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL97_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL97_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL97_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL97_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL97_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL97_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL98_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL98_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL98_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL98_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL98_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL98_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL98_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL98_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL98_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL99_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL99_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL99_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL99_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL99_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL99_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL99_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL99_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL99_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL101_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL101_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL101_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL101_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL101_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL101_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL101_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL101_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL101_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL104_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL104_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL104_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL104_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL104_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL104_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL104_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL104_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL104_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL107_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL107_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL107_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL107_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL107_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL107_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL107_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL107_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL107_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL111_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL111_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL111_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL111_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL111_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL111_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL111_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL111_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL111_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL112_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL112_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL112_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL112_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL112_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL112_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL112_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL112_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL112_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL123_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL123_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL123_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL123_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL123_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL123_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL123_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL123_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL123_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL127_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL127_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL127_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL127_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL127_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL127_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL127_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL127_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL127_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL128_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL128_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL128_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL128_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL128_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL128_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL128_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL128_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL128_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL162_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL162_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL162_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL162_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL162_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL162_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL162_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL162_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL162_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL166_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL166_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL166_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL166_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL166_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL166_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL166_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL166_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL166_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL186_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL186_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL186_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL186_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL186_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL186_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL186_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL186_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL186_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL187_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL187_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL187_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL187_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL187_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL187_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL187_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL187_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL187_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL188_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL188_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL188_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL188_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL188_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL188_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL188_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL188_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL188_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL213_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL213_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL213_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL213_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL213_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL213_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL213_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL213_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL213_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL220_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL220_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL220_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL220_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL220_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL220_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL220_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL220_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL220_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL225_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL225_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL225_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL225_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL225_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL225_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL225_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL225_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL225_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL226_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL226_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL226_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL226_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL226_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL226_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL226_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL226_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL226_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL227_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL227_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL227_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL227_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL227_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL227_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL227_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL227_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL227_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL232_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL232_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL232_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL232_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL232_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL232_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL232_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL232_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL232_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL239_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL239_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL239_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL239_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL239_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL239_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL239_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL239_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL239_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL248_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL248_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL248_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL248_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL248_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL248_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL248_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL248_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL248_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL249_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL249_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL249_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL249_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL249_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL249_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL249_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL249_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL249_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL252_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL252_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL252_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL252_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL252_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL252_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL252_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL252_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL252_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL253_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL253_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL253_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL253_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL253_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL253_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL253_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL253_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL253_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL254_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL254_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL254_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL254_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL254_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL254_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL254_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL254_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL254_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CS_S_CORE0 (RO) */
#define RBA_REG_MC_ME_CS_S_CORE0_POS                                       RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_CS_S_CORE0_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CS_S_CORE1 (RO) */
#define RBA_REG_MC_ME_CS_S_CORE1_POS                                       RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_CS_S_CORE1_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CS_S_CORE3 (RO) */
#define RBA_REG_MC_ME_CS_S_CORE3_POS                                       RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_CS_S_CORE3_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CS_S_CORE4 (RO) */
#define RBA_REG_MC_ME_CS_S_CORE4_POS                                       RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_CS_S_CORE4_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_RESET (RO) */
#define RBA_REG_MC_ME_CCTLx_RESET_POS                                      RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_CCTLx_RESET_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_TEST (RW) */
#define RBA_REG_MC_ME_CCTLx_TEST_POS                                       RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_CCTLx_TEST_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_SAFE (RW) */
#define RBA_REG_MC_ME_CCTLx_SAFE_POS                                       RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_CCTLx_SAFE_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_DRUN (RW) */
#define RBA_REG_MC_ME_CCTLx_DRUN_POS                                       RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_CCTLx_DRUN_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_RUN0 (RW) */
#define RBA_REG_MC_ME_CCTLx_RUN0_POS                                       RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_CCTLx_RUN0_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_RUN1 (RW) */
#define RBA_REG_MC_ME_CCTLx_RUN1_POS                                       RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_CCTLx_RUN1_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_RUN2 (RW) */
#define RBA_REG_MC_ME_CCTLx_RUN2_POS                                       RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_CCTLx_RUN2_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_RUN3 (RW) */
#define RBA_REG_MC_ME_CCTLx_RUN3_POS                                       RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_CCTLx_RUN3_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_HALT0 (RO) */
#define RBA_REG_MC_ME_CCTLx_HALT0_POS                                      RBA_REG_MC_ME_UL(8)
#define RBA_REG_MC_ME_CCTLx_HALT0_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_STOP0 (RO) */
#define RBA_REG_MC_ME_CCTLx_STOP0_POS                                      RBA_REG_MC_ME_UL(10)
#define RBA_REG_MC_ME_CCTLx_STOP0_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CCTLx_STANDBY0 (RO) */
#define RBA_REG_MC_ME_CCTLx_STANDBY0_POS                                   RBA_REG_MC_ME_UL(13)
#define RBA_REG_MC_ME_CCTLx_STANDBY0_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CADDRx_RMC (RW) */
#define RBA_REG_MC_ME_CADDRx_RMC_POS                                       RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_CADDRx_RMC_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CADDRx_ADDR (RW) */
#define RBA_REG_MC_ME_CADDRx_ADDR_POS                                      RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_CADDRx_ADDR_LEN                                      RBA_REG_MC_ME_UL(30)

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
