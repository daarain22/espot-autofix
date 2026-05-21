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

 #ifndef RBA_DMA_IFX_DEV3B_H
 #define RBA_DMA_IFX_DEV3B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_DMA_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module DMA on tc27x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 RDCRCR;                                          // DMA Channel Read Data CRC Register
    volatile uint32 SDCRCR;                                          // DMA Channel Source and Destination Address CRC Register
    volatile uint32 SADR;                                            // DMA Channel Source Address Register
    volatile uint32 DADR;                                            // DMA Channel Destination Address Register x
    volatile uint32 ADICR;                                           // DMA Channel Address and Interrupt Control Register x
    volatile uint32 CHCFGR;                                          // DMA Channel Configuration Register
    volatile uint32 SHADR;                                           // DMA Channel Shadow Address Register
    volatile uint32 CHCSR;                                           // DMA Channel Control and Status Register
} rba_Reg_DMA_ChanRegs_tst;

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0010000] : DMA Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0010004...0xF0010007] : reserved space
    volatile uint32 ID;                                              //[0xF0010008] : Module Identification Register
    volatile uint32 RESERVED1[5];                                    //[0xF001000C...0xF001001F] : reserved space
    volatile uint32 MEMCON;                                          //[0xF0010020] : DMA Memory Control Register
    volatile uint32 RESERVED2[7];                                    //[0xF0010024...0xF001003F] : reserved space
    volatile uint32 ACCEN00;                                         //[0xF0010040...0xF0010044] : DMA Hardware Resource 0 Access Enable Register 0
    volatile uint32 ACCEN01;                                         //[0xF0010040...0xF0010044] : DMA Hardware Resource 0 Access Enable Register 0
    volatile uint32 ACCEN10;                                         //[0xF0010048] : DMA Hardware Resource 1 Access Enable Register 0
    volatile uint32 ACCEN11;                                         //[0xF001004C] : DMA Hardware Resource 1 Access Enable Register 1
    volatile uint32 ACCEN20;                                         //[0xF0010050] : DMA Hardware Resource 2 Access Enable Register 0
    volatile uint32 ACCEN21;                                         //[0xF0010054] : DMA Hardware Resource 2 Access Enable Register 1
    volatile uint32 ACCEN30;                                         //[0xF0010058] : DMA Hardware Resource 3 Access Enable Register 0
    volatile uint32 ACCEN31;                                         //[0xF001005C] : DMA Hardware Resource 3 Access Enable Register 1
    volatile uint32 RESERVED3[48];                                   //[0xF0010060...0xF001011F] : reserved space
    volatile uint32 EER0;                                            //[0xF0010120] : DMA Enable Error Register 0
    volatile uint32 ERRSR0;                                          //[0xF0010124] : DMA Error Status Register 0
    volatile uint32 CLRE0;                                           //[0xF0010128] : DMA Clear Error Register 0
    volatile uint32 RESERVED4[1];                                    //[0xF001012C...0xF001012F] : reserved space
    volatile uint32 ME0SR;                                           //[0xF0010130] : DMA Move Engine 0 Status Register
    volatile uint32 RESERVED5[3];                                    //[0xF0010134...0xF001013F] : reserved space
    volatile uint32 ME00R;                                           //[0xF0010140] : DMA Move Engine 0 Read Register 0
    volatile uint32 ME01R;                                           //[0xF0010144] : DMA Move Engine 0 Read Register 1
    volatile uint32 ME02R;                                           //[0xF0010148] : DMA Move Engine 0 Read Register 2
    volatile uint32 ME03R;                                           //[0xF001014C] : DMA Move Engine 0 Read Register 3
    volatile uint32 ME04R;                                           //[0xF0010150] : DMA Move Engine 0 Read Register 4
    volatile uint32 ME05R;                                           //[0xF0010154] : DMA Move Engine 0 Read Register 5
    volatile uint32 ME06R;                                           //[0xF0010158] : DMA Move Engine 0 Read Register 6
    volatile uint32 ME07R;                                           //[0xF001015C] : DMA Move Engine 0 Read Register 7
    volatile uint32 RESERVED6[8];                                    //[0xF0010160...0xF001017F] : reserved space
    volatile uint32 ME0RDCRC;                                        //[0xF0010180] : DMA Move Engine 0 Channel Read Data CRC Register
    volatile uint32 ME0SDCRC;                                        //[0xF0010184] : DMA Move Engine 0 Channel Source and Destination Address CRC Register
    volatile uint32 ME0SADR;                                         //[0xF0010188] : DMA Move Engine 0 Channel Source Address Register
    volatile uint32 ME0DADR;                                         //[0xF001018C] : DMA Move Engine 0 Channel Destination Address Register x
    volatile uint32 ME0ADICR;                                        //[0xF0010190] : DMA Move Engine 0 Channel Address and Interrupt Control Register
    volatile uint32 ME0CHCR;                                         //[0xF0010194] : DMA Move Engine 0 Channel Control Register
    volatile uint32 ME0SHADR;                                        //[0xF0010198] : DMA Move Engine 0 Channel Shadow Address Register
    volatile uint32 ME0CHSR;                                         //[0xF001019C] : DMA Move Engine 0 Channel Status Register
    volatile uint32 RESERVED7[992];                                  //[0xF00101A0...0xF001111F] : reserved space
    volatile uint32 EER1;                                            //[0xF0011120] : DMA Enable Error Register 1
    volatile uint32 ERRSR1;                                          //[0xF0011124] : DMA Error Status Register 1
    volatile uint32 CLRE1;                                           //[0xF0011128] : DMA Clear Error Register 1
    volatile uint32 RESERVED8[1];                                    //[0xF001112C...0xF001112F] : reserved space
    volatile uint32 ME1SR;                                           //[0xF0011130] : DMA Move Engine 1 Status Register
    volatile uint32 RESERVED9[3];                                    //[0xF0011134...0xF001113F] : reserved space
    volatile uint32 ME10R;                                           //[0xF0011140] : DMA Move Engine 1 Read Register 0
    volatile uint32 ME11R;                                           //[0xF0011144] : DMA Move Engine 1 Read Register 1
    volatile uint32 ME12R;                                           //[0xF0011148] : DMA Move Engine 1 Read Register 2
    volatile uint32 ME13R;                                           //[0xF001114C] : DMA Move Engine 1 Read Register 3
    volatile uint32 ME14R;                                           //[0xF0011150] : DMA Move Engine 1 Read Register 4
    volatile uint32 ME15R;                                           //[0xF0011154] : DMA Move Engine 1 Read Register 5
    volatile uint32 ME16R;                                           //[0xF0011158] : DMA Move Engine 1 Read Register 6
    volatile uint32 ME17R;                                           //[0xF001115C] : DMA Move Engine 1 Read Register 7
    volatile uint32 RESERVED10[8];                                   //[0xF0011160...0xF001117F] : reserved space
    volatile uint32 ME1RDCRC;                                        //[0xF0011180] : DMA Move Engine 1 Channel Read Data CRC Register
    volatile uint32 ME1SDCRC;                                        //[0xF0011184] : DMA Move Engine 1 Channel Source and Destination Address CRC Register
    volatile uint32 ME1SADR;                                         //[0xF0011188] : DMA Move Engine 1 Channel Source Address Register
    volatile uint32 ME1DADR;                                         //[0xF001118C] : DMA Move Engine 1 Channel Destination Address Register x
    volatile uint32 ME1ADICR;                                        //[0xF0011190] : DMA Move Engine 1 Channel Address and Interrupt Control Register
    volatile uint32 ME1CHCR;                                         //[0xF0011194] : DMA Move Engine 1 Channel Control Register
    volatile uint32 ME1SHADR;                                        //[0xF0011198] : DMA Move Engine 1 Channel Shadow Address Register
    volatile uint32 ME1CHSR;                                         //[0xF001119C] : DMA Move Engine 1 Channel Status Register
    volatile uint32 RESERVED11[24];                                  //[0xF00111A0...0xF00111FF] : reserved space
    volatile uint32 OTSS;                                            //[0xF0011200] : DMA OCDS Trigger Set Select
    volatile uint32 ERRINTR;                                         //[0xF0011204] : DMA Error Interrupt Set Register
    volatile uint32 PRR[2];                                          //[0xF0011208...0xF001120C] : Pattern Read Register 0
    volatile uint32 TIME;                                            //[0xF0011210] : Time Register
    volatile uint32 RESERVED12[59];                                  //[0xF0011214...0xF00112FF] : reserved space
    volatile uint32 MODE[4];                                         //[0xF0011300...0xF001130C] : DMA Mode Register 0
    volatile uint32 RESERVED13[316];                                 //[0xF0011310...0xF00117FF] : reserved space
    volatile uint32 HRR[64];                                         //[0xF0011800...0xF00118FC] : DMA Channel Hardware Resource Register 000
    volatile uint32 RESERVED14[64];                                  //[0xF0011900...0xF00119FF] : reserved space
    volatile uint32 SUSENR[64];                                      //[0xF0011A00...0xF0011AFC] : DMA Suspend Enable Register 000
    volatile uint32 RESERVED15[64];                                  //[0xF0011B00...0xF0011BFF] : reserved space
    volatile uint32 SUSACR[64];                                      //[0xF0011C00...0xF0011CFC] : DMA Suspend Acknowledge Register 000
    volatile uint32 RESERVED16[64];                                  //[0xF0011D00...0xF0011DFF] : reserved space
    volatile uint32 TSR[64];                                         //[0xF0011E00...0xF0011EFC] : DMA Transaction State Register 000
    volatile uint32 RESERVED17[64];                                  //[0xF0011F00...0xF0011FFF] : reserved space
    rba_Reg_DMA_ChanRegs_tst       CH[64];
} rba_Reg_DMA_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_DMA_tst DMA              RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * USER DEFINED DECLARATIONS START HERE! (do not remove this comment)
 ***************************************************************************************************
*/

/*
 ***************************************************************************************************
 * Definitions of bits and bit fields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 31                      |              Bit 0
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

/* RBA_REG_DMA_CLC_DISR (RW) */
#define RBA_REG_DMA_CLC_DISR_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CLC_DISR_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLC_DISS (RH) */
#define RBA_REG_DMA_CLC_DISS_POS                                           RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_CLC_DISS_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLC_EDIS (RW) */
#define RBA_REG_DMA_CLC_EDIS_POS                                           RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_CLC_EDIS_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLC_RES (R) */
#define RBA_REG_DMA_CLC_RES_POS                                            RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_CLC_RES_LEN                                            RBA_REG_DMA_UL(28)

/* RBA_REG_DMA_ID_MOD_REV (R) */
#define RBA_REG_DMA_ID_MOD_REV_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ID_MOD_REV_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ID_MOD_TYPE (R) */
#define RBA_REG_DMA_ID_MOD_TYPE_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ID_MOD_TYPE_LEN                                        RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ID_MOD_NUMBER (R) */
#define RBA_REG_DMA_ID_MOD_NUMBER_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ID_MOD_NUMBER_LEN                                      RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_MEMCON_RES (R) */
#define RBA_REG_DMA_MEMCON_RES_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_MEMCON_RES_LEN                                         RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_MEMCON_INTERR (RWH) */
#define RBA_REG_DMA_MEMCON_INTERR_POS                                      RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_MEMCON_INTERR_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_MEMCON_RMWERR (RWH) */
#define RBA_REG_DMA_MEMCON_RMWERR_POS                                      RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_MEMCON_RMWERR_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_MEMCON_DATAERR (RWH) */
#define RBA_REG_DMA_MEMCON_DATAERR_POS                                     RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_MEMCON_DATAERR_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_MEMCON_PMIC (W) */
#define RBA_REG_DMA_MEMCON_PMIC_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_MEMCON_PMIC_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_MEMCON_ERRDIS (RW) */
#define RBA_REG_DMA_MEMCON_ERRDIS_POS                                      RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_MEMCON_ERRDIS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN0 (RW) */
#define RBA_REG_DMA_ACCEN00_EN0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN00_EN0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN1 (RW) */
#define RBA_REG_DMA_ACCEN00_EN1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ACCEN00_EN1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN2 (RW) */
#define RBA_REG_DMA_ACCEN00_EN2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ACCEN00_EN2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN3 (RW) */
#define RBA_REG_DMA_ACCEN00_EN3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ACCEN00_EN3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN4 (RW) */
#define RBA_REG_DMA_ACCEN00_EN4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ACCEN00_EN4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN5 (RW) */
#define RBA_REG_DMA_ACCEN00_EN5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ACCEN00_EN5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN6 (RW) */
#define RBA_REG_DMA_ACCEN00_EN6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ACCEN00_EN6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN7 (RW) */
#define RBA_REG_DMA_ACCEN00_EN7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ACCEN00_EN7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN8 (RW) */
#define RBA_REG_DMA_ACCEN00_EN8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ACCEN00_EN8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN9 (RW) */
#define RBA_REG_DMA_ACCEN00_EN9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_ACCEN00_EN9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN10 (RW) */
#define RBA_REG_DMA_ACCEN00_EN10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_ACCEN00_EN10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN11 (RW) */
#define RBA_REG_DMA_ACCEN00_EN11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_ACCEN00_EN11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN12 (RW) */
#define RBA_REG_DMA_ACCEN00_EN12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ACCEN00_EN12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN13 (RW) */
#define RBA_REG_DMA_ACCEN00_EN13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_ACCEN00_EN13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN14 (RW) */
#define RBA_REG_DMA_ACCEN00_EN14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ACCEN00_EN14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN15 (RW) */
#define RBA_REG_DMA_ACCEN00_EN15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ACCEN00_EN15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN16 (RW) */
#define RBA_REG_DMA_ACCEN00_EN16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ACCEN00_EN16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN17 (RW) */
#define RBA_REG_DMA_ACCEN00_EN17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ACCEN00_EN17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN18 (RW) */
#define RBA_REG_DMA_ACCEN00_EN18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ACCEN00_EN18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN19 (RW) */
#define RBA_REG_DMA_ACCEN00_EN19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ACCEN00_EN19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN20 (RW) */
#define RBA_REG_DMA_ACCEN00_EN20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ACCEN00_EN20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN21 (RW) */
#define RBA_REG_DMA_ACCEN00_EN21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ACCEN00_EN21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN22 (RW) */
#define RBA_REG_DMA_ACCEN00_EN22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ACCEN00_EN22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN23 (RW) */
#define RBA_REG_DMA_ACCEN00_EN23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ACCEN00_EN23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN24 (RW) */
#define RBA_REG_DMA_ACCEN00_EN24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ACCEN00_EN24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN25 (RW) */
#define RBA_REG_DMA_ACCEN00_EN25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ACCEN00_EN25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN26 (RW) */
#define RBA_REG_DMA_ACCEN00_EN26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ACCEN00_EN26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN27 (RW) */
#define RBA_REG_DMA_ACCEN00_EN27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_ACCEN00_EN27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN28 (RW) */
#define RBA_REG_DMA_ACCEN00_EN28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ACCEN00_EN28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN29 (RW) */
#define RBA_REG_DMA_ACCEN00_EN29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_ACCEN00_EN29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN30 (RW) */
#define RBA_REG_DMA_ACCEN00_EN30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ACCEN00_EN30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN00_EN31 (RW) */
#define RBA_REG_DMA_ACCEN00_EN31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ACCEN00_EN31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN01_RES (R) */
#define RBA_REG_DMA_ACCEN01_RES_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN01_RES_LEN                                        RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ACCEN10_EN0 (RW) */
#define RBA_REG_DMA_ACCEN10_EN0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN10_EN0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN1 (RW) */
#define RBA_REG_DMA_ACCEN10_EN1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ACCEN10_EN1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN2 (RW) */
#define RBA_REG_DMA_ACCEN10_EN2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ACCEN10_EN2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN3 (RW) */
#define RBA_REG_DMA_ACCEN10_EN3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ACCEN10_EN3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN4 (RW) */
#define RBA_REG_DMA_ACCEN10_EN4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ACCEN10_EN4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN5 (RW) */
#define RBA_REG_DMA_ACCEN10_EN5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ACCEN10_EN5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN6 (RW) */
#define RBA_REG_DMA_ACCEN10_EN6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ACCEN10_EN6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN7 (RW) */
#define RBA_REG_DMA_ACCEN10_EN7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ACCEN10_EN7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN8 (RW) */
#define RBA_REG_DMA_ACCEN10_EN8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ACCEN10_EN8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN9 (RW) */
#define RBA_REG_DMA_ACCEN10_EN9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_ACCEN10_EN9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN10 (RW) */
#define RBA_REG_DMA_ACCEN10_EN10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_ACCEN10_EN10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN11 (RW) */
#define RBA_REG_DMA_ACCEN10_EN11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_ACCEN10_EN11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN12 (RW) */
#define RBA_REG_DMA_ACCEN10_EN12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ACCEN10_EN12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN13 (RW) */
#define RBA_REG_DMA_ACCEN10_EN13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_ACCEN10_EN13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN14 (RW) */
#define RBA_REG_DMA_ACCEN10_EN14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ACCEN10_EN14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN15 (RW) */
#define RBA_REG_DMA_ACCEN10_EN15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ACCEN10_EN15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN16 (RW) */
#define RBA_REG_DMA_ACCEN10_EN16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ACCEN10_EN16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN17 (RW) */
#define RBA_REG_DMA_ACCEN10_EN17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ACCEN10_EN17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN18 (RW) */
#define RBA_REG_DMA_ACCEN10_EN18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ACCEN10_EN18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN19 (RW) */
#define RBA_REG_DMA_ACCEN10_EN19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ACCEN10_EN19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN20 (RW) */
#define RBA_REG_DMA_ACCEN10_EN20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ACCEN10_EN20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN21 (RW) */
#define RBA_REG_DMA_ACCEN10_EN21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ACCEN10_EN21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN22 (RW) */
#define RBA_REG_DMA_ACCEN10_EN22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ACCEN10_EN22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN23 (RW) */
#define RBA_REG_DMA_ACCEN10_EN23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ACCEN10_EN23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN24 (RW) */
#define RBA_REG_DMA_ACCEN10_EN24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ACCEN10_EN24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN25 (RW) */
#define RBA_REG_DMA_ACCEN10_EN25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ACCEN10_EN25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN26 (RW) */
#define RBA_REG_DMA_ACCEN10_EN26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ACCEN10_EN26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN27 (RW) */
#define RBA_REG_DMA_ACCEN10_EN27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_ACCEN10_EN27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN28 (RW) */
#define RBA_REG_DMA_ACCEN10_EN28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ACCEN10_EN28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN29 (RW) */
#define RBA_REG_DMA_ACCEN10_EN29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_ACCEN10_EN29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN30 (RW) */
#define RBA_REG_DMA_ACCEN10_EN30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ACCEN10_EN30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN10_EN31 (RW) */
#define RBA_REG_DMA_ACCEN10_EN31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ACCEN10_EN31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN11_RES (R) */
#define RBA_REG_DMA_ACCEN11_RES_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN11_RES_LEN                                        RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ACCEN20_EN0 (RW) */
#define RBA_REG_DMA_ACCEN20_EN0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN20_EN0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN1 (RW) */
#define RBA_REG_DMA_ACCEN20_EN1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ACCEN20_EN1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN2 (RW) */
#define RBA_REG_DMA_ACCEN20_EN2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ACCEN20_EN2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN3 (RW) */
#define RBA_REG_DMA_ACCEN20_EN3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ACCEN20_EN3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN4 (RW) */
#define RBA_REG_DMA_ACCEN20_EN4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ACCEN20_EN4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN5 (RW) */
#define RBA_REG_DMA_ACCEN20_EN5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ACCEN20_EN5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN6 (RW) */
#define RBA_REG_DMA_ACCEN20_EN6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ACCEN20_EN6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN7 (RW) */
#define RBA_REG_DMA_ACCEN20_EN7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ACCEN20_EN7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN8 (RW) */
#define RBA_REG_DMA_ACCEN20_EN8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ACCEN20_EN8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN9 (RW) */
#define RBA_REG_DMA_ACCEN20_EN9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_ACCEN20_EN9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN10 (RW) */
#define RBA_REG_DMA_ACCEN20_EN10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_ACCEN20_EN10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN11 (RW) */
#define RBA_REG_DMA_ACCEN20_EN11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_ACCEN20_EN11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN12 (RW) */
#define RBA_REG_DMA_ACCEN20_EN12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ACCEN20_EN12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN13 (RW) */
#define RBA_REG_DMA_ACCEN20_EN13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_ACCEN20_EN13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN14 (RW) */
#define RBA_REG_DMA_ACCEN20_EN14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ACCEN20_EN14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN15 (RW) */
#define RBA_REG_DMA_ACCEN20_EN15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ACCEN20_EN15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN16 (RW) */
#define RBA_REG_DMA_ACCEN20_EN16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ACCEN20_EN16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN17 (RW) */
#define RBA_REG_DMA_ACCEN20_EN17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ACCEN20_EN17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN18 (RW) */
#define RBA_REG_DMA_ACCEN20_EN18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ACCEN20_EN18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN19 (RW) */
#define RBA_REG_DMA_ACCEN20_EN19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ACCEN20_EN19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN20 (RW) */
#define RBA_REG_DMA_ACCEN20_EN20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ACCEN20_EN20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN21 (RW) */
#define RBA_REG_DMA_ACCEN20_EN21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ACCEN20_EN21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN22 (RW) */
#define RBA_REG_DMA_ACCEN20_EN22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ACCEN20_EN22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN23 (RW) */
#define RBA_REG_DMA_ACCEN20_EN23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ACCEN20_EN23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN24 (RW) */
#define RBA_REG_DMA_ACCEN20_EN24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ACCEN20_EN24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN25 (RW) */
#define RBA_REG_DMA_ACCEN20_EN25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ACCEN20_EN25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN26 (RW) */
#define RBA_REG_DMA_ACCEN20_EN26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ACCEN20_EN26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN27 (RW) */
#define RBA_REG_DMA_ACCEN20_EN27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_ACCEN20_EN27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN28 (RW) */
#define RBA_REG_DMA_ACCEN20_EN28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ACCEN20_EN28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN29 (RW) */
#define RBA_REG_DMA_ACCEN20_EN29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_ACCEN20_EN29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN30 (RW) */
#define RBA_REG_DMA_ACCEN20_EN30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ACCEN20_EN30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN20_EN31 (RW) */
#define RBA_REG_DMA_ACCEN20_EN31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ACCEN20_EN31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN21_RES (R) */
#define RBA_REG_DMA_ACCEN21_RES_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN21_RES_LEN                                        RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ACCEN30_EN0 (RW) */
#define RBA_REG_DMA_ACCEN30_EN0_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN30_EN0_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN1 (RW) */
#define RBA_REG_DMA_ACCEN30_EN1_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ACCEN30_EN1_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN2 (RW) */
#define RBA_REG_DMA_ACCEN30_EN2_POS                                        RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_ACCEN30_EN2_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN3 (RW) */
#define RBA_REG_DMA_ACCEN30_EN3_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ACCEN30_EN3_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN4 (RW) */
#define RBA_REG_DMA_ACCEN30_EN4_POS                                        RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ACCEN30_EN4_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN5 (RW) */
#define RBA_REG_DMA_ACCEN30_EN5_POS                                        RBA_REG_DMA_UL(5)
#define RBA_REG_DMA_ACCEN30_EN5_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN6 (RW) */
#define RBA_REG_DMA_ACCEN30_EN6_POS                                        RBA_REG_DMA_UL(6)
#define RBA_REG_DMA_ACCEN30_EN6_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN7 (RW) */
#define RBA_REG_DMA_ACCEN30_EN7_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ACCEN30_EN7_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN8 (RW) */
#define RBA_REG_DMA_ACCEN30_EN8_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ACCEN30_EN8_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN9 (RW) */
#define RBA_REG_DMA_ACCEN30_EN9_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_ACCEN30_EN9_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN10 (RW) */
#define RBA_REG_DMA_ACCEN30_EN10_POS                                       RBA_REG_DMA_UL(10)
#define RBA_REG_DMA_ACCEN30_EN10_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN11 (RW) */
#define RBA_REG_DMA_ACCEN30_EN11_POS                                       RBA_REG_DMA_UL(11)
#define RBA_REG_DMA_ACCEN30_EN11_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN12 (RW) */
#define RBA_REG_DMA_ACCEN30_EN12_POS                                       RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ACCEN30_EN12_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN13 (RW) */
#define RBA_REG_DMA_ACCEN30_EN13_POS                                       RBA_REG_DMA_UL(13)
#define RBA_REG_DMA_ACCEN30_EN13_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN14 (RW) */
#define RBA_REG_DMA_ACCEN30_EN14_POS                                       RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ACCEN30_EN14_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN15 (RW) */
#define RBA_REG_DMA_ACCEN30_EN15_POS                                       RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ACCEN30_EN15_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN16 (RW) */
#define RBA_REG_DMA_ACCEN30_EN16_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ACCEN30_EN16_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN17 (RW) */
#define RBA_REG_DMA_ACCEN30_EN17_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ACCEN30_EN17_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN18 (RW) */
#define RBA_REG_DMA_ACCEN30_EN18_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ACCEN30_EN18_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN19 (RW) */
#define RBA_REG_DMA_ACCEN30_EN19_POS                                       RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ACCEN30_EN19_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN20 (RW) */
#define RBA_REG_DMA_ACCEN30_EN20_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ACCEN30_EN20_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN21 (RW) */
#define RBA_REG_DMA_ACCEN30_EN21_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ACCEN30_EN21_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN22 (RW) */
#define RBA_REG_DMA_ACCEN30_EN22_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ACCEN30_EN22_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN23 (RW) */
#define RBA_REG_DMA_ACCEN30_EN23_POS                                       RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ACCEN30_EN23_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN24 (RW) */
#define RBA_REG_DMA_ACCEN30_EN24_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ACCEN30_EN24_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN25 (RW) */
#define RBA_REG_DMA_ACCEN30_EN25_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ACCEN30_EN25_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN26 (RW) */
#define RBA_REG_DMA_ACCEN30_EN26_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ACCEN30_EN26_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN27 (RW) */
#define RBA_REG_DMA_ACCEN30_EN27_POS                                       RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_ACCEN30_EN27_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN28 (RW) */
#define RBA_REG_DMA_ACCEN30_EN28_POS                                       RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ACCEN30_EN28_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN29 (RW) */
#define RBA_REG_DMA_ACCEN30_EN29_POS                                       RBA_REG_DMA_UL(29)
#define RBA_REG_DMA_ACCEN30_EN29_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN30 (RW) */
#define RBA_REG_DMA_ACCEN30_EN30_POS                                       RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ACCEN30_EN30_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN30_EN31 (RW) */
#define RBA_REG_DMA_ACCEN30_EN31_POS                                       RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_ACCEN30_EN31_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ACCEN31_RES (R) */
#define RBA_REG_DMA_ACCEN31_RES_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ACCEN31_RES_LEN                                        RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_EER0_RES (R) */
#define RBA_REG_DMA_EER0_RES_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_EER0_RES_LEN                                           RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_EER0_ESER (RW) */
#define RBA_REG_DMA_EER0_ESER_POS                                          RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_EER0_ESER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER0_EDER (RW) */
#define RBA_REG_DMA_EER0_EDER_POS                                          RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_EER0_EDER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER0_ERER (RW) */
#define RBA_REG_DMA_EER0_ERER_POS                                          RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_EER0_ERER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER0_ELER (RW) */
#define RBA_REG_DMA_EER0_ELER_POS                                          RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_EER0_ELER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_LEC (RH) */
#define RBA_REG_DMA_ERRSR0_LEC_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ERRSR0_LEC_LEN                                         RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ERRSR0_RES (R) */
#define RBA_REG_DMA_ERRSR0_RES_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ERRSR0_RES_LEN                                         RBA_REG_DMA_UL(9)

/* RBA_REG_DMA_ERRSR0_SER (RH) */
#define RBA_REG_DMA_ERRSR0_SER_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ERRSR0_SER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_DER (RH) */
#define RBA_REG_DMA_ERRSR0_DER_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ERRSR0_DER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_SPBER (RH) */
#define RBA_REG_DMA_ERRSR0_SPBER_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ERRSR0_SPBER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_SRIER (RH) */
#define RBA_REG_DMA_ERRSR0_SRIER_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ERRSR0_SRIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_RAMER (RH) */
#define RBA_REG_DMA_ERRSR0_RAMER_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ERRSR0_RAMER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_SLLER (RH) */
#define RBA_REG_DMA_ERRSR0_SLLER_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ERRSR0_SLLER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR0_DLLER (RH) */
#define RBA_REG_DMA_ERRSR0_DLLER_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ERRSR0_DLLER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_RES (R) */
#define RBA_REG_DMA_CLRE0_RES_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CLRE0_RES_LEN                                          RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_CLRE0_CSER (W) */
#define RBA_REG_DMA_CLRE0_CSER_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CLRE0_CSER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CDER (W) */
#define RBA_REG_DMA_CLRE0_CDER_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CLRE0_CDER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CSPBER (W) */
#define RBA_REG_DMA_CLRE0_CSPBER_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CLRE0_CSPBER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CSRIER (W) */
#define RBA_REG_DMA_CLRE0_CSRIER_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CLRE0_CSRIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CRAMER (W) */
#define RBA_REG_DMA_CLRE0_CRAMER_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CLRE0_CRAMER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CSLLER (W) */
#define RBA_REG_DMA_CLRE0_CSLLER_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CLRE0_CSLLER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE0_CDLLER (W) */
#define RBA_REG_DMA_CLRE0_CDLLER_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CLRE0_CDLLER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0SR_RS (RH) */
#define RBA_REG_DMA_ME0SR_RS_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0SR_RS_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0SR_RES (R) */
#define RBA_REG_DMA_ME0SR_RES_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ME0SR_RES_LEN                                          RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME0SR_WS (RH) */
#define RBA_REG_DMA_ME0SR_WS_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ME0SR_WS_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0SR_CH (RH) */
#define RBA_REG_DMA_ME0SR_CH_POS                                           RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME0SR_CH_LEN                                           RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ME00R_RD00 (RH) */
#define RBA_REG_DMA_ME00R_RD00_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME00R_RD00_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME00R_RD01 (RH) */
#define RBA_REG_DMA_ME00R_RD01_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME00R_RD01_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME00R_RD02 (RH) */
#define RBA_REG_DMA_ME00R_RD02_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME00R_RD02_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME00R_RD03 (RH) */
#define RBA_REG_DMA_ME00R_RD03_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME00R_RD03_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME01R_RD10 (RH) */
#define RBA_REG_DMA_ME01R_RD10_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME01R_RD10_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME01R_RD11 (RH) */
#define RBA_REG_DMA_ME01R_RD11_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME01R_RD11_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME01R_RD12 (RH) */
#define RBA_REG_DMA_ME01R_RD12_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME01R_RD12_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME01R_RD13 (RH) */
#define RBA_REG_DMA_ME01R_RD13_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME01R_RD13_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME02R_RD20 (RH) */
#define RBA_REG_DMA_ME02R_RD20_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME02R_RD20_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME02R_RD21 (RH) */
#define RBA_REG_DMA_ME02R_RD21_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME02R_RD21_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME02R_RD22 (RH) */
#define RBA_REG_DMA_ME02R_RD22_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME02R_RD22_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME02R_RD23 (RH) */
#define RBA_REG_DMA_ME02R_RD23_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME02R_RD23_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME03R_RD30 (RH) */
#define RBA_REG_DMA_ME03R_RD30_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME03R_RD30_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME03R_RD31 (RH) */
#define RBA_REG_DMA_ME03R_RD31_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME03R_RD31_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME03R_RD32 (RH) */
#define RBA_REG_DMA_ME03R_RD32_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME03R_RD32_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME03R_RD33 (RH) */
#define RBA_REG_DMA_ME03R_RD33_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME03R_RD33_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME04R_RD40 (RH) */
#define RBA_REG_DMA_ME04R_RD40_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME04R_RD40_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME04R_RD41 (RH) */
#define RBA_REG_DMA_ME04R_RD41_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME04R_RD41_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME04R_RD42 (RH) */
#define RBA_REG_DMA_ME04R_RD42_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME04R_RD42_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME04R_RD43 (RH) */
#define RBA_REG_DMA_ME04R_RD43_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME04R_RD43_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME05R_RD50 (RH) */
#define RBA_REG_DMA_ME05R_RD50_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME05R_RD50_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME05R_RD51 (RH) */
#define RBA_REG_DMA_ME05R_RD51_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME05R_RD51_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME05R_RD52 (RH) */
#define RBA_REG_DMA_ME05R_RD52_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME05R_RD52_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME05R_RD53 (RH) */
#define RBA_REG_DMA_ME05R_RD53_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME05R_RD53_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME06R_RD60 (RH) */
#define RBA_REG_DMA_ME06R_RD60_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME06R_RD60_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME06R_RD61 (RH) */
#define RBA_REG_DMA_ME06R_RD61_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME06R_RD61_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME06R_RD62 (RH) */
#define RBA_REG_DMA_ME06R_RD62_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME06R_RD62_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME06R_RD63 (RH) */
#define RBA_REG_DMA_ME06R_RD63_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME06R_RD63_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME07R_RD70 (RH) */
#define RBA_REG_DMA_ME07R_RD70_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME07R_RD70_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME07R_RD71 (RH) */
#define RBA_REG_DMA_ME07R_RD71_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME07R_RD71_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME07R_RD72 (RH) */
#define RBA_REG_DMA_ME07R_RD72_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME07R_RD72_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME07R_RD73 (RH) */
#define RBA_REG_DMA_ME07R_RD73_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME07R_RD73_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME0RDCRC_RDCRC (RH) */
#define RBA_REG_DMA_ME0RDCRC_RDCRC_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0RDCRC_RDCRC_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ME0SDCRC_SDCRC (RH) */
#define RBA_REG_DMA_ME0SDCRC_SDCRC_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0SDCRC_SDCRC_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ME0SADR_SADR (RH) */
#define RBA_REG_DMA_ME0SADR_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0SADR_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ME0DADR_DADR (RH) */
#define RBA_REG_DMA_ME0DADR_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0DADR_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ME0ADICR_SMF (RH) */
#define RBA_REG_DMA_ME0ADICR_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0ADICR_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME0ADICR_INCS (RH) */
#define RBA_REG_DMA_ME0ADICR_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ME0ADICR_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0ADICR_DMF (RH) */
#define RBA_REG_DMA_ME0ADICR_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ME0ADICR_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME0ADICR_INCD (RH) */
#define RBA_REG_DMA_ME0ADICR_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ME0ADICR_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0ADICR_CBLS (RH) */
#define RBA_REG_DMA_ME0ADICR_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME0ADICR_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ME0ADICR_CBLD (RH) */
#define RBA_REG_DMA_ME0ADICR_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ME0ADICR_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ME0ADICR_SHCT (RH) */
#define RBA_REG_DMA_ME0ADICR_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME0ADICR_SHCT_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ME0ADICR_SCBE (RH) */
#define RBA_REG_DMA_ME0ADICR_SCBE_POS                                      RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ME0ADICR_SCBE_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0ADICR_DCBE (RH) */
#define RBA_REG_DMA_ME0ADICR_DCBE_POS                                      RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ME0ADICR_DCBE_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0ADICR_STAMP (RH) */
#define RBA_REG_DMA_ME0ADICR_STAMP_POS                                     RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ME0ADICR_STAMP_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0ADICR_ETRL (RH) */
#define RBA_REG_DMA_ME0ADICR_ETRL_POS                                      RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ME0ADICR_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0ADICR_WRPSE (RH) */
#define RBA_REG_DMA_ME0ADICR_WRPSE_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME0ADICR_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0ADICR_WRPDE (RH) */
#define RBA_REG_DMA_ME0ADICR_WRPDE_POS                                     RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ME0ADICR_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0ADICR_INTCT (RH) */
#define RBA_REG_DMA_ME0ADICR_INTCT_POS                                     RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ME0ADICR_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ME0ADICR_IRDV (RH) */
#define RBA_REG_DMA_ME0ADICR_IRDV_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ME0ADICR_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ME0CHCR_TREL (RH) */
#define RBA_REG_DMA_ME0CHCR_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0CHCR_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_ME0CHCR_RES (R) */
#define RBA_REG_DMA_ME0CHCR_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ME0CHCR_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ME0CHCR_BLKM (RH) */
#define RBA_REG_DMA_ME0CHCR_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME0CHCR_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME0CHCR_RROAT (RH) */
#define RBA_REG_DMA_ME0CHCR_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ME0CHCR_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0CHCR_CHMODE (RH) */
#define RBA_REG_DMA_ME0CHCR_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ME0CHCR_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0CHCR_CHDW (RH) */
#define RBA_REG_DMA_ME0CHCR_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ME0CHCR_CHDW_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME0CHCR_PATSEL (RH) */
#define RBA_REG_DMA_ME0CHCR_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME0CHCR_PATSEL_LEN                                     RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME0CHCR_PRSEL (RH) */
#define RBA_REG_DMA_ME0CHCR_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ME0CHCR_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0CHCR_DMAPRIO (RH) */
#define RBA_REG_DMA_ME0CHCR_DMAPRIO_POS                                    RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ME0CHCR_DMAPRIO_LEN                                    RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ME0SHADR_SHADR (RH) */
#define RBA_REG_DMA_ME0SHADR_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0SHADR_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ME0CHSR_TCOUNT (RH) */
#define RBA_REG_DMA_ME0CHSR_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME0CHSR_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_ME0CHSR_RES (R) */
#define RBA_REG_DMA_ME0CHSR_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ME0CHSR_RES_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0CHSR_LXO (RH) */
#define RBA_REG_DMA_ME0CHSR_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ME0CHSR_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0CHSR_WRPS (RH) */
#define RBA_REG_DMA_ME0CHSR_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME0CHSR_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0CHSR_WRPD (RH) */
#define RBA_REG_DMA_ME0CHSR_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ME0CHSR_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0CHSR_ICH (RH) */
#define RBA_REG_DMA_ME0CHSR_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ME0CHSR_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0CHSR_IPM (RH) */
#define RBA_REG_DMA_ME0CHSR_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ME0CHSR_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0CHSR_BUFFER (RH) */
#define RBA_REG_DMA_ME0CHSR_BUFFER_POS                                     RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ME0CHSR_BUFFER_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME0CHSR_FROZEN (RH) */
#define RBA_REG_DMA_ME0CHSR_FROZEN_POS                                     RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ME0CHSR_FROZEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER1_RES (R) */
#define RBA_REG_DMA_EER1_RES_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_EER1_RES_LEN                                           RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_EER1_ESER (RW) */
#define RBA_REG_DMA_EER1_ESER_POS                                          RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_EER1_ESER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER1_EDER (RW) */
#define RBA_REG_DMA_EER1_EDER_POS                                          RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_EER1_EDER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER1_ERER (RW) */
#define RBA_REG_DMA_EER1_ERER_POS                                          RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_EER1_ERER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_EER1_ELER (RW) */
#define RBA_REG_DMA_EER1_ELER_POS                                          RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_EER1_ELER_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_LEC (RH) */
#define RBA_REG_DMA_ERRSR1_LEC_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ERRSR1_LEC_LEN                                         RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ERRSR1_RES (R) */
#define RBA_REG_DMA_ERRSR1_RES_POS                                         RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ERRSR1_RES_LEN                                         RBA_REG_DMA_UL(9)

/* RBA_REG_DMA_ERRSR1_SER (RH) */
#define RBA_REG_DMA_ERRSR1_SER_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ERRSR1_SER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_DER (RH) */
#define RBA_REG_DMA_ERRSR1_DER_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ERRSR1_DER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_SPBER (RH) */
#define RBA_REG_DMA_ERRSR1_SPBER_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ERRSR1_SPBER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_SRIER (RH) */
#define RBA_REG_DMA_ERRSR1_SRIER_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ERRSR1_SRIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_RAMER (RH) */
#define RBA_REG_DMA_ERRSR1_RAMER_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ERRSR1_RAMER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_SLLER (RH) */
#define RBA_REG_DMA_ERRSR1_SLLER_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ERRSR1_SLLER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRSR1_DLLER (RH) */
#define RBA_REG_DMA_ERRSR1_DLLER_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ERRSR1_DLLER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_RES (R) */
#define RBA_REG_DMA_CLRE1_RES_POS                                          RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CLRE1_RES_LEN                                          RBA_REG_DMA_UL(16)

/* RBA_REG_DMA_CLRE1_CSER (W) */
#define RBA_REG_DMA_CLRE1_CSER_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CLRE1_CSER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_CDER (W) */
#define RBA_REG_DMA_CLRE1_CDER_POS                                         RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CLRE1_CDER_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_CSPBER (W) */
#define RBA_REG_DMA_CLRE1_CSPBER_POS                                       RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CLRE1_CSPBER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_CSRIER (W) */
#define RBA_REG_DMA_CLRE1_CSRIER_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CLRE1_CSRIER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_CRAMER (W) */
#define RBA_REG_DMA_CLRE1_CRAMER_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CLRE1_CRAMER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_CSLLER (W) */
#define RBA_REG_DMA_CLRE1_CSLLER_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CLRE1_CSLLER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CLRE1_CDLLER (W) */
#define RBA_REG_DMA_CLRE1_CDLLER_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CLRE1_CDLLER_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1SR_RS (RH) */
#define RBA_REG_DMA_ME1SR_RS_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1SR_RS_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1SR_RES (R) */
#define RBA_REG_DMA_ME1SR_RES_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ME1SR_RES_LEN                                          RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME1SR_WS (RH) */
#define RBA_REG_DMA_ME1SR_WS_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ME1SR_WS_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1SR_CH (RH) */
#define RBA_REG_DMA_ME1SR_CH_POS                                           RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME1SR_CH_LEN                                           RBA_REG_DMA_UL(7)

/* RBA_REG_DMA_ME10R_RD00 (RH) */
#define RBA_REG_DMA_ME10R_RD00_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME10R_RD00_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME10R_RD01 (RH) */
#define RBA_REG_DMA_ME10R_RD01_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME10R_RD01_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME10R_RD02 (RH) */
#define RBA_REG_DMA_ME10R_RD02_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME10R_RD02_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME10R_RD03 (RH) */
#define RBA_REG_DMA_ME10R_RD03_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME10R_RD03_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME11R_RD10 (RH) */
#define RBA_REG_DMA_ME11R_RD10_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME11R_RD10_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME11R_RD11 (RH) */
#define RBA_REG_DMA_ME11R_RD11_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME11R_RD11_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME11R_RD12 (RH) */
#define RBA_REG_DMA_ME11R_RD12_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME11R_RD12_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME11R_RD13 (RH) */
#define RBA_REG_DMA_ME11R_RD13_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME11R_RD13_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME12R_RD20 (RH) */
#define RBA_REG_DMA_ME12R_RD20_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME12R_RD20_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME12R_RD21 (RH) */
#define RBA_REG_DMA_ME12R_RD21_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME12R_RD21_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME12R_RD22 (RH) */
#define RBA_REG_DMA_ME12R_RD22_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME12R_RD22_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME12R_RD23 (RH) */
#define RBA_REG_DMA_ME12R_RD23_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME12R_RD23_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME13R_RD30 (RH) */
#define RBA_REG_DMA_ME13R_RD30_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME13R_RD30_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME13R_RD31 (RH) */
#define RBA_REG_DMA_ME13R_RD31_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME13R_RD31_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME13R_RD32 (RH) */
#define RBA_REG_DMA_ME13R_RD32_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME13R_RD32_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME13R_RD33 (RH) */
#define RBA_REG_DMA_ME13R_RD33_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME13R_RD33_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME14R_RD40 (RH) */
#define RBA_REG_DMA_ME14R_RD40_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME14R_RD40_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME14R_RD41 (RH) */
#define RBA_REG_DMA_ME14R_RD41_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME14R_RD41_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME14R_RD42 (RH) */
#define RBA_REG_DMA_ME14R_RD42_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME14R_RD42_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME14R_RD43 (RH) */
#define RBA_REG_DMA_ME14R_RD43_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME14R_RD43_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME15R_RD50 (RH) */
#define RBA_REG_DMA_ME15R_RD50_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME15R_RD50_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME15R_RD51 (RH) */
#define RBA_REG_DMA_ME15R_RD51_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME15R_RD51_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME15R_RD52 (RH) */
#define RBA_REG_DMA_ME15R_RD52_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME15R_RD52_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME15R_RD53 (RH) */
#define RBA_REG_DMA_ME15R_RD53_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME15R_RD53_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME16R_RD60 (RH) */
#define RBA_REG_DMA_ME16R_RD60_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME16R_RD60_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME16R_RD61 (RH) */
#define RBA_REG_DMA_ME16R_RD61_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME16R_RD61_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME16R_RD62 (RH) */
#define RBA_REG_DMA_ME16R_RD62_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME16R_RD62_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME16R_RD63 (RH) */
#define RBA_REG_DMA_ME16R_RD63_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME16R_RD63_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME17R_RD70 (RH) */
#define RBA_REG_DMA_ME17R_RD70_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME17R_RD70_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME17R_RD71 (RH) */
#define RBA_REG_DMA_ME17R_RD71_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME17R_RD71_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME17R_RD72 (RH) */
#define RBA_REG_DMA_ME17R_RD72_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME17R_RD72_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME17R_RD73 (RH) */
#define RBA_REG_DMA_ME17R_RD73_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME17R_RD73_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_ME1RDCRC_RDCRC (RH) */
#define RBA_REG_DMA_ME1RDCRC_RDCRC_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1RDCRC_RDCRC_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ME1SDCRC_SDCRC (RH) */
#define RBA_REG_DMA_ME1SDCRC_SDCRC_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1SDCRC_SDCRC_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ME1SADR_SADR (RH) */
#define RBA_REG_DMA_ME1SADR_SADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1SADR_SADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ME1DADR_DADR (RH) */
#define RBA_REG_DMA_ME1DADR_DADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1DADR_DADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ME1ADICR_SMF (RH) */
#define RBA_REG_DMA_ME1ADICR_SMF_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1ADICR_SMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME1ADICR_INCS (RH) */
#define RBA_REG_DMA_ME1ADICR_INCS_POS                                      RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ME1ADICR_INCS_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1ADICR_DMF (RH) */
#define RBA_REG_DMA_ME1ADICR_DMF_POS                                       RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ME1ADICR_DMF_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME1ADICR_INCD (RH) */
#define RBA_REG_DMA_ME1ADICR_INCD_POS                                      RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ME1ADICR_INCD_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1ADICR_CBLS (RH) */
#define RBA_REG_DMA_ME1ADICR_CBLS_POS                                      RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ME1ADICR_CBLS_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ME1ADICR_CBLD (RH) */
#define RBA_REG_DMA_ME1ADICR_CBLD_POS                                      RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ME1ADICR_CBLD_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ME1ADICR_SHCT (RH) */
#define RBA_REG_DMA_ME1ADICR_SHCT_POS                                      RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME1ADICR_SHCT_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ME1ADICR_SCBE (RH) */
#define RBA_REG_DMA_ME1ADICR_SCBE_POS                                      RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ME1ADICR_SCBE_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1ADICR_DCBE (RH) */
#define RBA_REG_DMA_ME1ADICR_DCBE_POS                                      RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ME1ADICR_DCBE_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1ADICR_STAMP (RH) */
#define RBA_REG_DMA_ME1ADICR_STAMP_POS                                     RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ME1ADICR_STAMP_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1ADICR_ETRL (RH) */
#define RBA_REG_DMA_ME1ADICR_ETRL_POS                                      RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ME1ADICR_ETRL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1ADICR_WRPSE (RH) */
#define RBA_REG_DMA_ME1ADICR_WRPSE_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME1ADICR_WRPSE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1ADICR_WRPDE (RH) */
#define RBA_REG_DMA_ME1ADICR_WRPDE_POS                                     RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ME1ADICR_WRPDE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1ADICR_INTCT (RH) */
#define RBA_REG_DMA_ME1ADICR_INTCT_POS                                     RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ME1ADICR_INTCT_LEN                                     RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ME1ADICR_IRDV (RH) */
#define RBA_REG_DMA_ME1ADICR_IRDV_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ME1ADICR_IRDV_LEN                                      RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ME1CHCR_TREL (RH) */
#define RBA_REG_DMA_ME1CHCR_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1CHCR_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_ME1CHCR_RES (R) */
#define RBA_REG_DMA_ME1CHCR_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ME1CHCR_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ME1CHCR_BLKM (RH) */
#define RBA_REG_DMA_ME1CHCR_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME1CHCR_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME1CHCR_RROAT (RH) */
#define RBA_REG_DMA_ME1CHCR_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ME1CHCR_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1CHCR_CHMODE (RH) */
#define RBA_REG_DMA_ME1CHCR_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ME1CHCR_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1CHCR_CHDW (RH) */
#define RBA_REG_DMA_ME1CHCR_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ME1CHCR_CHDW_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME1CHCR_PATSEL (RH) */
#define RBA_REG_DMA_ME1CHCR_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ME1CHCR_PATSEL_LEN                                     RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ME1CHCR_PRSEL (RH) */
#define RBA_REG_DMA_ME1CHCR_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ME1CHCR_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1CHCR_DMAPRIO (RH) */
#define RBA_REG_DMA_ME1CHCR_DMAPRIO_POS                                    RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_ME1CHCR_DMAPRIO_LEN                                    RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ME1SHADR_SHADR (RH) */
#define RBA_REG_DMA_ME1SHADR_SHADR_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1SHADR_SHADR_LEN                                     RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ME1CHSR_TCOUNT (RH) */
#define RBA_REG_DMA_ME1CHSR_TCOUNT_POS                                     RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ME1CHSR_TCOUNT_LEN                                     RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_ME1CHSR_RES (R) */
#define RBA_REG_DMA_ME1CHSR_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_ME1CHSR_RES_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1CHSR_LXO (RH) */
#define RBA_REG_DMA_ME1CHSR_LXO_POS                                        RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_ME1CHSR_LXO_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1CHSR_WRPS (RH) */
#define RBA_REG_DMA_ME1CHSR_WRPS_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ME1CHSR_WRPS_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1CHSR_WRPD (RH) */
#define RBA_REG_DMA_ME1CHSR_WRPD_POS                                       RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_ME1CHSR_WRPD_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1CHSR_ICH (RH) */
#define RBA_REG_DMA_ME1CHSR_ICH_POS                                        RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ME1CHSR_ICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1CHSR_IPM (RH) */
#define RBA_REG_DMA_ME1CHSR_IPM_POS                                        RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ME1CHSR_IPM_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1CHSR_BUFFER (RH) */
#define RBA_REG_DMA_ME1CHSR_BUFFER_POS                                     RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ME1CHSR_BUFFER_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ME1CHSR_FROZEN (RH) */
#define RBA_REG_DMA_ME1CHSR_FROZEN_POS                                     RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ME1CHSR_FROZEN_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_OTSS_TGS (RW) */
#define RBA_REG_DMA_OTSS_TGS_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_OTSS_TGS_LEN                                           RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_OTSS_RES (R) */
#define RBA_REG_DMA_OTSS_RES_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_OTSS_RES_LEN                                           RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_OTSS_BS (RW) */
#define RBA_REG_DMA_OTSS_BS_POS                                            RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_OTSS_BS_LEN                                            RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRINTR_SIT (W) */
#define RBA_REG_DMA_ERRINTR_SIT_POS                                        RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ERRINTR_SIT_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ERRINTR_RES (R) */
#define RBA_REG_DMA_ERRINTR_RES_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_ERRINTR_RES_LEN                                        RBA_REG_DMA_UL(31)

/* RBA_REG_DMA_PRRx_PAT10 (RW) */
#define RBA_REG_DMA_PRRx_PAT10_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_PRRx_PAT10_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_PRRx_PAT11 (RW) */
#define RBA_REG_DMA_PRRx_PAT11_POS                                         RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_PRRx_PAT11_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_PRRx_PAT12 (RW) */
#define RBA_REG_DMA_PRRx_PAT12_POS                                         RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_PRRx_PAT12_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_PRRx_PAT13 (RW) */
#define RBA_REG_DMA_PRRx_PAT13_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_PRRx_PAT13_LEN                                         RBA_REG_DMA_UL(8)

/* RBA_REG_DMA_TIME_COUNT (R) */
#define RBA_REG_DMA_TIME_COUNT_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TIME_COUNT_LEN                                         RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_MODEx_MODE (RW) */
#define RBA_REG_DMA_MODEx_MODE_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_MODEx_MODE_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_MODEx_RES (R) */
#define RBA_REG_DMA_MODEx_RES_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_MODEx_RES_LEN                                          RBA_REG_DMA_UL(31)

/* RBA_REG_DMA_HRRx_HRP (RW) */
#define RBA_REG_DMA_HRRx_HRP_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_HRRx_HRP_LEN                                           RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_HRRx_RES (R) */
#define RBA_REG_DMA_HRRx_RES_POS                                           RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_HRRx_RES_LEN                                           RBA_REG_DMA_UL(30)

/* RBA_REG_DMA_SUSENRx_SUSEN (RW) */
#define RBA_REG_DMA_SUSENRx_SUSEN_POS                                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SUSENRx_SUSEN_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSENRx_RES (R) */
#define RBA_REG_DMA_SUSENRx_RES_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_SUSENRx_RES_LEN                                        RBA_REG_DMA_UL(31)

/* RBA_REG_DMA_SUSACRx_SUSAC (RH) */
#define RBA_REG_DMA_SUSACRx_SUSAC_POS                                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SUSACRx_SUSAC_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_SUSACRx_RES (R) */
#define RBA_REG_DMA_SUSACRx_RES_POS                                        RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_SUSACRx_RES_LEN                                        RBA_REG_DMA_UL(31)

/* RBA_REG_DMA_TSRx_RST (RWH) */
#define RBA_REG_DMA_TSRx_RST_POS                                           RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_TSRx_RST_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TSRx_HTRE (RH) */
#define RBA_REG_DMA_TSRx_HTRE_POS                                          RBA_REG_DMA_UL(1)
#define RBA_REG_DMA_TSRx_HTRE_LEN                                          RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TSRx_TRL (RH) */
#define RBA_REG_DMA_TSRx_TRL_POS                                           RBA_REG_DMA_UL(2)
#define RBA_REG_DMA_TSRx_TRL_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TSRx_CH (RH) */
#define RBA_REG_DMA_TSRx_CH_POS                                            RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_TSRx_CH_LEN                                            RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TSRx_RES (R) */
#define RBA_REG_DMA_TSRx_RES_POS                                           RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_TSRx_RES_LEN                                           RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_TSRx_HLTREQ (RWH) */
#define RBA_REG_DMA_TSRx_HLTREQ_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_TSRx_HLTREQ_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TSRx_HLTACK (RH) */
#define RBA_REG_DMA_TSRx_HLTACK_POS                                        RBA_REG_DMA_UL(9)
#define RBA_REG_DMA_TSRx_HLTACK_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TSRx_ECH (W) */
#define RBA_REG_DMA_TSRx_ECH_POS                                           RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_TSRx_ECH_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TSRx_DCH (W) */
#define RBA_REG_DMA_TSRx_DCH_POS                                           RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_TSRx_DCH_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TSRx_CTL (W) */
#define RBA_REG_DMA_TSRx_CTL_POS                                           RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_TSRx_CTL_LEN                                           RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_TSRx_HLTCLR (W) */
#define RBA_REG_DMA_TSRx_HLTCLR_POS                                        RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_TSRx_HLTCLR_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_RDCRCRx_RDCRC (RWH) */
#define RBA_REG_DMA_RDCRCRx_RDCRC_POS                                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_RDCRCRx_RDCRC_LEN                                      RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SDCRCRx_SDCRC (RWH) */
#define RBA_REG_DMA_SDCRCRx_SDCRC_POS                                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SDCRCRx_SDCRC_LEN                                      RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_SADRx_SADR (RWH) */
#define RBA_REG_DMA_SADRx_SADR_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SADRx_SADR_LEN                                         RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_DADRx_DADR (RWH) */
#define RBA_REG_DMA_DADRx_DADR_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_DADRx_DADR_LEN                                         RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_ADICRx_SMF (RWH) */
#define RBA_REG_DMA_ADICRx_SMF_POS                                         RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_ADICRx_SMF_LEN                                         RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADICRx_INCS (RWH) */
#define RBA_REG_DMA_ADICRx_INCS_POS                                        RBA_REG_DMA_UL(3)
#define RBA_REG_DMA_ADICRx_INCS_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADICRx_DMF (RWH) */
#define RBA_REG_DMA_ADICRx_DMF_POS                                         RBA_REG_DMA_UL(4)
#define RBA_REG_DMA_ADICRx_DMF_LEN                                         RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_ADICRx_INCD (RWH) */
#define RBA_REG_DMA_ADICRx_INCD_POS                                        RBA_REG_DMA_UL(7)
#define RBA_REG_DMA_ADICRx_INCD_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADICRx_CBLS (RWH) */
#define RBA_REG_DMA_ADICRx_CBLS_POS                                        RBA_REG_DMA_UL(8)
#define RBA_REG_DMA_ADICRx_CBLS_LEN                                        RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADICRx_CBLD (RWH) */
#define RBA_REG_DMA_ADICRx_CBLD_POS                                        RBA_REG_DMA_UL(12)
#define RBA_REG_DMA_ADICRx_CBLD_LEN                                        RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_ADICRx_SHCT (RWH) */
#define RBA_REG_DMA_ADICRx_SHCT_POS                                        RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_ADICRx_SHCT_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADICRx_SHWEN (RWH) */
#define RBA_REG_DMA_ADICRx_SHWEN_POS                                       RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_ADICRx_SHWEN_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADICRx_SHMODE (RWH) */
#define RBA_REG_DMA_ADICRx_SHMODE_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_ADICRx_SHMODE_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADICRx_SCBE (RWH) */
#define RBA_REG_DMA_ADICRx_SCBE_POS                                        RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_ADICRx_SCBE_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADICRx_DCBE (RWH) */
#define RBA_REG_DMA_ADICRx_DCBE_POS                                        RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_ADICRx_DCBE_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADICRx_STAMP (RWH) */
#define RBA_REG_DMA_ADICRx_STAMP_POS                                       RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_ADICRx_STAMP_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADICRx_ETRL (RWH) */
#define RBA_REG_DMA_ADICRx_ETRL_POS                                        RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_ADICRx_ETRL_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADICRx_WRPSE (RWH) */
#define RBA_REG_DMA_ADICRx_WRPSE_POS                                       RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_ADICRx_WRPSE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADICRx_WRPDE (RWH) */
#define RBA_REG_DMA_ADICRx_WRPDE_POS                                       RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_ADICRx_WRPDE_LEN                                       RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_ADICRx_INTCT (RWH) */
#define RBA_REG_DMA_ADICRx_INTCT_POS                                       RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_ADICRx_INTCT_LEN                                       RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_ADICRx_IRDV (RWH) */
#define RBA_REG_DMA_ADICRx_IRDV_POS                                        RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_ADICRx_IRDV_LEN                                        RBA_REG_DMA_UL(4)

/* RBA_REG_DMA_CHCFGRx_TREL (RWH) */
#define RBA_REG_DMA_CHCFGRx_TREL_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCFGRx_TREL_LEN                                       RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCFGRx_RES (R) */
#define RBA_REG_DMA_CHCFGRx_RES_POS                                        RBA_REG_DMA_UL(14)
#define RBA_REG_DMA_CHCFGRx_RES_LEN                                        RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCFGRx_BLKM (RWH) */
#define RBA_REG_DMA_CHCFGRx_BLKM_POS                                       RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCFGRx_BLKM_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCFGRx_RROAT (RWH) */
#define RBA_REG_DMA_CHCFGRx_RROAT_POS                                      RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCFGRx_RROAT_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCFGRx_CHMODE (RWH) */
#define RBA_REG_DMA_CHCFGRx_CHMODE_POS                                     RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCFGRx_CHMODE_LEN                                     RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCFGRx_CHDW (RWH) */
#define RBA_REG_DMA_CHCFGRx_CHDW_POS                                       RBA_REG_DMA_UL(21)
#define RBA_REG_DMA_CHCFGRx_CHDW_LEN                                       RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCFGRx_PATSEL (RWH) */
#define RBA_REG_DMA_CHCFGRx_PATSEL_POS                                     RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCFGRx_PATSEL_LEN                                     RBA_REG_DMA_UL(3)

/* RBA_REG_DMA_CHCFGRx_PRSEL (RWH) */
#define RBA_REG_DMA_CHCFGRx_PRSEL_POS                                      RBA_REG_DMA_UL(28)
#define RBA_REG_DMA_CHCFGRx_PRSEL_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCFGRx_DMAPRIO (RWH) */
#define RBA_REG_DMA_CHCFGRx_DMAPRIO_POS                                    RBA_REG_DMA_UL(30)
#define RBA_REG_DMA_CHCFGRx_DMAPRIO_LEN                                    RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_SHADRx_SHADR (RWH) */
#define RBA_REG_DMA_SHADRx_SHADR_POS                                       RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_SHADRx_SHADR_LEN                                       RBA_REG_DMA_UL(32)

/* RBA_REG_DMA_CHCSRx_TCOUNT (RH) */
#define RBA_REG_DMA_CHCSRx_TCOUNT_POS                                      RBA_REG_DMA_UL(0)
#define RBA_REG_DMA_CHCSRx_TCOUNT_LEN                                      RBA_REG_DMA_UL(14)

/* RBA_REG_DMA_CHCSRx_LXO (RH) */
#define RBA_REG_DMA_CHCSRx_LXO_POS                                         RBA_REG_DMA_UL(15)
#define RBA_REG_DMA_CHCSRx_LXO_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_WRPS (RH) */
#define RBA_REG_DMA_CHCSRx_WRPS_POS                                        RBA_REG_DMA_UL(16)
#define RBA_REG_DMA_CHCSRx_WRPS_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_WRPD (RH) */
#define RBA_REG_DMA_CHCSRx_WRPD_POS                                        RBA_REG_DMA_UL(17)
#define RBA_REG_DMA_CHCSRx_WRPD_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_ICH (RH) */
#define RBA_REG_DMA_CHCSRx_ICH_POS                                         RBA_REG_DMA_UL(18)
#define RBA_REG_DMA_CHCSRx_ICH_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_IPM (RH) */
#define RBA_REG_DMA_CHCSRx_IPM_POS                                         RBA_REG_DMA_UL(19)
#define RBA_REG_DMA_CHCSRx_IPM_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_RES (R) */
#define RBA_REG_DMA_CHCSRx_RES_POS                                         RBA_REG_DMA_UL(20)
#define RBA_REG_DMA_CHCSRx_RES_LEN                                         RBA_REG_DMA_UL(2)

/* RBA_REG_DMA_CHCSRx_BUFFER (RH) */
#define RBA_REG_DMA_CHCSRx_BUFFER_POS                                      RBA_REG_DMA_UL(22)
#define RBA_REG_DMA_CHCSRx_BUFFER_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_FROZEN (RWH) */
#define RBA_REG_DMA_CHCSRx_FROZEN_POS                                      RBA_REG_DMA_UL(23)
#define RBA_REG_DMA_CHCSRx_FROZEN_LEN                                      RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_SWB (W) */
#define RBA_REG_DMA_CHCSRx_SWB_POS                                         RBA_REG_DMA_UL(24)
#define RBA_REG_DMA_CHCSRx_SWB_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_CWRP (W) */
#define RBA_REG_DMA_CHCSRx_CWRP_POS                                        RBA_REG_DMA_UL(25)
#define RBA_REG_DMA_CHCSRx_CWRP_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_CICH (W) */
#define RBA_REG_DMA_CHCSRx_CICH_POS                                        RBA_REG_DMA_UL(26)
#define RBA_REG_DMA_CHCSRx_CICH_LEN                                        RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_SIT (W) */
#define RBA_REG_DMA_CHCSRx_SIT_POS                                         RBA_REG_DMA_UL(27)
#define RBA_REG_DMA_CHCSRx_SIT_LEN                                         RBA_REG_DMA_UL(1)

/* RBA_REG_DMA_CHCSRx_SCH (W) */
#define RBA_REG_DMA_CHCSRx_SCH_POS                                         RBA_REG_DMA_UL(31)
#define RBA_REG_DMA_CHCSRx_SCH_LEN                                         RBA_REG_DMA_UL(1)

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
