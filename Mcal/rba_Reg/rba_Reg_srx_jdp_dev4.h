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

#ifndef RBA_SRX_JDP_DEV4_H
#define RBA_SRX_JDP_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SRX_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SRX on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 GBL_CTRL;                                        //[0xFFE5C000] : Global Control Register
    volatile uint32 CHNL_EN;                                         //[0xFFE5C004] : Channel Enable Register
    volatile uint32 GBL_STATUS;                                      //[0xFFE5C008] : Global Status Register
    volatile uint32 FMSG_RDY;                                        //[0xFFE5C00C] : Fast Message Ready Register
    volatile uint32 SMSG_RDY;                                        //[0xFFE5C010] : Slow Serial Message Ready Register
    volatile uint32 RESERVED0[1];                                    //[0xFFE5C014...0xFFE5C017] : reserved space
    volatile uint32 DATA_CTRL1;                                      //[0xFFE5C018] : Data Control Register 1
    volatile uint32 DATA_CTRL2;                                      //[0xFFE5C01C] : Data Control Register 2
    volatile uint32 RESERVED1[2];                                    //[0xFFE5C020...0xFFE5C027] : reserved space
    volatile uint32 FDMA_CTRL;                                       //[0xFFE5C028] : Fast Message DMA Control Register
    volatile uint32 SDMA_CTRL;                                       //[0xFFE5C02C] : Slow Serial Message DMA Control Register
    volatile uint32 RESERVED2[1];                                    //[0xFFE5C030...0xFFE5C033] : reserved space
    volatile uint32 FRDY_IE;                                         //[0xFFE5C034] : Fast Message Ready Interrupt Control Register
    volatile uint32 SRDY_IE;                                         //[0xFFE5C038] : Slow Serial Message Ready Interrupt Control Register
    volatile uint32 RESERVED3[1];                                    //[0xFFE5C03C...0xFFE5C03F] : reserved space
    volatile uint32 DMA_FMSG_DATA;                                   //[0xFFE5C040] : DMA Fast Message Read Register
    volatile uint32 DMA_FMSG_CRC;                                    //[0xFFE5C044] : DMA Fast Message CRC Read Register
    volatile uint32 DMA_FMSG_TS;                                     //[0xFFE5C048] : DMA Fast Message Time Stamp Read Register
    volatile uint32 RESERVED4[1];                                    //[0xFFE5C04C...0xFFE5C04F] : reserved space
    volatile uint32 DMA_SMSG3;                                       //[0xFFE5C050] : DMA Serial Message Read Register Bit3
    volatile uint32 DMA_SMSG2;                                       //[0xFFE5C054] : DMA Serial Message Read Register Bit2
    volatile uint32 DMA_SMSG_TS;                                     //[0xFFE5C058] : DMA Serial Message Time Stamp Read Register
    volatile uint32 RESERVED5[1];                                    //[0xFFE5C05C...0xFFE5C05F] : reserved space
    volatile uint32 CH_CLK_CTRL0;                                    //[0xFFE5C060] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS0;                                      //[0xFFE5C064] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG0;                                      //[0xFFE5C068] : Channel 'n' Configuration Register
    volatile uint32 RESERVED6[1];                                    //[0xFFE5C06C...0xFFE5C06F] : reserved space
    volatile uint32 CH_CLK_CTRL1;                                    //[0xFFE5C070] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS1;                                      //[0xFFE5C074] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG1;                                      //[0xFFE5C078] : Channel 'n' Configuration Register
    volatile uint32 RESERVED7[1];                                    //[0xFFE5C07C...0xFFE5C07F] : reserved space
    volatile uint32 CH_CLK_CTRL2;                                    //[0xFFE5C080] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS2;                                      //[0xFFE5C084] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG2;                                      //[0xFFE5C088] : Channel 'n' Configuration Register
    volatile uint32 RESERVED8[1];                                    //[0xFFE5C08C...0xFFE5C08F] : reserved space
    volatile uint32 CH_CLK_CTRL3;                                    //[0xFFE5C090] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS3;                                      //[0xFFE5C094] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG3;                                      //[0xFFE5C098] : Channel 'n' Configuration Register
    volatile uint32 RESERVED9[1];                                    //[0xFFE5C09C...0xFFE5C09F] : reserved space
    volatile uint32 CH_CLK_CTRL4;                                    //[0xFFE5C0A0] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS4;                                      //[0xFFE5C0A4] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG4;                                      //[0xFFE5C0A8] : Channel 'n' Configuration Register
    volatile uint32 RESERVED10[1];                                   //[0xFFE5C0AC...0xFFE5C0AF] : reserved space
    volatile uint32 CH_CLK_CTRL5;                                    //[0xFFE5C0B0] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS5;                                      //[0xFFE5C0B4] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG5;                                      //[0xFFE5C0B8] : Channel 'n' Configuration Register
    volatile uint32 RESERVED11[1];                                   //[0xFFE5C0BC...0xFFE5C0BF] : reserved space
    volatile uint32 CH_CLK_CTRL6;                                    //[0xFFE5C0C0] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS6;                                      //[0xFFE5C0C4] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG6;                                      //[0xFFE5C0C8] : Channel 'n' Configuration Register
    volatile uint32 RESERVED12[1];                                   //[0xFFE5C0CC...0xFFE5C0CF] : reserved space
    volatile uint32 CH_CLK_CTRL7;                                    //[0xFFE5C0D0] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS7;                                      //[0xFFE5C0D4] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG7;                                      //[0xFFE5C0D8] : Channel 'n' Configuration Register
    volatile uint32 RESERVED13[1];                                   //[0xFFE5C0DC...0xFFE5C0DF] : reserved space
    volatile uint32 CH_CLK_CTRL8;                                    //[0xFFE5C0E0] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS8;                                      //[0xFFE5C0E4] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG8;                                      //[0xFFE5C0E8] : Channel 'n' Configuration Register
    volatile uint32 RESERVED14[1];                                   //[0xFFE5C0EC...0xFFE5C0EF] : reserved space
    volatile uint32 CH_CLK_CTRL9;                                    //[0xFFE5C0F0] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS9;                                      //[0xFFE5C0F4] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG9;                                      //[0xFFE5C0F8] : Channel 'n' Configuration Register
    volatile uint32 RESERVED15[1];                                   //[0xFFE5C0FC...0xFFE5C0FF] : reserved space
    volatile uint32 CH_CLK_CTRL10;                                   //[0xFFE5C100] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS10;                                     //[0xFFE5C104] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG10;                                     //[0xFFE5C108] : Channel 'n' Configuration Register
    volatile uint32 RESERVED16[1];                                   //[0xFFE5C10C...0xFFE5C10F] : reserved space
    volatile uint32 CH_CLK_CTRL11;                                   //[0xFFE5C110] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS11;                                     //[0xFFE5C114] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG11;                                     //[0xFFE5C118] : Channel 'n' Configuration Register
    volatile uint32 RESERVED17[1];                                   //[0xFFE5C11C...0xFFE5C11F] : reserved space
    volatile uint32 CH_CLK_CTRL12;                                   //[0xFFE5C120] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS12;                                     //[0xFFE5C124] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG12;                                     //[0xFFE5C128] : Channel 'n' Configuration Register
    volatile uint32 RESERVED18[1];                                   //[0xFFE5C12C...0xFFE5C12F] : reserved space
    volatile uint32 CH_CLK_CTRL13;                                   //[0xFFE5C130] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS13;                                     //[0xFFE5C134] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG13;                                     //[0xFFE5C138] : Channel 'n' Configuration Register
    volatile uint32 RESERVED19[1];                                   //[0xFFE5C13C...0xFFE5C13F] : reserved space
    volatile uint32 CH_CLK_CTRL14;                                   //[0xFFE5C140] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS14;                                     //[0xFFE5C144] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG14;                                     //[0xFFE5C148] : Channel 'n' Configuration Register
    volatile uint32 RESERVED20[1];                                   //[0xFFE5C14C...0xFFE5C14F] : reserved space
    volatile uint32 CH_CLK_CTRL15;                                   //[0xFFE5C150] : Channel 'n' Clock Control Register
    volatile uint32 CH_STATUS15;                                     //[0xFFE5C154] : Channel 'n' Status Register
    volatile uint32 CH_CONFIG15;                                     //[0xFFE5C158] : Channel 'n' Configuration Register
    volatile uint32 RESERVED21[1];                                   //[0xFFE5C15C...0xFFE5C15F] : reserved space
    volatile uint32 CH_FMSG_DATA0;                                   //[0xFFE5C160] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC0;                                    //[0xFFE5C164] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS0;                                     //[0xFFE5C168] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG30;                                       //[0xFFE5C16C] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG20;                                       //[0xFFE5C170] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS0;                                     //[0xFFE5C174] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA1;                                   //[0xFFE5C178] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC1;                                    //[0xFFE5C17C] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS1;                                     //[0xFFE5C180] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG31;                                       //[0xFFE5C184] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG21;                                       //[0xFFE5C188] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS1;                                     //[0xFFE5C18C] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA2;                                   //[0xFFE5C190] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC2;                                    //[0xFFE5C194] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS2;                                     //[0xFFE5C198] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG32;                                       //[0xFFE5C19C] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG22;                                       //[0xFFE5C1A0] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS2;                                     //[0xFFE5C1A4] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA3;                                   //[0xFFE5C1A8] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC3;                                    //[0xFFE5C1AC] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS3;                                     //[0xFFE5C1B0] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG33;                                       //[0xFFE5C1B4] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG23;                                       //[0xFFE5C1B8] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS3;                                     //[0xFFE5C1BC] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA4;                                   //[0xFFE5C1C0] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC4;                                    //[0xFFE5C1C4] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS4;                                     //[0xFFE5C1C8] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG34;                                       //[0xFFE5C1CC] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG24;                                       //[0xFFE5C1D0] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS4;                                     //[0xFFE5C1D4] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA5;                                   //[0xFFE5C1D8] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC5;                                    //[0xFFE5C1DC] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS5;                                     //[0xFFE5C1E0] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG35;                                       //[0xFFE5C1E4] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG25;                                       //[0xFFE5C1E8] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS5;                                     //[0xFFE5C1EC] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA6;                                   //[0xFFE5C1F0] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC6;                                    //[0xFFE5C1F4] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS6;                                     //[0xFFE5C1F8] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG36;                                       //[0xFFE5C1FC] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG26;                                       //[0xFFE5C200] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS6;                                     //[0xFFE5C204] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA7;                                   //[0xFFE5C208] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC7;                                    //[0xFFE5C20C] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS7;                                     //[0xFFE5C210] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG37;                                       //[0xFFE5C214] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG27;                                       //[0xFFE5C218] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS7;                                     //[0xFFE5C21C] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA8;                                   //[0xFFE5C220] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC8;                                    //[0xFFE5C224] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS8;                                     //[0xFFE5C228] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG38;                                       //[0xFFE5C22C] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG28;                                       //[0xFFE5C230] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS8;                                     //[0xFFE5C234] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA9;                                   //[0xFFE5C238] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC9;                                    //[0xFFE5C23C] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS9;                                     //[0xFFE5C240] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG39;                                       //[0xFFE5C244] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG29;                                       //[0xFFE5C248] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS9;                                     //[0xFFE5C24C] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA10;                                  //[0xFFE5C250] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC10;                                   //[0xFFE5C254] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS10;                                    //[0xFFE5C258] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG310;                                      //[0xFFE5C25C] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG210;                                      //[0xFFE5C260] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS10;                                    //[0xFFE5C264] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA11;                                  //[0xFFE5C268] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC11;                                   //[0xFFE5C26C] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS11;                                    //[0xFFE5C270] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG311;                                      //[0xFFE5C274] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG211;                                      //[0xFFE5C278] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS11;                                    //[0xFFE5C27C] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA12;                                  //[0xFFE5C280] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC12;                                   //[0xFFE5C284] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS12;                                    //[0xFFE5C288] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG312;                                      //[0xFFE5C28C] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG212;                                      //[0xFFE5C290] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS12;                                    //[0xFFE5C294] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA13;                                  //[0xFFE5C298] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC13;                                   //[0xFFE5C29C] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS13;                                    //[0xFFE5C2A0] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG313;                                      //[0xFFE5C2A4] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG213;                                      //[0xFFE5C2A8] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS13;                                    //[0xFFE5C2AC] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA14;                                  //[0xFFE5C2B0] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC14;                                   //[0xFFE5C2B4] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS14;                                    //[0xFFE5C2B8] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG314;                                      //[0xFFE5C2BC] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG214;                                      //[0xFFE5C2C0] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS14;                                    //[0xFFE5C2C4] : Channel 'n' Serial Message Time Stamp Register
    volatile uint32 CH_FMSG_DATA15;                                  //[0xFFE5C2C8] : Channel 'n' Fast Message Register
    volatile uint32 CH_FMSG_CRC15;                                   //[0xFFE5C2CC] : Channel 'n' Fast Message CRC Register
    volatile uint32 CH_FMSG_TS15;                                    //[0xFFE5C2D0] : Channel 'n' Fast Message Time Stamp
    volatile uint32 CH_SMSG315;                                      //[0xFFE5C2D4] : Channel 'n' Serial Message Register Bit3
    volatile uint32 CH_SMSG215;                                      //[0xFFE5C2D8] : Channel 'n' Serial Message Register Bit2
    volatile uint32 CH_SMSG_TS15;                                    //[0xFFE5C2DC] : Channel 'n' Serial Message Time Stamp Register
} rba_Reg_SRX_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SRX_tst SRX_0            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SRX_tst SRX_1            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SRX_GBL_CTRL_SENT_EN (RW) */
#define RBA_REG_SRX_GBL_CTRL_SENT_EN_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_GBL_CTRL_SENT_EN_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_GBL_CTRL_DBG_FRZ (RW) */
#define RBA_REG_SRX_GBL_CTRL_DBG_FRZ_POS                                   RBA_REG_SRX_UL(2)
#define RBA_REG_SRX_GBL_CTRL_DBG_FRZ_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_GBL_CTRL_FAST_CLR (RW) */
#define RBA_REG_SRX_GBL_CTRL_FAST_CLR_POS                                  RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_GBL_CTRL_FAST_CLR_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_GBL_CTRL_SMDUIE (RW) */
#define RBA_REG_SRX_GBL_CTRL_SMDUIE_POS                                    RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_GBL_CTRL_SMDUIE_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_GBL_CTRL_FMDUIE (RW) */
#define RBA_REG_SRX_GBL_CTRL_FMDUIE_POS                                    RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_GBL_CTRL_FMDUIE_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_GBL_CTRL_TSPRSC (RW) */
#define RBA_REG_SRX_GBL_CTRL_TSPRSC_POS                                    RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_GBL_CTRL_TSPRSC_LEN                                    RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CHNL_EN_EN_CHN (RW) */
#define RBA_REG_SRX_CHNL_EN_EN_CHN_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CHNL_EN_EN_CHN_LEN                                     RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_GBL_STATUS_SMDU (W1C) */
#define RBA_REG_SRX_GBL_STATUS_SMDU_POS                                    RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_GBL_STATUS_SMDU_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_GBL_STATUS_FDMU (W1C) */
#define RBA_REG_SRX_GBL_STATUS_FDMU_POS                                    RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_GBL_STATUS_FDMU_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_FMSG_RDY_F_RDYN (RW) */
#define RBA_REG_SRX_FMSG_RDY_F_RDYN_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_FMSG_RDY_F_RDYN_LEN                                    RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_SMSG_RDY_S_RDYN (RW) */
#define RBA_REG_SRX_SMSG_RDY_S_RDYN_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_SMSG_RDY_S_RDYN_LEN                                    RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_DATA_CTRL1_NIBBCH7 (RW) */
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH7_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH7_LEN                                 RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL1_NIBBCH6 (RW) */
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH6_POS                                 RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH6_LEN                                 RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL1_NIBBCH5 (RW) */
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH5_POS                                 RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH5_LEN                                 RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL1_NICCH4 (RW) */
#define RBA_REG_SRX_DATA_CTRL1_NICCH4_POS                                  RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_DATA_CTRL1_NICCH4_LEN                                  RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL1_NIBBCH3 (RW) */
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH3_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH3_LEN                                 RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL1_NIBBCH2 (RW) */
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH2_POS                                 RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH2_LEN                                 RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL1_NIBBCH1 (RW) */
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH1_POS                                 RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH1_LEN                                 RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL1_NIBBCH0 (RW) */
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH0_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_DATA_CTRL1_NIBBCH0_LEN                                 RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL2_NIBBCH15 (RW) */
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH15_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH15_LEN                                RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL2_NIBBCH14 (RW) */
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH14_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH14_LEN                                RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL2_NIBBCH13 (RW) */
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH13_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH13_LEN                                RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL2_NIBBCH12 (RW) */
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH12_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH12_LEN                                RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL2_NIBBCH11 (RW) */
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH11_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH11_LEN                                RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL2_NIBBCH10 (RW) */
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH10_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH10_LEN                                RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL2_NIBBCH9 (RW) */
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH9_POS                                 RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH9_LEN                                 RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_DATA_CTRL2_NIBBCH8 (RW) */
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH8_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_DATA_CTRL2_NIBBCH8_LEN                                 RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_FDMA_CTRL_FDMA_ENN (RW) */
#define RBA_REG_SRX_FDMA_CTRL_FDMA_ENN_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_FDMA_CTRL_FDMA_ENN_LEN                                 RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_SDMA_CTRL_SDMA_ENN (RW) */
#define RBA_REG_SRX_SDMA_CTRL_SDMA_ENN_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_SDMA_CTRL_SDMA_ENN_LEN                                 RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_FRDY_IE_FRDY_IEN (RW) */
#define RBA_REG_SRX_FRDY_IE_FRDY_IEN_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_FRDY_IE_FRDY_IEN_LEN                                   RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_SRDY_IE_SRDY_IEN (RW) */
#define RBA_REG_SRX_SRDY_IE_SRDY_IEN_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_SRDY_IE_SRDY_IEN_LEN                                   RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_DMA_FMSG_DATA_DNIB6 (RO) */
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_FMSG_DATA_DNIB5 (RO) */
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_FMSG_DATA_DNIB4 (RO) */
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_FMSG_DATA_DNIB3 (RO) */
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_FMSG_DATA_DNIB2 (RO) */
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_FMSG_DATA_DNIB1 (RO) */
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_DMA_FMSG_DATA_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_FMSG_DATA_SCNIB (RO) */
#define RBA_REG_SRX_DMA_FMSG_DATA_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_DMA_FMSG_DATA_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_FMSG_DATA_CHNUM (RO) */
#define RBA_REG_SRX_DMA_FMSG_DATA_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_DMA_FMSG_DATA_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_FMSG_CRC_CRC4B (RO) */
#define RBA_REG_SRX_DMA_FMSG_CRC_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_DMA_FMSG_CRC_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_FMSG_TS_TS (RO) */
#define RBA_REG_SRX_DMA_FMSG_TS_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_DMA_FMSG_TS_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_DMA_SMSG3_IDORDATA (RO) */
#define RBA_REG_SRX_DMA_SMSG3_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_DMA_SMSG3_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_SMSG3_ID (RO) */
#define RBA_REG_SRX_DMA_SMSG3_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_DMA_SMSG3_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_SMSG3_CFG (RO) */
#define RBA_REG_SRX_DMA_SMSG3_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_DMA_SMSG3_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_DMA_SMSG3_TYPE (RO) */
#define RBA_REG_SRX_DMA_SMSG3_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_DMA_SMSG3_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_DMA_SMSG3_CHNUM (RO) */
#define RBA_REG_SRX_DMA_SMSG3_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_DMA_SMSG3_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_DMA_SMSG2_DATA (RO) */
#define RBA_REG_SRX_DMA_SMSG2_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_DMA_SMSG2_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_DMA_SMSG2_SMCRC (RO) */
#define RBA_REG_SRX_DMA_SMSG2_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_DMA_SMSG2_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_DMA_SMSG_TS_TS (RO) */
#define RBA_REG_SRX_DMA_SMSG_TS_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_DMA_SMSG_TS_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_CLK_CTRL0_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL0_PRSC_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL0_PRSC_LEN                                  RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL0_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL0_COMP_EN_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL0_COMP_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL0_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL0_CMPRSC_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL0_CMPRSC_LEN                                RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS0_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS0_NUM_EDGES_ERR_POS                           RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS0_NUM_EDGES_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS0_FMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS0_FMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS0_SMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS0_SMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS0_NIB_VAL_ERR_POS                             RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS0_NIB_VAL_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS0_CAL_DIAG_ERR_POS                            RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS0_CAL_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS0_CAL_LEN_ERR_POS                             RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS0_CAL_LEN_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS0_PP_DIAG_ERR_POS                             RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS0_PP_DIAG_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS0_FMSG_OFLW_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS0_FMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS0_SMSG_OFLW_POS                               RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS0_SMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS0_CAL_20_25_POS                               RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS0_CAL_20_25_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS0_CAL_RESYNC_POS                              RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS0_CAL_RESYNC_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS0_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS0_BUS_IDLE_POS                                RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS0_BUS_IDLE_LEN                                RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG0_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG0_FIL_CNT_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG0_FIL_CNT_LEN                                 RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG0_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG0_SUCC_CAL_CHK_POS                            RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG0_SUCC_CAL_CHK_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG0_PAUSE_EN_POS                                RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG0_PAUSE_EN_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG0_SCRC_TYPE_POS                               RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG0_SCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG0_FCRC_SC_EN_POS                              RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG0_FCRC_SC_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG0_FCRC_TYPE_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG0_FCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG0_PP_CHKSEL_POS                               RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG0_PP_CHKSEL_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG0_CAL_RNG_POS                                 RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG0_CAL_RNG_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG0_DCHNG_INT_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG0_DCHNG_INT_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG0_IE_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG0_IE_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG0_IE_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG0_IE_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG0_IE_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG0_IE_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG0_IE_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG0_FCRC_CHK_OFF_POS                            RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG0_FCRC_CHK_OFF_LEN                            RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG0_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG0_IE_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG0_IE_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG0_IE_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG0_IE_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG0_IE_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG0_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG0_BUS_IDLE_CNT_POS                            RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG0_BUS_IDLE_CNT_LEN                            RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL1_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL1_PRSC_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL1_PRSC_LEN                                  RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL1_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL1_COMP_EN_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL1_COMP_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL1_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL1_CMPRSC_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL1_CMPRSC_LEN                                RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS1_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS1_NUM_EDGES_ERR_POS                           RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS1_NUM_EDGES_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS1_FMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS1_FMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS1_SMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS1_SMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS1_NIB_VAL_ERR_POS                             RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS1_NIB_VAL_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS1_CAL_DIAG_ERR_POS                            RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS1_CAL_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS1_CAL_LEN_ERR_POS                             RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS1_CAL_LEN_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS1_PP_DIAG_ERR_POS                             RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS1_PP_DIAG_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS1_FMSG_OFLW_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS1_FMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS1_SMSG_OFLW_POS                               RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS1_SMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS1_CAL_20_25_POS                               RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS1_CAL_20_25_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS1_CAL_RESYNC_POS                              RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS1_CAL_RESYNC_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS1_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS1_BUS_IDLE_POS                                RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS1_BUS_IDLE_LEN                                RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG1_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG1_FIL_CNT_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG1_FIL_CNT_LEN                                 RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG1_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG1_SUCC_CAL_CHK_POS                            RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG1_SUCC_CAL_CHK_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG1_PAUSE_EN_POS                                RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG1_PAUSE_EN_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG1_SCRC_TYPE_POS                               RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG1_SCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG1_FCRC_SC_EN_POS                              RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG1_FCRC_SC_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG1_FCRC_TYPE_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG1_FCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG1_PP_CHKSEL_POS                               RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG1_PP_CHKSEL_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG1_CAL_RNG_POS                                 RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG1_CAL_RNG_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG1_DCHNG_INT_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG1_DCHNG_INT_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG1_IE_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG1_IE_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG1_IE_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG1_IE_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG1_IE_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG1_IE_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG1_IE_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG1_FCRC_CHK_OFF_POS                            RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG1_FCRC_CHK_OFF_LEN                            RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG1_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG1_IE_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG1_IE_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG1_IE_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG1_IE_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG1_IE_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG1_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG1_BUS_IDLE_CNT_POS                            RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG1_BUS_IDLE_CNT_LEN                            RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL2_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL2_PRSC_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL2_PRSC_LEN                                  RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL2_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL2_COMP_EN_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL2_COMP_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL2_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL2_CMPRSC_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL2_CMPRSC_LEN                                RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS2_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS2_NUM_EDGES_ERR_POS                           RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS2_NUM_EDGES_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS2_FMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS2_FMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS2_SMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS2_SMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS2_NIB_VAL_ERR_POS                             RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS2_NIB_VAL_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS2_CAL_DIAG_ERR_POS                            RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS2_CAL_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS2_CAL_LEN_ERR_POS                             RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS2_CAL_LEN_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS2_PP_DIAG_ERR_POS                             RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS2_PP_DIAG_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS2_FMSG_OFLW_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS2_FMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS2_SMSG_OFLW_POS                               RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS2_SMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS2_CAL_20_25_POS                               RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS2_CAL_20_25_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS2_CAL_RESYNC_POS                              RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS2_CAL_RESYNC_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS2_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS2_BUS_IDLE_POS                                RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS2_BUS_IDLE_LEN                                RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG2_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG2_FIL_CNT_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG2_FIL_CNT_LEN                                 RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG2_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG2_SUCC_CAL_CHK_POS                            RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG2_SUCC_CAL_CHK_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG2_PAUSE_EN_POS                                RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG2_PAUSE_EN_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG2_SCRC_TYPE_POS                               RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG2_SCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG2_FCRC_SC_EN_POS                              RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG2_FCRC_SC_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG2_FCRC_TYPE_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG2_FCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG2_PP_CHKSEL_POS                               RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG2_PP_CHKSEL_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG2_CAL_RNG_POS                                 RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG2_CAL_RNG_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG2_DCHNG_INT_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG2_DCHNG_INT_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG2_IE_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG2_IE_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG2_IE_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG2_IE_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG2_IE_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG2_IE_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG2_IE_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG2_FCRC_CHK_OFF_POS                            RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG2_FCRC_CHK_OFF_LEN                            RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG2_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG2_IE_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG2_IE_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG2_IE_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG2_IE_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG2_IE_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG2_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG2_BUS_IDLE_CNT_POS                            RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG2_BUS_IDLE_CNT_LEN                            RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL3_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL3_PRSC_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL3_PRSC_LEN                                  RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL3_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL3_COMP_EN_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL3_COMP_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL3_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL3_CMPRSC_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL3_CMPRSC_LEN                                RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS3_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS3_NUM_EDGES_ERR_POS                           RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS3_NUM_EDGES_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS3_FMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS3_FMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS3_SMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS3_SMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS3_NIB_VAL_ERR_POS                             RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS3_NIB_VAL_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS3_CAL_DIAG_ERR_POS                            RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS3_CAL_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS3_CAL_LEN_ERR_POS                             RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS3_CAL_LEN_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS3_PP_DIAG_ERR_POS                             RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS3_PP_DIAG_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS3_FMSG_OFLW_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS3_FMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS3_SMSG_OFLW_POS                               RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS3_SMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS3_CAL_20_25_POS                               RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS3_CAL_20_25_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS3_CAL_RESYNC_POS                              RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS3_CAL_RESYNC_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS3_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS3_BUS_IDLE_POS                                RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS3_BUS_IDLE_LEN                                RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG3_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG3_FIL_CNT_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG3_FIL_CNT_LEN                                 RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG3_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG3_SUCC_CAL_CHK_POS                            RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG3_SUCC_CAL_CHK_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG3_PAUSE_EN_POS                                RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG3_PAUSE_EN_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG3_SCRC_TYPE_POS                               RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG3_SCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG3_FCRC_SC_EN_POS                              RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG3_FCRC_SC_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG3_FCRC_TYPE_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG3_FCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG3_PP_CHKSEL_POS                               RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG3_PP_CHKSEL_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG3_CAL_RNG_POS                                 RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG3_CAL_RNG_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG3_DCHNG_INT_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG3_DCHNG_INT_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG3_IE_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG3_IE_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG3_IE_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG3_IE_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG3_IE_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG3_IE_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG3_IE_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG3_FCRC_CHK_OFF_POS                            RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG3_FCRC_CHK_OFF_LEN                            RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG3_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG3_IE_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG3_IE_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG3_IE_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG3_IE_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG3_IE_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG3_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG3_BUS_IDLE_CNT_POS                            RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG3_BUS_IDLE_CNT_LEN                            RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL4_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL4_PRSC_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL4_PRSC_LEN                                  RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL4_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL4_COMP_EN_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL4_COMP_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL4_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL4_CMPRSC_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL4_CMPRSC_LEN                                RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS4_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS4_NUM_EDGES_ERR_POS                           RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS4_NUM_EDGES_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS4_FMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS4_FMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS4_SMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS4_SMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS4_NIB_VAL_ERR_POS                             RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS4_NIB_VAL_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS4_CAL_DIAG_ERR_POS                            RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS4_CAL_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS4_CAL_LEN_ERR_POS                             RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS4_CAL_LEN_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS4_PP_DIAG_ERR_POS                             RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS4_PP_DIAG_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS4_FMSG_OFLW_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS4_FMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS4_SMSG_OFLW_POS                               RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS4_SMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS4_CAL_20_25_POS                               RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS4_CAL_20_25_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS4_CAL_RESYNC_POS                              RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS4_CAL_RESYNC_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS4_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS4_BUS_IDLE_POS                                RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS4_BUS_IDLE_LEN                                RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG4_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG4_FIL_CNT_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG4_FIL_CNT_LEN                                 RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG4_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG4_SUCC_CAL_CHK_POS                            RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG4_SUCC_CAL_CHK_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG4_PAUSE_EN_POS                                RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG4_PAUSE_EN_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG4_SCRC_TYPE_POS                               RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG4_SCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG4_FCRC_SC_EN_POS                              RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG4_FCRC_SC_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG4_FCRC_TYPE_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG4_FCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG4_PP_CHKSEL_POS                               RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG4_PP_CHKSEL_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG4_CAL_RNG_POS                                 RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG4_CAL_RNG_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG4_DCHNG_INT_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG4_DCHNG_INT_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG4_IE_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG4_IE_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG4_IE_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG4_IE_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG4_IE_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG4_IE_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG4_IE_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG4_FCRC_CHK_OFF_POS                            RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG4_FCRC_CHK_OFF_LEN                            RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG4_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG4_IE_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG4_IE_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG4_IE_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG4_IE_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG4_IE_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG4_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG4_BUS_IDLE_CNT_POS                            RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG4_BUS_IDLE_CNT_LEN                            RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL5_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL5_PRSC_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL5_PRSC_LEN                                  RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL5_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL5_COMP_EN_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL5_COMP_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL5_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL5_CMPRSC_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL5_CMPRSC_LEN                                RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS5_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS5_NUM_EDGES_ERR_POS                           RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS5_NUM_EDGES_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS5_FMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS5_FMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS5_SMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS5_SMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS5_NIB_VAL_ERR_POS                             RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS5_NIB_VAL_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS5_CAL_DIAG_ERR_POS                            RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS5_CAL_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS5_CAL_LEN_ERR_POS                             RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS5_CAL_LEN_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS5_PP_DIAG_ERR_POS                             RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS5_PP_DIAG_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS5_FMSG_OFLW_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS5_FMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS5_SMSG_OFLW_POS                               RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS5_SMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS5_CAL_20_25_POS                               RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS5_CAL_20_25_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS5_CAL_RESYNC_POS                              RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS5_CAL_RESYNC_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS5_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS5_BUS_IDLE_POS                                RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS5_BUS_IDLE_LEN                                RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG5_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG5_FIL_CNT_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG5_FIL_CNT_LEN                                 RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG5_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG5_SUCC_CAL_CHK_POS                            RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG5_SUCC_CAL_CHK_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG5_PAUSE_EN_POS                                RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG5_PAUSE_EN_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG5_SCRC_TYPE_POS                               RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG5_SCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG5_FCRC_SC_EN_POS                              RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG5_FCRC_SC_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG5_FCRC_TYPE_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG5_FCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG5_PP_CHKSEL_POS                               RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG5_PP_CHKSEL_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG5_CAL_RNG_POS                                 RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG5_CAL_RNG_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG5_DCHNG_INT_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG5_DCHNG_INT_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG5_IE_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG5_IE_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG5_IE_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG5_IE_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG5_IE_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG5_IE_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG5_IE_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG5_FCRC_CHK_OFF_POS                            RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG5_FCRC_CHK_OFF_LEN                            RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG5_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG5_IE_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG5_IE_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG5_IE_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG5_IE_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG5_IE_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG5_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG5_BUS_IDLE_CNT_POS                            RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG5_BUS_IDLE_CNT_LEN                            RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL6_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL6_PRSC_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL6_PRSC_LEN                                  RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL6_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL6_COMP_EN_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL6_COMP_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL6_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL6_CMPRSC_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL6_CMPRSC_LEN                                RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS6_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS6_NUM_EDGES_ERR_POS                           RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS6_NUM_EDGES_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS6_FMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS6_FMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS6_SMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS6_SMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS6_NIB_VAL_ERR_POS                             RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS6_NIB_VAL_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS6_CAL_DIAG_ERR_POS                            RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS6_CAL_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS6_CAL_LEN_ERR_POS                             RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS6_CAL_LEN_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS6_PP_DIAG_ERR_POS                             RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS6_PP_DIAG_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS6_FMSG_OFLW_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS6_FMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS6_SMSG_OFLW_POS                               RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS6_SMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS6_CAL_20_25_POS                               RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS6_CAL_20_25_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS6_CAL_RESYNC_POS                              RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS6_CAL_RESYNC_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS6_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS6_BUS_IDLE_POS                                RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS6_BUS_IDLE_LEN                                RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG6_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG6_FIL_CNT_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG6_FIL_CNT_LEN                                 RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG6_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG6_SUCC_CAL_CHK_POS                            RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG6_SUCC_CAL_CHK_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG6_PAUSE_EN_POS                                RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG6_PAUSE_EN_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG6_SCRC_TYPE_POS                               RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG6_SCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG6_FCRC_SC_EN_POS                              RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG6_FCRC_SC_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG6_FCRC_TYPE_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG6_FCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG6_PP_CHKSEL_POS                               RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG6_PP_CHKSEL_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG6_CAL_RNG_POS                                 RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG6_CAL_RNG_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG6_DCHNG_INT_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG6_DCHNG_INT_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG6_IE_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG6_IE_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG6_IE_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG6_IE_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG6_IE_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG6_IE_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG6_IE_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG6_FCRC_CHK_OFF_POS                            RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG6_FCRC_CHK_OFF_LEN                            RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG6_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG6_IE_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG6_IE_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG6_IE_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG6_IE_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG6_IE_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG6_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG6_BUS_IDLE_CNT_POS                            RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG6_BUS_IDLE_CNT_LEN                            RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL7_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL7_PRSC_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL7_PRSC_LEN                                  RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL7_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL7_COMP_EN_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL7_COMP_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL7_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL7_CMPRSC_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL7_CMPRSC_LEN                                RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS7_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS7_NUM_EDGES_ERR_POS                           RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS7_NUM_EDGES_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS7_FMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS7_FMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS7_SMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS7_SMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS7_NIB_VAL_ERR_POS                             RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS7_NIB_VAL_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS7_CAL_DIAG_ERR_POS                            RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS7_CAL_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS7_CAL_LEN_ERR_POS                             RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS7_CAL_LEN_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS7_PP_DIAG_ERR_POS                             RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS7_PP_DIAG_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS7_FMSG_OFLW_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS7_FMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS7_SMSG_OFLW_POS                               RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS7_SMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS7_CAL_20_25_POS                               RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS7_CAL_20_25_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS7_CAL_RESYNC_POS                              RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS7_CAL_RESYNC_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS7_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS7_BUS_IDLE_POS                                RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS7_BUS_IDLE_LEN                                RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG7_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG7_FIL_CNT_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG7_FIL_CNT_LEN                                 RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG7_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG7_SUCC_CAL_CHK_POS                            RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG7_SUCC_CAL_CHK_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG7_PAUSE_EN_POS                                RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG7_PAUSE_EN_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG7_SCRC_TYPE_POS                               RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG7_SCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG7_FCRC_SC_EN_POS                              RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG7_FCRC_SC_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG7_FCRC_TYPE_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG7_FCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG7_PP_CHKSEL_POS                               RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG7_PP_CHKSEL_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG7_CAL_RNG_POS                                 RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG7_CAL_RNG_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG7_DCHNG_INT_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG7_DCHNG_INT_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG7_IE_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG7_IE_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG7_IE_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG7_IE_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG7_IE_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG7_IE_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG7_IE_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG7_FCRC_CHK_OFF_POS                            RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG7_FCRC_CHK_OFF_LEN                            RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG7_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG7_IE_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG7_IE_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG7_IE_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG7_IE_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG7_IE_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG7_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG7_BUS_IDLE_CNT_POS                            RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG7_BUS_IDLE_CNT_LEN                            RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL8_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL8_PRSC_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL8_PRSC_LEN                                  RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL8_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL8_COMP_EN_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL8_COMP_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL8_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL8_CMPRSC_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL8_CMPRSC_LEN                                RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS8_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS8_NUM_EDGES_ERR_POS                           RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS8_NUM_EDGES_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS8_FMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS8_FMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS8_SMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS8_SMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS8_NIB_VAL_ERR_POS                             RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS8_NIB_VAL_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS8_CAL_DIAG_ERR_POS                            RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS8_CAL_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS8_CAL_LEN_ERR_POS                             RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS8_CAL_LEN_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS8_PP_DIAG_ERR_POS                             RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS8_PP_DIAG_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS8_FMSG_OFLW_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS8_FMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS8_SMSG_OFLW_POS                               RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS8_SMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS8_CAL_20_25_POS                               RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS8_CAL_20_25_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS8_CAL_RESYNC_POS                              RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS8_CAL_RESYNC_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS8_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS8_BUS_IDLE_POS                                RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS8_BUS_IDLE_LEN                                RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG8_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG8_FIL_CNT_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG8_FIL_CNT_LEN                                 RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG8_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG8_SUCC_CAL_CHK_POS                            RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG8_SUCC_CAL_CHK_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG8_PAUSE_EN_POS                                RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG8_PAUSE_EN_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG8_SCRC_TYPE_POS                               RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG8_SCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG8_FCRC_SC_EN_POS                              RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG8_FCRC_SC_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG8_FCRC_TYPE_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG8_FCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG8_PP_CHKSEL_POS                               RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG8_PP_CHKSEL_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG8_CAL_RNG_POS                                 RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG8_CAL_RNG_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG8_DCHNG_INT_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG8_DCHNG_INT_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG8_IE_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG8_IE_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG8_IE_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG8_IE_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG8_IE_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG8_IE_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG8_IE_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG8_FCRC_CHK_OFF_POS                            RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG8_FCRC_CHK_OFF_LEN                            RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG8_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG8_IE_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG8_IE_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG8_IE_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG8_IE_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG8_IE_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG8_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG8_BUS_IDLE_CNT_POS                            RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG8_BUS_IDLE_CNT_LEN                            RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL9_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL9_PRSC_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL9_PRSC_LEN                                  RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL9_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL9_COMP_EN_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL9_COMP_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL9_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL9_CMPRSC_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL9_CMPRSC_LEN                                RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS9_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS9_NUM_EDGES_ERR_POS                           RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS9_NUM_EDGES_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS9_FMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS9_FMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS9_SMSG_CRC_ERR_POS                            RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS9_SMSG_CRC_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS9_NIB_VAL_ERR_POS                             RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS9_NIB_VAL_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS9_CAL_DIAG_ERR_POS                            RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS9_CAL_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS9_CAL_LEN_ERR_POS                             RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS9_CAL_LEN_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS9_PP_DIAG_ERR_POS                             RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS9_PP_DIAG_ERR_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS9_FMSG_OFLW_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS9_FMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS9_SMSG_OFLW_POS                               RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS9_SMSG_OFLW_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS9_CAL_20_25_POS                               RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS9_CAL_20_25_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS9_CAL_RESYNC_POS                              RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS9_CAL_RESYNC_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS9_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS9_BUS_IDLE_POS                                RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS9_BUS_IDLE_LEN                                RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG9_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG9_FIL_CNT_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG9_FIL_CNT_LEN                                 RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG9_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG9_SUCC_CAL_CHK_POS                            RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG9_SUCC_CAL_CHK_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG9_PAUSE_EN_POS                                RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG9_PAUSE_EN_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG9_SCRC_TYPE_POS                               RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG9_SCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG9_FCRC_SC_EN_POS                              RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG9_FCRC_SC_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG9_FCRC_TYPE_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG9_FCRC_TYPE_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG9_PP_CHKSEL_POS                               RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG9_PP_CHKSEL_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG9_CAL_RNG_POS                                 RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG9_CAL_RNG_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG9_DCHNG_INT_POS                               RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG9_DCHNG_INT_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG9_IE_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG9_IE_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG9_IE_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG9_IE_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG9_IE_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG9_IE_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG9_IE_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG9_FCRC_CHK_OFF_POS                            RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG9_FCRC_CHK_OFF_LEN                            RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG9_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG9_IE_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG9_IE_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG9_IE_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG9_IE_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG9_IE_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG9_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG9_BUS_IDLE_CNT_POS                            RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG9_BUS_IDLE_CNT_LEN                            RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL10_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL10_PRSC_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL10_PRSC_LEN                                 RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL10_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL10_COMP_EN_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL10_COMP_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL10_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL10_CMPRSC_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL10_CMPRSC_LEN                               RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS10_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS10_NUM_EDGES_ERR_POS                          RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS10_NUM_EDGES_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS10_FMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS10_FMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS10_SMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS10_SMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS10_NIB_VAL_ERR_POS                            RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS10_NIB_VAL_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS10_CAL_DIAG_ERR_POS                           RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS10_CAL_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS10_CAL_LEN_ERR_POS                            RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS10_CAL_LEN_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS10_PP_DIAG_ERR_POS                            RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS10_PP_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS10_FMSG_OFLW_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS10_FMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS10_SMSG_OFLW_POS                              RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS10_SMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS10_CAL_20_25_POS                              RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS10_CAL_20_25_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS10_CAL_RESYNC_POS                             RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS10_CAL_RESYNC_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS10_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS10_BUS_IDLE_POS                               RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS10_BUS_IDLE_LEN                               RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG10_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG10_FIL_CNT_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG10_FIL_CNT_LEN                                RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG10_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG10_SUCC_CAL_CHK_POS                           RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG10_SUCC_CAL_CHK_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG10_PAUSE_EN_POS                               RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG10_PAUSE_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG10_SCRC_TYPE_POS                              RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG10_SCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG10_FCRC_SC_EN_POS                             RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG10_FCRC_SC_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG10_FCRC_TYPE_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG10_FCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG10_PP_CHKSEL_POS                              RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG10_PP_CHKSEL_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG10_CAL_RNG_POS                                RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG10_CAL_RNG_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG10_DCHNG_INT_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG10_DCHNG_INT_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_NUM_EDGES_ERR_POS                       RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG10_IE_NUM_EDGES_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_FMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG10_IE_FMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_SMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG10_IE_SMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_NIB_VAL_ERR_POS                         RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG10_IE_NIB_VAL_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_CAL_DIAG_ERR_POS                        RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG10_IE_CAL_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_CAL_LEN_ERR_POS                         RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG10_IE_CAL_LEN_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_PP_DIAG_ERR_POS                         RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG10_IE_PP_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG10_FCRC_CHK_OFF_POS                           RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG10_FCRC_CHK_OFF_LEN                           RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG10_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_FMSG_OFLW_POS                           RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG10_IE_FMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_SMSG_OFLW_POS                           RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG10_IE_SMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_CAL_20_25_POS                           RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG10_IE_CAL_20_25_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG10_IE_CAL_RESYNC_POS                          RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG10_IE_CAL_RESYNC_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG10_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG10_BUS_IDLE_CNT_POS                           RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG10_BUS_IDLE_CNT_LEN                           RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL11_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL11_PRSC_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL11_PRSC_LEN                                 RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL11_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL11_COMP_EN_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL11_COMP_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL11_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL11_CMPRSC_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL11_CMPRSC_LEN                               RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS11_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS11_NUM_EDGES_ERR_POS                          RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS11_NUM_EDGES_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS11_FMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS11_FMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS11_SMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS11_SMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS11_NIB_VAL_ERR_POS                            RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS11_NIB_VAL_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS11_CAL_DIAG_ERR_POS                           RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS11_CAL_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS11_CAL_LEN_ERR_POS                            RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS11_CAL_LEN_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS11_PP_DIAG_ERR_POS                            RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS11_PP_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS11_FMSG_OFLW_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS11_FMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS11_SMSG_OFLW_POS                              RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS11_SMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS11_CAL_20_25_POS                              RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS11_CAL_20_25_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS11_CAL_RESYNC_POS                             RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS11_CAL_RESYNC_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS11_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS11_BUS_IDLE_POS                               RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS11_BUS_IDLE_LEN                               RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG11_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG11_FIL_CNT_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG11_FIL_CNT_LEN                                RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG11_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG11_SUCC_CAL_CHK_POS                           RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG11_SUCC_CAL_CHK_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG11_PAUSE_EN_POS                               RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG11_PAUSE_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG11_SCRC_TYPE_POS                              RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG11_SCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG11_FCRC_SC_EN_POS                             RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG11_FCRC_SC_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG11_FCRC_TYPE_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG11_FCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG11_PP_CHKSEL_POS                              RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG11_PP_CHKSEL_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG11_CAL_RNG_POS                                RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG11_CAL_RNG_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG11_DCHNG_INT_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG11_DCHNG_INT_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_NUM_EDGES_ERR_POS                       RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG11_IE_NUM_EDGES_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_FMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG11_IE_FMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_SMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG11_IE_SMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_NIB_VAL_ERR_POS                         RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG11_IE_NIB_VAL_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_CAL_DIAG_ERR_POS                        RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG11_IE_CAL_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_CAL_LEN_ERR_POS                         RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG11_IE_CAL_LEN_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_PP_DIAG_ERR_POS                         RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG11_IE_PP_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG11_FCRC_CHK_OFF_POS                           RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG11_FCRC_CHK_OFF_LEN                           RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG11_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_FMSG_OFLW_POS                           RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG11_IE_FMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_SMSG_OFLW_POS                           RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG11_IE_SMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_CAL_20_25_POS                           RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG11_IE_CAL_20_25_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG11_IE_CAL_RESYNC_POS                          RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG11_IE_CAL_RESYNC_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG11_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG11_BUS_IDLE_CNT_POS                           RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG11_BUS_IDLE_CNT_LEN                           RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL12_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL12_PRSC_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL12_PRSC_LEN                                 RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL12_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL12_COMP_EN_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL12_COMP_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL12_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL12_CMPRSC_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL12_CMPRSC_LEN                               RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS12_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS12_NUM_EDGES_ERR_POS                          RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS12_NUM_EDGES_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS12_FMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS12_FMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS12_SMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS12_SMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS12_NIB_VAL_ERR_POS                            RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS12_NIB_VAL_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS12_CAL_DIAG_ERR_POS                           RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS12_CAL_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS12_CAL_LEN_ERR_POS                            RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS12_CAL_LEN_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS12_PP_DIAG_ERR_POS                            RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS12_PP_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS12_FMSG_OFLW_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS12_FMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS12_SMSG_OFLW_POS                              RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS12_SMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS12_CAL_20_25_POS                              RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS12_CAL_20_25_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS12_CAL_RESYNC_POS                             RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS12_CAL_RESYNC_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS12_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS12_BUS_IDLE_POS                               RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS12_BUS_IDLE_LEN                               RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG12_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG12_FIL_CNT_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG12_FIL_CNT_LEN                                RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG12_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG12_SUCC_CAL_CHK_POS                           RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG12_SUCC_CAL_CHK_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG12_PAUSE_EN_POS                               RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG12_PAUSE_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG12_SCRC_TYPE_POS                              RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG12_SCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG12_FCRC_SC_EN_POS                             RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG12_FCRC_SC_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG12_FCRC_TYPE_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG12_FCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG12_PP_CHKSEL_POS                              RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG12_PP_CHKSEL_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG12_CAL_RNG_POS                                RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG12_CAL_RNG_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG12_DCHNG_INT_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG12_DCHNG_INT_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_NUM_EDGES_ERR_POS                       RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG12_IE_NUM_EDGES_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_FMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG12_IE_FMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_SMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG12_IE_SMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_NIB_VAL_ERR_POS                         RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG12_IE_NIB_VAL_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_CAL_DIAG_ERR_POS                        RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG12_IE_CAL_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_CAL_LEN_ERR_POS                         RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG12_IE_CAL_LEN_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_PP_DIAG_ERR_POS                         RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG12_IE_PP_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG12_FCRC_CHK_OFF_POS                           RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG12_FCRC_CHK_OFF_LEN                           RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG12_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_FMSG_OFLW_POS                           RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG12_IE_FMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_SMSG_OFLW_POS                           RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG12_IE_SMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_CAL_20_25_POS                           RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG12_IE_CAL_20_25_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG12_IE_CAL_RESYNC_POS                          RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG12_IE_CAL_RESYNC_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG12_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG12_BUS_IDLE_CNT_POS                           RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG12_BUS_IDLE_CNT_LEN                           RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL13_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL13_PRSC_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL13_PRSC_LEN                                 RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL13_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL13_COMP_EN_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL13_COMP_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL13_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL13_CMPRSC_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL13_CMPRSC_LEN                               RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS13_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS13_NUM_EDGES_ERR_POS                          RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS13_NUM_EDGES_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS13_FMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS13_FMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS13_SMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS13_SMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS13_NIB_VAL_ERR_POS                            RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS13_NIB_VAL_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS13_CAL_DIAG_ERR_POS                           RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS13_CAL_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS13_CAL_LEN_ERR_POS                            RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS13_CAL_LEN_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS13_PP_DIAG_ERR_POS                            RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS13_PP_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS13_FMSG_OFLW_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS13_FMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS13_SMSG_OFLW_POS                              RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS13_SMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS13_CAL_20_25_POS                              RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS13_CAL_20_25_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS13_CAL_RESYNC_POS                             RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS13_CAL_RESYNC_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS13_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS13_BUS_IDLE_POS                               RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS13_BUS_IDLE_LEN                               RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG13_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG13_FIL_CNT_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG13_FIL_CNT_LEN                                RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG13_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG13_SUCC_CAL_CHK_POS                           RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG13_SUCC_CAL_CHK_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG13_PAUSE_EN_POS                               RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG13_PAUSE_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG13_SCRC_TYPE_POS                              RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG13_SCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG13_FCRC_SC_EN_POS                             RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG13_FCRC_SC_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG13_FCRC_TYPE_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG13_FCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG13_PP_CHKSEL_POS                              RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG13_PP_CHKSEL_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG13_CAL_RNG_POS                                RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG13_CAL_RNG_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG13_DCHNG_INT_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG13_DCHNG_INT_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_NUM_EDGES_ERR_POS                       RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG13_IE_NUM_EDGES_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_FMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG13_IE_FMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_SMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG13_IE_SMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_NIB_VAL_ERR_POS                         RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG13_IE_NIB_VAL_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_CAL_DIAG_ERR_POS                        RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG13_IE_CAL_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_CAL_LEN_ERR_POS                         RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG13_IE_CAL_LEN_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_PP_DIAG_ERR_POS                         RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG13_IE_PP_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG13_FCRC_CHK_OFF_POS                           RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG13_FCRC_CHK_OFF_LEN                           RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG13_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_FMSG_OFLW_POS                           RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG13_IE_FMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_SMSG_OFLW_POS                           RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG13_IE_SMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_CAL_20_25_POS                           RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG13_IE_CAL_20_25_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG13_IE_CAL_RESYNC_POS                          RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG13_IE_CAL_RESYNC_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG13_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG13_BUS_IDLE_CNT_POS                           RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG13_BUS_IDLE_CNT_LEN                           RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL14_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL14_PRSC_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL14_PRSC_LEN                                 RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL14_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL14_COMP_EN_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL14_COMP_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL14_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL14_CMPRSC_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL14_CMPRSC_LEN                               RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS14_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS14_NUM_EDGES_ERR_POS                          RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS14_NUM_EDGES_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS14_FMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS14_FMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS14_SMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS14_SMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS14_NIB_VAL_ERR_POS                            RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS14_NIB_VAL_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS14_CAL_DIAG_ERR_POS                           RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS14_CAL_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS14_CAL_LEN_ERR_POS                            RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS14_CAL_LEN_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS14_PP_DIAG_ERR_POS                            RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS14_PP_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS14_FMSG_OFLW_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS14_FMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS14_SMSG_OFLW_POS                              RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS14_SMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS14_CAL_20_25_POS                              RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS14_CAL_20_25_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS14_CAL_RESYNC_POS                             RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS14_CAL_RESYNC_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS14_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS14_BUS_IDLE_POS                               RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS14_BUS_IDLE_LEN                               RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG14_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG14_FIL_CNT_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG14_FIL_CNT_LEN                                RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG14_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG14_SUCC_CAL_CHK_POS                           RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG14_SUCC_CAL_CHK_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG14_PAUSE_EN_POS                               RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG14_PAUSE_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG14_SCRC_TYPE_POS                              RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG14_SCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG14_FCRC_SC_EN_POS                             RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG14_FCRC_SC_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG14_FCRC_TYPE_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG14_FCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG14_PP_CHKSEL_POS                              RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG14_PP_CHKSEL_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG14_CAL_RNG_POS                                RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG14_CAL_RNG_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG14_DCHNG_INT_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG14_DCHNG_INT_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_NUM_EDGES_ERR_POS                       RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG14_IE_NUM_EDGES_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_FMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG14_IE_FMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_SMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG14_IE_SMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_NIB_VAL_ERR_POS                         RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG14_IE_NIB_VAL_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_CAL_DIAG_ERR_POS                        RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG14_IE_CAL_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_CAL_LEN_ERR_POS                         RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG14_IE_CAL_LEN_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_PP_DIAG_ERR_POS                         RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG14_IE_PP_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG14_FCRC_CHK_OFF_POS                           RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG14_FCRC_CHK_OFF_LEN                           RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG14_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_FMSG_OFLW_POS                           RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG14_IE_FMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_SMSG_OFLW_POS                           RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG14_IE_SMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_CAL_20_25_POS                           RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG14_IE_CAL_20_25_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG14_IE_CAL_RESYNC_POS                          RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG14_IE_CAL_RESYNC_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG14_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG14_BUS_IDLE_CNT_POS                           RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG14_BUS_IDLE_CNT_LEN                           RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_CLK_CTRL15_PRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL15_PRSC_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CLK_CTRL15_PRSC_LEN                                 RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_CH_CLK_CTRL15_COMP_EN (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL15_COMP_EN_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CLK_CTRL15_COMP_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CLK_CTRL15_CMPRSC (RW) */
#define RBA_REG_SRX_CH_CLK_CTRL15_CMPRSC_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CLK_CTRL15_CMPRSC_LEN                               RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_CH_STATUS15_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS15_NUM_EDGES_ERR_POS                          RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_STATUS15_NUM_EDGES_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS15_FMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_STATUS15_FMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS15_SMSG_CRC_ERR_POS                           RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_STATUS15_SMSG_CRC_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS15_NIB_VAL_ERR_POS                            RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_STATUS15_NIB_VAL_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS15_CAL_DIAG_ERR_POS                           RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_STATUS15_CAL_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS15_CAL_LEN_ERR_POS                            RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_STATUS15_CAL_LEN_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_CH_STATUS15_PP_DIAG_ERR_POS                            RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_STATUS15_PP_DIAG_ERR_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS15_FMSG_OFLW_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_STATUS15_FMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_CH_STATUS15_SMSG_OFLW_POS                              RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_STATUS15_SMSG_OFLW_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_CAL_20_25 (W1C) */
#define RBA_REG_SRX_CH_STATUS15_CAL_20_25_POS                              RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_STATUS15_CAL_20_25_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_CH_STATUS15_CAL_RESYNC_POS                             RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_STATUS15_CAL_RESYNC_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_STATUS15_BUS_IDLE (W1C) */
#define RBA_REG_SRX_CH_STATUS15_BUS_IDLE_POS                               RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_CH_STATUS15_BUS_IDLE_LEN                               RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG15_FIL_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG15_FIL_CNT_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_CONFIG15_FIL_CNT_LEN                                RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_CH_CONFIG15_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_CH_CONFIG15_SUCC_CAL_CHK_POS                           RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_CONFIG15_SUCC_CAL_CHK_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_PAUSE_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG15_PAUSE_EN_POS                               RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_CH_CONFIG15_PAUSE_EN_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_SCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG15_SCRC_TYPE_POS                              RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_CONFIG15_SCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_CH_CONFIG15_FCRC_SC_EN_POS                             RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_CH_CONFIG15_FCRC_SC_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_FCRC_TYPE (RW) */
#define RBA_REG_SRX_CH_CONFIG15_FCRC_TYPE_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_CONFIG15_FCRC_TYPE_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_PP_CHKSEL (RW) */
#define RBA_REG_SRX_CH_CONFIG15_PP_CHKSEL_POS                              RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_CH_CONFIG15_PP_CHKSEL_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_CAL_RNG (RW) */
#define RBA_REG_SRX_CH_CONFIG15_CAL_RNG_POS                                RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_CH_CONFIG15_CAL_RNG_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_DCHNG_INT (RW) */
#define RBA_REG_SRX_CH_CONFIG15_DCHNG_INT_POS                              RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_CH_CONFIG15_DCHNG_INT_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_NUM_EDGES_ERR_POS                       RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_CONFIG15_IE_NUM_EDGES_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_FMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_CH_CONFIG15_IE_FMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_SMSG_CRC_ERR_POS                        RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_CH_CONFIG15_IE_SMSG_CRC_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_NIB_VAL_ERR_POS                         RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_CH_CONFIG15_IE_NIB_VAL_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_CAL_DIAG_ERR_POS                        RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_CONFIG15_IE_CAL_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_CAL_LEN_ERR_POS                         RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_CH_CONFIG15_IE_CAL_LEN_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_PP_DIAG_ERR_POS                         RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_CH_CONFIG15_IE_PP_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_CH_CONFIG15_FCRC_CHK_OFF_POS                           RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_CH_CONFIG15_FCRC_CHK_OFF_LEN                           RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_CH_CONFIG15_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_FMSG_OFLW_POS                           RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_CONFIG15_IE_FMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_SMSG_OFLW_POS                           RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_CH_CONFIG15_IE_SMSG_OFLW_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_CAL_20_25_POS                           RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_CH_CONFIG15_IE_CAL_20_25_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_CH_CONFIG15_IE_CAL_RESYNC_POS                          RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_CONFIG15_IE_CAL_RESYNC_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_CONFIG15_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_CH_CONFIG15_BUS_IDLE_CNT_POS                           RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_CONFIG15_BUS_IDLE_CNT_LEN                           RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_CH_FMSG_DATA0_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA0_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA0_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA0_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA0_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA0_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA0_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA0_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA0_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA0_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA0_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA0_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA0_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC0_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC0_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC0_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS0_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS0_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS0_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG30_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG30_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG30_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG30_ID (RO) */
#define RBA_REG_SRX_CH_SMSG30_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG30_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG30_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG30_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG30_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG30_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG30_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG30_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG30_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG30_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG30_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG20_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG20_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG20_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG20_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG20_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG20_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS0_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS0_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS0_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA1_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA1_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA1_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA1_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA1_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA1_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA1_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA1_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA1_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA1_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA1_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA1_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA1_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC1_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC1_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC1_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS1_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS1_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS1_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG31_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG31_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG31_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG31_ID (RO) */
#define RBA_REG_SRX_CH_SMSG31_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG31_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG31_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG31_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG31_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG31_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG31_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG31_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG31_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG31_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG31_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG21_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG21_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG21_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG21_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG21_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG21_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS1_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS1_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS1_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA2_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA2_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA2_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA2_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA2_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA2_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA2_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA2_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA2_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA2_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA2_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA2_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA2_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC2_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC2_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC2_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS2_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS2_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS2_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG32_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG32_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG32_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG32_ID (RO) */
#define RBA_REG_SRX_CH_SMSG32_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG32_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG32_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG32_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG32_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG32_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG32_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG32_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG32_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG32_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG32_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG22_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG22_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG22_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG22_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG22_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG22_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS2_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS2_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS2_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA3_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA3_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA3_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA3_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA3_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA3_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA3_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA3_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA3_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA3_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA3_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA3_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA3_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC3_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC3_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC3_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS3_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS3_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS3_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG33_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG33_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG33_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG33_ID (RO) */
#define RBA_REG_SRX_CH_SMSG33_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG33_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG33_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG33_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG33_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG33_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG33_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG33_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG33_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG33_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG33_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG23_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG23_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG23_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG23_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG23_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG23_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS3_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS3_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS3_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA4_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA4_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA4_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA4_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA4_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA4_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA4_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA4_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA4_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA4_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA4_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA4_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA4_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC4_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC4_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC4_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS4_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS4_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS4_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG34_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG34_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG34_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG34_ID (RO) */
#define RBA_REG_SRX_CH_SMSG34_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG34_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG34_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG34_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG34_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG34_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG34_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG34_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG34_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG34_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG34_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG24_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG24_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG24_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG24_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG24_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG24_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS4_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS4_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS4_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA5_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA5_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA5_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA5_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA5_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA5_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA5_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA5_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA5_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA5_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA5_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA5_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA5_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC5_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC5_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC5_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS5_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS5_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS5_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG35_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG35_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG35_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG35_ID (RO) */
#define RBA_REG_SRX_CH_SMSG35_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG35_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG35_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG35_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG35_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG35_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG35_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG35_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG35_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG35_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG35_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG25_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG25_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG25_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG25_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG25_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG25_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS5_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS5_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS5_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA6_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA6_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA6_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA6_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA6_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA6_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA6_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA6_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA6_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA6_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA6_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA6_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA6_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC6_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC6_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC6_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS6_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS6_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS6_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG36_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG36_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG36_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG36_ID (RO) */
#define RBA_REG_SRX_CH_SMSG36_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG36_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG36_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG36_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG36_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG36_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG36_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG36_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG36_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG36_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG36_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG26_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG26_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG26_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG26_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG26_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG26_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS6_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS6_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS6_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA7_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA7_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA7_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA7_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA7_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA7_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA7_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA7_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA7_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA7_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA7_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA7_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA7_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC7_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC7_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC7_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS7_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS7_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS7_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG37_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG37_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG37_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG37_ID (RO) */
#define RBA_REG_SRX_CH_SMSG37_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG37_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG37_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG37_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG37_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG37_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG37_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG37_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG37_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG37_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG37_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG27_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG27_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG27_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG27_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG27_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG27_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS7_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS7_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS7_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA8_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA8_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA8_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA8_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA8_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA8_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA8_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA8_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA8_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA8_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA8_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA8_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA8_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC8_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC8_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC8_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS8_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS8_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS8_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG38_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG38_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG38_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG38_ID (RO) */
#define RBA_REG_SRX_CH_SMSG38_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG38_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG38_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG38_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG38_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG38_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG38_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG38_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG38_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG38_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG38_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG28_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG28_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG28_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG28_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG28_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG28_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS8_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS8_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS8_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA9_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB6_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB6_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA9_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB5_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB5_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA9_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB4_POS                                RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB4_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA9_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB3_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB3_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA9_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB2_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB2_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA9_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB1_POS                                RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA9_DNIB1_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA9_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA9_SCNIB_POS                                RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA9_SCNIB_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA9_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA9_CHNUM_POS                                RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA9_CHNUM_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC9_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC9_CRC4B_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC9_CRC4B_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS9_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS9_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS9_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG39_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG39_IDORDATA_POS                                 RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG39_IDORDATA_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG39_ID (RO) */
#define RBA_REG_SRX_CH_SMSG39_ID_POS                                       RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG39_ID_LEN                                       RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG39_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG39_CFG_POS                                      RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG39_CFG_LEN                                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG39_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG39_TYPE_POS                                     RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG39_TYPE_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG39_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG39_CHNUM_POS                                    RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG39_CHNUM_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG29_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG29_DATA_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG29_DATA_LEN                                     RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG29_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG29_SMCRC_POS                                    RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG29_SMCRC_LEN                                    RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS9_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS9_TS_POS                                     RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS9_TS_LEN                                     RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA10_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB6_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB6_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA10_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB5_POS                               RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB5_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA10_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB4_POS                               RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB4_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA10_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB3_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB3_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA10_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB2_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB2_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA10_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB1_POS                               RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA10_DNIB1_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA10_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA10_SCNIB_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA10_SCNIB_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA10_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA10_CHNUM_POS                               RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA10_CHNUM_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC10_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC10_CRC4B_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC10_CRC4B_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS10_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS10_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS10_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG310_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG310_IDORDATA_POS                                RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG310_IDORDATA_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG310_ID (RO) */
#define RBA_REG_SRX_CH_SMSG310_ID_POS                                      RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG310_ID_LEN                                      RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG310_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG310_CFG_POS                                     RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG310_CFG_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG310_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG310_TYPE_POS                                    RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG310_TYPE_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG310_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG310_CHNUM_POS                                   RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG310_CHNUM_LEN                                   RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG210_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG210_DATA_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG210_DATA_LEN                                    RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG210_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG210_SMCRC_POS                                   RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG210_SMCRC_LEN                                   RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS10_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS10_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS10_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA11_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB6_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB6_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA11_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB5_POS                               RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB5_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA11_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB4_POS                               RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB4_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA11_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB3_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB3_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA11_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB2_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB2_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA11_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB1_POS                               RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA11_DNIB1_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA11_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA11_SCNIB_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA11_SCNIB_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA11_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA11_CHNUM_POS                               RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA11_CHNUM_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC11_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC11_CRC4B_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC11_CRC4B_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS11_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS11_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS11_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG311_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG311_IDORDATA_POS                                RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG311_IDORDATA_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG311_ID (RO) */
#define RBA_REG_SRX_CH_SMSG311_ID_POS                                      RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG311_ID_LEN                                      RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG311_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG311_CFG_POS                                     RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG311_CFG_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG311_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG311_TYPE_POS                                    RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG311_TYPE_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG311_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG311_CHNUM_POS                                   RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG311_CHNUM_LEN                                   RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG211_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG211_DATA_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG211_DATA_LEN                                    RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG211_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG211_SMCRC_POS                                   RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG211_SMCRC_LEN                                   RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS11_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS11_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS11_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA12_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB6_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB6_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA12_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB5_POS                               RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB5_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA12_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB4_POS                               RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB4_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA12_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB3_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB3_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA12_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB2_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB2_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA12_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB1_POS                               RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA12_DNIB1_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA12_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA12_SCNIB_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA12_SCNIB_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA12_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA12_CHNUM_POS                               RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA12_CHNUM_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC12_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC12_CRC4B_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC12_CRC4B_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS12_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS12_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS12_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG312_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG312_IDORDATA_POS                                RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG312_IDORDATA_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG312_ID (RO) */
#define RBA_REG_SRX_CH_SMSG312_ID_POS                                      RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG312_ID_LEN                                      RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG312_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG312_CFG_POS                                     RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG312_CFG_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG312_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG312_TYPE_POS                                    RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG312_TYPE_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG312_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG312_CHNUM_POS                                   RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG312_CHNUM_LEN                                   RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG212_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG212_DATA_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG212_DATA_LEN                                    RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG212_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG212_SMCRC_POS                                   RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG212_SMCRC_LEN                                   RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS12_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS12_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS12_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA13_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB6_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB6_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA13_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB5_POS                               RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB5_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA13_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB4_POS                               RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB4_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA13_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB3_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB3_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA13_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB2_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB2_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA13_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB1_POS                               RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA13_DNIB1_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA13_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA13_SCNIB_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA13_SCNIB_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA13_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA13_CHNUM_POS                               RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA13_CHNUM_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC13_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC13_CRC4B_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC13_CRC4B_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS13_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS13_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS13_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG313_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG313_IDORDATA_POS                                RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG313_IDORDATA_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG313_ID (RO) */
#define RBA_REG_SRX_CH_SMSG313_ID_POS                                      RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG313_ID_LEN                                      RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG313_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG313_CFG_POS                                     RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG313_CFG_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG313_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG313_TYPE_POS                                    RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG313_TYPE_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG313_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG313_CHNUM_POS                                   RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG313_CHNUM_LEN                                   RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG213_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG213_DATA_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG213_DATA_LEN                                    RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG213_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG213_SMCRC_POS                                   RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG213_SMCRC_LEN                                   RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS13_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS13_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS13_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA14_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB6_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB6_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA14_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB5_POS                               RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB5_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA14_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB4_POS                               RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB4_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA14_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB3_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB3_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA14_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB2_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB2_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA14_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB1_POS                               RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA14_DNIB1_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA14_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA14_SCNIB_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA14_SCNIB_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA14_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA14_CHNUM_POS                               RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA14_CHNUM_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC14_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC14_CRC4B_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC14_CRC4B_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS14_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS14_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS14_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG314_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG314_IDORDATA_POS                                RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG314_IDORDATA_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG314_ID (RO) */
#define RBA_REG_SRX_CH_SMSG314_ID_POS                                      RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG314_ID_LEN                                      RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG314_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG314_CFG_POS                                     RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG314_CFG_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG314_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG314_TYPE_POS                                    RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG314_TYPE_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG314_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG314_CHNUM_POS                                   RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG314_CHNUM_LEN                                   RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG214_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG214_DATA_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG214_DATA_LEN                                    RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG214_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG214_SMCRC_POS                                   RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG214_SMCRC_LEN                                   RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS14_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS14_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS14_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_FMSG_DATA15_DNIB6 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB6_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB6_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA15_DNIB5 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB5_POS                               RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB5_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA15_DNIB4 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB4_POS                               RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB4_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA15_DNIB3 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB3_POS                               RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB3_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA15_DNIB2 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB2_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB2_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA15_DNIB1 (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB1_POS                               RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_CH_FMSG_DATA15_DNIB1_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA15_SCNIB (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA15_SCNIB_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_CH_FMSG_DATA15_SCNIB_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_DATA15_CHNUM (RO) */
#define RBA_REG_SRX_CH_FMSG_DATA15_CHNUM_POS                               RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_FMSG_DATA15_CHNUM_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_CRC15_CRC4B (RO) */
#define RBA_REG_SRX_CH_FMSG_CRC15_CRC4B_POS                                RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_FMSG_CRC15_CRC4B_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_FMSG_TS15_TS (RO) */
#define RBA_REG_SRX_CH_FMSG_TS15_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_FMSG_TS15_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_CH_SMSG315_IDORDATA (RO) */
#define RBA_REG_SRX_CH_SMSG315_IDORDATA_POS                                RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_CH_SMSG315_IDORDATA_LEN                                RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG315_ID (RO) */
#define RBA_REG_SRX_CH_SMSG315_ID_POS                                      RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_CH_SMSG315_ID_LEN                                      RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG315_CFG (RO) */
#define RBA_REG_SRX_CH_SMSG315_CFG_POS                                     RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_CH_SMSG315_CFG_LEN                                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG315_TYPE (RO) */
#define RBA_REG_SRX_CH_SMSG315_TYPE_POS                                    RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_CH_SMSG315_TYPE_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_CH_SMSG315_CHNUM (RO) */
#define RBA_REG_SRX_CH_SMSG315_CHNUM_POS                                   RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_CH_SMSG315_CHNUM_LEN                                   RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_CH_SMSG215_DATA (RO) */
#define RBA_REG_SRX_CH_SMSG215_DATA_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG215_DATA_LEN                                    RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_CH_SMSG215_SMCRC (RO) */
#define RBA_REG_SRX_CH_SMSG215_SMCRC_POS                                   RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_CH_SMSG215_SMCRC_LEN                                   RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_CH_SMSG_TS15_TS (RO) */
#define RBA_REG_SRX_CH_SMSG_TS15_TS_POS                                    RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_CH_SMSG_TS15_TS_LEN                                    RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_GBL_CTRL_SENT_EN (RW) */
#define RBA_REG_SRX_0_GBL_CTRL_SENT_EN_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_GBL_CTRL_SENT_EN_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_GBL_CTRL_DBG_FRZ (RW) */
#define RBA_REG_SRX_0_GBL_CTRL_DBG_FRZ_POS                                 RBA_REG_SRX_UL(2)
#define RBA_REG_SRX_0_GBL_CTRL_DBG_FRZ_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_GBL_CTRL_FAST_CLR (RW) */
#define RBA_REG_SRX_0_GBL_CTRL_FAST_CLR_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_GBL_CTRL_FAST_CLR_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_GBL_CTRL_SMDUIE (RW) */
#define RBA_REG_SRX_0_GBL_CTRL_SMDUIE_POS                                  RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_GBL_CTRL_SMDUIE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_GBL_CTRL_FMDUIE (RW) */
#define RBA_REG_SRX_0_GBL_CTRL_FMDUIE_POS                                  RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_GBL_CTRL_FMDUIE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_GBL_CTRL_TSPRSC (RW) */
#define RBA_REG_SRX_0_GBL_CTRL_TSPRSC_POS                                  RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_GBL_CTRL_TSPRSC_LEN                                  RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CHNL_EN_EN_CHN (RW) */
#define RBA_REG_SRX_0_CHNL_EN_EN_CHN_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CHNL_EN_EN_CHN_LEN                                   RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_0_GBL_STATUS_SMDU (W1C) */
#define RBA_REG_SRX_0_GBL_STATUS_SMDU_POS                                  RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_GBL_STATUS_SMDU_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_GBL_STATUS_FDMU (W1C) */
#define RBA_REG_SRX_0_GBL_STATUS_FDMU_POS                                  RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_GBL_STATUS_FDMU_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_FMSG_RDY_F_RDYN (RW) */
#define RBA_REG_SRX_0_FMSG_RDY_F_RDYN_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_FMSG_RDY_F_RDYN_LEN                                  RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_0_SMSG_RDY_S_RDYN (RW) */
#define RBA_REG_SRX_0_SMSG_RDY_S_RDYN_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_SMSG_RDY_S_RDYN_LEN                                  RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_0_DATA_CTRL1_NIBBCH7 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH7_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH7_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL1_NIBBCH6 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH6_POS                               RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH6_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL1_NIBBCH5 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH5_POS                               RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH5_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL1_NICCH4 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL1_NICCH4_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_DATA_CTRL1_NICCH4_LEN                                RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL1_NIBBCH3 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH3_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH3_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL1_NIBBCH2 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH2_POS                               RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH2_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL1_NIBBCH1 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH1_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH1_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL1_NIBBCH0 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH0_POS                               RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_DATA_CTRL1_NIBBCH0_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL2_NIBBCH15 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH15_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH15_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL2_NIBBCH14 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH14_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH14_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL2_NIBBCH13 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH13_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH13_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL2_NIBBCH12 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH12_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH12_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL2_NIBBCH11 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH11_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH11_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL2_NIBBCH10 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH10_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH10_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL2_NIBBCH9 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH9_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH9_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_DATA_CTRL2_NIBBCH8 (RW) */
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH8_POS                               RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_DATA_CTRL2_NIBBCH8_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_0_FDMA_CTRL_FDMA_ENN (RW) */
#define RBA_REG_SRX_0_FDMA_CTRL_FDMA_ENN_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_FDMA_CTRL_FDMA_ENN_LEN                               RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_0_SDMA_CTRL_SDMA_ENN (RW) */
#define RBA_REG_SRX_0_SDMA_CTRL_SDMA_ENN_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_SDMA_CTRL_SDMA_ENN_LEN                               RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_0_FRDY_IE_FRDY_IEN (RW) */
#define RBA_REG_SRX_0_FRDY_IE_FRDY_IEN_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_FRDY_IE_FRDY_IEN_LEN                                 RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_0_SRDY_IE_SRDY_IEN (RW) */
#define RBA_REG_SRX_0_SRDY_IE_SRDY_IEN_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_SRDY_IE_SRDY_IEN_LEN                                 RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB6 (RO) */
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB5 (RO) */
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB4 (RO) */
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB3 (RO) */
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB2 (RO) */
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB1 (RO) */
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_DMA_FMSG_DATA_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_FMSG_DATA_SCNIB (RO) */
#define RBA_REG_SRX_0_DMA_FMSG_DATA_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_DMA_FMSG_DATA_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_FMSG_DATA_CHNUM (RO) */
#define RBA_REG_SRX_0_DMA_FMSG_DATA_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_DMA_FMSG_DATA_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_FMSG_CRC_CRC4B (RO) */
#define RBA_REG_SRX_0_DMA_FMSG_CRC_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_DMA_FMSG_CRC_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_FMSG_TS_TS (RO) */
#define RBA_REG_SRX_0_DMA_FMSG_TS_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_DMA_FMSG_TS_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_DMA_SMSG3_IDORDATA (RO) */
#define RBA_REG_SRX_0_DMA_SMSG3_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_DMA_SMSG3_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_SMSG3_ID (RO) */
#define RBA_REG_SRX_0_DMA_SMSG3_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_DMA_SMSG3_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_SMSG3_CFG (RO) */
#define RBA_REG_SRX_0_DMA_SMSG3_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_DMA_SMSG3_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_DMA_SMSG3_TYPE (RO) */
#define RBA_REG_SRX_0_DMA_SMSG3_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_DMA_SMSG3_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_DMA_SMSG3_CHNUM (RO) */
#define RBA_REG_SRX_0_DMA_SMSG3_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_DMA_SMSG3_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_DMA_SMSG2_DATA (RO) */
#define RBA_REG_SRX_0_DMA_SMSG2_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_DMA_SMSG2_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_DMA_SMSG2_SMCRC (RO) */
#define RBA_REG_SRX_0_DMA_SMSG2_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_DMA_SMSG2_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_DMA_SMSG_TS_TS (RO) */
#define RBA_REG_SRX_0_DMA_SMSG_TS_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_DMA_SMSG_TS_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_CLK_CTRL0_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL0_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL0_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL0_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL0_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL0_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL0_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL0_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL0_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS0_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS0_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS0_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS0_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS0_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS0_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS0_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS0_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS0_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS0_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS0_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS0_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS0_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS0_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS0_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG0_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG0_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG0_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG0_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG0_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG0_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG0_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG0_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG0_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG0_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG0_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG0_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG0_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG0_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG0_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG0_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG0_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL1_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL1_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL1_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL1_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL1_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL1_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL1_CM_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL1_CM_PRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL1_CM_PRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS1_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS1_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS1_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS1_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS1_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS1_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS1_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS1_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS1_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS1_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS1_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS1_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS1_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS1_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS1_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG1_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG1_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG1_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG1_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG1_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG1_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG1_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG1_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG1_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG1_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG1_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG1_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG1_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG1_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG1_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG1_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG1_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL2_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL2_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL2_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL2_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL2_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL2_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL2_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL2_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL2_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS2_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS2_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS2_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS2_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS2_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS2_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS2_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS2_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS2_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS2_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS2_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS2_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS2_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS2_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS2_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG2_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG2_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG2_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG2_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG2_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG2_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG2_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG2_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG2_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG2_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG2_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG2_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG2_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG2_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG2_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG2_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG2_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL3_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL3_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL3_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL3_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL3_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL3_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL3_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL3_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL3_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS3_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS3_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS3_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS3_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS3_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS3_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS3_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS3_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS3_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS3_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS3_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS3_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS3_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS3_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS3_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG3_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG3_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG3_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG3_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG3_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG3_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG3_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG3_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG3_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG3_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG3_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG3_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG3_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG3_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG3_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG3_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG3_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL4_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL4_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL4_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL4_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL4_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL4_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL4_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL4_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL4_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS4_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS4_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS4_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS4_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS4_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS4_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS4_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS4_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS4_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS4_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS4_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS4_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS4_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS4_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS4_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG4_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG4_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG4_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG4_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG4_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG4_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG4_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG4_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG4_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG4_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG4_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG4_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG4_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG4_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG4_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG4_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG4_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL5_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL5_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL5_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL5_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL5_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL5_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL5_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL5_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL5_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS5_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS5_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS5_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS5_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS5_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS5_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS5_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS5_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS5_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS5_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS5_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS5_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS5_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS5_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS5_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG5_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG5_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG5_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG5_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG5_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG5_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG5_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG5_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG5_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG5_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG5_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG5_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG5_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG5_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG5_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG5_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG5_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL6_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL6_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL6_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL6_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL6_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL6_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL6_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL6_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL6_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS6_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS6_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS6_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS6_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS6_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS6_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS6_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS6_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS6_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS6_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS6_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS6_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS6_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS6_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS6_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG6_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG6_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG6_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG6_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG6_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG6_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG6_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG6_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG6_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG6_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG6_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG6_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG6_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG6_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG6_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG6_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG6_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL7_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL7_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL7_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL7_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL7_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL7_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL7_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL7_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL7_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS7_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS7_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS7_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS7_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS7_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS7_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS7_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS7_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS7_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS7_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS7_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS7_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS7_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS7_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS7_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG7_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG7_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG7_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG7_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG7_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG7_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG7_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG7_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG7_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG7_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG7_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG7_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG7_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG7_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG7_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG7_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG7_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL8_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL8_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL8_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL8_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL8_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL8_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL8_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL8_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL8_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS8_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS8_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS8_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS8_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS8_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS8_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS8_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS8_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS8_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS8_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS8_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS8_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS8_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS8_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS8_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG8_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG8_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG8_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG8_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG8_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG8_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG8_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG8_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG8_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG8_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG8_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG8_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG8_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG8_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG8_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG8_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG8_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL9_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL9_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL9_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL9_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL9_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL9_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL9_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL9_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL9_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS9_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS9_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS9_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS9_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS9_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS9_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS9_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS9_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS9_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS9_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS9_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS9_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS9_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS9_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS9_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG9_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG9_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG9_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG9_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG9_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG9_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG9_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG9_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG9_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG9_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG9_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG9_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG9_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG9_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG9_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG9_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG9_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL10_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL10_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL10_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL10_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL10_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL10_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL10_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL10_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL10_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS10_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS10_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS10_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS10_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS10_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS10_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS10_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS10_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS10_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS10_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS10_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS10_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS10_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS10_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS10_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG10_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG10_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG10_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG10_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG10_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG10_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG10_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG10_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG10_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG10_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG10_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG10_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG10_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG10_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG10_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG10_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG10_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL11_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL11_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL11_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL11_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL11_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL11_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL11_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL11_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL11_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS11_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS11_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS11_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS11_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS11_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS11_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS11_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS11_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS11_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS11_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS11_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS11_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS11_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS11_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS11_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG11_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG11_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG11_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG11_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG11_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG11_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG11_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG11_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG11_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG11_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG11_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG11_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG11_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG11_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG11_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG11_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG11_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL12_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL12_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL12_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL12_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL12_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL12_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL12_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL12_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL12_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS12_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS12_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS12_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS12_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS12_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS12_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS12_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS12_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS12_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS12_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS12_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS12_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS12_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS12_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS12_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG12_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG12_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG12_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG12_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG12_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG12_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG12_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG12_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG12_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG12_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG12_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG12_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG12_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG12_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG12_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG12_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG12_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL13_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL13_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL13_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL13_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL13_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL13_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL13_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL13_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL13_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS13_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS13_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS13_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS13_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS13_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS13_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS13_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS13_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS13_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS13_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS13_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS13_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS13_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS13_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS13_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG13_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG13_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG13_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG13_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG13_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG13_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG13_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG13_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG13_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG13_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG13_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG13_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG13_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG13_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG13_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG13_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG13_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL14_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL14_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL14_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL14_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL14_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL14_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL14_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL14_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL14_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS14_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS14_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS14_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS14_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS14_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS14_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS14_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS14_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS14_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS14_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS14_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS14_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS14_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS14_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS14_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG14_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG14_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG14_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG14_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG14_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG14_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG14_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG14_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG14_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG14_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG14_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG14_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG14_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG14_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG14_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG14_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG14_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_CLK_CTRL15_PRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL15_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CLK_CTRL15_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_0_CH_CLK_CTRL15_COMP_EN (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL15_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CLK_CTRL15_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CLK_CTRL15_CMPRSC (RW) */
#define RBA_REG_SRX_0_CH_CLK_CTRL15_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CLK_CTRL15_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_0_CH_STATUS15_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_STATUS15_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_STATUS15_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_STATUS15_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_STATUS15_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_STATUS15_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_STATUS15_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_STATUS15_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_STATUS15_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_STATUS15_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_CAL_20_25 (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_STATUS15_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_STATUS15_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_STATUS15_BUS_IDLE (W1C) */
#define RBA_REG_SRX_0_CH_STATUS15_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_0_CH_STATUS15_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG15_FIL_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_CONFIG15_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_0_CH_CONFIG15_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_CONFIG15_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_PAUSE_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_0_CH_CONFIG15_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_SCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_CONFIG15_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_0_CH_CONFIG15_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_FCRC_TYPE (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_CONFIG15_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_PP_CHKSEL (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_0_CH_CONFIG15_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_CAL_RNG (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_0_CH_CONFIG15_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_DCHNG_INT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_0_CH_CONFIG15_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_0_CH_CONFIG15_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_0_CH_CONFIG15_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_CONFIG15_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_CONFIG15_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_0_CH_CONFIG15_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_CONFIG15_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA0_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA0_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA0_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA0_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA0_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA0_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA0_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC0_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC0_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC0_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS0_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS0_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS0_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG30_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG30_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG30_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG30_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG30_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG30_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG30_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG30_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG30_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG30_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG30_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG30_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG30_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG30_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG30_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG20_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG20_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG20_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG20_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG20_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG20_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS0_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS0_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS0_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA1_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA1_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA1_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA1_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA1_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA1_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA1_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC1_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC1_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC1_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS1_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS1_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS1_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG31_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG31_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG31_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG31_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG31_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG31_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG31_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG31_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG31_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG31_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG31_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG31_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG31_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG31_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG31_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG21_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG21_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG21_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG21_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG21_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG21_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS1_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS1_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS1_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA2_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA2_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA2_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA2_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA2_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA2_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA2_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC2_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC2_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC2_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS2_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS2_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS2_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG32_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG32_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG32_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG32_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG32_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG32_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG32_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG32_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG32_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG32_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG32_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG32_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG32_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG32_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG32_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG22_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG22_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG22_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG22_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG22_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG22_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS2_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS2_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS2_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA3_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA3_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA3_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA3_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA3_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA3_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA3_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC3_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC3_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC3_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS3_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS3_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS3_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG33_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG33_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG33_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG33_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG33_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG33_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG33_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG33_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG33_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG33_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG33_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG33_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG33_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG33_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG33_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG23_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG23_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG23_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG23_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG23_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG23_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS3_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS3_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS3_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA4_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA4_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA4_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA4_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA4_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA4_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA4_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC4_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC4_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC4_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS4_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS4_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS4_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG34_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG34_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG34_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG34_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG34_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG34_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG34_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG34_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG34_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG34_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG34_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG34_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG34_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG34_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG34_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG24_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG24_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG24_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG24_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG24_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG24_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS4_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS4_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS4_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA5_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA5_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA5_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA5_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA5_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA5_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA5_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC5_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC5_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC5_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS5_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS5_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS5_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG35_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG35_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG35_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG35_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG35_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG35_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG35_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG35_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG35_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG35_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG35_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG35_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG35_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG35_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG35_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG25_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG25_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG25_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG25_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG25_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG25_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS5_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS5_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS5_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA6_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA6_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA6_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA6_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA6_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA6_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA6_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC6_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC6_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC6_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS6_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS6_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS6_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG36_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG36_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG36_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG36_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG36_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG36_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG36_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG36_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG36_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG36_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG36_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG36_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG36_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG36_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG36_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG26_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG26_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG26_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG26_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG26_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG26_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS6_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS6_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS6_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA7_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA7_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA7_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA7_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA7_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA7_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA7_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC7_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC7_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC7_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS7_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS7_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS7_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG37_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG37_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG37_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG37_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG37_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG37_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG37_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG37_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG37_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG37_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG37_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG37_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG37_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG37_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG37_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG27_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG27_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG27_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG27_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG27_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG27_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS7_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS7_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS7_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA8_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA8_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA8_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA8_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA8_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA8_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA8_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC8_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC8_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC8_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS8_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS8_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS8_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG38_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG38_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG38_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG38_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG38_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG38_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG38_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG38_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG38_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG38_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG38_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG38_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG38_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG38_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG38_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG28_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG28_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG28_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG28_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG28_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG28_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS8_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS8_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS8_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA9_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA9_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA9_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA9_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA9_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA9_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA9_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC9_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC9_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC9_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS9_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS9_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS9_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG39_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG39_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG39_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG39_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG39_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG39_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG39_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG39_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG39_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG39_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG39_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG39_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG39_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG39_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG39_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG29_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG29_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG29_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG29_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG29_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG29_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS9_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS9_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS9_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA10_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA10_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA10_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA10_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA10_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA10_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA10_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC10_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC10_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC10_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS10_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS10_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS10_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG310_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG310_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG310_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG310_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG310_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG310_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG310_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG310_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG310_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG310_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG310_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG310_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG310_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG310_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG310_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG210_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG210_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG210_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG210_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG210_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG210_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS10_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS10_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS10_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA11_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA11_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA11_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA11_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA11_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA11_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA11_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC11_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC11_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC11_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS11_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS11_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS11_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG311_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG311_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG311_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG311_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG311_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG311_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG311_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG311_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG311_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG311_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG311_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG311_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG311_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG311_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG311_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG211_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG211_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG211_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG211_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG211_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG211_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS11_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS11_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS11_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA12_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA12_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA12_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA12_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA12_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA12_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA12_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC12_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC12_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC12_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS12_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS12_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS12_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG312_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG312_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG312_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG312_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG312_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG312_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG312_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG312_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG312_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG312_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG312_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG312_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG312_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG312_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG312_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG212_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG212_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG212_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG212_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG212_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG212_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS12_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS12_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS12_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA13_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA13_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA13_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA13_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA13_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA13_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA13_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC13_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC13_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC13_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS13_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS13_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS13_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG313_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG313_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG313_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG313_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG313_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG313_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG313_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG313_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG313_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG313_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG313_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG313_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG313_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG313_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG313_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG213_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG213_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG213_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG213_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG213_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG213_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS13_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS13_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS13_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA14_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA14_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA14_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA14_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA14_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA14_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA14_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC14_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC14_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC14_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS14_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS14_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS14_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG314_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG314_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG314_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG314_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG314_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG314_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG314_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG314_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG314_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG314_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG314_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG314_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG314_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG314_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG314_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG214_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG214_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG214_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG214_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG214_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG214_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS14_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS14_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS14_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB6 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB5 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB4 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB3 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB2 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB1 (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_0_CH_FMSG_DATA15_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA15_SCNIB (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA15_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_0_CH_FMSG_DATA15_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_DATA15_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_FMSG_DATA15_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_FMSG_DATA15_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_CRC15_CRC4B (RO) */
#define RBA_REG_SRX_0_CH_FMSG_CRC15_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_FMSG_CRC15_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_FMSG_TS15_TS (RO) */
#define RBA_REG_SRX_0_CH_FMSG_TS15_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_FMSG_TS15_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_0_CH_SMSG315_IDORDATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG315_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_0_CH_SMSG315_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG315_ID (RO) */
#define RBA_REG_SRX_0_CH_SMSG315_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_0_CH_SMSG315_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG315_CFG (RO) */
#define RBA_REG_SRX_0_CH_SMSG315_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_0_CH_SMSG315_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG315_TYPE (RO) */
#define RBA_REG_SRX_0_CH_SMSG315_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_0_CH_SMSG315_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_0_CH_SMSG315_CHNUM (RO) */
#define RBA_REG_SRX_0_CH_SMSG315_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_0_CH_SMSG315_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_0_CH_SMSG215_DATA (RO) */
#define RBA_REG_SRX_0_CH_SMSG215_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG215_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_0_CH_SMSG215_SMCRC (RO) */
#define RBA_REG_SRX_0_CH_SMSG215_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_0_CH_SMSG215_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_0_CH_SMSG_TS15_TS (RO) */
#define RBA_REG_SRX_0_CH_SMSG_TS15_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_0_CH_SMSG_TS15_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_GBL_CTRL_SENT_EN (RW) */
#define RBA_REG_SRX_1_GBL_CTRL_SENT_EN_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_GBL_CTRL_SENT_EN_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_GBL_CTRL_DBG_FRZ (RW) */
#define RBA_REG_SRX_1_GBL_CTRL_DBG_FRZ_POS                                 RBA_REG_SRX_UL(2)
#define RBA_REG_SRX_1_GBL_CTRL_DBG_FRZ_LEN                                 RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_GBL_CTRL_FAST_CLR (RW) */
#define RBA_REG_SRX_1_GBL_CTRL_FAST_CLR_POS                                RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_GBL_CTRL_FAST_CLR_LEN                                RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_GBL_CTRL_SMDUIE (RW) */
#define RBA_REG_SRX_1_GBL_CTRL_SMDUIE_POS                                  RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_GBL_CTRL_SMDUIE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_GBL_CTRL_FMDUIE (RW) */
#define RBA_REG_SRX_1_GBL_CTRL_FMDUIE_POS                                  RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_GBL_CTRL_FMDUIE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_GBL_CTRL_TSPRSC (RW) */
#define RBA_REG_SRX_1_GBL_CTRL_TSPRSC_POS                                  RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_GBL_CTRL_TSPRSC_LEN                                  RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CHNL_EN_EN_CHN (RW) */
#define RBA_REG_SRX_1_CHNL_EN_EN_CHN_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CHNL_EN_EN_CHN_LEN                                   RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_1_GBL_STATUS_SMDU (W1C) */
#define RBA_REG_SRX_1_GBL_STATUS_SMDU_POS                                  RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_GBL_STATUS_SMDU_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_GBL_STATUS_FDMU (W1C) */
#define RBA_REG_SRX_1_GBL_STATUS_FDMU_POS                                  RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_GBL_STATUS_FDMU_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_FMSG_RDY_F_RDYN (RW) */
#define RBA_REG_SRX_1_FMSG_RDY_F_RDYN_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_FMSG_RDY_F_RDYN_LEN                                  RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_1_SMSG_RDY_S_RDYN (RW) */
#define RBA_REG_SRX_1_SMSG_RDY_S_RDYN_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_SMSG_RDY_S_RDYN_LEN                                  RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_1_DATA_CTRL1_NIBBCH7 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH7_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH7_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL1_NIBBCH6 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH6_POS                               RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH6_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL1_NIBBCH5 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH5_POS                               RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH5_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL1_NICCH4 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL1_NICCH4_POS                                RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_DATA_CTRL1_NICCH4_LEN                                RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL1_NIBBCH3 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH3_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH3_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL1_NIBBCH2 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH2_POS                               RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH2_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL1_NIBBCH1 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH1_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH1_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL1_NIBBCH0 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH0_POS                               RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_DATA_CTRL1_NIBBCH0_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL2_NIBBCH15 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH15_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH15_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL2_NIBBCH14 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH14_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH14_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL2_NIBBCH13 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH13_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH13_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL2_NIBBCH12 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH12_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH12_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL2_NIBBCH11 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH11_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH11_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL2_NIBBCH10 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH10_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH10_LEN                              RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL2_NIBBCH9 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH9_POS                               RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH9_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_DATA_CTRL2_NIBBCH8 (RW) */
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH8_POS                               RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_DATA_CTRL2_NIBBCH8_LEN                               RBA_REG_SRX_UL(3)

/* RBA_REG_SRX_1_FDMA_CTRL_FDMA_ENN (RW) */
#define RBA_REG_SRX_1_FDMA_CTRL_FDMA_ENN_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_FDMA_CTRL_FDMA_ENN_LEN                               RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_1_SDMA_CTRL_SDMA_ENN (RW) */
#define RBA_REG_SRX_1_SDMA_CTRL_SDMA_ENN_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_SDMA_CTRL_SDMA_ENN_LEN                               RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_1_FRDY_IE_FRDY_IEN (RW) */
#define RBA_REG_SRX_1_FRDY_IE_FRDY_IEN_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_FRDY_IE_FRDY_IEN_LEN                                 RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_1_SRDY_IE_SRDY_IEN (RW) */
#define RBA_REG_SRX_1_SRDY_IE_SRDY_IEN_POS                                 RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_SRDY_IE_SRDY_IEN_LEN                                 RBA_REG_SRX_UL(16)

/* RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB6 (RO) */
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB5 (RO) */
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB4 (RO) */
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB3 (RO) */
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB2 (RO) */
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB1 (RO) */
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_DMA_FMSG_DATA_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_FMSG_DATA_SCNIB (RO) */
#define RBA_REG_SRX_1_DMA_FMSG_DATA_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_DMA_FMSG_DATA_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_FMSG_DATA_CHNUM (RO) */
#define RBA_REG_SRX_1_DMA_FMSG_DATA_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_DMA_FMSG_DATA_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_FMSG_CRC_CRC4B (RO) */
#define RBA_REG_SRX_1_DMA_FMSG_CRC_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_DMA_FMSG_CRC_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_FMSG_TS_TS (RO) */
#define RBA_REG_SRX_1_DMA_FMSG_TS_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_DMA_FMSG_TS_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_DMA_SMSG3_IDORDATA (RO) */
#define RBA_REG_SRX_1_DMA_SMSG3_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_DMA_SMSG3_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_SMSG3_ID (RO) */
#define RBA_REG_SRX_1_DMA_SMSG3_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_DMA_SMSG3_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_SMSG3_CFG (RO) */
#define RBA_REG_SRX_1_DMA_SMSG3_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_DMA_SMSG3_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_DMA_SMSG3_TYPE (RO) */
#define RBA_REG_SRX_1_DMA_SMSG3_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_DMA_SMSG3_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_DMA_SMSG3_CHNUM (RO) */
#define RBA_REG_SRX_1_DMA_SMSG3_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_DMA_SMSG3_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_DMA_SMSG2_DATA (RO) */
#define RBA_REG_SRX_1_DMA_SMSG2_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_DMA_SMSG2_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_DMA_SMSG2_SMCRC (RO) */
#define RBA_REG_SRX_1_DMA_SMSG2_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_DMA_SMSG2_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_DMA_SMSG_TS_TS (RO) */
#define RBA_REG_SRX_1_DMA_SMSG_TS_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_DMA_SMSG_TS_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_CLK_CTRL0_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL0_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL0_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL0_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL0_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL0_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL0_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL0_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL0_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS0_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS0_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS0_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS0_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS0_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS0_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS0_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS0_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS0_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS0_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS0_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS0_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS0_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS0_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS0_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG0_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG0_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG0_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG0_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG0_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG0_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG0_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG0_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG0_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG0_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG0_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG0_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG0_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG0_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG0_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG0_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG0_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL1_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL1_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL1_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL1_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL1_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL1_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL1_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL1_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL1_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS1_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS1_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS1_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS1_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS1_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS1_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS1_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS1_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS1_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS1_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS1_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS1_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS1_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS1_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS1_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG1_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG1_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG1_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG1_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG1_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG1_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG1_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG1_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG1_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG1_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG1_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG1_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG1_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG1_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG1_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG1_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG1_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL2_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL2_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL2_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL2_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL2_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL2_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL2_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL2_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL2_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS2_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS2_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS2_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS2_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS2_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS2_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS2_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS2_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS2_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS2_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS2_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS2_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS2_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS2_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS2_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG2_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG2_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG2_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG2_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG2_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG2_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG2_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG2_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG2_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG2_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG2_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG2_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG2_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG2_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG2_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG2_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG2_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL3_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL3_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL3_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL3_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL3_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL3_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL3_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL3_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL3_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS3_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS3_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS3_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS3_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS3_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS3_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS3_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS3_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS3_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS3_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS3_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS3_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS3_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS3_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS3_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG3_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG3_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG3_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG3_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG3_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG3_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG3_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG3_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG3_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG3_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG3_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG3_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG3_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG3_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG3_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG3_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG3_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL4_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL4_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL4_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL4_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL4_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL4_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL4_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL4_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL4_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS4_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS4_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS4_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS4_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS4_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS4_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS4_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS4_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS4_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS4_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS4_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS4_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS4_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS4_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS4_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG4_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG4_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG4_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG4_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG4_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG4_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG4_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG4_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG4_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG4_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG4_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG4_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG4_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG4_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG4_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG4_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG4_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL5_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL5_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL5_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL5_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL5_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL5_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL5_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL5_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL5_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS5_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS5_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS5_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS5_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS5_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS5_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS5_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS5_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS5_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS5_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS5_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS5_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS5_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS5_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS5_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG5_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG5_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG5_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG5_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG5_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG5_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG5_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG5_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG5_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG5_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG5_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG5_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG5_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG5_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG5_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG5_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG5_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL6_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL6_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL6_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL6_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL6_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL6_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL6_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL6_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL6_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS6_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS6_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS6_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS6_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS6_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS6_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS6_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS6_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS6_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS6_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS6_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS6_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS6_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS6_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS6_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG6_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG6_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG6_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG6_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG6_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG6_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG6_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG6_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG6_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG6_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG6_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG6_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG6_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG6_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG6_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG6_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG6_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL7_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL7_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL7_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL7_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL7_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL7_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL7_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL7_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL7_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS7_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS7_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS7_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS7_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS7_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS7_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS7_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS7_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS7_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS7_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS7_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS7_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS7_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS7_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS7_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG7_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG7_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG7_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG7_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG7_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG7_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG7_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG7_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG7_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG7_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG7_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG7_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG7_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG7_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG7_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG7_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG7_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL8_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL8_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL8_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL8_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL8_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL8_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL8_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL8_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL8_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS8_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS8_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS8_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS8_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS8_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS8_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS8_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS8_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS8_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS8_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS8_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS8_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS8_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS8_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS8_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG8_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG8_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG8_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG8_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG8_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG8_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG8_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG8_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG8_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG8_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG8_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG8_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG8_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG8_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG8_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG8_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG8_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL9_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL9_PRSC_POS                                RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL9_PRSC_LEN                                RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL9_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL9_COMP_EN_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL9_COMP_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL9_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL9_CMPRSC_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL9_CMPRSC_LEN                              RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS9_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_NUM_EDGES_ERR_POS                         RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS9_NUM_EDGES_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_FMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS9_FMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_SMSG_CRC_ERR_POS                          RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS9_SMSG_CRC_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_NIB_VAL_ERR_POS                           RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS9_NIB_VAL_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_CAL_DIAG_ERR_POS                          RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS9_CAL_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_CAL_LEN_ERR_POS                           RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS9_CAL_LEN_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_PP_DIAG_ERR_POS                           RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS9_PP_DIAG_ERR_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_FMSG_OFLW_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS9_FMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_SMSG_OFLW_POS                             RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS9_SMSG_OFLW_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_CAL_20_25_POS                             RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS9_CAL_20_25_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_CAL_RESYNC_POS                            RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS9_CAL_RESYNC_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS9_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS9_BUS_IDLE_POS                              RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS9_BUS_IDLE_LEN                              RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG9_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_FIL_CNT_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG9_FIL_CNT_LEN                               RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG9_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_SUCC_CAL_CHK_POS                          RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG9_SUCC_CAL_CHK_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_PAUSE_EN_POS                              RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG9_PAUSE_EN_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_SCRC_TYPE_POS                             RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG9_SCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_FCRC_SC_EN_POS                            RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG9_FCRC_SC_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_FCRC_TYPE_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG9_FCRC_TYPE_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_PP_CHKSEL_POS                             RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG9_PP_CHKSEL_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_CAL_RNG_POS                               RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG9_CAL_RNG_LEN                               RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_DCHNG_INT_POS                             RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG9_DCHNG_INT_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_NUM_EDGES_ERR_POS                      RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_NUM_EDGES_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_FMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_FMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_SMSG_CRC_ERR_POS                       RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_SMSG_CRC_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_NIB_VAL_ERR_POS                        RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_NIB_VAL_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_DIAG_ERR_POS                       RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_LEN_ERR_POS                        RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_LEN_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_PP_DIAG_ERR_POS                        RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_PP_DIAG_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_FCRC_CHK_OFF_POS                          RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG9_FCRC_CHK_OFF_LEN                          RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG9_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_FMSG_OFLW_POS                          RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_FMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_SMSG_OFLW_POS                          RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_SMSG_OFLW_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_20_25_POS                          RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_20_25_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_RESYNC_POS                         RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG9_IE_CAL_RESYNC_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG9_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG9_BUS_IDLE_CNT_POS                          RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG9_BUS_IDLE_CNT_LEN                          RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL10_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL10_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL10_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL10_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL10_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL10_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL10_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL10_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL10_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS10_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS10_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS10_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS10_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS10_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS10_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS10_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS10_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS10_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS10_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS10_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS10_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS10_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS10_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS10_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG10_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG10_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG10_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG10_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG10_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG10_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG10_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG10_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG10_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG10_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG10_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG10_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG10_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG10_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG10_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG10_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG10_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL11_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL11_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL11_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL11_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL11_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL11_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL11_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL11_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL11_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS11_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS11_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS11_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS11_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS11_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS11_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS11_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS11_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS11_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS11_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS11_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS11_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS11_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS11_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS11_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG11_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG11_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG11_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG11_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG11_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG11_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG11_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG11_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG11_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG11_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG11_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG11_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG11_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG11_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG11_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG11_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG11_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL12_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL12_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL12_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL12_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL12_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL12_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL12_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL12_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL12_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS12_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS12_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS12_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS12_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS12_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS12_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS12_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS12_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS12_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS12_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS12_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS12_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS12_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS12_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS12_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG12_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG12_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG12_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG12_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG12_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG12_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG12_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG12_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG12_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG12_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG12_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG12_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG12_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG12_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG12_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG12_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG12_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL13_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL13_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL13_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL13_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL13_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL13_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL13_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL13_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL13_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS13_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS13_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS13_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS13_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS13_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS13_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS13_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS13_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS13_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS13_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS13_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS13_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS13_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS13_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS13_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG13_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG13_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG13_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG13_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG13_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG13_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG13_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG13_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG13_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG13_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG13_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG13_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG13_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG13_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG13_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG13_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG13_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL14_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL14_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL14_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL14_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL14_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL14_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL14_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL14_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL14_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS14_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS14_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS14_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS14_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS14_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS14_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS14_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS14_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS14_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS14_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS14_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS14_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS14_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS14_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS14_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG14_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG14_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG14_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG14_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG14_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG14_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG14_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG14_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG14_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG14_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG14_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG14_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG14_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG14_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG14_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG14_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG14_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_CLK_CTRL15_PRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL15_PRSC_POS                               RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CLK_CTRL15_PRSC_LEN                               RBA_REG_SRX_UL(14)

/* RBA_REG_SRX_1_CH_CLK_CTRL15_COMP_EN (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL15_COMP_EN_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CLK_CTRL15_COMP_EN_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CLK_CTRL15_CMPRSC (RW) */
#define RBA_REG_SRX_1_CH_CLK_CTRL15_CMPRSC_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CLK_CTRL15_CMPRSC_LEN                             RBA_REG_SRX_UL(15)

/* RBA_REG_SRX_1_CH_STATUS15_NUM_EDGES_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_NUM_EDGES_ERR_POS                        RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_STATUS15_NUM_EDGES_ERR_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_FMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_FMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_STATUS15_FMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_SMSG_CRC_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_SMSG_CRC_ERR_POS                         RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_STATUS15_SMSG_CRC_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_NIB_VAL_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_NIB_VAL_ERR_POS                          RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_STATUS15_NIB_VAL_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_CAL_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_CAL_DIAG_ERR_POS                         RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_STATUS15_CAL_DIAG_ERR_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_CAL_LEN_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_CAL_LEN_ERR_POS                          RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_STATUS15_CAL_LEN_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_PP_DIAG_ERR (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_PP_DIAG_ERR_POS                          RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_STATUS15_PP_DIAG_ERR_LEN                          RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_FMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_FMSG_OFLW_POS                            RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_STATUS15_FMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_SMSG_OFLW (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_SMSG_OFLW_POS                            RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_STATUS15_SMSG_OFLW_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_CAL_20_25 (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_CAL_20_25_POS                            RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_STATUS15_CAL_20_25_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_CAL_RESYNC (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_CAL_RESYNC_POS                           RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_STATUS15_CAL_RESYNC_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_STATUS15_BUS_IDLE (W1C) */
#define RBA_REG_SRX_1_CH_STATUS15_BUS_IDLE_POS                             RBA_REG_SRX_UL(31)
#define RBA_REG_SRX_1_CH_STATUS15_BUS_IDLE_LEN                             RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG15_FIL_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_FIL_CNT_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_CONFIG15_FIL_CNT_LEN                              RBA_REG_SRX_UL(8)

/* RBA_REG_SRX_1_CH_CONFIG15_SUCC_CAL_CHK (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_SUCC_CAL_CHK_POS                         RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_CONFIG15_SUCC_CAL_CHK_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_PAUSE_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_PAUSE_EN_POS                             RBA_REG_SRX_UL(9)
#define RBA_REG_SRX_1_CH_CONFIG15_PAUSE_EN_LEN                             RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_SCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_SCRC_TYPE_POS                            RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_CONFIG15_SCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_FCRC_SC_EN (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_FCRC_SC_EN_POS                           RBA_REG_SRX_UL(11)
#define RBA_REG_SRX_1_CH_CONFIG15_FCRC_SC_EN_LEN                           RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_FCRC_TYPE (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_FCRC_TYPE_POS                            RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_CONFIG15_FCRC_TYPE_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_PP_CHKSEL (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_PP_CHKSEL_POS                            RBA_REG_SRX_UL(13)
#define RBA_REG_SRX_1_CH_CONFIG15_PP_CHKSEL_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_CAL_RNG (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_CAL_RNG_POS                              RBA_REG_SRX_UL(14)
#define RBA_REG_SRX_1_CH_CONFIG15_CAL_RNG_LEN                              RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_DCHNG_INT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_DCHNG_INT_POS                            RBA_REG_SRX_UL(15)
#define RBA_REG_SRX_1_CH_CONFIG15_DCHNG_INT_LEN                            RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_IE_NUM_EDGES_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_NUM_EDGES_ERR_POS                     RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_NUM_EDGES_ERR_LEN                     RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_IE_FMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_FMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(17)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_FMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_IE_SMSG_CRC_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_SMSG_CRC_ERR_POS                      RBA_REG_SRX_UL(18)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_SMSG_CRC_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_IE_NIB_VAL_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_NIB_VAL_ERR_POS                       RBA_REG_SRX_UL(19)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_NIB_VAL_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_DIAG_ERR_POS                      RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_DIAG_ERR_LEN                      RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_LEN_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_LEN_ERR_POS                       RBA_REG_SRX_UL(21)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_LEN_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_IE_PP_DIAG_ERR (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_PP_DIAG_ERR_POS                       RBA_REG_SRX_UL(22)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_PP_DIAG_ERR_LEN                       RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_FCRC_CHK_OFF (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_FCRC_CHK_OFF_POS                         RBA_REG_SRX_UL(23)
#define RBA_REG_SRX_1_CH_CONFIG15_FCRC_CHK_OFF_LEN                         RBA_REG_SRX_UL(1)
/* RBA_REG_SRX_1_CH_CONFIG15_IE_FMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_FMSG_OFLW_POS                         RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_FMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_IE_SMSG_OFLW (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_SMSG_OFLW_POS                         RBA_REG_SRX_UL(25)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_SMSG_OFLW_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_20_25 (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_20_25_POS                         RBA_REG_SRX_UL(26)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_20_25_LEN                         RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_RESYNC (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_RESYNC_POS                        RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_CONFIG15_IE_CAL_RESYNC_LEN                        RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_CONFIG15_BUS_IDLE_CNT (RW) */
#define RBA_REG_SRX_1_CH_CONFIG15_BUS_IDLE_CNT_POS                         RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_CONFIG15_BUS_IDLE_CNT_LEN                         RBA_REG_SRX_UL(4)
/* RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA0_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA0_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA0_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA0_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA0_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA0_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA0_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC0_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC0_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC0_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS0_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS0_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS0_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG30_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG30_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG30_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG30_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG30_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG30_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG30_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG30_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG30_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG30_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG30_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG30_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG30_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG30_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG30_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG20_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG20_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG20_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG20_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG20_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG20_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS0_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS0_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS0_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA1_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA1_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA1_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA1_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA1_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA1_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA1_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC1_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC1_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC1_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS1_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS1_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS1_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG31_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG31_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG31_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG31_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG31_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG31_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG31_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG31_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG31_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG31_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG31_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG31_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG31_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG31_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG31_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG21_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG21_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG21_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG21_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG21_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG21_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS1_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS1_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS1_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA2_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA2_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA2_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA2_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA2_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA2_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA2_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC2_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC2_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC2_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS2_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS2_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS2_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG32_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG32_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG32_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG32_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG32_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG32_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG32_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG32_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG32_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG32_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG32_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG32_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG32_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG32_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG32_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG22_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG22_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG22_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG22_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG22_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG22_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS2_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS2_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS2_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA3_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA3_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA3_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA3_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA3_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA3_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA3_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC3_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC3_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC3_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS3_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS3_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS3_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG33_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG33_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG33_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG33_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG33_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG33_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG33_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG33_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG33_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG33_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG33_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG33_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG33_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG33_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG33_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG23_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG23_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG23_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG23_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG23_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG23_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS3_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS3_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS3_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA4_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA4_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA4_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA4_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA4_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA4_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA4_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC4_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC4_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC4_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS4_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS4_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS4_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG34_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG34_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG34_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG34_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG34_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG34_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG34_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG34_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG34_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG34_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG34_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG34_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG34_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG34_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG34_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG24_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG24_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG24_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG24_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG24_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG24_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS4_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS4_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS4_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA5_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA5_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA5_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA5_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA5_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA5_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA5_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC5_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC5_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC5_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS5_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS5_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS5_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG35_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG35_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG35_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG35_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG35_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG35_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG35_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG35_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG35_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG35_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG35_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG35_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG35_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG35_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG35_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG25_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG25_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG25_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG25_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG25_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG25_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS5_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS5_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS5_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA6_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA6_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA6_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA6_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA6_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA6_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA6_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC6_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC6_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC6_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS6_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS6_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS6_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG36_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG36_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG36_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG36_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG36_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG36_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG36_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG36_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG36_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG36_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG36_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG36_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG36_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG36_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG36_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG26_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG26_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG26_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG26_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG26_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG26_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS6_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS6_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS6_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA7_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA7_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA7_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA7_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA7_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA7_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA7_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC7_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC7_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC7_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS7_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS7_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS7_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG37_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG37_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG37_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG37_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG37_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG37_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG37_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG37_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG37_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG37_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG37_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG37_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG37_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG37_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG37_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG27_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG27_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG27_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG27_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG27_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG27_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS7_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS7_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS7_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA8_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA8_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA8_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA8_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA8_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA8_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA8_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC8_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC8_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC8_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS8_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS8_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS8_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG38_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG38_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG38_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG38_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG38_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG38_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG38_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG38_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG38_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG38_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG38_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG38_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG38_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG38_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG38_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG28_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG28_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG28_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG28_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG28_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG28_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS8_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS8_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS8_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB6_POS                              RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB6_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB5_POS                              RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB5_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB4_POS                              RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB4_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB3_POS                              RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB3_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB2_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB2_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB1_POS                              RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA9_DNIB1_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA9_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA9_SCNIB_POS                              RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA9_SCNIB_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA9_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA9_CHNUM_POS                              RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA9_CHNUM_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC9_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC9_CRC4B_POS                               RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC9_CRC4B_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS9_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS9_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS9_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG39_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG39_IDORDATA_POS                               RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG39_IDORDATA_LEN                               RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG39_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG39_ID_POS                                     RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG39_ID_LEN                                     RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG39_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG39_CFG_POS                                    RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG39_CFG_LEN                                    RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG39_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG39_TYPE_POS                                   RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG39_TYPE_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG39_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG39_CHNUM_POS                                  RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG39_CHNUM_LEN                                  RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG29_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG29_DATA_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG29_DATA_LEN                                   RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG29_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG29_SMCRC_POS                                  RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG29_SMCRC_LEN                                  RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS9_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS9_TS_POS                                   RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS9_TS_LEN                                   RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA10_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA10_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA10_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA10_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA10_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA10_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA10_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC10_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC10_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC10_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS10_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS10_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS10_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG310_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG310_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG310_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG310_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG310_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG310_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG310_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG310_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG310_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG310_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG310_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG310_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG310_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG310_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG310_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG210_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG210_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG210_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG210_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG210_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG210_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS10_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS10_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS10_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA11_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA11_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA11_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA11_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA11_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA11_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA11_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC11_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC11_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC11_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS11_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS11_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS11_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG311_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG311_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG311_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG311_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG311_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG311_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG311_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG311_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG311_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG311_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG311_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG311_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG311_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG311_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG311_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG211_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG211_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG211_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG211_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG211_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG211_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS11_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS11_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS11_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA12_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA12_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA12_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA12_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA12_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA12_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA12_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC12_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC12_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC12_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS12_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS12_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS12_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG312_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG312_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG312_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG312_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG312_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG312_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG312_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG312_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG312_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG312_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG312_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG312_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG312_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG312_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG312_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG212_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG212_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG212_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG212_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG212_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG212_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS12_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS12_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS12_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA13_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA13_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA13_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA13_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA13_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA13_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA13_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC13_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC13_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC13_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS13_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS13_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS13_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG313_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG313_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG313_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG313_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG313_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG313_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG313_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG313_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG313_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG313_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG313_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG313_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG313_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG313_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG313_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG213_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG213_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG213_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG213_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG213_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG213_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS13_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS13_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS13_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA14_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA14_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA14_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA14_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA14_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA14_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA14_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC14_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC14_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC14_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS14_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS14_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS14_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG314_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG314_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG314_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG314_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG314_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG314_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG314_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG314_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG314_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG314_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG314_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG314_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG314_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG314_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG314_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG214_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG214_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG214_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG214_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG214_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG214_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS14_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS14_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS14_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB6 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB6_POS                             RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB6_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB5 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB5_POS                             RBA_REG_SRX_UL(4)
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB5_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB4 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB4_POS                             RBA_REG_SRX_UL(8)
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB4_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB3 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB3_POS                             RBA_REG_SRX_UL(12)
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB3_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB2 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB2_POS                             RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB2_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB1 (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB1_POS                             RBA_REG_SRX_UL(20)
#define RBA_REG_SRX_1_CH_FMSG_DATA15_DNIB1_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA15_SCNIB (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA15_SCNIB_POS                             RBA_REG_SRX_UL(24)
#define RBA_REG_SRX_1_CH_FMSG_DATA15_SCNIB_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_DATA15_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_FMSG_DATA15_CHNUM_POS                             RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_FMSG_DATA15_CHNUM_LEN                             RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_CRC15_CRC4B (RO) */
#define RBA_REG_SRX_1_CH_FMSG_CRC15_CRC4B_POS                              RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_FMSG_CRC15_CRC4B_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_FMSG_TS15_TS (RO) */
#define RBA_REG_SRX_1_CH_FMSG_TS15_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_FMSG_TS15_TS_LEN                                  RBA_REG_SRX_UL(32)

/* RBA_REG_SRX_1_CH_SMSG315_IDORDATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG315_IDORDATA_POS                              RBA_REG_SRX_UL(1)
#define RBA_REG_SRX_1_CH_SMSG315_IDORDATA_LEN                              RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG315_ID (RO) */
#define RBA_REG_SRX_1_CH_SMSG315_ID_POS                                    RBA_REG_SRX_UL(6)
#define RBA_REG_SRX_1_CH_SMSG315_ID_LEN                                    RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG315_CFG (RO) */
#define RBA_REG_SRX_1_CH_SMSG315_CFG_POS                                   RBA_REG_SRX_UL(10)
#define RBA_REG_SRX_1_CH_SMSG315_CFG_LEN                                   RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG315_TYPE (RO) */
#define RBA_REG_SRX_1_CH_SMSG315_TYPE_POS                                  RBA_REG_SRX_UL(27)
#define RBA_REG_SRX_1_CH_SMSG315_TYPE_LEN                                  RBA_REG_SRX_UL(1)

/* RBA_REG_SRX_1_CH_SMSG315_CHNUM (RO) */
#define RBA_REG_SRX_1_CH_SMSG315_CHNUM_POS                                 RBA_REG_SRX_UL(28)
#define RBA_REG_SRX_1_CH_SMSG315_CHNUM_LEN                                 RBA_REG_SRX_UL(4)

/* RBA_REG_SRX_1_CH_SMSG215_DATA (RO) */
#define RBA_REG_SRX_1_CH_SMSG215_DATA_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG215_DATA_LEN                                  RBA_REG_SRX_UL(12)

/* RBA_REG_SRX_1_CH_SMSG215_SMCRC (RO) */
#define RBA_REG_SRX_1_CH_SMSG215_SMCRC_POS                                 RBA_REG_SRX_UL(16)
#define RBA_REG_SRX_1_CH_SMSG215_SMCRC_LEN                                 RBA_REG_SRX_UL(6)

/* RBA_REG_SRX_1_CH_SMSG_TS15_TS (RO) */
#define RBA_REG_SRX_1_CH_SMSG_TS15_TS_POS                                  RBA_REG_SRX_UL(0)
#define RBA_REG_SRX_1_CH_SMSG_TS15_TS_LEN                                  RBA_REG_SRX_UL(32)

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
