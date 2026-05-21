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

#ifndef RBA_FEC_JDP_DEV2_H
#define RBA_FEC_JDP_DEV2_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_FEC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module FEC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 EIR;                                             //[0xFC0B0004] : Interrupt Event Register
    volatile uint32 EIMR;                                            //[0xFC0B0008] : Interrupt Mask Register
    volatile uint32 RESERVED0[1];                                    //[0xFC0B000C...0xFC0B000F] : reserved space
    volatile uint32 RDAR;                                            //[0xFC0B0010] : Receive Descriptor Active Register
    volatile uint32 TDAR;                                            //[0xFC0B0014] : Transmit Descriptor Active Register
    volatile uint32 RESERVED1[3];                                    //[0xFC0B0018...0xFC0B0023] : reserved space
    volatile uint32 ECR;                                             //[0xFC0B0024] : Ethernet Control Register
    volatile uint32 RESERVED2[6];                                    //[0xFC0B0028...0xFC0B003F] : reserved space
    volatile uint32 MMFR;                                            //[0xFC0B0040] : MII Management Frame Register
    volatile uint32 MSCR;                                            //[0xFC0B0044] : MII Speed Control Register
    volatile uint32 RESERVED3[7];                                    //[0xFC0B0048...0xFC0B0063] : reserved space
    volatile uint32 MIBC;                                            //[0xFC0B0064] : MIB Control/Status Register
    volatile uint32 RESERVED4[7];                                    //[0xFC0B0068...0xFC0B0083] : reserved space
    volatile uint32 RCR;                                             //[0xFC0B0084] : Receive Control Register
    volatile uint32 RESERVED5[15];                                   //[0xFC0B0088...0xFC0B00C3] : reserved space
    volatile uint32 TCR;                                             //[0xFC0B00C4] : Transmit Control Register
    volatile uint32 RESERVED6[7];                                    //[0xFC0B00C8...0xFC0B00E3] : reserved space
    volatile uint32 PALR;                                            //[0xFC0B00E4] : Physical Address Low Register
    volatile uint32 PAUR;                                            //[0xFC0B00E8] : Physical Address High Register and Type Field
    volatile uint32 OPD;                                             //[0xFC0B00EC] : Opcode/Pause Duration
    volatile uint32 RESERVED7[10];                                   //[0xFC0B00F0...0xFC0B0117] : reserved space
    volatile uint32 IAUR;                                            //[0xFC0B0118] : Descriptor Individual Upper Address Register
    volatile uint32 IALR;                                            //[0xFC0B011C] : Descriptor Individual Lower Address Register
    volatile uint32 GAUR;                                            //[0xFC0B0120] : Descriptor Group Upper Address Register
    volatile uint32 GALR;                                            //[0xFC0B0124] : Descriptor Group Lower Address Register
    volatile uint32 RESERVED8[7];                                    //[0xFC0B0128...0xFC0B0143] : reserved space
    volatile uint32 TFWR;                                            //[0xFC0B0144] : Transmit FIFO Watermark
    volatile uint32 RESERVED9[1];                                    //[0xFC0B0148...0xFC0B014B] : reserved space
    volatile uint32 FRBR;                                            //[0xFC0B014C] : FIFO Receive Bound Register
    volatile uint32 FRSR;                                            //[0xFC0B0150] : FIFO Receive FIFO Start Register
    volatile uint32 RESERVED10[11];                                  //[0xFC0B0154...0xFC0B017F] : reserved space
    volatile uint32 ERDSR;                                           //[0xFC0B0180] : Receive Descriptor Ring Start Register
    volatile uint32 ETDSR;                                           //[0xFC0B0184] : Transmit Buffer Descriptor Ring Start Register
    volatile uint32 EMRBR;                                           //[0xFC0B0188] : Receive Buffer Size Register
    volatile uint32 RESERVED11[29];
    volatile uint32 RMON_T_DROP;
    volatile uint32 RMON_T_PACKETS;
    volatile uint32 RMON_T_BC_PKT;
    volatile uint32 RMON_T_MC_PKT;
    volatile uint32 RMON_T_CRC_ALIGN;
    volatile uint32 RMON_T_UNDERSIZE;
    volatile uint32 RMON_T_OVERSIZE;
    volatile uint32 RMON_T_FRAG;
    volatile uint32 RMON_T_JAB;
    volatile uint32 RMON_T_COL;
    volatile uint32 RMON_T_P64;
    volatile uint32 RMON_T_P65TO127;
    volatile uint32 RMON_T_P128TO255;
    volatile uint32 RMON_T_P256TO511;
    volatile uint32 RMON_T_P512TO1023;
    volatile uint32 RMON_T_P1024TO2047;
    volatile uint32 RMON_T_P_GTE2048;
    volatile uint32 RMON_T_OCTETS;
    volatile uint32 IEEE_T_DROP;
    volatile uint32 IEEE_T_FRAME_OK;
    volatile uint32 IEEE_T_1COL;
    volatile uint32 IEEE_T_MCOL;
    volatile uint32 IEEE_T_DEF;
    volatile uint32 IEEE_T_LCOL;
    volatile uint32 IEEE_T_EXCOL;
    volatile uint32 IEEE_T_MACERR;
    volatile uint32 IEEE_T_CSERR;
    volatile uint32 IEEE_T_SQE;
    volatile uint32 IEEE_T_FDXFC;
    volatile uint32 IEEE_T_OCTETS_OK;
    volatile uint32 RESERVED12[2];
    volatile uint32 RMON_R_DROP;
    volatile uint32 RMON_R_PACKETS;
    volatile uint32 RMON_R_BC_PKT;
    volatile uint32 RMON_R_MC_PKT;
    volatile uint32 RMON_R_CRC_ALIGN;
    volatile uint32 RMON_R_UNDERSIZE;
    volatile uint32 RMON_R_OVERSIZE;
    volatile uint32 RMON_R_FRAG;
    volatile uint32 RMON_R_JAB;
    volatile uint32 RESERVED13[1];
    volatile uint32 RMON_R_P64;
    volatile uint32 RMON_R_P65TO127;
    volatile uint32 RMON_R_P128TO255;
    volatile uint32 RMON_R_P256TO511;
    volatile uint32 RMON_R_P512TO1023;
    volatile uint32 RMON_R_P1024TO2047;
    volatile uint32 RMON_R_P_GTE2048;
    volatile uint32 RMON_R_OCTETS;
    volatile uint32 IEEE_R_DROP;
    volatile uint32 IEEE_R_FRAME_OK;
    volatile uint32 IEEE_R_CRC;
    volatile uint32 IEEE_R_ALIGN;
    volatile uint32 IEEE_R_MACERR;
    volatile uint32 IEEE_R_FDXFC;
    volatile uint32 IEEE_R_OCTETS_OK;
} rba_Reg_FEC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_FEC_tst FEC              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_FEC_EIR_UN (W1C) */
#define RBA_REG_FEC_EIR_UN_POS                                             RBA_REG_FEC_UL(19)
#define RBA_REG_FEC_EIR_UN_LEN                                             RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_RL (W1C) */
#define RBA_REG_FEC_EIR_RL_POS                                             RBA_REG_FEC_UL(20)
#define RBA_REG_FEC_EIR_RL_LEN                                             RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_LC (W1C) */
#define RBA_REG_FEC_EIR_LC_POS                                             RBA_REG_FEC_UL(21)
#define RBA_REG_FEC_EIR_LC_LEN                                             RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_EBERR (W1C) */
#define RBA_REG_FEC_EIR_EBERR_POS                                          RBA_REG_FEC_UL(22)
#define RBA_REG_FEC_EIR_EBERR_LEN                                          RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_MII (W1C) */
#define RBA_REG_FEC_EIR_MII_POS                                            RBA_REG_FEC_UL(23)
#define RBA_REG_FEC_EIR_MII_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_RXB (W1C) */
#define RBA_REG_FEC_EIR_RXB_POS                                            RBA_REG_FEC_UL(24)
#define RBA_REG_FEC_EIR_RXB_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_RXF (W1C) */
#define RBA_REG_FEC_EIR_RXF_POS                                            RBA_REG_FEC_UL(25)
#define RBA_REG_FEC_EIR_RXF_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_TXB (W1C) */
#define RBA_REG_FEC_EIR_TXB_POS                                            RBA_REG_FEC_UL(26)
#define RBA_REG_FEC_EIR_TXB_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_TXF (W1C) */
#define RBA_REG_FEC_EIR_TXF_POS                                            RBA_REG_FEC_UL(27)
#define RBA_REG_FEC_EIR_TXF_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_GRA (W1C) */
#define RBA_REG_FEC_EIR_GRA_POS                                            RBA_REG_FEC_UL(28)
#define RBA_REG_FEC_EIR_GRA_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_BABT (W1C) */
#define RBA_REG_FEC_EIR_BABT_POS                                           RBA_REG_FEC_UL(29)
#define RBA_REG_FEC_EIR_BABT_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_BABR (W1C) */
#define RBA_REG_FEC_EIR_BABR_POS                                           RBA_REG_FEC_UL(30)
#define RBA_REG_FEC_EIR_BABR_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIR_HBERR (W1C) */
#define RBA_REG_FEC_EIR_HBERR_POS                                          RBA_REG_FEC_UL(31)
#define RBA_REG_FEC_EIR_HBERR_LEN                                          RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_UN (RW) */
#define RBA_REG_FEC_EIMR_UN_POS                                            RBA_REG_FEC_UL(19)
#define RBA_REG_FEC_EIMR_UN_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_RL (RW) */
#define RBA_REG_FEC_EIMR_RL_POS                                            RBA_REG_FEC_UL(20)
#define RBA_REG_FEC_EIMR_RL_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_LC (RW) */
#define RBA_REG_FEC_EIMR_LC_POS                                            RBA_REG_FEC_UL(21)
#define RBA_REG_FEC_EIMR_LC_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_EBERR (RW) */
#define RBA_REG_FEC_EIMR_EBERR_POS                                         RBA_REG_FEC_UL(22)
#define RBA_REG_FEC_EIMR_EBERR_LEN                                         RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_MII (RW) */
#define RBA_REG_FEC_EIMR_MII_POS                                           RBA_REG_FEC_UL(23)
#define RBA_REG_FEC_EIMR_MII_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_RXB (RW) */
#define RBA_REG_FEC_EIMR_RXB_POS                                           RBA_REG_FEC_UL(24)
#define RBA_REG_FEC_EIMR_RXB_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_RXF (RW) */
#define RBA_REG_FEC_EIMR_RXF_POS                                           RBA_REG_FEC_UL(25)
#define RBA_REG_FEC_EIMR_RXF_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_TXB (RW) */
#define RBA_REG_FEC_EIMR_TXB_POS                                           RBA_REG_FEC_UL(26)
#define RBA_REG_FEC_EIMR_TXB_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_TXF (RW) */
#define RBA_REG_FEC_EIMR_TXF_POS                                           RBA_REG_FEC_UL(27)
#define RBA_REG_FEC_EIMR_TXF_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_GRA (RW) */
#define RBA_REG_FEC_EIMR_GRA_POS                                           RBA_REG_FEC_UL(28)
#define RBA_REG_FEC_EIMR_GRA_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_BABT (RW) */
#define RBA_REG_FEC_EIMR_BABT_POS                                          RBA_REG_FEC_UL(29)
#define RBA_REG_FEC_EIMR_BABT_LEN                                          RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_BABR (RW) */
#define RBA_REG_FEC_EIMR_BABR_POS                                          RBA_REG_FEC_UL(30)
#define RBA_REG_FEC_EIMR_BABR_LEN                                          RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_EIMR_HBERR (RW) */
#define RBA_REG_FEC_EIMR_HBERR_POS                                         RBA_REG_FEC_UL(31)
#define RBA_REG_FEC_EIMR_HBERR_LEN                                         RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RDAR_RDAR (RW) */
#define RBA_REG_FEC_RDAR_RDAR_POS                                          RBA_REG_FEC_UL(24)
#define RBA_REG_FEC_RDAR_RDAR_LEN                                          RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_TDAR_TDAR (RW) */
#define RBA_REG_FEC_TDAR_TDAR_POS                                          RBA_REG_FEC_UL(24)
#define RBA_REG_FEC_TDAR_TDAR_LEN                                          RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_ECR_RESET (RW) */
#define RBA_REG_FEC_ECR_RESET_POS                                          RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_ECR_RESET_LEN                                          RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_ECR_ETHER_EN (RW) */
#define RBA_REG_FEC_ECR_ETHER_EN_POS                                       RBA_REG_FEC_UL(1)
#define RBA_REG_FEC_ECR_ETHER_EN_LEN                                       RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_MMFR_DATA (RW) */
#define RBA_REG_FEC_MMFR_DATA_POS                                          RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_MMFR_DATA_LEN                                          RBA_REG_FEC_UL(16)

/* RBA_REG_FEC_MMFR_TA (RW) */
#define RBA_REG_FEC_MMFR_TA_POS                                            RBA_REG_FEC_UL(16)
#define RBA_REG_FEC_MMFR_TA_LEN                                            RBA_REG_FEC_UL(2)

/* RBA_REG_FEC_MMFR_RA (RW) */
#define RBA_REG_FEC_MMFR_RA_POS                                            RBA_REG_FEC_UL(18)
#define RBA_REG_FEC_MMFR_RA_LEN                                            RBA_REG_FEC_UL(5)

/* RBA_REG_FEC_MMFR_PA (RW) */
#define RBA_REG_FEC_MMFR_PA_POS                                            RBA_REG_FEC_UL(23)
#define RBA_REG_FEC_MMFR_PA_LEN                                            RBA_REG_FEC_UL(5)

/* RBA_REG_FEC_MMFR_OP (RW) */
#define RBA_REG_FEC_MMFR_OP_POS                                            RBA_REG_FEC_UL(28)
#define RBA_REG_FEC_MMFR_OP_LEN                                            RBA_REG_FEC_UL(2)

/* RBA_REG_FEC_MMFR_ST (RW) */
#define RBA_REG_FEC_MMFR_ST_POS                                            RBA_REG_FEC_UL(30)
#define RBA_REG_FEC_MMFR_ST_LEN                                            RBA_REG_FEC_UL(2)

/* RBA_REG_FEC_MSCR_MII_SPEED (RW) */
#define RBA_REG_FEC_MSCR_MII_SPEED_POS                                     RBA_REG_FEC_UL(1)
#define RBA_REG_FEC_MSCR_MII_SPEED_LEN                                     RBA_REG_FEC_UL(6)

/* RBA_REG_FEC_MSCR_DIS_PRE (RW) */
#define RBA_REG_FEC_MSCR_DIS_PRE_POS                                       RBA_REG_FEC_UL(7)
#define RBA_REG_FEC_MSCR_DIS_PRE_LEN                                       RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_MIBC_MIB_IDLE (RO) */
#define RBA_REG_FEC_MIBC_MIB_IDLE_POS                                      RBA_REG_FEC_UL(30)
#define RBA_REG_FEC_MIBC_MIB_IDLE_LEN                                      RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_MIBC_MIB_DIS (RW) */
#define RBA_REG_FEC_MIBC_MIB_DIS_POS                                       RBA_REG_FEC_UL(31)
#define RBA_REG_FEC_MIBC_MIB_DIS_LEN                                       RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RCR_LOOP (RW) */
#define RBA_REG_FEC_RCR_LOOP_POS                                           RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RCR_LOOP_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RCR_DRT (RW) */
#define RBA_REG_FEC_RCR_DRT_POS                                            RBA_REG_FEC_UL(1)
#define RBA_REG_FEC_RCR_DRT_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RCR_MII_MODE (RW) */
#define RBA_REG_FEC_RCR_MII_MODE_POS                                       RBA_REG_FEC_UL(2)
#define RBA_REG_FEC_RCR_MII_MODE_LEN                                       RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RCR_PROM (RW) */
#define RBA_REG_FEC_RCR_PROM_POS                                           RBA_REG_FEC_UL(3)
#define RBA_REG_FEC_RCR_PROM_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RCR_BC_REJ (RW) */
#define RBA_REG_FEC_RCR_BC_REJ_POS                                         RBA_REG_FEC_UL(4)
#define RBA_REG_FEC_RCR_BC_REJ_LEN                                         RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RCR_FCE (RW) */
#define RBA_REG_FEC_RCR_FCE_POS                                            RBA_REG_FEC_UL(5)
#define RBA_REG_FEC_RCR_FCE_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RCR_MAX_FL (RW) */
#define RBA_REG_FEC_RCR_MAX_FL_POS                                         RBA_REG_FEC_UL(16)
#define RBA_REG_FEC_RCR_MAX_FL_LEN                                         RBA_REG_FEC_UL(11)

/* RBA_REG_FEC_TCR_GTS (RW) */
#define RBA_REG_FEC_TCR_GTS_POS                                            RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_TCR_GTS_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_TCR_HBC (RW) */
#define RBA_REG_FEC_TCR_HBC_POS                                            RBA_REG_FEC_UL(1)
#define RBA_REG_FEC_TCR_HBC_LEN                                            RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_TCR_FDEN (RW) */
#define RBA_REG_FEC_TCR_FDEN_POS                                           RBA_REG_FEC_UL(2)
#define RBA_REG_FEC_TCR_FDEN_LEN                                           RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_TCR_TFC_PAUSE (RW) */
#define RBA_REG_FEC_TCR_TFC_PAUSE_POS                                      RBA_REG_FEC_UL(3)
#define RBA_REG_FEC_TCR_TFC_PAUSE_LEN                                      RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_TCR_RFC_PAUSE (RO) */
#define RBA_REG_FEC_TCR_RFC_PAUSE_POS                                      RBA_REG_FEC_UL(4)
#define RBA_REG_FEC_TCR_RFC_PAUSE_LEN                                      RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_PALR_PADDR1 (RW) */
#define RBA_REG_FEC_PALR_PADDR1_POS                                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_PALR_PADDR1_LEN                                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_PAUR_TYPE (RO) */
#define RBA_REG_FEC_PAUR_TYPE_POS                                          RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_PAUR_TYPE_LEN                                          RBA_REG_FEC_UL(16)

/* RBA_REG_FEC_PAUR_PADDR2 (RW) */
#define RBA_REG_FEC_PAUR_PADDR2_POS                                        RBA_REG_FEC_UL(16)
#define RBA_REG_FEC_PAUR_PADDR2_LEN                                        RBA_REG_FEC_UL(16)

/* RBA_REG_FEC_OPD_PAUSE_DUR (RW) */
#define RBA_REG_FEC_OPD_PAUSE_DUR_POS                                      RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_OPD_PAUSE_DUR_LEN                                      RBA_REG_FEC_UL(16)

/* RBA_REG_FEC_OPD_OPCODE (RO) */
#define RBA_REG_FEC_OPD_OPCODE_POS                                         RBA_REG_FEC_UL(16)
#define RBA_REG_FEC_OPD_OPCODE_LEN                                         RBA_REG_FEC_UL(16)

/* RBA_REG_FEC_IAUR_IADDR1 (RW) */
#define RBA_REG_FEC_IAUR_IADDR1_POS                                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IAUR_IADDR1_LEN                                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IALR_IADDR2 (RW) */
#define RBA_REG_FEC_IALR_IADDR2_POS                                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IALR_IADDR2_LEN                                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_GAUR_GADDR1 (RW) */
#define RBA_REG_FEC_GAUR_GADDR1_POS                                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_GAUR_GADDR1_LEN                                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_GALR_GADDR2 (RW) */
#define RBA_REG_FEC_GALR_GADDR2_POS                                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_GALR_GADDR2_LEN                                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_TFWR_TFWR (RW) */
#define RBA_REG_FEC_TFWR_TFWR_POS                                          RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_TFWR_TFWR_LEN                                          RBA_REG_FEC_UL(2)

/* RBA_REG_FEC_FRBR_R_BOUND (RO) */
#define RBA_REG_FEC_FRBR_R_BOUND_POS                                       RBA_REG_FEC_UL(2)
#define RBA_REG_FEC_FRBR_R_BOUND_LEN                                       RBA_REG_FEC_UL(8)

/* RBA_REG_FEC_FRSR_R_FSTART (RW) */
#define RBA_REG_FEC_FRSR_R_FSTART_POS                                      RBA_REG_FEC_UL(2)
#define RBA_REG_FEC_FRSR_R_FSTART_LEN                                      RBA_REG_FEC_UL(8)

/* RBA_REG_FEC_ERDSR_R_DES_START (RW) */
#define RBA_REG_FEC_ERDSR_R_DES_START_POS                                  RBA_REG_FEC_UL(2)
#define RBA_REG_FEC_ERDSR_R_DES_START_LEN                                  RBA_REG_FEC_UL(30)

/* RBA_REG_FEC_ETDSR_X_DES_START (RW) */
#define RBA_REG_FEC_ETDSR_X_DES_START_POS                                  RBA_REG_FEC_UL(2)
#define RBA_REG_FEC_ETDSR_X_DES_START_LEN                                  RBA_REG_FEC_UL(30)

/* RBA_REG_FEC_EMRBR_R_BUF_SIZE (RW) */
#define RBA_REG_FEC_EMRBR_R_BUF_SIZE_POS                                   RBA_REG_FEC_UL(4)
#define RBA_REG_FEC_EMRBR_R_BUF_SIZE_LEN                                   RBA_REG_FEC_UL(7)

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
