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

#ifndef RBA_FEC_ST_DEV3PLUS_C1_H
#define RBA_FEC_ST_DEV3PLUS_C1_H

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
    volatile uint32 EIR;                                             //[0xFBC54004] : Interrupt Event Register
    volatile uint32 EIMR;                                            //[0xFBC54008] : Interrupt Mask Register
    volatile uint32 RESERVED0[1];                                    //[0xFBC5400C...0xFBC5400F] : reserved space
    volatile uint32 RDAR;                                            //[0xFBC54010] : Receive Descriptor Active Register
    volatile uint32 TDAR;                                            //[0xFBC54014] : Transmit Descriptor Active Register
    volatile uint32 RESERVED1[3];                                    //[0xFBC54018...0xFBC54023] : reserved space
    volatile uint32 ECR;                                             //[0xFBC54024] : Ethernet Control Register
    volatile uint32 RESERVED2[6];                                    //[0xFBC54028...0xFBC5403F] : reserved space
    volatile uint32 MMFR;                                            //[0xFBC54040] : MII Management Frame Register
    volatile uint32 MSCR;                                            //[0xFBC54044] : MII Speed Control Register
    volatile uint32 RESERVED3[7];                                    //[0xFBC54048...0xFBC54063] : reserved space
    volatile uint32 MIBC;                                            //[0xFBC54064] : MIB Control Register
    volatile uint32 RESERVED4[7];                                    //[0xFBC54068...0xFBC54083] : reserved space
    volatile uint32 RCR;                                             //[0xFBC54084] : Receive Control Register
    volatile uint32 RESERVED5[15];                                   //[0xFBC54088...0xFBC540C3] : reserved space
    volatile uint32 TCR;                                             //[0xFBC540C4] : Transmit Control Register
    volatile uint32 RESERVED6[7];                                    //[0xFBC540C8...0xFBC540E3] : reserved space
    volatile uint32 PALR;                                            //[0xFBC540E4] : Physical Address Low Register
    volatile uint32 PAUR;                                            //[0xFBC540E8] : Physical Address High Register and Type Field
    volatile uint32 OPD;                                             //[0xFBC540EC] : Opcode/Pause Duration
    volatile uint32 RESERVED7[10];                                   //[0xFBC540F0...0xFBC54117] : reserved space
    volatile uint32 IAUR;                                            //[0xFBC54118] : Descriptor Individual Upper Address Register
    volatile uint32 IALR;                                            //[0xFBC5411C] : Descriptor Individual Lower Address Register
    volatile uint32 GAUR;                                            //[0xFBC54120] : Descriptor Group Upper Address Register
    volatile uint32 GALR;                                            //[0xFBC54124] : Descriptor Group Lower Address Register
    volatile uint32 RESERVED8[7];                                    //[0xFBC54128...0xFBC54143] : reserved space
    volatile uint32 TFWR;                                            //[0xFBC54144] : Transmit FIFO Watermark
    volatile uint32 RESERVED9[1];                                    //[0xFBC54148...0xFBC5414B] : reserved space
    volatile uint32 FRBR;                                            //[0xFBC5414C] : FIFO Receive Bound Register
    volatile uint32 FRSR;                                            //[0xFBC54150] : FIFO Receive Start Register
    volatile uint32 RESERVED10[11];                                  //[0xFBC54154...0xFBC5417F] : reserved space
    volatile uint32 ERDSR;                                           //[0xFBC54180] : Receive Descriptor Ring Start Register
    volatile uint32 ETDSR;                                           //[0xFBC54184] : Transmit Buffer Descriptor Ring Start Register
    volatile uint32 EMRBR;                                           //[0xFBC54188] : Receive Buffer Size Register
    volatile uint32 RESERVED11[29];                                  //[0xFBC5418C...0xFBC541FF] : reserved space
    volatile uint32 RMON_T_DROP;                                     //[0xFBC54200] : Count of frames not counted correctly
    volatile uint32 RMON_T_PACKETS;                                  //[0xFBC54204] : RMON Tx packet count
    volatile uint32 RMON_T_BC_PKT;                                   //[0xFBC54208] : RMON Tx broadcast packets
    volatile uint32 RMON_T_MC_PKT;                                   //[0xFBC5420C] : RMON Tx multicast packets
    volatile uint32 RMON_T_CRC_ALIGN;                                //[0xFBC54210] : RMON Tx packets with CRC/align error
    volatile uint32 RMON_T_UNDERSIZE;                                //[0xFBC54214] : RMON Tx packets < 64 bytes, good CRC
    volatile uint32 RMON_T_OVERSIZE;                                 //[0xFBC54218] : RMON Tx packets > MAX_FL bytes, good CRC
    volatile uint32 RMON_T_FRAG;                                     //[0xFBC5421C] : RMON Tx packets < 64 bytes, bad CRC
    volatile uint32 RMON_T_JAB;                                      //[0xFBC54220] : RMON Tx packets > MAX_FL bytes, bad CRC
    volatile uint32 RMON_T_COL;                                      //[0xFBC54224] : RMON Tx collision count
    volatile uint32 RMON_T_P64;                                      //[0xFBC54228] : RMON Tx 64 byte packets
    volatile uint32 RMON_T_P65TO127;                                 //[0xFBC5422C] : RMON Tx 65 to 127 byte packets
    volatile uint32 RMON_T_P128TO255;                                //[0xFBC54230] : RMON Tx 128 to 255 byte packets
    volatile uint32 RMON_T_P256TO511;                                //[0xFBC54234] : RMON Tx 256 to 511 byte packets
    volatile uint32 RMON_T_P512TO1023;                               //[0xFBC54238] : RMON Tx 512 to 1023 byte packets
    volatile uint32 RMON_T_P1024TO2047;                              //[0xFBC5423C] : RMON Tx 1024 to 2047 byte packets
    volatile uint32 RMON_T_P_GTE2048;                                //[0xFBC54240] : RMON Tx packets with > 2048 bytes
    volatile uint32 RMON_T_OCTETS;                                   //[0xFBC54244] : RMON Tx Octets
    volatile uint32 IEEE_T_DROP;                                     //[0xFBC54248] : Count of transmitted frames not counted correctly
    volatile uint32 IEEE_T_FRAME_OK;                                 //[0xFBC5424C] : Frames transmitted OK
    volatile uint32 IEEE_T_1COL;                                     //[0xFBC54250] : Frames transmitted with single collision
    volatile uint32 IEEE_T_MCOL;                                     //[0xFBC54254] : Frames transmitted with multiple collisions
    volatile uint32 IEEE_T_DEF;                                      //[0xFBC54258] : Frames transmitted after deferral delay
    volatile uint32 IEEE_T_LCOL;                                     //[0xFBC5425C] : Frames transmitted with late collision
    volatile uint32 IEEE_T_EXCOL;                                    //[0xFBC54260] : Frames transmitted with excessive collisions
    volatile uint32 IEEE_T_MACERR;                                   //[0xFBC54264] : Frames transmitted with Tx FIFO underrun
    volatile uint32 IEEE_T_CSERR;                                    //[0xFBC54268] : Frames transmitted with carrier sense error
    volatile uint32 IEEE_T_SQE;                                      //[0xFBC5426C] : Frames transmitted with SQE error
    volatile uint32 IEEE_T_FDXFC;                                    //[0xFBC54270] : Flow control pause frames transmitted
    volatile uint32 IEEE_T_OCTETS_OK;                                //[0xFBC54274] : Octet count for frames transmitted without error
    volatile uint32 RESERVED12[2];                                   //[0xFBC54278...0xFBC5427F] : reserved space
    volatile uint32 RMON_R_DROP;                                     //[0xFBC54280] : Count of received frames not counted correctly
    volatile uint32 RMON_R_PACKETS;                                  //[0xFBC54284] : RMON Rx packet count
    volatile uint32 RMON_R_BC_PKT;                                   //[0xFBC54288] : RMON Rx broadcast packets
    volatile uint32 RMON_R_MC_PKT;                                   //[0xFBC5428C] : RMON Rx multicast packets
    volatile uint32 RMON_R_CRC_ALIGN;                                //[0xFBC54290] : RMON Rx packets with CRC/Align error
    volatile uint32 RMON_R_UNDERSIZE;                                //[0xFBC54294] : RMON Rx packets < 64 bytes, good CRC
    volatile uint32 RMON_R_OVERSIZE;                                 //[0xFBC54298] : RMON Rx packets > MAX_FL bytes, good CRC
    volatile uint32 RMON_R_FRAG;                                     //[0xFBC5429C] : RMON Rx packets < 64 bytes, bad CRC
    volatile uint32 RMON_R_JAB;                                      //[0xFBC542A0] : RMON Rx packets > MAX_FL bytes, bad CRC
    volatile uint32 RESERVED13[1];                                   //[0xFBC542A4] : Reserved
    volatile uint32 RMON_R_P64;                                      //[0xFBC542A8] : RMON Rx 64 byte packets
    volatile uint32 RMON_R_P65TO127;                                 //[0xFBC542AC] : RMON Rx 65 to 127 byte packets
    volatile uint32 RMON_R_P128TO255;                                //[0xFBC542B0] : RMON Rx 128 to 255 byte packets
    volatile uint32 RMON_R_P256TO511;                                //[0xFBC542B4] : RMON Rx 256 to 511 byte packets
    volatile uint32 RMON_R_P512TO1023;                               //[0xFBC542B8] : RMON Rx 512 to 1023 byte packets
    volatile uint32 RMON_R_P1024TO2047;                              //[0xFBC542BC] : RMON Rx 1024 to 2047 byte packets
    volatile uint32 RMON_R_P_GTE2048;                                //[0xFBC542C0] : RMON Rx packets with > 2048 bytes
    volatile uint32 RMON_R_OCTETS;                                   //[0xFBC542C4] : RMON Rx octets
    volatile uint32 IEEE_R_DROP;                                     //[0xFBC542C8] : Count of received frames not counted correctly
    volatile uint32 IEEE_R_FRAME_OK;                                 //[0xFBC542CC] : Frames received OK
    volatile uint32 IEEE_R_CRC;                                      //[0xFBC542D0] : Frames received with CRC error
    volatile uint32 IEEE_R_ALIGN;                                    //[0xFBC542D4] : Frames received with alignment error
    volatile uint32 IEEE_R_MACERR;                                   //[0xFBC542D8] : Receive FIFO overflow count
    volatile uint32 IEEE_R_FDXFC;                                    //[0xFBC542DC] : Flow control pause frames received
    volatile uint32 IEEE_R_OCTETS_OK;                                //[0xFBC542E0] : Octet count for frames received without error
} rba_Reg_FEC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_FEC_tst FEC              RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_FEC_tst FEC_0            RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_FEC_tst FEC_1            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_FEC_RCR_RMII_MODE (RO) */
#define RBA_REG_FEC_RCR_RMII_MODE_POS                                      RBA_REG_FEC_UL(8)
#define RBA_REG_FEC_RCR_RMII_MODE_LEN                                      RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RCR_RMII_10T (RW) */
#define RBA_REG_FEC_RCR_RMII_10T_POS                                       RBA_REG_FEC_UL(9)
#define RBA_REG_FEC_RCR_RMII_10T_LEN                                       RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RCR_RMII_LOOP (RW) */
#define RBA_REG_FEC_RCR_RMII_LOOP_POS                                      RBA_REG_FEC_UL(10)
#define RBA_REG_FEC_RCR_RMII_LOOP_LEN                                      RBA_REG_FEC_UL(1)

/* RBA_REG_FEC_RCR_RMII_ECHO (RW) */
#define RBA_REG_FEC_RCR_RMII_ECHO_POS                                      RBA_REG_FEC_UL(11)
#define RBA_REG_FEC_RCR_RMII_ECHO_LEN                                      RBA_REG_FEC_UL(1)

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

/* RBA_REG_FEC_RMON_T_DROP_RMON_T_DROP (RO) */
#define RBA_REG_FEC_RMON_T_DROP_RMON_T_DROP_POS                            RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_DROP_RMON_T_DROP_LEN                            RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_PACKETS_RMON_T_PACKETS (RO) */
#define RBA_REG_FEC_RMON_T_PACKETS_RMON_T_PACKETS_POS                      RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_PACKETS_RMON_T_PACKETS_LEN                      RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_BC_PKT_RMON_T_BC_PKT (RO) */
#define RBA_REG_FEC_RMON_T_BC_PKT_RMON_T_BC_PKT_POS                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_BC_PKT_RMON_T_BC_PKT_LEN                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_MC_PKT_RMON_T_MC_PKT (RO) */
#define RBA_REG_FEC_RMON_T_MC_PKT_RMON_T_MC_PKT_POS                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_MC_PKT_RMON_T_MC_PKT_LEN                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_CRC_ALIGN_RMON_T_CRC_ALIGN (RO) */
#define RBA_REG_FEC_RMON_T_CRC_ALIGN_RMON_T_CRC_ALIGN_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_CRC_ALIGN_RMON_T_CRC_ALIGN_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_UNDERSIZE_RMON_T_UNDERSIZE (RO) */
#define RBA_REG_FEC_RMON_T_UNDERSIZE_RMON_T_UNDERSIZE_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_UNDERSIZE_RMON_T_UNDERSIZE_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_OVERSIZE_RMON_T_OVERSIZE (RO) */
#define RBA_REG_FEC_RMON_T_OVERSIZE_RMON_T_OVERSIZE_POS                    RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_OVERSIZE_RMON_T_OVERSIZE_LEN                    RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_FRAG_RMON_T_FRAG (RO) */
#define RBA_REG_FEC_RMON_T_FRAG_RMON_T_FRAG_POS                            RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_FRAG_RMON_T_FRAG_LEN                            RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_JAB_RMON_T_JAB (RO) */
#define RBA_REG_FEC_RMON_T_JAB_RMON_T_JAB_POS                              RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_JAB_RMON_T_JAB_LEN                              RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_COL_RMON_T_COL (RO) */
#define RBA_REG_FEC_RMON_T_COL_RMON_T_COL_POS                              RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_COL_RMON_T_COL_LEN                              RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_P64_RMON_T_P64 (RO) */
#define RBA_REG_FEC_RMON_T_P64_RMON_T_P64_POS                              RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_P64_RMON_T_P64_LEN                              RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_P65TO127_RMON_T_P65TO127 (RO) */
#define RBA_REG_FEC_RMON_T_P65TO127_RMON_T_P65TO127_POS                    RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_P65TO127_RMON_T_P65TO127_LEN                    RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_P128TO255_RMON_T_P128TO255 (RO) */
#define RBA_REG_FEC_RMON_T_P128TO255_RMON_T_P128TO255_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_P128TO255_RMON_T_P128TO255_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_P256TO511_RMON_T_P256TO511 (RO) */
#define RBA_REG_FEC_RMON_T_P256TO511_RMON_T_P256TO511_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_P256TO511_RMON_T_P256TO511_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_P512TO1023_RMON_T_P512TO1023 (RO) */
#define RBA_REG_FEC_RMON_T_P512TO1023_RMON_T_P512TO1023_POS                RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_P512TO1023_RMON_T_P512TO1023_LEN                RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_P1024TO2047_RMON_T_P1024TO2047 (RO) */
#define RBA_REG_FEC_RMON_T_P1024TO2047_RMON_T_P1024TO2047_POS              RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_P1024TO2047_RMON_T_P1024TO2047_LEN              RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_P_GTE2048_RMON_T_P_GTE2048 (RO) */
#define RBA_REG_FEC_RMON_T_P_GTE2048_RMON_T_P_GTE2048_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_P_GTE2048_RMON_T_P_GTE2048_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_T_OCTETS_RMON_T_OCTETS (RO) */
#define RBA_REG_FEC_RMON_T_OCTETS_RMON_T_OCTETS_POS                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_T_OCTETS_RMON_T_OCTETS_LEN                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_DROP_IEEE_T_DROP (RO) */
#define RBA_REG_FEC_IEEE_T_DROP_IEEE_T_DROP_POS                            RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_DROP_IEEE_T_DROP_LEN                            RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_FRAME_OK_IEEE_T_FRAME_OK (RO) */
#define RBA_REG_FEC_IEEE_T_FRAME_OK_IEEE_T_FRAME_OK_POS                    RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_FRAME_OK_IEEE_T_FRAME_OK_LEN                    RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_1COL_IEEE_T_1COL (RO) */
#define RBA_REG_FEC_IEEE_T_1COL_IEEE_T_1COL_POS                            RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_1COL_IEEE_T_1COL_LEN                            RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_MCOL_IEEE_T_MCOL (RO) */
#define RBA_REG_FEC_IEEE_T_MCOL_IEEE_T_MCOL_POS                            RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_MCOL_IEEE_T_MCOL_LEN                            RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_DEF_IEEE_T_DEF (RO) */
#define RBA_REG_FEC_IEEE_T_DEF_IEEE_T_DEF_POS                              RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_DEF_IEEE_T_DEF_LEN                              RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_LCOL_IEEE_T_LCOL (RO) */
#define RBA_REG_FEC_IEEE_T_LCOL_IEEE_T_LCOL_POS                            RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_LCOL_IEEE_T_LCOL_LEN                            RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_EXCOL_IEEE_T_EXCOL (RO) */
#define RBA_REG_FEC_IEEE_T_EXCOL_IEEE_T_EXCOL_POS                          RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_EXCOL_IEEE_T_EXCOL_LEN                          RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_MACERR_IEEE_T_MACERR (RO) */
#define RBA_REG_FEC_IEEE_T_MACERR_IEEE_T_MACERR_POS                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_MACERR_IEEE_T_MACERR_LEN                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_CSERR_IEEE_T_CSERR (RO) */
#define RBA_REG_FEC_IEEE_T_CSERR_IEEE_T_CSERR_POS                          RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_CSERR_IEEE_T_CSERR_LEN                          RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_SQE_IEEE_T_SQE (RO) */
#define RBA_REG_FEC_IEEE_T_SQE_IEEE_T_SQE_POS                              RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_SQE_IEEE_T_SQE_LEN                              RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_FDXFC_IEEE_T_FDXFC (RO) */
#define RBA_REG_FEC_IEEE_T_FDXFC_IEEE_T_FDXFC_POS                          RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_FDXFC_IEEE_T_FDXFC_LEN                          RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_T_OCTETS_OK_IEEE_T_OCTETS_OK (RO) */
#define RBA_REG_FEC_IEEE_T_OCTETS_OK_IEEE_T_OCTETS_OK_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_T_OCTETS_OK_IEEE_T_OCTETS_OK_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_DROP_RMON_R_DROP (RO) */
#define RBA_REG_FEC_RMON_R_DROP_RMON_R_DROP_POS                            RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_DROP_RMON_R_DROP_LEN                            RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_PACKETS_RMON_R_PACKETS (RO) */
#define RBA_REG_FEC_RMON_R_PACKETS_RMON_R_PACKETS_POS                      RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_PACKETS_RMON_R_PACKETS_LEN                      RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_BC_PKT_RMON_R_BC_PKT (RO) */
#define RBA_REG_FEC_RMON_R_BC_PKT_RMON_R_BC_PKT_POS                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_BC_PKT_RMON_R_BC_PKT_LEN                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_MC_PKT_RMON_R_MC_PKT (RO) */
#define RBA_REG_FEC_RMON_R_MC_PKT_RMON_R_MC_PKT_POS                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_MC_PKT_RMON_R_MC_PKT_LEN                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_CRC_ALIGN_RMON_R_CRC_ALIGN (RO) */
#define RBA_REG_FEC_RMON_R_CRC_ALIGN_RMON_R_CRC_ALIGN_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_CRC_ALIGN_RMON_R_CRC_ALIGN_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_UNDERSIZE_RMON_R_UNDERSIZE (RO) */
#define RBA_REG_FEC_RMON_R_UNDERSIZE_RMON_R_UNDERSIZE_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_UNDERSIZE_RMON_R_UNDERSIZE_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_OVERSIZE_RMON_R_OVERSIZE (RO) */
#define RBA_REG_FEC_RMON_R_OVERSIZE_RMON_R_OVERSIZE_POS                    RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_OVERSIZE_RMON_R_OVERSIZE_LEN                    RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_FRAG_RMON_R_FRAG (RO) */
#define RBA_REG_FEC_RMON_R_FRAG_RMON_R_FRAG_POS                            RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_FRAG_RMON_R_FRAG_LEN                            RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_JAB_RMON_R_JAB (RO) */
#define RBA_REG_FEC_RMON_R_JAB_RMON_R_JAB_POS                              RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_JAB_RMON_R_JAB_LEN                              RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_RESVD_0_RMON_R_RESVD_0 (RO) */
#define RBA_REG_FEC_RMON_R_RESVD_0_RMON_R_RESVD_0_POS                      RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_RESVD_0_RMON_R_RESVD_0_LEN                      RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_P64_RMON_R_P64 (RO) */
#define RBA_REG_FEC_RMON_R_P64_RMON_R_P64_POS                              RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_P64_RMON_R_P64_LEN                              RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_P65TO127_RMON_R_P65TO127 (RO) */
#define RBA_REG_FEC_RMON_R_P65TO127_RMON_R_P65TO127_POS                    RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_P65TO127_RMON_R_P65TO127_LEN                    RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_P128TO255_RMON_R_P128TO255 (RO) */
#define RBA_REG_FEC_RMON_R_P128TO255_RMON_R_P128TO255_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_P128TO255_RMON_R_P128TO255_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_P256TO511_RMON_R_P256TO511 (RO) */
#define RBA_REG_FEC_RMON_R_P256TO511_RMON_R_P256TO511_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_P256TO511_RMON_R_P256TO511_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_P512TO1023_RMON_R_P512TO1023 (RO) */
#define RBA_REG_FEC_RMON_R_P512TO1023_RMON_R_P512TO1023_POS                RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_P512TO1023_RMON_R_P512TO1023_LEN                RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_P1024TO2047_RMON_R_P1024TO2047 (RO) */
#define RBA_REG_FEC_RMON_R_P1024TO2047_RMON_R_P1024TO2047_POS              RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_P1024TO2047_RMON_R_P1024TO2047_LEN              RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_P_GTE2048_RMON_R_P_GTE2048 (RO) */
#define RBA_REG_FEC_RMON_R_P_GTE2048_RMON_R_P_GTE2048_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_P_GTE2048_RMON_R_P_GTE2048_LEN                  RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_RMON_R_OCTETS_RMON_R_OCTETS (RO) */
#define RBA_REG_FEC_RMON_R_OCTETS_RMON_R_OCTETS_POS                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_RMON_R_OCTETS_RMON_R_OCTETS_LEN                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_R_DROP_IEEE_R_DROP (RO) */
#define RBA_REG_FEC_IEEE_R_DROP_IEEE_R_DROP_POS                            RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_R_DROP_IEEE_R_DROP_LEN                            RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_R_FRAME_OK_IEEE_R_FRAME_OK (RO) */
#define RBA_REG_FEC_IEEE_R_FRAME_OK_IEEE_R_FRAME_OK_POS                    RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_R_FRAME_OK_IEEE_R_FRAME_OK_LEN                    RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_R_CRC_IEEE_R_CRC (RO) */
#define RBA_REG_FEC_IEEE_R_CRC_IEEE_R_CRC_POS                              RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_R_CRC_IEEE_R_CRC_LEN                              RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_R_ALIGN_IEEE_R_ALIGN (RO) */
#define RBA_REG_FEC_IEEE_R_ALIGN_IEEE_R_ALIGN_POS                          RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_R_ALIGN_IEEE_R_ALIGN_LEN                          RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_R_MACERR_IEEE_R_MACERR (RO) */
#define RBA_REG_FEC_IEEE_R_MACERR_IEEE_R_MACERR_POS                        RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_R_MACERR_IEEE_R_MACERR_LEN                        RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_R_FDXFC_IEEE_R_FDXFC (RO) */
#define RBA_REG_FEC_IEEE_R_FDXFC_IEEE_R_FDXFC_POS                          RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_R_FDXFC_IEEE_R_FDXFC_LEN                          RBA_REG_FEC_UL(32)

/* RBA_REG_FEC_IEEE_R_OCTETS_OK_IEEE_R_OCTETS_OK (RO) */
#define RBA_REG_FEC_IEEE_R_OCTETS_OK_IEEE_R_OCTETS_OK_POS                  RBA_REG_FEC_UL(0)
#define RBA_REG_FEC_IEEE_R_OCTETS_OK_IEEE_R_OCTETS_OK_LEN                  RBA_REG_FEC_UL(32)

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
