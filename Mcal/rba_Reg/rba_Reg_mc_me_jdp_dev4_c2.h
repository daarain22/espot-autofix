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

 #ifndef RBA_MC_ME_JDP_DEV4_C2_H
 #define RBA_MC_ME_JDP_DEV4_C2_H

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
    volatile uint32 GS;                                              //[0xFFFB8000] : Global Status Register
    volatile uint32 MCTL;                                            //[0xFFFB8004] : Mode Control Register
    volatile uint32 ME;                                              //[0xFFFB8008] : Mode Enable Register
    volatile uint32 IS;                                              //[0xFFFB800C] : Interrupt Status Register
    volatile uint32 IM;                                              //[0xFFFB8010] : Interrupt Mask Register
    volatile uint32 IMTS;                                            //[0xFFFB8014] : Invalid Mode Transition Status Register
    volatile uint32 DMTS;                                            //[0xFFFB8018] : Debug Mode Transition Status Register
    volatile uint32 RESERVED0[1];                                    //[0xFFFB801C...0xFFFB801F] : reserved space
    volatile uint32 RESET_MC;                                        //[0xFFFB8020] : RESET Mode Configuration Register
    volatile uint32 TEST_MC;                                         //[0xFFFB8024] : TEST Mode Configuration Register
    volatile uint32 SAFE_MC;                                         //[0xFFFB8028] : SAFE Mode Configuration Register
    volatile uint32 DRUN_MC;                                         //[0xFFFB802C] : DRUN Mode Configuration Register
    volatile uint32 RUN_MC[4];                                       //[0xFFFB8030...0xFFFB803C] : RUN Mode Configuration Register
    volatile uint32 HALT_MC;                                         //[0xFFFB8040] : HALT0 Mode Configuration Register
    volatile uint32 RESERVED1[1];                                    //[0xFFFB8044...0xFFFB8047] : reserved space
    volatile uint32 STOP_MC;                                         //[0xFFFB8048] : STOP0 Mode Configuration Register
    volatile uint32 RESERVED2[5];                                    //[0xFFFB804C...0xFFFB805F] : reserved space
    volatile uint32 PS[8];                                           //[0xFFFB8060...0xFFFB807C] : Peripheral Status Register 0
    volatile uint32 RUN_PC[8];                                       //[0xFFFB8080...0xFFFB809C] : Run Peripheral Configuration Register
    volatile uint32 LP_PC[8];                                        //[0xFFFB80A0...0xFFFB80BC] : Low-Power Peripheral Configuration Register
    volatile uint8 RESERVED3[3];                                     //[0xFFFB80C0...0xFFFB80C2] : reserved space
    volatile uint8 PCTL3;                                            //[0xFFFB80C3] : EBI_0 Peripheral Control Register
    volatile uint8 RESERVED4[5];                                     //[0xFFFB80C4...0xFFFB80C8] : reserved space
    volatile uint8 PCTL9;                                            //[0xFFFB80C9] : LFAST_0 Peripheral Control Register
    volatile uint8 RESERVED5[1];                                     //[0xFFFB80CA...0xFFFB80CA] : reserved space
    volatile uint8 PCTL11;                                           //[0xFFFB80CB] : SIPI_0 Peripheral Control Register
    volatile uint8 RESERVED6[3];                                     //[0xFFFB80CC...0xFFFB80CE] : reserved space
    volatile uint8 PCTL15;                                           //[0xFFFB80CF] : SIUL Peripheral Control Register
    volatile uint8 RESERVED7[14];                                    //[0xFFFB80D0...0xFFFB80DD] : reserved space
    volatile uint8 PCTL30;                                           //[0xFFFB80DE] : PIT_RTC_0 Peripheral Control Register
    volatile uint8 PCTL31;                                           //[0xFFFB80DF] : PIT_RTC_1 Peripheral Control Register
    volatile uint8 RESERVED8[4];                                     //[0xFFFB80E0...0xFFFB80E3] : reserved space
    volatile uint8 PCTL36;                                           //[0xFFFB80E4] : DMAMUX_0 Peripheral Control Register
    volatile uint8 RESERVED9[1];                                     //[0xFFFB80E5...0xFFFB80E5] : reserved space
    volatile uint8 PCTL38;                                           //[0xFFFB80E6] : CRC_0 Peripheral Control Register
    volatile uint8 RESERVED10[17];                                   //[0xFFFB80E7...0xFFFB80F7] : reserved space
    volatile uint8 PCTL56;                                           //[0xFFFB80F8] : ADCSD_8 Peripheral Control Register
    volatile uint8 PCTL57;                                           //[0xFFFB80F9] : ADCSD_6 Peripheral Control Register
    volatile uint8 PCTL58;                                           //[0xFFFB80FA] : ADCSD_4 Peripheral Control Register
    volatile uint8 PCTL59;                                           //[0xFFFB80FB] : ADCSD_2 Peripheral Control Register
    volatile uint8 PCTL60;                                           //[0xFFFB80FC] : ADCSD_0 Peripheral Control Register
    volatile uint8 RESERVED11[6];                                    //[0xFFFB80FD...0xFFFB8102] : reserved space
    volatile uint8 PCTL67;                                           //[0xFFFB8103] : MCAN_4 Peripheral Control Register
    volatile uint8 PCTL68;                                           //[0xFFFB8104] : MCAN_3 Peripheral Control Register
    volatile uint8 PCTL69;                                           //[0xFFFB8105] : MCAN_2 Peripheral Control Register
    volatile uint8 PCTL70;                                           //[0xFFFB8106] : MCAN_1 Peripheral Control Register
    volatile uint8 RESERVED12[1];                                    //[0xFFFB8107...0xFFFB8107] : reserved space
    volatile uint8 PCTL72;                                           //[0xFFFB8108] : TTCAN Peripheral Control Register
    volatile uint8 RESERVED13[1];                                    //[0xFFFB8109...0xFFFB8109] : reserved space
    volatile uint8 PCTL74;                                           //[0xFFFB810A] : CAN_RAM_CTRL Peripheral Control Register
    volatile uint8 RESERVED14[9];                                    //[0xFFFB810B...0xFFFB8113] : reserved space
    volatile uint8 PCTL84;                                           //[0xFFFB8114] : LINFlexD_16 Peripheral Control Register
    volatile uint8 PCTL85;                                           //[0xFFFB8115] : LINFlexD_14 Peripheral Control Register
    volatile uint8 RESERVED15[5];                                    //[0xFFFB8116...0xFFFB811A] : reserved space
    volatile uint8 PCTL91;                                           //[0xFFFB811B] : LINFlexD_1 Peripheral Control Register
    volatile uint8 PCTL92;                                           //[0xFFFB811C] : LINFlexD_0 Peripheral Control Register
    volatile uint8 PCTL93;                                           //[0xFFFB811D] : DSPI_12 Peripheral Control Register
    volatile uint8 RESERVED16[2];                                    //[0xFFFB811E...0xFFFB811F] : reserved space
    volatile uint8 PCTL96;                                           //[0xFFFB8120] : DSPI_6 Peripheral Control Register
    volatile uint8 PCTL97;                                           //[0xFFFB8121] : DSPI_4 Peripheral Control Register
    volatile uint8 PCTL98;                                           //[0xFFFB8122] : DSPI_1 Peripheral Control Register
    volatile uint8 PCTL99;                                           //[0xFFFB8123] : DSPI_0 Peripheral Control Register
    volatile uint8 RESERVED17[1];                                    //[0xFFFB8124...0xFFFB8124] : reserved space
    volatile uint8 PCTL101;                                          //[0xFFFB8125] : IIC_0 Peripheral Control Register
    volatile uint8 RESERVED18[2];                                    //[0xFFFB8126...0xFFFB8127] : reserved space
    volatile uint8 PCTL104;                                          //[0xFFFB8128] : SENT_0 Peripheral Control Register
    volatile uint8 RESERVED19[2];                                    //[0xFFFB8129...0xFFFB812A] : reserved space
    volatile uint8 PCTL107;                                          //[0xFFFB812B] : FLEXRAY_0 Peripheral Control Register
    volatile uint8 RESERVED20[3];                                    //[0xFFFB812C...0xFFFB812E] : reserved space
    volatile uint8 PCTL111;                                          //[0xFFFB812F] : PSI5_0 Peripheral Control Register
    volatile uint8 PCTL112;                                          //[0xFFFB8130] : ADCSAR_b Peripheral Control Register
    volatile uint8 RESERVED21[10];                                   //[0xFFFB8131...0xFFFB813A] : reserved space
    volatile uint8 PCTL123;                                          //[0xFFFB813B] : ADCSAR_4 Peripheral Control Register
    volatile uint8 RESERVED22[3];                                    //[0xFFFB813C...0xFFFB813E] : reserved space
    volatile uint8 PCTL127;                                          //[0xFFFB813F] : ADCSAR_0 Peripheral Control Register
    volatile uint8 PCTL128;                                          //[0xFFFB8140] : GTMINT Peripheral Control Register
    volatile uint8 RESERVED23[33];                                   //[0xFFFB8141...0xFFFB8161] : reserved space
    volatile uint8 PCTL162;                                          //[0xFFFB8162] : PSI5_S_0 Peripheral Control Register
    volatile uint8 RESERVED24[3];                                    //[0xFFFB8163...0xFFFB8165] : reserved space
    volatile uint8 PCTL166;                                          //[0xFFFB8166] : CRC_1 Peripheral Control Register
    volatile uint8 RESERVED25[17];                                   //[0xFFFB8167...0xFFFB8177] : reserved space
    volatile uint8 PCTL184;                                          //[0xFFFB8178] : ADCSD_9 Peripheral Control Register
    volatile uint8 PCTL185;                                          //[0xFFFB8179] : ADCSD_7 Peripheral Control Register
    volatile uint8 PCTL186;                                          //[0xFFFB817A] : ADCSD_5 Peripheral Control Register
    volatile uint8 PCTL187;                                          //[0xFFFB817B] : ADCSD_3 Peripheral Control Register
    volatile uint8 PCTL188;                                          //[0xFFFB817C] : ADCSD_1 Peripheral Control Register
    volatile uint8 RESERVED26[24];                                   //[0xFFFB817D...0xFFFB8194] : reserved space
    volatile uint8 PCTL213;                                          //[0xFFFB8195] : LINFlexD_15 Peripheral Control Register
    volatile uint8 RESERVED27[6];                                    //[0xFFFB8196...0xFFFB819B] : reserved space
    volatile uint8 PCTL220;                                          //[0xFFFB819C] : LINFlexD_2 Peripheral Control Register
    volatile uint8 RESERVED28[4];                                    //[0xFFFB819D...0xFFFB81A0] : reserved space
    volatile uint8 PCTL225;                                          //[0xFFFB81A1] : DSPI_5 Peripheral Control Register
    volatile uint8 PCTL226;                                          //[0xFFFB81A2] : DSPI_3 Peripheral Control Register
    volatile uint8 PCTL227;                                          //[0xFFFB81A3] : DSPI_2 Peripheral Control Register
    volatile uint8 RESERVED29[1];                                    //[0xFFFB81A4...0xFFFB81A4] : reserved space
    volatile uint8 PCTL229;                                          //[0xFFFB81A5] : IIC_1 Peripheral Control Register
    volatile uint8 RESERVED30[2];                                    //[0xFFFB81A6...0xFFFB81A7] : reserved space
    volatile uint8 PCTL232;                                          //[0xFFFB81A8] : SENT_1 Peripheral Control Register
    volatile uint8 RESERVED31[2];                                    //[0xFFFB81A9...0xFFFB81AA] : reserved space
    volatile uint8 PCTL235;                                          //[0xFFFB81AB] : FLEXRAY_1 Peripheral Control Register
    volatile uint8 RESERVED32[3];                                    //[0xFFFB81AC...0xFFFB81AE] : reserved space
    volatile uint8 PCTL239;                                          //[0xFFFB81AF] : PSI5_1 Peripheral Control Register
    volatile uint8 RESERVED33[5];                                    //[0xFFFB81B0...0xFFFB81B4] : reserved space
    volatile uint8 PCTL245;                                          //[0xFFFB81B5] : ADCSAR_10 Peripheral Control Register
    volatile uint8 PCTL246;                                          //[0xFFFB81B6] : ADCSAR_9 Peripheral Control Register
    volatile uint8 PCTL247;                                          //[0xFFFB81B7] : ADCSAR_8 Peripheral Control Register
    volatile uint8 PCTL248;                                          //[0xFFFB81B8] : ADCSAR_7 Peripheral Control Register
    volatile uint8 PCTL249;                                          //[0xFFFB81B9] : ADCSAR_6 Peripheral Control Register
    volatile uint8 PCTL250;                                          //[0xFFFB81BA] : ADCSAR_5 Peripheral Control Register
    volatile uint8 RESERVED34[1];                                    //[0xFFFB81BB...0xFFFB81BB] : reserved space
    volatile uint8 PCTL252;                                          //[0xFFFB81BC] : ADCSAR_3 Peripheral Control Register
    volatile uint8 PCTL253;                                          //[0xFFFB81BD] : ADCSAR_2 Peripheral Control Register
    volatile uint8 PCTL254;                                          //[0xFFFB81BE] : ADCSAR_1 Peripheral Control Register
    volatile uint8 RESERVED35[1];                                    //[0xFFFB81BF...0xFFFB81BF] : reserved space
    volatile uint32 CS;                                              //[0xFFFB81C0] : Core Status Register
    volatile uint16 CCTL[5];                                         //[0xFFFB81C4...0xFFFB81CC] : CORE0 Core Control Register
    volatile uint16 RESERVED36[9];                                   //[0xFFFB81CE...0xFFFB81DF] : reserved space
    volatile uint32 CADDR[5];                                        //[0xFFFB81E0...0xFFFB81F0] : CORE0 Core Address Register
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

/* RBA_REG_MC_ME_RUN_MCx_SYSCLK (RW) */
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

/* RBA_REG_MC_ME_PS0_S_EBI_0 (RO) */
#define RBA_REG_MC_ME_PS0_S_EBI_0_POS                                      RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PS0_S_EBI_0_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS0_S_LFAST_0 (RO) */
#define RBA_REG_MC_ME_PS0_S_LFAST_0_POS                                    RBA_REG_MC_ME_UL(9)
#define RBA_REG_MC_ME_PS0_S_LFAST_0_LEN                                    RBA_REG_MC_ME_UL(1)

/* Compatibility Macro */
/* RBA_REG_MC_ME_PS0_S_DIGRF_0 (RO) */
#define RBA_REG_MC_ME_PS0_S_DIGRF_0_POS                                    RBA_REG_MC_ME_UL(9)
#define RBA_REG_MC_ME_PS0_S_DIGRF_0_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS0_S_SIPI_0 (RO) */
#define RBA_REG_MC_ME_PS0_S_SIPI_0_POS                                     RBA_REG_MC_ME_UL(11)
#define RBA_REG_MC_ME_PS0_S_SIPI_0_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS0_S_SIUL (RO) */
#define RBA_REG_MC_ME_PS0_S_SIUL_POS                                       RBA_REG_MC_ME_UL(15)
#define RBA_REG_MC_ME_PS0_S_SIUL_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS0_S_PIT_RTC_0 (RO) */
#define RBA_REG_MC_ME_PS0_S_PIT_RTC_0_POS                                  RBA_REG_MC_ME_UL(30)
#define RBA_REG_MC_ME_PS0_S_PIT_RTC_0_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS0_S_PIT_RTC_1 (RO) */
#define RBA_REG_MC_ME_PS0_S_PIT_RTC_1_POS                                  RBA_REG_MC_ME_UL(31)
#define RBA_REG_MC_ME_PS0_S_PIT_RTC_1_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_DMAMUX_0 (RO) */
#define RBA_REG_MC_ME_PS1_S_DMAMUX_0_POS                                   RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_PS1_S_DMAMUX_0_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_CRC_0 (RO) */
#define RBA_REG_MC_ME_PS1_S_CRC_0_POS                                      RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PS1_S_CRC_0_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_ADCSD_8 (RO) */
#define RBA_REG_MC_ME_PS1_S_ADCSD_8_POS                                    RBA_REG_MC_ME_UL(24)
#define RBA_REG_MC_ME_PS1_S_ADCSD_8_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_ADCSD_6 (RO) */
#define RBA_REG_MC_ME_PS1_S_ADCSD_6_POS                                    RBA_REG_MC_ME_UL(25)
#define RBA_REG_MC_ME_PS1_S_ADCSD_6_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_ADCSD_4 (RO) */
#define RBA_REG_MC_ME_PS1_S_ADCSD_4_POS                                    RBA_REG_MC_ME_UL(26)
#define RBA_REG_MC_ME_PS1_S_ADCSD_4_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_ADCSD_2 (RO) */
#define RBA_REG_MC_ME_PS1_S_ADCSD_2_POS                                    RBA_REG_MC_ME_UL(27)
#define RBA_REG_MC_ME_PS1_S_ADCSD_2_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS1_S_ADCSD_0 (RO) */
#define RBA_REG_MC_ME_PS1_S_ADCSD_0_POS                                    RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_PS1_S_ADCSD_0_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_MCAN_4 (RO) */
#define RBA_REG_MC_ME_PS2_S_MCAN_4_POS                                     RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PS2_S_MCAN_4_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_MCAN_3 (RO) */
#define RBA_REG_MC_ME_PS2_S_MCAN_3_POS                                     RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_PS2_S_MCAN_3_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_MCAN_2 (RO) */
#define RBA_REG_MC_ME_PS2_S_MCAN_2_POS                                     RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_PS2_S_MCAN_2_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_MCAN_1 (RO) */
#define RBA_REG_MC_ME_PS2_S_MCAN_1_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PS2_S_MCAN_1_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_TTCAN (RO) */
#define RBA_REG_MC_ME_PS2_S_TTCAN_POS                                      RBA_REG_MC_ME_UL(8)
#define RBA_REG_MC_ME_PS2_S_TTCAN_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_CAN_RAM_CTRL (RO) */
#define RBA_REG_MC_ME_PS2_S_CAN_RAM_CTRL_POS                               RBA_REG_MC_ME_UL(10)
#define RBA_REG_MC_ME_PS2_S_CAN_RAM_CTRL_LEN                               RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_16 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_16_POS                                RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_16_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_14 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_14_POS                                RBA_REG_MC_ME_UL(21)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_14_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_1 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_1_POS                                 RBA_REG_MC_ME_UL(27)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_1_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_LINFLEXD_0 (RO) */
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_0_POS                                 RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_PS2_S_LINFLEXD_0_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS2_S_DSPI_12 (RO) */
#define RBA_REG_MC_ME_PS2_S_DSPI_12_POS                                    RBA_REG_MC_ME_UL(29)
#define RBA_REG_MC_ME_PS2_S_DSPI_12_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_DSPI_6 (RO) */
#define RBA_REG_MC_ME_PS3_S_DSPI_6_POS                                     RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PS3_S_DSPI_6_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_DSPI_4 (RO) */
#define RBA_REG_MC_ME_PS3_S_DSPI_4_POS                                     RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_PS3_S_DSPI_4_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_DSPI_1 (RO) */
#define RBA_REG_MC_ME_PS3_S_DSPI_1_POS                                     RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_PS3_S_DSPI_1_LEN                                     RBA_REG_MC_ME_UL(1)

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

/* RBA_REG_MC_ME_PS3_S_ADCSAR_4 (RO) */
#define RBA_REG_MC_ME_PS3_S_ADCSAR_4_POS                                   RBA_REG_MC_ME_UL(27)
#define RBA_REG_MC_ME_PS3_S_ADCSAR_4_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS3_S_ADCSAR_0 (RO) */
#define RBA_REG_MC_ME_PS3_S_ADCSAR_0_POS                                   RBA_REG_MC_ME_UL(31)
#define RBA_REG_MC_ME_PS3_S_ADCSAR_0_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS4_S_GTMINT (RO) */
#define RBA_REG_MC_ME_PS4_S_GTMINT_POS                                     RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PS4_S_GTMINT_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_PSI5S_0 (RO) */
#define RBA_REG_MC_ME_PS5_S_PSI5S_0_POS                                    RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_PS5_S_PSI5S_0_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_CRC_1 (RO) */
#define RBA_REG_MC_ME_PS5_S_CRC_1_POS                                      RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PS5_S_CRC_1_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_ADCSD_9 (RO) */
#define RBA_REG_MC_ME_PS5_S_ADCSD_9_POS                                    RBA_REG_MC_ME_UL(24)
#define RBA_REG_MC_ME_PS5_S_ADCSD_9_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_ADCSD_7 (RO) */
#define RBA_REG_MC_ME_PS5_S_ADCSD_7_POS                                    RBA_REG_MC_ME_UL(25)
#define RBA_REG_MC_ME_PS5_S_ADCSD_7_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_ADCSD_5 (RO) */
#define RBA_REG_MC_ME_PS5_S_ADCSD_5_POS                                    RBA_REG_MC_ME_UL(26)
#define RBA_REG_MC_ME_PS5_S_ADCSD_5_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_ADCSD_3 (RO) */
#define RBA_REG_MC_ME_PS5_S_ADCSD_3_POS                                    RBA_REG_MC_ME_UL(27)
#define RBA_REG_MC_ME_PS5_S_ADCSD_3_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS5_S_ADCSD_1 (RO) */
#define RBA_REG_MC_ME_PS5_S_ADCSD_1_POS                                    RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_PS5_S_ADCSD_1_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_LINFLEXD_15 (RO) */
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_15_POS                                RBA_REG_MC_ME_UL(21)
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_15_LEN                                RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS6_S_LINFLEXD_2 (RO) */
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_2_POS                                 RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_PS6_S_LINFLEXD_2_LEN                                 RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_DSPI_5 (RO) */
#define RBA_REG_MC_ME_PS7_S_DSPI_5_POS                                     RBA_REG_MC_ME_UL(1)
#define RBA_REG_MC_ME_PS7_S_DSPI_5_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_DSPI_3 (RO) */
#define RBA_REG_MC_ME_PS7_S_DSPI_3_POS                                     RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_PS7_S_DSPI_3_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_DSPI_2 (RO) */
#define RBA_REG_MC_ME_PS7_S_DSPI_2_POS                                     RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PS7_S_DSPI_2_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_IIC_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_IIC_1_POS                                      RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_PS7_S_IIC_1_LEN                                      RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_SENT_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_SENT_1_POS                                     RBA_REG_MC_ME_UL(8)
#define RBA_REG_MC_ME_PS7_S_SENT_1_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_FLEXRAY_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_FLEXRAY_1_POS                                  RBA_REG_MC_ME_UL(11)
#define RBA_REG_MC_ME_PS7_S_FLEXRAY_1_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_PSI5_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_PSI5_1_POS                                     RBA_REG_MC_ME_UL(15)
#define RBA_REG_MC_ME_PS7_S_PSI5_1_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_10 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_10_POS                                  RBA_REG_MC_ME_UL(21)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_10_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_9 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_9_POS                                   RBA_REG_MC_ME_UL(22)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_9_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_8 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_8_POS                                   RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_8_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_7 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_7_POS                                   RBA_REG_MC_ME_UL(24)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_7_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_6 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_6_POS                                   RBA_REG_MC_ME_UL(25)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_6_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_5 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_5_POS                                   RBA_REG_MC_ME_UL(26)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_5_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_3 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_3_POS                                   RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_3_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_2 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_2_POS                                   RBA_REG_MC_ME_UL(29)
#define RBA_REG_MC_ME_PS7_S_ADCSAR_2_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PS7_S_ADCSAR_1 (RO) */
#define RBA_REG_MC_ME_PS7_S_ADCSAR_1_POS                                   RBA_REG_MC_ME_UL(30)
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

/* RBA_REG_MC_ME_PCTL3_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL3_RUN_CFG_POS                                    RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL3_RUN_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL3_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL3_LP_CFG_POS                                     RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL3_LP_CFG_LEN                                     RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL3_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL3_DBG_F_POS                                      RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL3_DBG_F_LEN                                      RBA_REG_MC_ME_UL(1)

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

/* RBA_REG_MC_ME_PCTL56_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL56_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL56_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL56_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL56_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL56_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL56_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL56_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL56_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL57_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL57_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL57_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL57_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL57_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL57_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL57_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL57_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL57_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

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

/* RBA_REG_MC_ME_PCTL84_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL84_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL84_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL84_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL84_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL84_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL84_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL84_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL84_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL85_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL85_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL85_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL85_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL85_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL85_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL85_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL85_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL85_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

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

/* RBA_REG_MC_ME_PCTL96_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL96_RUN_CFG_POS                                   RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL96_RUN_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL96_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL96_LP_CFG_POS                                    RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL96_LP_CFG_LEN                                    RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL96_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL96_DBG_F_POS                                     RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL96_DBG_F_LEN                                     RBA_REG_MC_ME_UL(1)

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

/* RBA_REG_MC_ME_PCTL184_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL184_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL184_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL184_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL184_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL184_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL184_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL184_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL184_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL185_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL185_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL185_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL185_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL185_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL185_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL185_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL185_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL185_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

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

/* RBA_REG_MC_ME_PCTL229_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL229_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL229_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL229_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL229_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL229_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL229_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL229_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL229_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL232_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL232_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL232_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL232_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL232_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL232_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL232_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL232_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL232_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL235_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL235_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL235_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL235_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL235_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL235_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL235_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL235_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL235_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL239_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL239_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL239_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL239_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL239_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL239_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL239_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL239_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL239_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL245_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL245_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL245_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL245_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL245_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL245_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL245_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL245_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL245_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL246_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL246_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL246_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL246_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL246_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL246_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL246_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL246_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL246_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_PCTL247_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL247_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL247_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL247_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL247_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL247_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL247_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL247_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL247_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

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

/* RBA_REG_MC_ME_PCTL250_RUN_CFG (RW) */
#define RBA_REG_MC_ME_PCTL250_RUN_CFG_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_PCTL250_RUN_CFG_LEN                                  RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL250_LP_CFG (RW) */
#define RBA_REG_MC_ME_PCTL250_LP_CFG_POS                                   RBA_REG_MC_ME_UL(3)
#define RBA_REG_MC_ME_PCTL250_LP_CFG_LEN                                   RBA_REG_MC_ME_UL(3)

/* RBA_REG_MC_ME_PCTL250_DBG_F (RW) */
#define RBA_REG_MC_ME_PCTL250_DBG_F_POS                                    RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_PCTL250_DBG_F_LEN                                    RBA_REG_MC_ME_UL(1)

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

/* RBA_REG_MC_ME_CS_S_CORE2 (RO) */
#define RBA_REG_MC_ME_CS_S_CORE2_POS                                       RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_CS_S_CORE2_LEN                                       RBA_REG_MC_ME_UL(1)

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

/* RBA_REG_MC_ME_CADDRx_RMC (RW) */
#define RBA_REG_MC_ME_CADDRx_RMC_POS                                       RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_CADDRx_RMC_LEN                                       RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_CADDRx_ADDR (RW) */
#define RBA_REG_MC_ME_CADDRx_ADDR_POS                                      RBA_REG_MC_ME_UL(2)
#define RBA_REG_MC_ME_CADDRx_ADDR_LEN                                      RBA_REG_MC_ME_UL(30)

/* Compatibility macros */
/* RBA_REG_MC_ME_HALT0_MC_SYSCLK (RW) */
#define RBA_REG_MC_ME_HALT0_MC_SYSCLK_POS                                  RBA_REG_MC_ME_UL(0)
#define RBA_REG_MC_ME_HALT0_MC_SYSCLK_LEN                                  RBA_REG_MC_ME_UL(4)

/* RBA_REG_MC_ME_HALT0_MC_IRCON (RO) */
#define RBA_REG_MC_ME_HALT0_MC_IRCON_POS                                   RBA_REG_MC_ME_UL(4)
#define RBA_REG_MC_ME_HALT0_MC_IRCON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT0_MC_XOSCON (RW) */
#define RBA_REG_MC_ME_HALT0_MC_XOSCON_POS                                  RBA_REG_MC_ME_UL(5)
#define RBA_REG_MC_ME_HALT0_MC_XOSCON_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT0_MC_PLL0ON (RW) */
#define RBA_REG_MC_ME_HALT0_MC_PLL0ON_POS                                  RBA_REG_MC_ME_UL(6)
#define RBA_REG_MC_ME_HALT0_MC_PLL0ON_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT0_MC_PLL1ON (RW) */
#define RBA_REG_MC_ME_HALT0_MC_PLL1ON_POS                                  RBA_REG_MC_ME_UL(7)
#define RBA_REG_MC_ME_HALT0_MC_PLL1ON_LEN                                  RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT0_MC_FLAON (RW) */
#define RBA_REG_MC_ME_HALT0_MC_FLAON_POS                                   RBA_REG_MC_ME_UL(16)
#define RBA_REG_MC_ME_HALT0_MC_FLAON_LEN                                   RBA_REG_MC_ME_UL(2)

/* RBA_REG_MC_ME_HALT0_MC_MVRON (RO) */
#define RBA_REG_MC_ME_HALT0_MC_MVRON_POS                                   RBA_REG_MC_ME_UL(20)
#define RBA_REG_MC_ME_HALT0_MC_MVRON_LEN                                   RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT0_MC_PDO (RO) */
#define RBA_REG_MC_ME_HALT0_MC_PDO_POS                                     RBA_REG_MC_ME_UL(23)
#define RBA_REG_MC_ME_HALT0_MC_PDO_LEN                                     RBA_REG_MC_ME_UL(1)

/* RBA_REG_MC_ME_HALT0_MC_PWRLVL (RO) */
#define RBA_REG_MC_ME_HALT0_MC_PWRLVL_POS                                  RBA_REG_MC_ME_UL(28)
#define RBA_REG_MC_ME_HALT0_MC_PWRLVL_LEN                                  RBA_REG_MC_ME_UL(3)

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
