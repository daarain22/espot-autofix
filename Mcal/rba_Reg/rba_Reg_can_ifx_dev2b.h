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

#ifndef RBA_CAN_IFX_DEV2B_H
#define RBA_CAN_IFX_DEV2B_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CAN_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CAN on TC26x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 EMONDATA[7];                                     // Message Object Function Control Register
    volatile uint32 MOCTR;                                           // Message Object Control Register
} rba_Reg_CAN_MsgObj_tst;

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0018000] : CAN Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0018004...0xF0018007] : reserved space
    volatile uint32 ID;                                              //[0xF0018008] : Module Identification Register
    volatile uint32 FDR;                                             //[0xF001800C] : CAN Fractional Divider Register
    volatile uint32 RESERVED1[54];                                   //[0xF0018010...0xF00180E7] : reserved space
    volatile uint32 OCS;                                             //[0xF00180E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF00180EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF00180F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF00180F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF00180F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00180FC] : Access Enable Register 0
    volatile uint32 LIST[16];                                        //[0xF0018100...0xF001813C] : List Register 0
    volatile uint32 MSPND[8];                                        //[0xF0018140...0xF001815C] : Message Pending Register 0
    volatile uint32 RESERVED2[8];                                    //[0xF0018160...0xF001817F] : reserved space
    volatile uint32 MSID[8];                                         //[0xF0018180...0xF001819C] : Message Index Register 0
    volatile uint32 RESERVED3[8];                                    //[0xF00181A0...0xF00181BF] : reserved space
    volatile uint32 MSIMASK;                                         //[0xF00181C0] : Message Index Mask Register
    volatile uint32 PANCTR;                                          //[0xF00181C4] : Panel Control Register
    volatile uint32 MCR;                                             //[0xF00181C8] : Module Control Register
    volatile uint32 MITR;                                            //[0xF00181CC] : Module Interrupt Trigger Register
    volatile uint32 MECR;                                            //[0xF00181D0] : Measure Control Register
    volatile uint32 MESTAT;                                          //[0xF00181D4] : Measure Status Register
    volatile uint32 RESERVED4[10];                                   //[0xF00181D8...0xF00181FF] : reserved space
    volatile uint32 NCR0;                                            //[0xF0018200] : Node 0 Control Register
    volatile uint32 NSR0;                                            //[0xF0018204] : Node 0 Status Register
    volatile uint32 NIPR0;                                           //[0xF0018208] : Node 0 Interrupt Pointer Register
    volatile uint32 NPCR0;                                           //[0xF001820C] : Node 0 Port Control Register
    volatile uint32 NBTEVR0;                                         //[0xF0018210] : Node 0 Bit Timing Extended View Register
    volatile uint32 NECNT0;                                          //[0xF0018214] : Node 0 Error Counter Register
    volatile uint32 NFCR0;                                           //[0xF0018218] : Node 0 Frame Counter Register
    volatile uint32 NTCCR0;                                          //[0xF001821C] : Node 0 Timer Clock Control Register
    volatile uint32 NTRTR0;                                          //[0xF0018220] : Node 0 Timer Receive Timeout Register
    volatile uint32 NTATTR0;                                         //[0xF0018224] : Node 0 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR0;                                         //[0xF0018228] : Node 0 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR0;                                         //[0xF001822C] : Node 0 Timer C Transmit Trigger Register
    volatile uint32 RESERVED5[2];                                    //[0xF0018230...0xF0018237] : reserved space
    volatile uint32 FNBTR0;                                          //[0xF0018238] : Fast Node 0 Bit Timing Register
    volatile uint32 NTDCR0;                                          //[0xF001823C] : Node 0 Transmitter Delay Compensation Register
    volatile uint32 RESERVED6[48];                                   //[0xF0018240...0xF00182FF] : reserved space
    volatile uint32 NCR1;                                            //[0xF0018300] : Node 1 Control Register
    volatile uint32 NSR1;                                            //[0xF0018304] : Node 1 Status Register
    volatile uint32 NIPR1;                                           //[0xF0018308] : Node 1 Interrupt Pointer Register
    volatile uint32 NPCR1;                                           //[0xF001830C] : Node 1 Port Control Register
    volatile uint32 NBTEVR1;                                         //[0xF0018310] : Node 1 Bit Timing Extended View Register
    volatile uint32 NECNT1;                                          //[0xF0018314] : Node 1 Error Counter Register
    volatile uint32 NFCR1;                                           //[0xF0018318] : Node 1 Frame Counter Register
    volatile uint32 NTCCR1;                                          //[0xF001831C] : Node 1 Timer Clock Control Register
    volatile uint32 NTRTR1;                                          //[0xF0018320] : Node 1 Timer Receive Timeout Register
    volatile uint32 NTATTR1;                                         //[0xF0018324] : Node 1 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR1;                                         //[0xF0018328] : Node 1 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR1;                                         //[0xF001832C] : Node 1 Timer C Transmit Trigger Register
    volatile uint32 RESERVED7[2];                                    //[0xF0018330...0xF0018337] : reserved space
    volatile uint32 FNBTR1;                                          //[0xF0018338] : Fast Node 1 Bit Timing Register
    volatile uint32 NTDCR1;                                          //[0xF001833C] : Node 1 Transmitter Delay Compensation Register
    volatile uint32 RESERVED8[48];                                   //[0xF0018340...0xF00183FF] : reserved space
    volatile uint32 NCR2;                                            //[0xF0018400] : Node 2 Control Register
    volatile uint32 NSR2;                                            //[0xF0018404] : Node 2 Status Register
    volatile uint32 NIPR2;                                           //[0xF0018408] : Node 2 Interrupt Pointer Register
    volatile uint32 NPCR2;                                           //[0xF001840C] : Node 2 Port Control Register
    volatile uint32 NBTEVR2;                                         //[0xF0018410] : Node 2 Bit Timing Extended View Register
    volatile uint32 NECNT2;                                          //[0xF0018414] : Node 2 Error Counter Register
    volatile uint32 NFCR2;                                           //[0xF0018418] : Node 2 Frame Counter Register
    volatile uint32 NTCCR2;                                          //[0xF001841C] : Node 2 Timer Clock Control Register
    volatile uint32 NTRTR2;                                          //[0xF0018420] : Node 2 Timer Receive Timeout Register
    volatile uint32 NTATTR2;                                         //[0xF0018424] : Node 2 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR2;                                         //[0xF0018428] : Node 2 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR2;                                         //[0xF001842C] : Node 2 Timer C Transmit Trigger Register
    volatile uint32 RESERVED9[2];                                    //[0xF0018430...0xF0018437] : reserved space
    volatile uint32 FNBTR2;                                          //[0xF0018438] : Fast Node 2 Bit Timing Register
    volatile uint32 NTDCR2;                                          //[0xF001843C] : Node 2 Transmitter Delay Compensation Register
    volatile uint32 RESERVED10[48];                                  //[0xF0018440...0xF00184FF] : reserved space
    volatile uint32 NCR3;                                            //[0xF0018500] : Node 3 Control Register
    volatile uint32 NSR3;                                            //[0xF0018504] : Node 3 Status Register
    volatile uint32 NIPR3;                                           //[0xF0018508] : Node 3 Interrupt Pointer Register
    volatile uint32 NPCR3;                                           //[0xF001850C] : Node 3 Port Control Register
    volatile uint32 NBTEVR3;                                         //[0xF0018510] : Node 3 Bit Timing Extended View Register
    volatile uint32 NECNT3;                                          //[0xF0018514] : Node 3 Error Counter Register
    volatile uint32 NFCR3;                                           //[0xF0018518] : Node 3 Frame Counter Register
    volatile uint32 NTCCR3;                                          //[0xF001851C] : Node 3 Timer Clock Control Register
    volatile uint32 NTRTR3;                                          //[0xF0018520] : Node 3 Timer Receive Timeout Register
    volatile uint32 NTATTR3;                                         //[0xF0018524] : Node 3 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR3;                                         //[0xF0018528] : Node 3 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR3;                                         //[0xF001852C] : Node 3 Timer C Transmit Trigger Register
    volatile uint32 RESERVED11[2];                                   //[0xF0018530...0xF0018537] : reserved space
    volatile uint32 FNBTR3;                                          //[0xF0018538] : Fast Node 3 Bit Timing Register
    volatile uint32 NTDCR3;                                          //[0xF001853C] : Node 3 Transmitter Delay Compensation Register
    volatile uint32 RESERVED12[48];                                  //[0xF0018540...0xF00185FF] : reserved space
    volatile uint32 NCR4;                                            //[0xF0018600] : Node 4 Control Register
    volatile uint32 NSR4;                                            //[0xF0018604] : Node 4 Status Register
    volatile uint32 NIPR4;                                           //[0xF0018608] : Node 4 Interrupt Pointer Register
    volatile uint32 NPCR4;                                           //[0xF001860C] : Node 4 Port Control Register
    volatile uint32 NBTEVR4;                                         //[0xF0018610] : Node 4 Bit Timing Extended View Register
    volatile uint32 NECNT4;                                          //[0xF0018614] : Node 4 Error Counter Register
    volatile uint32 NFCR4;                                           //[0xF0018618] : Node 4 Frame Counter Register
    volatile uint32 NTCCR4;                                          //[0xF001861C] : Node 4 Timer Clock Control Register
    volatile uint32 NTRTR4;                                          //[0xF0018620] : Node 4 Timer Receive Timeout Register
    volatile uint32 NTATTR4;                                         //[0xF0018624] : Node 4 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR4;                                         //[0xF0018628] : Node 4 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR4;                                         //[0xF001862C] : Node 4 Timer C Transmit Trigger Register
    volatile uint32 RESERVED13[2];                                   //[0xF0018630...0xF0018637] : reserved space
    volatile uint32 FNBTR4;                                          //[0xF0018638] : Fast Node 4 Bit Timing Register
    volatile uint32 NTDCR4;                                          //[0xF001863C] : Node 4 Transmitter Delay Compensation Register
    volatile uint32 RESERVED14[624];                                 //[0xF0018640...0xF0018FFF] : reserved space
    rba_Reg_CAN_MsgObj_tst         MO[256];
} rba_Reg_CAN_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CAN_tst CAN              RBA_REG_ATTR_MEM_BSS_SECTION;

#define MOSTAT MOCTR
/*
 ***************************************************************************************************
 * USER DEFINED DECLARATIONS START HERE! (do not remove this comment)
 ***************************************************************************************************
*/

#define RBA_REG_CAN_BASE                RBA_REG_CAN_UL(0xF0004000)

/********* Module Control Registers ***********/

/* Clock Control Register */

#define RBA_REG_CAN_CLC_DISR      RBA_REG_CAN_UL(0x00000001)
#define RBA_REG_CAN_CLC_DISS      RBA_REG_CAN_UL(0x00000002)
#define RBA_REG_CAN_CLC_SPEN      RBA_REG_CAN_UL(0x00000004)
#define RBA_REG_CAN_CLC_EDIS      RBA_REG_CAN_UL(0x00000008)
#define RBA_REG_CAN_CLC_SBWE      RBA_REG_CAN_UL(0x00000010)

#define  RBA_REG_CAN_CLC_RESET       RBA_REG_CAN_UL(0x00000002)
#define  RBA_REG_CAN_CLC_ENABLE      RBA_REG_CAN_UL(0x00000008)

/* Fractional Divider Register */

#define RBA_REG_CAN_FDR_STEP        RBA_REG_CAN_UL(0x000003FF)
#define RBA_REG_CAN_FDR_SC           RBA_REG_CAN_UL(0x00003000)
#define RBA_REG_CAN_FDR_DM           RBA_REG_CAN_UL(0x0000C000)
#define RBA_REG_CAN_FDR_RESULT       RBA_REG_CAN_UL(0x03FF0000)
#define RBA_REG_CAN_FDR_SUSACK       RBA_REG_CAN_UL(0x10000000)
#define RBA_REG_CAN_FDR_SUSRES       RBA_REG_CAN_UL(0x20000000)
#define RBA_REG_CAN_FDR_ENHW         RBA_REG_CAN_UL(0x40000000)
#define RBA_REG_CAN_FDR_DISCLK       RBA_REG_CAN_UL(0x80000000)

/* Command Panel Registers */

#define RBA_REG_CAN_PANCTR_PANCMD      RBA_REG_CAN_UL(0x000000FF)
#define RBA_REG_CAN_PANCTR_BUSY        RBA_REG_CAN_UL(0x00000100)
#define RBA_REG_CAN_PANCTR_RBUSY       RBA_REG_CAN_UL(0x00002000)
#define RBA_REG_CAN_PANCTR_PANAR1      RBA_REG_CAN_UL(0x00FF0000)
#define RBA_REG_CAN_PANCTR_PANAR2      RBA_REG_CAN_UL(0xFF000000)

#define CAN_PANCTR_PANCMD_INIT                         RBA_REG_CAN_UL(0x00000001)
#define RBA_REG_CAN_PANCTR_PANCMD_STAT_ALLOC        RBA_REG_CAN_UL(0x00000002)
#define RBA_REG_CAN_PANCTR_PANCMD_DYNC_ALLOC        RBA_REG_CAN_UL(0x00000003)
#define RBA_REG_CAN_PANCTR_PANCMD_STAT_INS_BEF      RBA_REG_CAN_UL(0x00000004)
#define RBA_REG_CAN_PANCTR_PANCMD_DYNC_INS_BEF      RBA_REG_CAN_UL(0x00000005)
#define RBA_REG_CAN_PANCTR_PANCMD_STAT_INS_BEH      RBA_REG_CAN_UL(0x00000006)
#define RBA_REG_CAN_PANCTR_PANCMD_DYNC_INS_BEH      RBA_REG_CAN_UL(0x00000007)

/* Message Index Register*/

#define RBA_REG_CAN_MSID_INDEX          RBA_REG_CAN_UL(0x00000020)

/****** Node Specific Registers *************/

/* Node Control Register*/

#define RBA_REG_CAN_NCR_INIT        RBA_REG_CAN_UL(0x00000001)
#define RBA_REG_CAN_NCR_TRIE        RBA_REG_CAN_UL(0x00000002)
#define RBA_REG_CAN_NCR_LECIE       RBA_REG_CAN_UL(0x00000004)
#define RBA_REG_CAN_NCR_ALIE        RBA_REG_CAN_UL(0x00000008)
#define RBA_REG_CAN_NCR_CANDIS      RBA_REG_CAN_UL(0x00000010)
#define RBA_REG_CAN_NCR_CCE         RBA_REG_CAN_UL(0x00000040)
#define RBA_REG_CAN_NCR_CALM        RBA_REG_CAN_UL(0x00000080)
#define RBA_REG_CAN_NCR_SUSEN       RBA_REG_CAN_UL(0x00000100)
#define RBA_REG_CAN_NCR_FDEN        RBA_REG_CAN_UL(0x00000200)

/* Node Status Register */

#define RBA_REG_CAN_NSR_LEC         RBA_REG_CAN_UL(0x00000007)
#define RBA_REG_CAN_NSR_TXOK        RBA_REG_CAN_UL(0x00000008)
#define RBA_REG_CAN_NSR_RXOK        RBA_REG_CAN_UL(0x00000010)
#define RBA_REG_CAN_NSR_ALERT       RBA_REG_CAN_UL(0x00000020)
#define RBA_REG_CAN_NSR_EWRN        RBA_REG_CAN_UL(0x00000040)
#define RBA_REG_CAN_NSR_BOFF        RBA_REG_CAN_UL(0x00000080)
#define RBA_REG_CAN_NSR_LLE         RBA_REG_CAN_UL(0x00000100)
#define RBA_REG_CAN_NSR_LOE         RBA_REG_CAN_UL(0x00000200)
#define RBA_REG_CAN_NSR_SUSACK      RBA_REG_CAN_UL(0x00000400)
#define RBA_REG_CAN_NSR_RESI        RBA_REG_CAN_UL(0x00000800)
#define RBA_REG_CAN_NSR_FLEC        RBA_REG_CAN_UL(0x00001000)

#define RBA_REG_CAN_NSR_LEC_STUFF_ERR      RBA_REG_CAN_UL(0x00000001)
#define RBA_REG_CAN_NSR_LEC_FORM_ERR       RBA_REG_CAN_UL(0x00000002)
#define RBA_REG_CAN_NSR_LEC_ACK_ERR        RBA_REG_CAN_UL(0x00000003)
#define RBA_REG_CAN_NSR_LEC_BIT1_ERR       RBA_REG_CAN_UL(0x00000004)
#define RBA_REG_CAN_NSR_LEC_BIT0_ERR       RBA_REG_CAN_UL(0x00000005)
#define RBA_REG_CAN_NSR_LEC_CRC_ERR        RBA_REG_CAN_UL(0x00000006)

/* Node Interrupt Pointer Register */

#define RBA_REG_CAN_NIPR_ALINP       RBA_REG_CAN_UL(0x0000000F)
#define RBA_REG_CAN_NIPR_LECINP      RBA_REG_CAN_UL(0x000000F0)
#define RBA_REG_CAN_NIPR_TRINP       RBA_REG_CAN_UL(0x00000F00)
#define RBA_REG_CAN_NIPR_CFCINP      RBA_REG_CAN_UL(0x0000F000)

/* Node Port Control Register */

#define RBA_REG_CAN_NPCR_RXSEL      RBA_REG_CAN_UL(0x00000007)
#define RBA_REG_CAN_NPCR_LBM        RBA_REG_CAN_UL(0x00000100)

/* Node Bit Timing Register */

#define RBA_REG_CAN_NBTEVR_BRP        RBA_REG_CAN_UL(0x0000003F)
#define RBA_REG_CAN_NBTEVR_SJW        RBA_REG_CAN_UL(0x00000F00)
#define RBA_REG_CAN_NBTEVR_TSEG1      RBA_REG_CAN_UL(0x0FC00000)
#define RBA_REG_CAN_NBTEVR_TSEG2      RBA_REG_CAN_UL(0x001F0000)
#define RBA_REG_CAN_NBTEVR_DIV8       RBA_REG_CAN_UL(0x00008000)

/* Node Error Counter Register */

#define RBA_REG_CAN_NECNT_REC       RBA_REG_CAN_UL(0x000000FF)
#define RBA_REG_CAN_NECNT_TEC       RBA_REG_CAN_UL(0x0000FF00)
#define RBA_REG_CAN_NECNT_EWRNVL    RBA_REG_CAN_UL(0x00FF0000)
#define RBA_REG_CAN_NECNT_LETD      RBA_REG_CAN_UL(0x01000000)
#define RBA_REG_CAN_NECNT_LEINC     RBA_REG_CAN_UL(0x02000000)

 /* Node Frame Counter Register */

#define RBA_REG_CAN_NFCR_CFC        RBA_REG_CAN_UL(0x0000FFFF)
#define RBA_REG_CAN_NFCR_CFSEL      RBA_REG_CAN_UL(0x00070000)
#define RBA_REG_CAN_NFCR_CFMOD      RBA_REG_CAN_UL(0x00180000)
#define RBA_REG_CAN_NFCR_CFCIE      RBA_REG_CAN_UL(0x00400000)
#define RBA_REG_CAN_NFCR_CFCOV      RBA_REG_CAN_UL(0x00800000)

/* FNBTRx */

#define RBA_REG_CAN_FNBTR_FBRP      RBA_REG_CAN_UL(0x0000003F)
#define RBA_REG_CAN_FNBTR_FSJW      RBA_REG_CAN_UL(0x000000C0)
#define RBA_REG_CAN_FNBTR_FTSEG1    RBA_REG_CAN_UL(0x00000F00)
#define RBA_REG_CAN_FNBTR_FTSEG2    RBA_REG_CAN_UL(0x00007000)

/* NTDCRx */

#define RBA_REG_CAN_NTDCR_TDCV      RBA_REG_CAN_UL(0x0000001F)
#define RBA_REG_CAN_NTDCR_TDCO      RBA_REG_CAN_UL(0x00000F00)
#define RBA_REG_CAN_NTDCR_TDC       RBA_REG_CAN_UL(0x00008000)

/******** Message Object Registers ****************/

/* Message Object Control Register */

  /* To set a bit use #define with _WR */
  /* To Reset particular bit use without _WR #defines */

#define RBA_REG_CAN_MOCTR_RXPND     RBA_REG_CAN_UL(0x00000001)
#define RBA_REG_CAN_MOCTR_TXPND     RBA_REG_CAN_UL(0x00000002)
#define RBA_REG_CAN_MOCTR_RXUPD     RBA_REG_CAN_UL(0x00000004)
#define RBA_REG_CAN_MOCTR_NEWDAT    RBA_REG_CAN_UL(0x00000008)
#define RBA_REG_CAN_MOCTR_MSGLST    RBA_REG_CAN_UL(0x00000010)
#define RBA_REG_CAN_MOCTR_MSGVAL    RBA_REG_CAN_UL(0x00000020)
#define RBA_REG_CAN_MOCTR_RTSEL     RBA_REG_CAN_UL(0x00000040)
#define RBA_REG_CAN_MOCTR_RXEN      RBA_REG_CAN_UL(0x00000080)
#define RBA_REG_CAN_MOCTR_TXRQ      RBA_REG_CAN_UL(0x00000100)
#define RBA_REG_CAN_MOCTR_TXEN0     RBA_REG_CAN_UL(0x00000200)
#define RBA_REG_CAN_MOCTR_TXEN1     RBA_REG_CAN_UL(0x00000400)
#define RBA_REG_CAN_MOCTR_DIR       RBA_REG_CAN_UL(0x00000800)
#define RBA_REG_CAN_MOCTR_LIST      RBA_REG_CAN_UL(0x0000F000)

#define RBA_REG_CAN_MOCTR_RXPND_SET     RBA_REG_CAN_UL(0x00010000)
#define RBA_REG_CAN_MOCTR_TXPND_SET     RBA_REG_CAN_UL(0x00020000)
#define RBA_REG_CAN_MOCTR_RXUPD_SET     RBA_REG_CAN_UL(0x00040000)
#define RBA_REG_CAN_MOCTR_NEWDAT_SET    RBA_REG_CAN_UL(0x00080000)
#define RBA_REG_CAN_MOCTR_MSGLST_SET    RBA_REG_CAN_UL(0x00100000)
#define RBA_REG_CAN_MOCTR_MSGVAL_SET    RBA_REG_CAN_UL(0x00200000)
#define RBA_REG_CAN_MOCTR_RTSEL_SET     RBA_REG_CAN_UL(0x00400000)
#define RBA_REG_CAN_MOCTR_RXEN_SET      RBA_REG_CAN_UL(0x00800000)
#define RBA_REG_CAN_MOCTR_TXRQ_SET      RBA_REG_CAN_UL(0x01000000)
#define RBA_REG_CAN_MOCTR_TXEN0_SET     RBA_REG_CAN_UL(0x02000000)
#define RBA_REG_CAN_MOCTR_TXEN1_SET     RBA_REG_CAN_UL(0x04000000)
#define RBA_REG_CAN_MOCTR_DIR_SET       RBA_REG_CAN_UL(0x08000000)

/* Message Data low Register */

#define RBA_REG_CAN_EMOxDATAy_DB0      RBA_REG_CAN_UL(0x000000FF)
#define RBA_REG_CAN_EMOxDATAy_DB1      RBA_REG_CAN_UL(0x0000FF00)
#define RBA_REG_CAN_EMOxDATAy_DB2      RBA_REG_CAN_UL(0x00FF0000)
#define RBA_REG_CAN_EMOxDATAy_DB3      RBA_REG_CAN_UL(0xFF000000)

/* Compatibility macros */

/* Node Bit Timing Register */

#define RBA_REG_CAN_NBTR_BRP        RBA_REG_CAN_UL(0x0000003F)
#define RBA_REG_CAN_NBTR_SJW        RBA_REG_CAN_UL(0x000000C0)
#define RBA_REG_CAN_NBTR_TSEG1      RBA_REG_CAN_UL(0x00000F00)
#define RBA_REG_CAN_NBTR_TSEG2      RBA_REG_CAN_UL(0x00007000)
#define RBA_REG_CAN_NBTR_DIV8       RBA_REG_CAN_UL(0x00008000)

/* Message Object Interrupt Pointer Register */

#define RBA_REG_CAN_MOIPR_RXINP     RBA_REG_CAN_UL(0x0000000F)
#define RBA_REG_CAN_MOIPR_TXINP     RBA_REG_CAN_UL(0x000000F0)
#define RBA_REG_CAN_MOIPR_MPN       RBA_REG_CAN_UL(0x0000FF00)
#define RBA_REG_CAN_MOIPR_CFCVAL    RBA_REG_CAN_UL(0xFFFF0000)

/* Message Object Function Control Register */

#define RBA_REG_CAN_MOFCR_MMC       RBA_REG_CAN_UL(0x0000000F)
#define RBA_REG_CAN_MOFCR_GDFS      RBA_REG_CAN_UL(0x00000100)
#define RBA_REG_CAN_MOFCR_IDC       RBA_REG_CAN_UL(0x00000200)
#define RBA_REG_CAN_MOFCR_DLCC      RBA_REG_CAN_UL(0x00000400)
#define RBA_REG_CAN_MOFCR_DATC      RBA_REG_CAN_UL(0x00000800)
#define RBA_REG_CAN_MOFCR_RXIE      RBA_REG_CAN_UL(0x00010000)
#define RBA_REG_CAN_MOFCR_TXIE      RBA_REG_CAN_UL(0x00020000)
#define RBA_REG_CAN_MOFCR_OVIE      RBA_REG_CAN_UL(0x00040000)
#define RBA_REG_CAN_MOFCR_FRRENB    RBA_REG_CAN_UL(0x00100000)
#define RBA_REG_CAN_MOFCR_RMM       RBA_REG_CAN_UL(0x00200000)
#define RBA_REG_CAN_MOFCR_SDT       RBA_REG_CAN_UL(0x00400000)
#define RBA_REG_CAN_MOFCR_STT       RBA_REG_CAN_UL(0x00800000)
#define RBA_REG_CAN_MOFCR_DLC       RBA_REG_CAN_UL(0x0F000000)
#define RBA_REG_CAN_MOFCR_MSC       RBA_REG_CAN_UL(0xF0000000)

/* Message Object FIFO/Gateway Pointer Register   */

#define RBA_REG_CAN_MOGPR_BOT       RBA_REG_CAN_UL(0x000000FF)
#define RBA_REG_CAN_MOGPR_TOP       RBA_REG_CAN_UL(0x0000FF00)
#define RBA_REG_CAN_MOGPR_CUR       RBA_REG_CAN_UL(0x00FF0000)
#define RBA_REG_CAN_MOGPR_SEL       RBA_REG_CAN_UL(0xFF000000)

/* Message Object Acceptance Mask Register */

#define RBA_REG_CAN_MOAMR_AM        RBA_REG_CAN_UL(0x1FFFFFFF)
#define RBA_REG_CAN_MOAMR_MIDE      RBA_REG_CAN_UL(0x20000000)

 /* Message Object Arbitration Register */

#define RBA_REG_CAN_MOAR_ID         RBA_REG_CAN_UL(0x1FFFFFFF)
#define RBA_REG_CAN_MOAR_IDE_EXD    RBA_REG_CAN_UL(0x20000000)
#define RBA_REG_CAN_MOAR_PRI        RBA_REG_CAN_UL(0xC0000000)

/* Message Data low Register */

#define RBA_REG_CAN_MODATA_DB0      RBA_REG_CAN_UL(0x000000FF)
#define RBA_REG_CAN_MODATA_DB1      RBA_REG_CAN_UL(0x0000FF00)
#define RBA_REG_CAN_MODATA_DB2      RBA_REG_CAN_UL(0x00FF0000)
#define RBA_REG_CAN_MODATA_DB3      RBA_REG_CAN_UL(0xFF000000)

/* Message Data High Register */

#define RBA_REG_CAN_MODATA_DB4      RBA_REG_CAN_UL(0x000000FF)
#define RBA_REG_CAN_MODATA_DB5      RBA_REG_CAN_UL(0x0000FF00)
#define RBA_REG_CAN_MODATA_DB6      RBA_REG_CAN_UL(0x00FF0000)
#define RBA_REG_CAN_MODATA_DB7      RBA_REG_CAN_UL(0xFF000000)

/* End of compatibility */

/*
 ***************************************************************************************************
 * USER DEFINED DECLARATIONS END HERE! (do not remove this comment)
 ***************************************************************************************************
*/

/*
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

/* RBA_REG_CAN_CLC_DISR (RW) */
#define RBA_REG_CAN_CLC_DISR_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_CLC_DISR_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_CLC_DISS (RH) */
#define RBA_REG_CAN_CLC_DISS_POS                                           RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_CLC_DISS_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_CLC_EDIS (RW) */
#define RBA_REG_CAN_CLC_EDIS_POS                                           RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_CLC_EDIS_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ID_MOD_REV (R) */
#define RBA_REG_CAN_ID_MODREV_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_ID_MODREV_LEN                                          RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_ID_MOD_TYPE (R) */
#define RBA_REG_CAN_ID_MODTYPE_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_ID_MODTYPE_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_ID_MOD_NUMBER (R) */
#define RBA_REG_CAN_ID_MODNUMBER_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_ID_MODNUMBER_LEN                                       RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_FDR_STEP (RW) */
#define RBA_REG_CAN_FDR_STEP_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_FDR_STEP_LEN                                           RBA_REG_CAN_UL(10)

/* RBA_REG_CAN_FDR_DM (RW) */
#define RBA_REG_CAN_FDR_DM_POS                                             RBA_REG_CAN_UL(14)
#define RBA_REG_CAN_FDR_DM_LEN                                             RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_OCS_TGS (RW) */
#define RBA_REG_CAN_OCS_TGS_POS                                            RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_OCS_TGS_LEN                                            RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_OCS_TGB (RW) */
#define RBA_REG_CAN_OCS_TGB_POS                                            RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_OCS_TGB_LEN                                            RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_OCS_TG_P (W) */
#define RBA_REG_CAN_OCS_TG_P_POS                                           RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_OCS_TG_P_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_OCS_SUS (RW) */
#define RBA_REG_CAN_OCS_SUS_POS                                            RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_OCS_SUS_LEN                                            RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_OCS_SUS_P (W) */
#define RBA_REG_CAN_OCS_SUS_P_POS                                          RBA_REG_CAN_UL(28)
#define RBA_REG_CAN_OCS_SUS_P_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_OCS_SUSSTA (RH) */
#define RBA_REG_CAN_OCS_SUSSTA_POS                                         RBA_REG_CAN_UL(29)
#define RBA_REG_CAN_OCS_SUSSTA_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_KRSTCLR_CLR (W) */
#define RBA_REG_CAN_KRSTCLR_CLR_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_KRSTCLR_CLR_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_KRST1_RST (RWH) */
#define RBA_REG_CAN_KRST1_RST_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_KRST1_RST_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_KRST0_RST (RWH) */
#define RBA_REG_CAN_KRST0_RST_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_KRST0_RST_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_KRST0_RSTSTAT (RW) */
#define RBA_REG_CAN_KRST0_RSTSTAT_POS                                      RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_KRST0_RSTSTAT_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN0 (RW) */
#define RBA_REG_CAN_ACCEN0_EN0_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_ACCEN0_EN0_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN1 (RW) */
#define RBA_REG_CAN_ACCEN0_EN1_POS                                         RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_ACCEN0_EN1_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN2 (RW) */
#define RBA_REG_CAN_ACCEN0_EN2_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_ACCEN0_EN2_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN3 (RW) */
#define RBA_REG_CAN_ACCEN0_EN3_POS                                         RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_ACCEN0_EN3_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN4 (RW) */
#define RBA_REG_CAN_ACCEN0_EN4_POS                                         RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_ACCEN0_EN4_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN5 (RW) */
#define RBA_REG_CAN_ACCEN0_EN5_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_ACCEN0_EN5_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN6 (RW) */
#define RBA_REG_CAN_ACCEN0_EN6_POS                                         RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_ACCEN0_EN6_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN7 (RW) */
#define RBA_REG_CAN_ACCEN0_EN7_POS                                         RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_ACCEN0_EN7_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN8 (RW) */
#define RBA_REG_CAN_ACCEN0_EN8_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_ACCEN0_EN8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN9 (RW) */
#define RBA_REG_CAN_ACCEN0_EN9_POS                                         RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_ACCEN0_EN9_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN10 (RW) */
#define RBA_REG_CAN_ACCEN0_EN10_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_ACCEN0_EN10_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN11 (RW) */
#define RBA_REG_CAN_ACCEN0_EN11_POS                                        RBA_REG_CAN_UL(11)
#define RBA_REG_CAN_ACCEN0_EN11_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN12 (RW) */
#define RBA_REG_CAN_ACCEN0_EN12_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_ACCEN0_EN12_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN13 (RW) */
#define RBA_REG_CAN_ACCEN0_EN13_POS                                        RBA_REG_CAN_UL(13)
#define RBA_REG_CAN_ACCEN0_EN13_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN14 (RW) */
#define RBA_REG_CAN_ACCEN0_EN14_POS                                        RBA_REG_CAN_UL(14)
#define RBA_REG_CAN_ACCEN0_EN14_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN15 (RW) */
#define RBA_REG_CAN_ACCEN0_EN15_POS                                        RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_ACCEN0_EN15_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN16 (RW) */
#define RBA_REG_CAN_ACCEN0_EN16_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_ACCEN0_EN16_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN17 (RW) */
#define RBA_REG_CAN_ACCEN0_EN17_POS                                        RBA_REG_CAN_UL(17)
#define RBA_REG_CAN_ACCEN0_EN17_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN18 (RW) */
#define RBA_REG_CAN_ACCEN0_EN18_POS                                        RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_ACCEN0_EN18_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN19 (RW) */
#define RBA_REG_CAN_ACCEN0_EN19_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_ACCEN0_EN19_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN20 (RW) */
#define RBA_REG_CAN_ACCEN0_EN20_POS                                        RBA_REG_CAN_UL(20)
#define RBA_REG_CAN_ACCEN0_EN20_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN21 (RW) */
#define RBA_REG_CAN_ACCEN0_EN21_POS                                        RBA_REG_CAN_UL(21)
#define RBA_REG_CAN_ACCEN0_EN21_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN22 (RW) */
#define RBA_REG_CAN_ACCEN0_EN22_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_ACCEN0_EN22_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN23 (RW) */
#define RBA_REG_CAN_ACCEN0_EN23_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_ACCEN0_EN23_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN24 (RW) */
#define RBA_REG_CAN_ACCEN0_EN24_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_ACCEN0_EN24_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN25 (RW) */
#define RBA_REG_CAN_ACCEN0_EN25_POS                                        RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_ACCEN0_EN25_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN26 (RW) */
#define RBA_REG_CAN_ACCEN0_EN26_POS                                        RBA_REG_CAN_UL(26)
#define RBA_REG_CAN_ACCEN0_EN26_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN27 (RW) */
#define RBA_REG_CAN_ACCEN0_EN27_POS                                        RBA_REG_CAN_UL(27)
#define RBA_REG_CAN_ACCEN0_EN27_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN28 (RW) */
#define RBA_REG_CAN_ACCEN0_EN28_POS                                        RBA_REG_CAN_UL(28)
#define RBA_REG_CAN_ACCEN0_EN28_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN29 (RW) */
#define RBA_REG_CAN_ACCEN0_EN29_POS                                        RBA_REG_CAN_UL(29)
#define RBA_REG_CAN_ACCEN0_EN29_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN30 (RW) */
#define RBA_REG_CAN_ACCEN0_EN30_POS                                        RBA_REG_CAN_UL(30)
#define RBA_REG_CAN_ACCEN0_EN30_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN31 (RW) */
#define RBA_REG_CAN_ACCEN0_EN31_POS                                        RBA_REG_CAN_UL(31)
#define RBA_REG_CAN_ACCEN0_EN31_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_LISTx_BEGIN (RH) */
#define RBA_REG_CAN_LISTx_BEGIN_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_LISTx_BEGIN_LEN                                        RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_LISTx_END (RH) */
#define RBA_REG_CAN_LISTx_END_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_LISTx_END_LEN                                          RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_LISTx_SIZE (RH) */
#define RBA_REG_CAN_LISTx_SIZE_POS                                         RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_LISTx_SIZE_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_LISTx_EMPTY (RH) */
#define RBA_REG_CAN_LISTx_EMPTY_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_LISTx_EMPTY_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MSPNDx_PND (RWH) */
#define RBA_REG_CAN_MSPNDx_PND_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MSPNDx_PND_LEN                                         RBA_REG_CAN_UL(32)

/* RBA_REG_CAN_MSIDx_INDEX (RH) */
#define RBA_REG_CAN_MSIDx_INDEX_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MSIDx_INDEX_LEN                                        RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_MSIMASK_IM (RW) */
#define RBA_REG_CAN_MSIMASK_IM_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MSIMASK_IM_LEN                                         RBA_REG_CAN_UL(32)

/* RBA_REG_CAN_PANCTR_PANCMD (RWH) */
#define RBA_REG_CAN_PANCTR_PANCMD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_PANCTR_PANCMD_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_PANCTR_BUSY (RH) */
#define RBA_REG_CAN_PANCTR_BUSY_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_PANCTR_BUSY_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_PANCTR_RBUSY (RH) */
#define RBA_REG_CAN_PANCTR_RBUSY_POS                                       RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_PANCTR_RBUSY_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_PANCTR_PANAR1 (RWH) */
#define RBA_REG_CAN_PANCTR_PANAR1_POS                                      RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_PANCTR_PANAR1_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_PANCTR_PANAR2 (RWH) */
#define RBA_REG_CAN_PANCTR_PANAR2_POS                                      RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_PANCTR_PANAR2_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MCR_CLKSEL (RW) */
#define RBA_REG_CAN_MCR_CLKSEL_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MCR_CLKSEL_LEN                                         RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_MCR_MPSEL (RW) */
#define RBA_REG_CAN_MCR_MPSEL_POS                                          RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_MCR_MPSEL_LEN                                          RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_MITR_IT (W) */
#define RBA_REG_CAN_MITR_IT_POS                                            RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MITR_IT_LEN                                            RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_MECR_TH (RW) */
#define RBA_REG_CAN_MECR_TH_POS                                            RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MECR_TH_LEN                                            RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_MECR_INP (RW) */
#define RBA_REG_CAN_MECR_INP_POS                                           RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_MECR_INP_LEN                                           RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_MECR_NODE (RW) */
#define RBA_REG_CAN_MECR_NODE_POS                                          RBA_REG_CAN_UL(20)
#define RBA_REG_CAN_MECR_NODE_LEN                                          RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_MECR_ANYED (RW) */
#define RBA_REG_CAN_MECR_ANYED_POS                                         RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_MECR_ANYED_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MECR_CAPEIE (RW) */
#define RBA_REG_CAN_MECR_CAPEIE_POS                                        RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_MECR_CAPEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MECR_DEPTH (RW) */
#define RBA_REG_CAN_MECR_DEPTH_POS                                         RBA_REG_CAN_UL(27)
#define RBA_REG_CAN_MECR_DEPTH_LEN                                         RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_MECR_SOF (RW) */
#define RBA_REG_CAN_MECR_SOF_POS                                           RBA_REG_CAN_UL(30)
#define RBA_REG_CAN_MECR_SOF_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MESTAT_CAPT (RH) */
#define RBA_REG_CAN_MESTAT_CAPT_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MESTAT_CAPT_LEN                                        RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_MESTAT_CAPRED (RH) */
#define RBA_REG_CAN_MESTAT_CAPRED_POS                                      RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_MESTAT_CAPRED_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MESTAT_CAPE (RWH) */
#define RBA_REG_CAN_MESTAT_CAPE_POS                                        RBA_REG_CAN_UL(17)
#define RBA_REG_CAN_MESTAT_CAPE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_INIT (RWH) */
#define RBA_REG_CAN_NCRx_INIT_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NCRx_INIT_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_TRIE (RW) */
#define RBA_REG_CAN_NCRx_TRIE_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_NCRx_TRIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_LECIE (RW) */
#define RBA_REG_CAN_NCRx_LECIE_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_NCRx_LECIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_ALIE (RW) */
#define RBA_REG_CAN_NCRx_ALIE_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NCRx_ALIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_CANDIS (RW) */
#define RBA_REG_CAN_NCRx_CANDIS_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NCRx_CANDIS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_TXDIS (RW) */
#define RBA_REG_CAN_NCRx_TXDIS_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NCRx_TXDIS_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_CCE (RW) */
#define RBA_REG_CAN_NCRx_CCE_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NCRx_CCE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_CALM (RW) */
#define RBA_REG_CAN_NCRx_CALM_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NCRx_CALM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_SUSEN (RW) */
#define RBA_REG_CAN_NCRx_SUSEN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NCRx_SUSEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_FDEN (RW) */
#define RBA_REG_CAN_NCRx_FDEN_POS                                          RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NCRx_FDEN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_LEC (RWH) */
#define RBA_REG_CAN_NSRx_LEC_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NSRx_LEC_LEN                                           RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NSRx_TXOK (RWH) */
#define RBA_REG_CAN_NSRx_TXOK_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NSRx_TXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_RXOK (RWH) */
#define RBA_REG_CAN_NSRx_RXOK_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NSRx_RXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_ALERT (RWH) */
#define RBA_REG_CAN_NSRx_ALERT_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NSRx_ALERT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_EWRN (RH) */
#define RBA_REG_CAN_NSRx_EWRN_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NSRx_EWRN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_BOFF (RH) */
#define RBA_REG_CAN_NSRx_BOFF_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NSRx_BOFF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_LLE (RWH) */
#define RBA_REG_CAN_NSRx_LLE_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NSRx_LLE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_LOE (RWH) */
#define RBA_REG_CAN_NSRx_LOE_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NSRx_LOE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_SUSACK (RH) */
#define RBA_REG_CAN_NSRx_SUSACK_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_NSRx_SUSACK_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_RESI (RH) */
#define RBA_REG_CAN_NSRx_RESI_POS                                          RBA_REG_CAN_UL(11)
#define RBA_REG_CAN_NSRx_RESI_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_FLEC (RWH) */
#define RBA_REG_CAN_NSRx_FLEC_POS                                          RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NSRx_FLEC_LEN                                          RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NIPRx_ALINP (RW) */
#define RBA_REG_CAN_NIPRx_ALINP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NIPRx_ALINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPRx_LECINP (RW) */
#define RBA_REG_CAN_NIPRx_LECINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NIPRx_LECINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPRx_TRINP (RW) */
#define RBA_REG_CAN_NIPRx_TRINP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NIPRx_TRINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPRx_CFCINP (RW) */
#define RBA_REG_CAN_NIPRx_CFCINP_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NIPRx_CFCINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPRx_TEINP (RW) */
#define RBA_REG_CAN_NIPRx_TEINP_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NIPRx_TEINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NPCRx_RXSEL (RW) */
#define RBA_REG_CAN_NPCRx_RXSEL_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NPCRx_RXSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NPCRx_LBM (RW) */
#define RBA_REG_CAN_NPCRx_LBM_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NPCRx_LBM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTEVRx_BRP (RW) */
#define RBA_REG_CAN_NBTEVRx_BRP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NBTEVRx_BRP_LEN                                        RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NBTEVRx_SJW (RW) */
#define RBA_REG_CAN_NBTEVRx_SJW_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NBTEVRx_SJW_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NBTEVRx_DIV8 (RW) */
#define RBA_REG_CAN_NBTEVRx_DIV8_POS                                       RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NBTEVRx_DIV8_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTEVRx_TSEG2 (RW) */
#define RBA_REG_CAN_NBTEVRx_TSEG2_POS                                      RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NBTEVRx_TSEG2_LEN                                      RBA_REG_CAN_UL(5)

/* RBA_REG_CAN_NBTEVRx_TSEG1 (RW) */
#define RBA_REG_CAN_NBTEVRx_TSEG1_POS                                      RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NBTEVRx_TSEG1_LEN                                      RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NECNTx_REC (RWH) */
#define RBA_REG_CAN_NECNTx_REC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NECNTx_REC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNTx_TEC (RWH) */
#define RBA_REG_CAN_NECNTx_TEC_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NECNTx_TEC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNTx_EWRNLVL (RW) */
#define RBA_REG_CAN_NECNTx_EWRNLVL_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NECNTx_EWRNLVL_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNTx_LETD (RH) */
#define RBA_REG_CAN_NECNTx_LETD_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NECNTx_LETD_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNTx_LEINC (RH) */
#define RBA_REG_CAN_NECNTx_LEINC_POS                                       RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_NECNTx_LEINC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCRx_CFC (RWH) */
#define RBA_REG_CAN_NFCRx_CFC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NFCRx_CFC_LEN                                          RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NFCRx_CFSEL (RW) */
#define RBA_REG_CAN_NFCRx_CFSEL_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NFCRx_CFSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NFCRx_CFMOD (RW) */
#define RBA_REG_CAN_NFCRx_CFMOD_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_NFCRx_CFMOD_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NFCRx_CFCIE (RW) */
#define RBA_REG_CAN_NFCRx_CFCIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NFCRx_CFCIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCRx_CFCOV (RWH) */
#define RBA_REG_CAN_NFCRx_CFCOV_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NFCRx_CFCOV_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCCRx_TPSC (RW) */
#define RBA_REG_CAN_NTCCRx_TPSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTCCRx_TPSC_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTCCRx_TRIGSRC (RW) */
#define RBA_REG_CAN_NTCCRx_TRIGSRC_POS                                     RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_NTCCRx_TRIGSRC_LEN                                     RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTRTRx_RELOAD (RW) */
#define RBA_REG_CAN_NTRTRx_RELOAD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTRTRx_RELOAD_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTRTRx_TEIE (RW) */
#define RBA_REG_CAN_NTRTRx_TEIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NTRTRx_TEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTRTRx_TE (RWH) */
#define RBA_REG_CAN_NTRTRx_TE_POS                                          RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NTRTRx_TE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTATTRx_RELOAD (RW) */
#define RBA_REG_CAN_NTATTRx_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTATTRx_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTATTRx_TXMO (RW) */
#define RBA_REG_CAN_NTATTRx_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTATTRx_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTATTRx_STRT (RW) */
#define RBA_REG_CAN_NTATTRx_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTATTRx_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTBTTRx_RELOAD (RW) */
#define RBA_REG_CAN_NTBTTRx_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTBTTRx_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTBTTRx_TXMO (RW) */
#define RBA_REG_CAN_NTBTTRx_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTBTTRx_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTBTTRx_STRT (RW) */
#define RBA_REG_CAN_NTBTTRx_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTBTTRx_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCTTRx_RELOAD (RW) */
#define RBA_REG_CAN_NTCTTRx_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTCTTRx_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTCTTRx_TXMO (RW) */
#define RBA_REG_CAN_NTCTTRx_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTCTTRx_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTCTTRx_STRT (RW) */
#define RBA_REG_CAN_NTCTTRx_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTCTTRx_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_FNBTRx_FBRP (RW) */
#define RBA_REG_CAN_FNBTRx_FBRP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_FNBTRx_FBRP_LEN                                        RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_FNBTRx_FSJW (RW) */
#define RBA_REG_CAN_FNBTRx_FSJW_POS                                        RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_FNBTRx_FSJW_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_FNBTRx_FTSEG1 (RW) */
#define RBA_REG_CAN_FNBTRx_FTSEG1_POS                                      RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_FNBTRx_FTSEG1_LEN                                      RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_FNBTRx_FTSEG2 (RW) */
#define RBA_REG_CAN_FNBTRx_FTSEG2_POS                                      RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_FNBTRx_FTSEG2_LEN                                      RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTDCRx_TDCV (R) */
#define RBA_REG_CAN_NTDCRx_TDCV_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTDCRx_TDCV_LEN                                        RBA_REG_CAN_UL(5)

/* RBA_REG_CAN_NTDCRx_TDCO (RW) */
#define RBA_REG_CAN_NTDCRx_TDCO_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTDCRx_TDCO_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTDCRx_TDC (RW) */
#define RBA_REG_CAN_NTDCRx_TDC_POS                                         RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NTDCRx_TDC_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_EMOxDATAy_DB0 (RWH) */
#define RBA_REG_CAN_EMOxDATAy_DB0_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_EMOxDATAy_DB0_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_EMOxDATAy_DB1 (RWH) */
#define RBA_REG_CAN_EMOxDATAy_DB1_POS                                      RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_EMOxDATAy_DB1_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_EMOxDATAy_DB2 (RWH) */
#define RBA_REG_CAN_EMOxDATAy_DB2_POS                                      RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_EMOxDATAy_DB2_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_EMOxDATAy_DB3 (RWH) */
#define RBA_REG_CAN_EMOxDATAy_DB3_POS                                      RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_EMOxDATAy_DB3_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MOSTATx_RXPND (RH) */
#define RBA_REG_CAN_MOSTATx_RXPND_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MOSTATx_RXPND_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_TXPND (RH) */
#define RBA_REG_CAN_MOSTATx_TXPND_POS                                      RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_MOSTATx_TXPND_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_RXUPD (RH) */
#define RBA_REG_CAN_MOSTATx_RXUPD_POS                                      RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_MOSTATx_RXUPD_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_NEWDAT (RH) */
#define RBA_REG_CAN_MOSTATx_NEWDAT_POS                                     RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_MOSTATx_NEWDAT_LEN                                     RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_MSGLST (RH) */
#define RBA_REG_CAN_MOSTATx_MSGLST_POS                                     RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_MOSTATx_MSGLST_LEN                                     RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_MSGVAL (RH) */
#define RBA_REG_CAN_MOSTATx_MSGVAL_POS                                     RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_MOSTATx_MSGVAL_LEN                                     RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_RTSEL (RH) */
#define RBA_REG_CAN_MOSTATx_RTSEL_POS                                      RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_MOSTATx_RTSEL_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_RXEN (RH) */
#define RBA_REG_CAN_MOSTATx_RXEN_POS                                       RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_MOSTATx_RXEN_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_TXRQ (RH) */
#define RBA_REG_CAN_MOSTATx_TXRQ_POS                                       RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_MOSTATx_TXRQ_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_TXEN0 (RH) */
#define RBA_REG_CAN_MOSTATx_TXEN0_POS                                      RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_MOSTATx_TXEN0_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_TXEN1 (RH) */
#define RBA_REG_CAN_MOSTATx_TXEN1_POS                                      RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_MOSTATx_TXEN1_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_DIR (RH) */
#define RBA_REG_CAN_MOSTATx_DIR_POS                                        RBA_REG_CAN_UL(11)
#define RBA_REG_CAN_MOSTATx_DIR_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOSTATx_LIST (RH) */
#define RBA_REG_CAN_MOSTATx_LIST_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_MOSTATx_LIST_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_MOSTATx_PPREV (RH) */
#define RBA_REG_CAN_MOSTATx_PPREV_POS                                      RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_MOSTATx_PPREV_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MOSTATx_PNEXT (RH) */
#define RBA_REG_CAN_MOSTATx_PNEXT_POS                                      RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_MOSTATx_PNEXT_LEN                                      RBA_REG_CAN_UL(8)

/* Compatibility macros */
/* RBA_REG_CAN_NBTRx_BRP (rw) */
#define RBA_REG_CAN_NBTRx_BRP_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NBTRx_BRP_LEN                                          RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NBTRx_SJW (rw) */
#define RBA_REG_CAN_NBTRx_SJW_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NBTRx_SJW_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NBTRx_TSEG1 (rw) */
#define RBA_REG_CAN_NBTRx_TSEG1_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NBTRx_TSEG1_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NBTRx_TSEG2 (rw) */
#define RBA_REG_CAN_NBTRx_TSEG2_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NBTRx_TSEG2_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NBTRx_DIV8 (rw) */
#define RBA_REG_CAN_NBTRx_DIV8_POS                                         RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NBTRx_DIV8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTRx_FTX (rw) */
#define RBA_REG_CAN_NBTRx_FTX_POS                                          RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NBTRx_FTX_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_MMC (RW) */
#define RBA_REG_CAN_MOFCRx_MMC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MOFCRx_MMC_LEN                                         RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_MOFCRx_RXTOE (RW) */
#define RBA_REG_CAN_MOFCRx_RXTOE_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_MOFCRx_RXTOE_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_GDFS (RW) */
#define RBA_REG_CAN_MOFCRx_GDFS_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_MOFCRx_GDFS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_IDC (RW) */
#define RBA_REG_CAN_MOFCRx_IDC_POS                                         RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_MOFCRx_IDC_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_DLCC (RW) */
#define RBA_REG_CAN_MOFCRx_DLCC_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_MOFCRx_DLCC_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_DATC (RW) */
#define RBA_REG_CAN_MOFCRx_DATC_POS                                        RBA_REG_CAN_UL(11)
#define RBA_REG_CAN_MOFCRx_DATC_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_RXIE (RW) */
#define RBA_REG_CAN_MOFCRx_RXIE_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_MOFCRx_RXIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_TXIE (RW) */
#define RBA_REG_CAN_MOFCRx_TXIE_POS                                        RBA_REG_CAN_UL(17)
#define RBA_REG_CAN_MOFCRx_TXIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_OVIE (RW) */
#define RBA_REG_CAN_MOFCRx_OVIE_POS                                        RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_MOFCRx_OVIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_FRREN (RW) */
#define RBA_REG_CAN_MOFCRx_FRREN_POS                                       RBA_REG_CAN_UL(20)
#define RBA_REG_CAN_MOFCRx_FRREN_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_RMM (RW) */
#define RBA_REG_CAN_MOFCRx_RMM_POS                                         RBA_REG_CAN_UL(21)
#define RBA_REG_CAN_MOFCRx_RMM_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_SDT (RW) */
#define RBA_REG_CAN_MOFCRx_SDT_POS                                         RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_MOFCRx_SDT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_STT (RW) */
#define RBA_REG_CAN_MOFCRx_STT_POS                                         RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_MOFCRx_STT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOFCRx_DLC (RWH) */
#define RBA_REG_CAN_MOFCRx_DLC_POS                                         RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_MOFCRx_DLC_LEN                                         RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_MOFGPRx_BOT (RW) */
#define RBA_REG_CAN_MOFGPRx_BOT_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MOFGPRx_BOT_LEN                                        RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MOFGPRx_TOP (RW) */
#define RBA_REG_CAN_MOFGPRx_TOP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_MOFGPRx_TOP_LEN                                        RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MOFGPRx_CUR (RWH) */
#define RBA_REG_CAN_MOFGPRx_CUR_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_MOFGPRx_CUR_LEN                                        RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MOFGPRx_SEL (RW) */
#define RBA_REG_CAN_MOFGPRx_SEL_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_MOFGPRx_SEL_LEN                                        RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MOIPRx_RXINP (RW) */
#define RBA_REG_CAN_MOIPRx_RXINP_POS                                       RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MOIPRx_RXINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_MOIPRx_TXINP (RW) */
#define RBA_REG_CAN_MOIPRx_TXINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_MOIPRx_TXINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_MOIPRx_MPN (RW) */
#define RBA_REG_CAN_MOIPRx_MPN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_MOIPRx_MPN_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MOIPRx_CFCVAL (RWH) */
#define RBA_REG_CAN_MOIPRx_CFCVAL_POS                                      RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_MOIPRx_CFCVAL_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_MOAMRx_AM (RW) */
#define RBA_REG_CAN_MOAMRx_AM_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MOAMRx_AM_LEN                                          RBA_REG_CAN_UL(29)

/* RBA_REG_CAN_MOAMRx_MIDE (RW) */
#define RBA_REG_CAN_MOAMRx_MIDE_POS                                        RBA_REG_CAN_UL(29)
#define RBA_REG_CAN_MOAMRx_MIDE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MODATALx_DB0 (RWH) */
#define RBA_REG_CAN_MODATALx_DB0_POS                                       RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MODATALx_DB0_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MODATALx_DB1 (RWH) */
#define RBA_REG_CAN_MODATALx_DB1_POS                                       RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_MODATALx_DB1_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MODATALx_DB2 (RWH) */
#define RBA_REG_CAN_MODATALx_DB2_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_MODATALx_DB2_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MODATALx_DB3 (RWH) */
#define RBA_REG_CAN_MODATALx_DB3_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_MODATALx_DB3_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MODATAHx_DB4 (RWH) */
#define RBA_REG_CAN_MODATAHx_DB4_POS                                       RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MODATAHx_DB4_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MODATAHx_DB5 (RWH) */
#define RBA_REG_CAN_MODATAHx_DB5_POS                                       RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_MODATAHx_DB5_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MODATAHx_DB6 (RWH) */
#define RBA_REG_CAN_MODATAHx_DB6_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_MODATAHx_DB6_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MODATAHx_DB7 (RWH) */
#define RBA_REG_CAN_MODATAHx_DB7_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_MODATAHx_DB7_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MOARx_ID (RWH) */
#define RBA_REG_CAN_MOARx_ID_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MOARx_ID_LEN                                           RBA_REG_CAN_UL(29)

/* RBA_REG_CAN_MOARx_IDE (RWH) */
#define RBA_REG_CAN_MOARx_IDE_POS                                          RBA_REG_CAN_UL(29)
#define RBA_REG_CAN_MOARx_IDE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MOARx_PRI (RW) */
#define RBA_REG_CAN_MOARx_PRI_POS                                          RBA_REG_CAN_UL(30)
#define RBA_REG_CAN_MOARx_PRI_LEN                                          RBA_REG_CAN_UL(2)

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
