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

#ifndef RBA_CAN_IFX_DEV3_H
#define RBA_CAN_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/*ul suffix in C context */
#define RBA_REG_CAN_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CAN on IFX_DEV3
 *
 * \scope           [API]
 ***************************************************************************************************
*/

/* sub-struct for message object definition */
typedef struct
{
    volatile uint32 MOFCR;                                           // Message Object Function Control Register
    volatile uint32 MOFGPR;                                          // Message Object FIFO/Gateway Pointer Register
    volatile uint32 MOIPR;                                           // Message Object Interrupt Pointer Register
    volatile uint32 MOAMR;                                           // Message Object Acceptance Mask Register
    volatile uint32 MODATAL;                                         // Message Object Data Register Low
    volatile uint32 MODATAH;                                         // Message Object Data Register High
    volatile uint32 MOAR;                                            // Message Object Arbitration Register
    volatile uint32 MOCTR;                                           // Message Object Control Register
} rba_Reg_CAN_MsgObj_tst;

typedef struct
{
    volatile uint32 NCR;
    volatile uint32 NSR;
    volatile uint32 NIPR;
    volatile uint32 NPCR;
    volatile uint32 NBTR;
    volatile uint32 NECNT;
    volatile uint32 NFCR;
    volatile uint32 NTCCR;
    volatile uint32 NTRTR;
    volatile uint32 NTATTR;
    volatile uint32 NTBTTR;
    volatile uint32 NTCTTR;
    volatile uint32 RESERVED[52];
} rba_Reg_CAN_Node_tst;

typedef struct
{
    rba_Reg_CAN_Node_tst           NODE1;
    rba_Reg_CAN_Node_tst           NODE2;
    rba_Reg_CAN_Node_tst           NODE3;
    rba_Reg_CAN_Node_tst           NODE4;
    rba_Reg_CAN_Node_tst           NODE5;
    rba_Reg_CAN_Node_tst           NODE6;
    rba_Reg_CAN_Node_tst           NODE7;
} rba_Reg_CAN_Nodes_tst;

/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             // [0xF0018000] : CAN Clock Control Register
    volatile uint32 RESERVED0[1];                                    // [0xF0018004...0xF0018007] : reserved space
    volatile uint32 ID;                                              // [0xF0018008] : Module Identification Register
    volatile uint32 FDR;                                             // [0xF001800C] : CAN Fractional Divider Register
    volatile uint32 RESERVED1[54];                                   // [0xF0018010...0xF00180E7] : reserved space
    volatile uint32 OCS;                                             // [0xF00180E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         // [0xF00180EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           // [0xF00180F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           // [0xF00180F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          // [0xF00180F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          // [0xF00180FC] : Access Enable Register 0
    volatile uint32 LIST[16];                                        // [0xF0018100...0xF001813F] : List Register
    volatile uint32 MSPND[8];                                        // [0xF0018140...0xF001815F] : Message Pending Register
    volatile uint32 RESERVED2[8];                                    // [0xF0018160...0xF001817F] : reserved space
    volatile uint32 MSID[8];                                         // [0xF0018180...0xF001819F] : Message Index Register
    volatile uint32 RESERVED3[8];                                    // [0xF00181A0...0xF00181BF] : reserved space
    volatile uint32 MSIMASK;                                         // [0xF00181C0] : Message Index Mask Register
    volatile uint32 PANCTR;                                          // [0xF00181C4] : Panel Control Register
    volatile uint32 MCR;                                             // [0xF00181C8] : Module Control Register
    volatile uint32 MITR;                                            // [0xF00181CC] : Module Interrupt Trigger Register
    volatile uint32 RESERVED4[12];                                   // [0xF00181D0...0xF00181FF] : reserved space
    volatile uint32 NCR0;                                            // [0xF0018200] : Node 0 Control Register
    volatile uint32 NSR0;                                            // [0xF0018204] : Node 0 Status Register
    volatile uint32 NIPR0;                                           // [0xF0018208] : Node 0 Interrupt Pointer Register
    volatile uint32 NPCR0;                                           // [0xF001820C] : Node 0 Port Control Register
    volatile uint32 NBTR0;                                           // [0xF0018210] : Node 0 Bit Timing Register
    volatile uint32 NECNT0;                                          // [0xF0018214] : Node 0 Error Counter Register
    volatile uint32 NFCR0;                                           // [0xF0018218] : Node 0 Frame Counter Register
    volatile uint32 NTCCR0;                                          // [0xF001821C] : Node 0 Timer Clock Control Register
    volatile uint32 NTRTR0;                                          // [0xF0018220] : Node 0 Timer Receive Timeout Register
    volatile uint32 NTATTR0;                                         // [0xF0018224] : Node 0 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR0;                                         // [0xF0018228] : Node 0 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR0;                                         // [0xF001822C] : Node 0 Timer C Transmit Trigger Register
    volatile uint32 RESERVED5[20];                                   // [0xF0018230...0xF001827F] : reserved space
    volatile uint32 LTR;                                             // [0xF0018280] : Local Time Register
    volatile uint32 SYNMR;                                           // [0xF0018284] : Synchronization Mark Register
    volatile uint32 REFMR;                                           // [0xF0018288] : Reference Mark Register
    volatile uint32 LREFMR;                                          // [0xF001828C] : Last Reference Mark Register
    volatile uint32 TURR;                                            // [0xF0018290] : Time Unit Ratio Register
    volatile uint32 CYCTMR;                                          // [0xF0018294] : Cycle Time Register
    volatile uint32 LOR;                                             // [0xF0018298] : Local Offset Register
    volatile uint32 GMR;                                             // [0xF001829C] : Global Mark Register
    volatile uint32 LGMR;                                            // [0xF00182A0] : Last Global Mark Register
    volatile uint32 AWDR;                                            // [0xF00182A4] : Application Watchdog Register
    volatile uint32 LTCR;                                            // [0xF00182A8] : Local Time Capture Register
    volatile uint32 RESERVED6[5];                                    // [0xF00182AC...0xF00182BF] : reserved space
    volatile uint32 TTCR;                                            // [0xF00182C0] : Time Trigger Control Register
    volatile uint32 TTCFGR;                                          // [0xF00182C4] : Time Trigger Configuration Register
    volatile uint32 TTSR;                                            // [0xF00182C8] : Time Trigger Status Register
    volatile uint32 TTFMR;                                           // [0xF00182CC] : Time Trigger Flag Modification Register
    volatile uint32 TTIRR;                                           // [0xF00182D0] : Time Trigger Interrupt Request Register
    volatile uint32 TTIER;                                           // [0xF00182D4] : Time Trigger Interrupt Enable Register
    volatile uint32 TTINPR;                                          // [0xF00182D8] : Time Trigger Interrupt Node Pointer Register
    volatile uint32 RESERVED7[5];                                    // [0xF00182DC...0xF00182EF] : reserved space
    volatile uint32 STSRL;                                           // [0xF00182F0] : Scheduler Timing Status Register Low
    volatile uint32 STSRH;                                           // [0xF00182F4] : Scheduler Timing Status Register High
    volatile uint32 SISR;                                            // [0xF00182F8] : Scheduler Instruction Status Register
    volatile uint32 RESERVED8[1];                                    // [0xF00182FC...0xF00182FF] : reserved space
    volatile uint32 NCR1;                                            // [0xF0018300] : Node 1 Control Register
    volatile uint32 NSR1;                                            // [0xF0018304] : Node 1 Status Register
    volatile uint32 NIPR1;                                           // [0xF0018308] : Node 1 Interrupt Pointer Register
    volatile uint32 NPCR1;                                           // [0xF001830C] : Node 1 Port Control Register
    volatile uint32 NBTR1;                                           // [0xF0018310] : Node 1 Bit Timing Register
    volatile uint32 NECNT1;                                          // [0xF0018314] : Node 1 Error Counter Register
    volatile uint32 NFCR1;                                           // [0xF0018318] : Node 1 Frame Counter Register
    volatile uint32 NTCCR1;                                          // [0xF001831C] : Node 1 Timer Clock Control Register
    volatile uint32 NTRTR1;                                          // [0xF0018320] : Node 1 Timer Receive Timeout Register
    volatile uint32 NTATTR1;                                         // [0xF0018324] : Node 1 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR1;                                         // [0xF0018328] : Node 1 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR1;                                         // [0xF001832C] : Node 1 Timer C Transmit Trigger Register
    volatile uint32 RESERVED9[52];                                   // [0xF0018330...0xF00183FF] : reserved space
    volatile uint32 NCR2;                                            // [0xF0018400] : Node 2 Control Register
    volatile uint32 NSR2;                                            // [0xF0018404] : Node 2 Status Register
    volatile uint32 NIPR2;                                           // [0xF0018408] : Node 2 Interrupt Pointer Register
    volatile uint32 NPCR2;                                           // [0xF001840C] : Node 2 Port Control Register
    volatile uint32 NBTR2;                                           // [0xF0018410] : Node 2 Bit Timing Register
    volatile uint32 NECNT2;                                          // [0xF0018414] : Node 2 Error Counter Register
    volatile uint32 NFCR2;                                           // [0xF0018418] : Node 2 Frame Counter Register
    volatile uint32 NTCCR2;                                          // [0xF001841C] : Node 2 Timer Clock Control Register
    volatile uint32 NTRTR2;                                          // [0xF0018420] : Node 2 Timer Receive Timeout Register
    volatile uint32 NTATTR2;                                         // [0xF0018424] : Node 2 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR2;                                         // [0xF0018428] : Node 2 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR2;                                         // [0xF001842C] : Node 2 Timer C Transmit Trigger Register
    volatile uint32 RESERVED10[52];                                  // [0xF0018430...0xF00184FF] : reserved space
    volatile uint32 NCR3;                                            // [0xF0018500] : Node 3 Control Register
    volatile uint32 NSR3;                                            // [0xF0018504] : Node 3 Status Register
    volatile uint32 NIPR3;                                           // [0xF0018508] : Node 3 Interrupt Pointer Register
    volatile uint32 NPCR3;                                           // [0xF001850C] : Node 3 Port Control Register
    volatile uint32 NBTR3;                                           // [0xF0018510] : Node 3 Bit Timing Register
    volatile uint32 NECNT3;                                          // [0xF0018514] : Node 3 Error Counter Register
    volatile uint32 NFCR3;                                           // [0xF0018518] : Node 3 Frame Counter Register
    volatile uint32 NTCCR3;                                          // [0xF001851C] : Node 3 Timer Clock Control Register
    volatile uint32 NTRTR3;                                          // [0xF0018520] : Node 3 Timer Receive Timeout Register
    volatile uint32 NTATTR3;                                         // [0xF0018524] : Node 3 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR3;                                         // [0xF0018528] : Node 3 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR3;                                         // [0xF001852C] : Node 3 Timer C Transmit Trigger Register
    volatile uint32 RESERVED11[52];                                  // [0xF0018530...0xF00185FF] : reserved space
    volatile uint32 NCR4;                                            // [0xF0018600] : Node 4 Control Register
    volatile uint32 NSR4;                                            // [0xF0018604] : Node 4 Status Register
    volatile uint32 NIPR4;                                           // [0xF0018608] : Node 4 Interrupt Pointer Register
    volatile uint32 NPCR4;                                           // [0xF001860C] : Node 4 Port Control Register
    volatile uint32 NBTR4;                                           // [0xF0018610] : Node 4 Bit Timing Register
    volatile uint32 NECNT4;                                          // [0xF0018614] : Node 4 Error Counter Register
    volatile uint32 NFCR4;                                           // [0xF0018618] : Node 4 Frame Counter Register
    volatile uint32 NTCCR4;                                          // [0xF001861C] : Node 4 Timer Clock Control Register
    volatile uint32 NTRTR4;                                          // [0xF0018620] : Node 4 Timer Receive Timeout Register
    volatile uint32 NTATTR4;                                         // [0xF0018624] : Node 4 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR4;                                         // [0xF0018628] : Node 4 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR4;                                         // [0xF001862C] : Node 4 Timer C Transmit Trigger Register
    volatile uint32 RESERVED12[52];                                  // [0xF0018630...0xF00186FF] : reserved space
    volatile uint32 NCR5;                                            // [0xF0018700] : Node 5 Control Register
    volatile uint32 NSR5;                                            // [0xF0018704] : Node 5 Status Register
    volatile uint32 NIPR5;                                           // [0xF0018708] : Node 5 Interrupt Pointer Register
    volatile uint32 NPCR5;                                           // [0xF001870C] : Node 5 Port Control Register
    volatile uint32 NBTR5;                                           // [0xF0018710] : Node 5 Bit Timing Register
    volatile uint32 NECNT5;                                          // [0xF0018714] : Node 5 Error Counter Register
    volatile uint32 NFCR5;                                           // [0xF0018718] : Node 5 Frame Counter Register
    volatile uint32 NTCCR5;                                          // [0xF001871C] : Node 5 Timer Clock Control Register
    volatile uint32 NTRTR5;                                          // [0xF0018720] : Node 5 Timer Receive Timeout Register
    volatile uint32 NTATTR5;                                         // [0xF0018724] : Node 5 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR5;                                         // [0xF0018728] : Node 5 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR5;                                         // [0xF001872C] : Node 5 Timer C Transmit Trigger Register
    volatile uint32 RESERVED13[52];                                  // [0xF0018730...0xF00187FF] : reserved space
    volatile uint32 NCR6;                                            // [0xF0018800] : Node 6 Control Register
    volatile uint32 NSR6;                                            // [0xF0018804] : Node 6 Status Register
    volatile uint32 NIPR6;                                           // [0xF0018808] : Node 6 Interrupt Pointer Register
    volatile uint32 NPCR6;                                           // [0xF001880C] : Node 6 Port Control Register
    volatile uint32 NBTR6;                                           // [0xF0018810] : Node 6 Bit Timing Register
    volatile uint32 NECNT6;                                          // [0xF0018814] : Node 6 Error Counter Register
    volatile uint32 NFCR6;                                           // [0xF0018818] : Node 6 Frame Counter Register
    volatile uint32 NTCCR6;                                          // [0xF001881C] : Node 6 Timer Clock Control Register
    volatile uint32 NTRTR6;                                          // [0xF0018820] : Node 6 Timer Receive Timeout Register
    volatile uint32 NTATTR6;                                         // [0xF0018824] : Node 6 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR6;                                         // [0xF0018828] : Node 6 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR6;                                         // [0xF001882C] : Node 6 Timer C Transmit Trigger Register
    volatile uint32 RESERVED14[52];                                  // [0xF0018830...0xF00188FF] : reserved space
    volatile uint32 NCR7;                                            // [0xF0018900] : Node 7 Control Register
    volatile uint32 NSR7;                                            // [0xF0018904] : Node 7 Status Register
    volatile uint32 NIPR7;                                           // [0xF0018908] : Node 7 Interrupt Pointer Register
    volatile uint32 NPCR7;                                           // [0xF001890C] : Node 7 Port Control Register
    volatile uint32 NBTR7;                                           // [0xF0018910] : Node 7 Bit Timing Register
    volatile uint32 NECNT7;                                          // [0xF0018914] : Node 7 Error Counter Register
    volatile uint32 NFCR7;                                           // [0xF0018918] : Node 7 Frame Counter Register
    volatile uint32 NTCCR7;                                          // [0xF001891C] : Node 7 Timer Clock Control Register
    volatile uint32 NTRTR7;                                          // [0xF0018920] : Node 7 Timer Receive Timeout Register
    volatile uint32 NTATTR7;                                         // [0xF0018924] : Node 7 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR7;                                         // [0xF0018928] : Node 7 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR7;                                         // [0xF001892C] : Node 7 Timer C Transmit Trigger Register
    volatile uint32 RESERVED15[436];                                 // [0xF0018930...0xF0018FFF] : reserved space
    rba_Reg_CAN_MsgObj_tst         MO[256];
    volatile uint32 RESERVED16[1023];                                // [0xF001B000...0xF001BFFB] : reserved space
    volatile uint32 STPTR0;                                          // [0xF001BFFC] : Scheduler Start Pointer Node 0 Register
} rba_Reg_CAN_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CAN_tst CAN              RBA_REG_ATTR_MEM_BSS_SECTION;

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

#define RBA_REG_CAN_NBTR_BRP        RBA_REG_CAN_UL(0x0000003F)
#define RBA_REG_CAN_NBTR_SJW        RBA_REG_CAN_UL(0x000000C0)
#define RBA_REG_CAN_NBTR_TSEG1      RBA_REG_CAN_UL(0x00000F00)
#define RBA_REG_CAN_NBTR_TSEG2      RBA_REG_CAN_UL(0x00007000)
#define RBA_REG_CAN_NBTR_DIV8       RBA_REG_CAN_UL(0x00008000)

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

/*
 ***************************************************************************************************
 * USER DEFINED DECLARATIONS END HERE! (do not remove this comment)
 ***************************************************************************************************
*/

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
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

/* RBA_REG_CAN_CLC_DISR (rw) */
#define RBA_REG_CAN_CLC_DISR_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_CLC_DISR_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_CLC_DISS (rh) */
#define RBA_REG_CAN_CLC_DISS_POS                                           RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_CLC_DISS_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_CLC_EDIS (rw) */
#define RBA_REG_CAN_CLC_EDIS_POS                                           RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_CLC_EDIS_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ID_MODREV (r) */
#define RBA_REG_CAN_ID_MODREV_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_ID_MODREV_LEN                                          RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_ID_MODTYPE (r) */
#define RBA_REG_CAN_ID_MODTYPE_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_ID_MODTYPE_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_ID_MODNUMBER (r) */
#define RBA_REG_CAN_ID_MODNUMBER_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_ID_MODNUMBER_LEN                                       RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_FDR_STEP (rw) */
#define RBA_REG_CAN_FDR_STEP_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_FDR_STEP_LEN                                           RBA_REG_CAN_UL(10)

/* RBA_REG_CAN_FDR_DM (rw) */
#define RBA_REG_CAN_FDR_DM_POS                                             RBA_REG_CAN_UL(14)
#define RBA_REG_CAN_FDR_DM_LEN                                             RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_OCS_TGS (rw) */
#define RBA_REG_CAN_OCS_TGS_POS                                            RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_OCS_TGS_LEN                                            RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_OCS_TGB (rw) */
#define RBA_REG_CAN_OCS_TGB_POS                                            RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_OCS_TGB_LEN                                            RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_OCS_TG_P (w) */
#define RBA_REG_CAN_OCS_TG_P_POS                                           RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_OCS_TG_P_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_OCS_SUS (rw) */
#define RBA_REG_CAN_OCS_SUS_POS                                            RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_OCS_SUS_LEN                                            RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_OCS_SUS_P (w) */
#define RBA_REG_CAN_OCS_SUS_P_POS                                          RBA_REG_CAN_UL(28)
#define RBA_REG_CAN_OCS_SUS_P_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_OCS_SUSSTA (rh) */
#define RBA_REG_CAN_OCS_SUSSTA_POS                                         RBA_REG_CAN_UL(29)
#define RBA_REG_CAN_OCS_SUSSTA_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_KRSTCLR_CLR (w) */
#define RBA_REG_CAN_KRSTCLR_CLR_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_KRSTCLR_CLR_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_KRST1_RST (rwh) */
#define RBA_REG_CAN_KRST1_RST_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_KRST1_RST_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_KRST0_RST (rwh) */
#define RBA_REG_CAN_KRST0_RST_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_KRST0_RST_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_KRST0_RSTSTAT (rw) */
#define RBA_REG_CAN_KRST0_RSTSTAT_POS                                      RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_KRST0_RSTSTAT_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN0 (rw) */
#define RBA_REG_CAN_ACCEN0_EN0_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_ACCEN0_EN0_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN1 (rw) */
#define RBA_REG_CAN_ACCEN0_EN1_POS                                         RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_ACCEN0_EN1_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN2 (rw) */
#define RBA_REG_CAN_ACCEN0_EN2_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_ACCEN0_EN2_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN3 (rw) */
#define RBA_REG_CAN_ACCEN0_EN3_POS                                         RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_ACCEN0_EN3_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN4 (rw) */
#define RBA_REG_CAN_ACCEN0_EN4_POS                                         RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_ACCEN0_EN4_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN5 (rw) */
#define RBA_REG_CAN_ACCEN0_EN5_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_ACCEN0_EN5_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN6 (rw) */
#define RBA_REG_CAN_ACCEN0_EN6_POS                                         RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_ACCEN0_EN6_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN7 (rw) */
#define RBA_REG_CAN_ACCEN0_EN7_POS                                         RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_ACCEN0_EN7_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN8 (rw) */
#define RBA_REG_CAN_ACCEN0_EN8_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_ACCEN0_EN8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN9 (rw) */
#define RBA_REG_CAN_ACCEN0_EN9_POS                                         RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_ACCEN0_EN9_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN10 (rw) */
#define RBA_REG_CAN_ACCEN0_EN10_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_ACCEN0_EN10_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN11 (rw) */
#define RBA_REG_CAN_ACCEN0_EN11_POS                                        RBA_REG_CAN_UL(11)
#define RBA_REG_CAN_ACCEN0_EN11_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN12 (rw) */
#define RBA_REG_CAN_ACCEN0_EN12_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_ACCEN0_EN12_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN13 (rw) */
#define RBA_REG_CAN_ACCEN0_EN13_POS                                        RBA_REG_CAN_UL(13)
#define RBA_REG_CAN_ACCEN0_EN13_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN14 (rw) */
#define RBA_REG_CAN_ACCEN0_EN14_POS                                        RBA_REG_CAN_UL(14)
#define RBA_REG_CAN_ACCEN0_EN14_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN15 (rw) */
#define RBA_REG_CAN_ACCEN0_EN15_POS                                        RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_ACCEN0_EN15_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN16 (rw) */
#define RBA_REG_CAN_ACCEN0_EN16_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_ACCEN0_EN16_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN17 (rw) */
#define RBA_REG_CAN_ACCEN0_EN17_POS                                        RBA_REG_CAN_UL(17)
#define RBA_REG_CAN_ACCEN0_EN17_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN18 (rw) */
#define RBA_REG_CAN_ACCEN0_EN18_POS                                        RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_ACCEN0_EN18_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN19 (rw) */
#define RBA_REG_CAN_ACCEN0_EN19_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_ACCEN0_EN19_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN20 (rw) */
#define RBA_REG_CAN_ACCEN0_EN20_POS                                        RBA_REG_CAN_UL(20)
#define RBA_REG_CAN_ACCEN0_EN20_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN21 (rw) */
#define RBA_REG_CAN_ACCEN0_EN21_POS                                        RBA_REG_CAN_UL(21)
#define RBA_REG_CAN_ACCEN0_EN21_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN22 (rw) */
#define RBA_REG_CAN_ACCEN0_EN22_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_ACCEN0_EN22_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN23 (rw) */
#define RBA_REG_CAN_ACCEN0_EN23_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_ACCEN0_EN23_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN24 (rw) */
#define RBA_REG_CAN_ACCEN0_EN24_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_ACCEN0_EN24_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN25 (rw) */
#define RBA_REG_CAN_ACCEN0_EN25_POS                                        RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_ACCEN0_EN25_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN26 (rw) */
#define RBA_REG_CAN_ACCEN0_EN26_POS                                        RBA_REG_CAN_UL(26)
#define RBA_REG_CAN_ACCEN0_EN26_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN27 (rw) */
#define RBA_REG_CAN_ACCEN0_EN27_POS                                        RBA_REG_CAN_UL(27)
#define RBA_REG_CAN_ACCEN0_EN27_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN28 (rw) */
#define RBA_REG_CAN_ACCEN0_EN28_POS                                        RBA_REG_CAN_UL(28)
#define RBA_REG_CAN_ACCEN0_EN28_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN29 (rw) */
#define RBA_REG_CAN_ACCEN0_EN29_POS                                        RBA_REG_CAN_UL(29)
#define RBA_REG_CAN_ACCEN0_EN29_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN30 (rw) */
#define RBA_REG_CAN_ACCEN0_EN30_POS                                        RBA_REG_CAN_UL(30)
#define RBA_REG_CAN_ACCEN0_EN30_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_ACCEN0_EN31 (rw) */
#define RBA_REG_CAN_ACCEN0_EN31_POS                                        RBA_REG_CAN_UL(31)
#define RBA_REG_CAN_ACCEN0_EN31_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_LISTx_BEGIN (rh) */
#define RBA_REG_CAN_LISTx_BEGIN_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_LISTx_BEGIN_LEN                                        RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_LISTx_END (rh) */
#define RBA_REG_CAN_LISTx_END_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_LISTx_END_LEN                                          RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_LISTx_SIZE (rh) */
#define RBA_REG_CAN_LISTx_SIZE_POS                                         RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_LISTx_SIZE_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_LISTx_EMPTY (rh) */
#define RBA_REG_CAN_LISTx_EMPTY_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_LISTx_EMPTY_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_MSPNDx_PND (rwh) */
#define RBA_REG_CAN_MSPNDx_PND_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MSPNDx_PND_LEN                                         RBA_REG_CAN_UL(32)

/* RBA_REG_CAN_MSIDx_INDEX (rh) */
#define RBA_REG_CAN_MSIDx_INDEX_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MSIDx_INDEX_LEN                                        RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_MSIMASK_IM (rw) */
#define RBA_REG_CAN_MSIMASK_IM_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MSIMASK_IM_LEN                                         RBA_REG_CAN_UL(32)

/* RBA_REG_CAN_PANCTR_PANCMD (rwh) */
#define RBA_REG_CAN_PANCTR_PANCMD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_PANCTR_PANCMD_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_PANCTR_BUSY (rh) */
#define RBA_REG_CAN_PANCTR_BUSY_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_PANCTR_BUSY_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_PANCTR_RBUSY (rh) */
#define RBA_REG_CAN_PANCTR_RBUSY_POS                                       RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_PANCTR_RBUSY_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_PANCTR_PANAR1 (rwh) */
#define RBA_REG_CAN_PANCTR_PANAR1_POS                                      RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_PANCTR_PANAR1_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_PANCTR_PANAR2 (rwh) */
#define RBA_REG_CAN_PANCTR_PANAR2_POS                                      RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_PANCTR_PANAR2_LEN                                      RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_MCR_CLKSEL (rw) */
#define RBA_REG_CAN_MCR_CLKSEL_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MCR_CLKSEL_LEN                                         RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_MCR_MPSEL (rw) */
#define RBA_REG_CAN_MCR_MPSEL_POS                                          RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_MCR_MPSEL_LEN                                          RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_MITR_IT (w) */
#define RBA_REG_CAN_MITR_IT_POS                                            RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_MITR_IT_LEN                                            RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NCRx_INIT (rwh) */
#define RBA_REG_CAN_NCRx_INIT_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NCRx_INIT_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_TRIE (rw) */
#define RBA_REG_CAN_NCRx_TRIE_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_NCRx_TRIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_LECIE (rw) */
#define RBA_REG_CAN_NCRx_LECIE_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_NCRx_LECIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_ALIE (rw) */
#define RBA_REG_CAN_NCRx_ALIE_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NCRx_ALIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_CANDIS (rw) */
#define RBA_REG_CAN_NCRx_CANDIS_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NCRx_CANDIS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_TXDIS (rw) */
#define RBA_REG_CAN_NCRx_TXDIS_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NCRx_TXDIS_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_CCE (rw) */
#define RBA_REG_CAN_NCRx_CCE_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NCRx_CCE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_CALM (rw) */
#define RBA_REG_CAN_NCRx_CALM_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NCRx_CALM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCRx_SUSEN (rw) */
#define RBA_REG_CAN_NCRx_SUSEN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NCRx_SUSEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_LEC (rwh) */
#define RBA_REG_CAN_NSRx_LEC_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NSRx_LEC_LEN                                           RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NSRx_TXOK (rwh) */
#define RBA_REG_CAN_NSRx_TXOK_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NSRx_TXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_RXOK (rwh) */
#define RBA_REG_CAN_NSRx_RXOK_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NSRx_RXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_ALERT (rwh) */
#define RBA_REG_CAN_NSRx_ALERT_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NSRx_ALERT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_EWRN (rh) */
#define RBA_REG_CAN_NSRx_EWRN_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NSRx_EWRN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_BOFF (rh) */
#define RBA_REG_CAN_NSRx_BOFF_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NSRx_BOFF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_LLE (rwh) */
#define RBA_REG_CAN_NSRx_LLE_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NSRx_LLE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_LOE (rwh) */
#define RBA_REG_CAN_NSRx_LOE_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NSRx_LOE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSRx_SUSACK (rh) */
#define RBA_REG_CAN_NSRx_SUSACK_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_NSRx_SUSACK_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NIPRx_ALINP (rw) */
#define RBA_REG_CAN_NIPRx_ALINP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NIPRx_ALINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPRx_LECINP (rw) */
#define RBA_REG_CAN_NIPRx_LECINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NIPRx_LECINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPRx_TRINP (rw) */
#define RBA_REG_CAN_NIPRx_TRINP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NIPRx_TRINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPRx_CFCINP (rw) */
#define RBA_REG_CAN_NIPRx_CFCINP_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NIPRx_CFCINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPRx_TEINP (rw) */
#define RBA_REG_CAN_NIPRx_TEINP_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NIPRx_TEINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NPCRx_RXSEL (rw) */
#define RBA_REG_CAN_NPCRx_RXSEL_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NPCRx_RXSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NPCRx_LBM (rw) */
#define RBA_REG_CAN_NPCRx_LBM_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NPCRx_LBM_LEN                                          RBA_REG_CAN_UL(1)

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

/* RBA_REG_CAN_NECNTx_REC (rwh) */
#define RBA_REG_CAN_NECNTx_REC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NECNTx_REC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNTx_TEC (rwh) */
#define RBA_REG_CAN_NECNTx_TEC_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NECNTx_TEC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNTx_EWRNLVL (rw) */
#define RBA_REG_CAN_NECNTx_EWRNLVL_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NECNTx_EWRNLVL_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNTx_LETD (rh) */
#define RBA_REG_CAN_NECNTx_LETD_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NECNTx_LETD_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNTx_LEINC (rh) */
#define RBA_REG_CAN_NECNTx_LEINC_POS                                       RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_NECNTx_LEINC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCRx_CFC (rwh) */
#define RBA_REG_CAN_NFCRx_CFC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NFCRx_CFC_LEN                                          RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NFCRx_CFSEL (rw) */
#define RBA_REG_CAN_NFCRx_CFSEL_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NFCRx_CFSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NFCRx_CFMOD (rw) */
#define RBA_REG_CAN_NFCRx_CFMOD_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_NFCRx_CFMOD_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NFCRx_CFCIE (rw) */
#define RBA_REG_CAN_NFCRx_CFCIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NFCRx_CFCIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCRx_CFCOV (rwh) */
#define RBA_REG_CAN_NFCRx_CFCOV_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NFCRx_CFCOV_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCCRx_TPSC (rw) */
#define RBA_REG_CAN_NTCCRx_TPSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTCCRx_TPSC_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTCCRx_TRIGSRC (rw) */
#define RBA_REG_CAN_NTCCRx_TRIGSRC_POS                                     RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_NTCCRx_TRIGSRC_LEN                                     RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTRTRx_RELOAD (rw) */
#define RBA_REG_CAN_NTRTRx_RELOAD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTRTRx_RELOAD_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTRTRx_TEIE (rw) */
#define RBA_REG_CAN_NTRTRx_TEIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NTRTRx_TEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTRTRx_TE (rwh) */
#define RBA_REG_CAN_NTRTRx_TE_POS                                          RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NTRTRx_TE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTATTRx_RELOAD (rw) */
#define RBA_REG_CAN_NTATTRx_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTATTRx_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTATTRx_TXMO (rw) */
#define RBA_REG_CAN_NTATTRx_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTATTRx_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTATTRx_STRT (rw) */
#define RBA_REG_CAN_NTATTRx_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTATTRx_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTBTTRx_RELOAD (rw) */
#define RBA_REG_CAN_NTBTTRx_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTBTTRx_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTBTTRx_TXMO (rw) */
#define RBA_REG_CAN_NTBTTRx_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTBTTRx_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTBTTRx_STRT (rw) */
#define RBA_REG_CAN_NTBTTRx_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTBTTRx_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCTTRx_RELOAD (rw) */
#define RBA_REG_CAN_NTCTTRx_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTCTTRx_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTCTTRx_TXMO (rw) */
#define RBA_REG_CAN_NTCTTRx_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTCTTRx_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTCTTRx_STRT (rw) */
#define RBA_REG_CAN_NTCTTRx_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTCTTRx_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_LTR_LTFR (rh) */
#define RBA_REG_CAN_LTR_LTFR_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_LTR_LTFR_LEN                                           RBA_REG_CAN_UL(10)

/* RBA_REG_CAN_LTR_LT (rh) */
#define RBA_REG_CAN_LTR_LT_POS                                             RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_LTR_LT_LEN                                             RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_SYNMR_SYNMFR (rh) */
#define RBA_REG_CAN_SYNMR_SYNMFR_POS                                       RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_SYNMR_SYNMFR_LEN                                       RBA_REG_CAN_UL(7)

/* RBA_REG_CAN_SYNMR_SYNM (rh) */
#define RBA_REG_CAN_SYNMR_SYNM_POS                                         RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_SYNMR_SYNM_LEN                                         RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_REFMR_REFMFR (rh) */
#define RBA_REG_CAN_REFMR_REFMFR_POS                                       RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_REFMR_REFMFR_LEN                                       RBA_REG_CAN_UL(7)

/* RBA_REG_CAN_REFMR_REFM (rh) */
#define RBA_REG_CAN_REFMR_REFM_POS                                         RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_REFMR_REFM_LEN                                         RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_LREFMR_LREFMFR (rh) */
#define RBA_REG_CAN_LREFMR_LREFMFR_POS                                     RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_LREFMR_LREFMFR_LEN                                     RBA_REG_CAN_UL(7)

/* RBA_REG_CAN_LREFMR_LREFM (rh) */
#define RBA_REG_CAN_LREFMR_LREFM_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_LREFMR_LREFM_LEN                                       RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_TURR_ADJEN (rwh) */
#define RBA_REG_CAN_TURR_ADJEN_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_TURR_ADJEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TURR_TURADJ (rwh) */
#define RBA_REG_CAN_TURR_TURADJ_POS                                        RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_TURR_TURADJ_LEN                                        RBA_REG_CAN_UL(10)

/* RBA_REG_CAN_TURR_VAL (rh) */
#define RBA_REG_CAN_TURR_VAL_POS                                           RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_TURR_VAL_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TURR_LTCS (rw) */
#define RBA_REG_CAN_TURR_LTCS_POS                                          RBA_REG_CAN_UL(17)
#define RBA_REG_CAN_TURR_LTCS_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TURR_LTDIV (rw) */
#define RBA_REG_CAN_TURR_LTDIV_POS                                         RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_TURR_LTDIV_LEN                                         RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_TURR_TUR (rh) */
#define RBA_REG_CAN_TURR_TUR_POS                                           RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_TURR_TUR_LEN                                           RBA_REG_CAN_UL(10)

/* RBA_REG_CAN_CYCTMR_CYCTM (rh) */
#define RBA_REG_CAN_CYCTMR_CYCTM_POS                                       RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_CYCTMR_CYCTM_LEN                                       RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_CYCTMR_BCC (rh) */
#define RBA_REG_CAN_CYCTMR_BCC_POS                                         RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_CYCTMR_BCC_LEN                                         RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_CYCTMR_CSM (rh) */
#define RBA_REG_CAN_CYCTMR_CSM_POS                                         RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_CYCTMR_CSM_LEN                                         RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_LOR_NEWDISC (rh) */
#define RBA_REG_CAN_LOR_NEWDISC_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_LOR_NEWDISC_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_LOR_DISC (rh) */
#define RBA_REG_CAN_LOR_DISC_POS                                           RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_LOR_DISC_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_LOR_LOFFR (rwh) */
#define RBA_REG_CAN_LOR_LOFFR_POS                                          RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_LOR_LOFFR_LEN                                          RBA_REG_CAN_UL(7)

/* RBA_REG_CAN_LOR_LOF (rwh) */
#define RBA_REG_CAN_LOR_LOF_POS                                            RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_LOR_LOF_LEN                                            RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_GMR_GMFR (rh) */
#define RBA_REG_CAN_GMR_GMFR_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_GMR_GMFR_LEN                                           RBA_REG_CAN_UL(7)

/* RBA_REG_CAN_GMR_GM (rh) */
#define RBA_REG_CAN_GMR_GM_POS                                             RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_GMR_GM_LEN                                             RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_LGMR_LGMFR (rh) */
#define RBA_REG_CAN_LGMR_LGMFR_POS                                         RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_LGMR_LGMFR_LEN                                         RBA_REG_CAN_UL(7)

/* RBA_REG_CAN_LGMR_LGM (rh) */
#define RBA_REG_CAN_LGMR_LGM_POS                                           RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_LGMR_LGM_LEN                                           RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_AWDR_AWDV (rwh) */
#define RBA_REG_CAN_AWDR_AWDV_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_AWDR_AWDV_LEN                                          RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_LTCR_LTFRC (rh) */
#define RBA_REG_CAN_LTCR_LTFRC_POS                                         RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_LTCR_LTFRC_LEN                                         RBA_REG_CAN_UL(10)

/* RBA_REG_CAN_LTCR_LTC (rh) */
#define RBA_REG_CAN_LTCR_LTC_POS                                           RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_LTCR_LTC_LEN                                           RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_TTCR_TTM (rw) */
#define RBA_REG_CAN_TTCR_TTM_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_TTCR_TTM_LEN                                           RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_TTCR_ETESEL (rw) */
#define RBA_REG_CAN_TTCR_ETESEL_POS                                        RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_TTCR_ETESEL_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_TTCR_ETSSEL (rw) */
#define RBA_REG_CAN_TTCR_ETSSEL_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_TTCR_ETSSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_TTCR_ETM (rw) */
#define RBA_REG_CAN_TTCR_ETM_POS                                           RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_TTCR_ETM_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTCR_TTLVL (rw) */
#define RBA_REG_CAN_TTCR_TTLVL_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_TTCR_TTLVL_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTCR_LTCTSS (rw) */
#define RBA_REG_CAN_TTCR_LTCTSS_POS                                        RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_TTCR_LTCTSS_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_TTCR_TMPRIO (rw) */
#define RBA_REG_CAN_TTCR_TMPRIO_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_TTCR_TMPRIO_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_TTCR_ETSSEX (rw) */
#define RBA_REG_CAN_TTCR_ETSSEX_POS                                        RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_TTCR_ETSSEX_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTCR_CYCLE (rw) */
#define RBA_REG_CAN_TTCR_CYCLE_POS                                         RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_TTCR_CYCLE_LEN                                         RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_TTCR_TENW (rw) */
#define RBA_REG_CAN_TTCR_TENW_POS                                          RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_TTCR_TENW_LEN                                          RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_TTCR_RMDLC (rw) */
#define RBA_REG_CAN_TTCR_RMDLC_POS                                         RBA_REG_CAN_UL(28)
#define RBA_REG_CAN_TTCR_RMDLC_LEN                                         RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_TTCFGR_IRO (rw) */
#define RBA_REG_CAN_TTCFGR_IRO_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_TTCFGR_IRO_LEN                                         RBA_REG_CAN_UL(7)

/* RBA_REG_CAN_TTCFGR_EXPTT (rw) */
#define RBA_REG_CAN_TTCFGR_EXPTT_POS                                       RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_TTCFGR_EXPTT_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_TTCFGR_RTO (rh) */
#define RBA_REG_CAN_TTCFGR_RTO_POS                                         RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_TTCFGR_RTO_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_TTCFGR_TTCNT (rh) */
#define RBA_REG_CAN_TTCFGR_TTCNT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_TTCFGR_TTCNT_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_TTSR_ERRS (rh) */
#define RBA_REG_CAN_TTSR_ERRS_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_TTSR_ERRS_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_TTSR_MSR (rh) */
#define RBA_REG_CAN_TTSR_MSR_POS                                           RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_TTSR_MSR_LEN                                           RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_TTSR_SYNCS (rh) */
#define RBA_REG_CAN_TTSR_SYNCS_POS                                         RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_TTSR_SYNCS_LEN                                         RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_TTSR_EFI (rh) */
#define RBA_REG_CAN_TTSR_EFI_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_TTSR_EFI_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTSR_EFF (rh) */
#define RBA_REG_CAN_TTSR_EFF_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_TTSR_EFF_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTSR_REFTRG (rh) */
#define RBA_REG_CAN_TTSR_REFTRG_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_TTSR_REFTRG_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTSR_ARB (rh) */
#define RBA_REG_CAN_TTSR_ARB_POS                                           RBA_REG_CAN_UL(11)
#define RBA_REG_CAN_TTSR_ARB_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTSR_CFGM (rh) */
#define RBA_REG_CAN_TTSR_CFGM_POS                                          RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_TTSR_CFGM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTSR_TMPC (rh) */
#define RBA_REG_CAN_TTSR_TMPC_POS                                          RBA_REG_CAN_UL(13)
#define RBA_REG_CAN_TTSR_TMPC_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTSR_TRAF (rh) */
#define RBA_REG_CAN_TTSR_TRAF_POS                                          RBA_REG_CAN_UL(14)
#define RBA_REG_CAN_TTSR_TRAF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTSR_RECF (rh) */
#define RBA_REG_CAN_TTSR_RECF_POS                                          RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_TTSR_RECF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTSR_MSCMIN (rh) */
#define RBA_REG_CAN_TTSR_MSCMIN_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_TTSR_MSCMIN_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_TTSR_MSCMAX (rh) */
#define RBA_REG_CAN_TTSR_MSCMAX_POS                                        RBA_REG_CAN_UL(20)
#define RBA_REG_CAN_TTSR_MSCMAX_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_TTSR_NIG (rh) */
#define RBA_REG_CAN_TTSR_NIG_POS                                           RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_TTSR_NIG_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTSR_ETR (rh) */
#define RBA_REG_CAN_TTSR_ETR_POS                                           RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_TTSR_ETR_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTSR_ETREV (rh) */
#define RBA_REG_CAN_TTSR_ETREV_POS                                         RBA_REG_CAN_UL(26)
#define RBA_REG_CAN_TTSR_ETREV_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTFMR_CFGMEL (w) */
#define RBA_REG_CAN_TTFMR_CFGMEL_POS                                       RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_TTFMR_CFGMEL_LEN                                       RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_TTFMR_NIGSR (w) */
#define RBA_REG_CAN_TTFMR_NIGSR_POS                                        RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_TTFMR_NIGSR_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_TTFMR_STE (w) */
#define RBA_REG_CAN_TTFMR_STE_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_TTFMR_STE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTFMR_ETREVR (w) */
#define RBA_REG_CAN_TTFMR_ETREVR_POS                                       RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_TTFMR_ETREVR_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_NMC (rwh) */
#define RBA_REG_CAN_TTIRR_NMC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_TTIRR_NMC_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_NBC (rwh) */
#define RBA_REG_CAN_TTIRR_NBC_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_TTIRR_NBC_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_TENWER (rwh) */
#define RBA_REG_CAN_TTIRR_TENWER_POS                                       RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_TTIRR_TENWER_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_TTUF (rwh) */
#define RBA_REG_CAN_TTIRR_TTUF_POS                                         RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_TTIRR_TTUF_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_TTOF (rwh) */
#define RBA_REG_CAN_TTIRR_TTOF_POS                                         RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_TTIRR_TTOF_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_WTE (rwh) */
#define RBA_REG_CAN_TTIRR_WTE_POS                                          RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_TTIRR_WTE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_IWTE (rwh) */
#define RBA_REG_CAN_TTIRR_IWTE_POS                                         RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_TTIRR_IWTE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_AWDERR (rwh) */
#define RBA_REG_CAN_TTIRR_AWDERR_POS                                       RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_TTIRR_AWDERR_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_ERRSC (rwh) */
#define RBA_REG_CAN_TTIRR_ERRSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_TTIRR_ERRSC_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_MSRC (rwh) */
#define RBA_REG_CAN_TTIRR_MSRC_POS                                         RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_TTIRR_MSRC_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_SYNCSC (rwh) */
#define RBA_REG_CAN_TTIRR_SYNCSC_POS                                       RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_TTIRR_SYNCSC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_EOS (rwh) */
#define RBA_REG_CAN_TTIRR_EOS_POS                                          RBA_REG_CAN_UL(11)
#define RBA_REG_CAN_TTIRR_EOS_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_WFE (rwh) */
#define RBA_REG_CAN_TTIRR_WFE_POS                                          RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_TTIRR_WFE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_DISC (rwh) */
#define RBA_REG_CAN_TTIRR_DISC_POS                                         RBA_REG_CAN_UL(13)
#define RBA_REG_CAN_TTIRR_DISC_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_SERR1 (rwh) */
#define RBA_REG_CAN_TTIRR_SERR1_POS                                        RBA_REG_CAN_UL(14)
#define RBA_REG_CAN_TTIRR_SERR1_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_SERR2 (rwh) */
#define RBA_REG_CAN_TTIRR_SERR2_POS                                        RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_TTIRR_SERR2_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_CFGERR (rwh) */
#define RBA_REG_CAN_TTIRR_CFGERR_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_TTIRR_CFGERR_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIRR_TURERR (rwh) */
#define RBA_REG_CAN_TTIRR_TURERR_POS                                       RBA_REG_CAN_UL(17)
#define RBA_REG_CAN_TTIRR_TURERR_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIER_NBCIE (rw) */
#define RBA_REG_CAN_TTIER_NBCIE_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_TTIER_NBCIE_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_TTIER_TENWERIE (rw) */
#define RBA_REG_CAN_TTIER_TENWERIE_POS                                     RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_TTIER_TENWERIE_LEN                                     RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIER_TTERIE (rw) */
#define RBA_REG_CAN_TTIER_TTERIE_POS                                       RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_TTIER_TTERIE_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIER_WTEIE (rw) */
#define RBA_REG_CAN_TTIER_WTEIE_POS                                        RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_TTIER_WTEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIER_AWDIE (rw) */
#define RBA_REG_CAN_TTIER_AWDIE_POS                                        RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_TTIER_AWDIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIER_ERRSCIE (rw) */
#define RBA_REG_CAN_TTIER_ERRSCIE_POS                                      RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_TTIER_ERRSCIE_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIER_MSRCIE (rw) */
#define RBA_REG_CAN_TTIER_MSRCIE_POS                                       RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_TTIER_MSRCIE_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIER_SYNCSCIE (rw) */
#define RBA_REG_CAN_TTIER_SYNCSCIE_POS                                     RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_TTIER_SYNCSCIE_LEN                                     RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIER_SEIE (rw) */
#define RBA_REG_CAN_TTIER_SEIE_POS                                         RBA_REG_CAN_UL(11)
#define RBA_REG_CAN_TTIER_SEIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTIER_NOTIFIE (rw) */
#define RBA_REG_CAN_TTIER_NOTIFIE_POS                                      RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_TTIER_NOTIFIE_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_TTINPR_ERRINP (rw) */
#define RBA_REG_CAN_TTINPR_ERRINP_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_TTINPR_ERRINP_LEN                                      RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_TTINPR_NBCINP (rw) */
#define RBA_REG_CAN_TTINPR_NBCINP_POS                                      RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_TTINPR_NBCINP_LEN                                      RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_TTINPR_NOTIFINP (rw) */
#define RBA_REG_CAN_TTINPR_NOTIFINP_POS                                    RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_TTINPR_NOTIFINP_LEN                                    RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_STSRL_RMETMV (rh) */
#define RBA_REG_CAN_STSRL_RMETMV_POS                                       RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_STSRL_RMETMV_LEN                                       RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_STSRL_BCETMV (rh) */
#define RBA_REG_CAN_STSRL_BCETMV_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_STSRL_BCETMV_LEN                                       RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_STSRH_TMETMV (rh) */
#define RBA_REG_CAN_STSRH_TMETMV_POS                                       RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_STSRH_TMETMV_LEN                                       RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_STSRH_RCEMSGNR (rh) */
#define RBA_REG_CAN_STSRH_RCEMSGNR_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_STSRH_RCEMSGNR_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_STSRH_TCEMSGNR (rh) */
#define RBA_REG_CAN_STSRH_TCEMSGNR_POS                                     RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_STSRH_TCEMSGNR_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_SISR_INP (rh) */
#define RBA_REG_CAN_SISR_INP_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_SISR_INP_LEN                                           RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_SISR_IENTRAF0 (rh) */
#define RBA_REG_CAN_SISR_IENTRAF0_POS                                      RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_SISR_IENTRAF0_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_IENTRAF1 (rh) */
#define RBA_REG_CAN_SISR_IENTRAF1_POS                                      RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_SISR_IENTRAF1_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_IENRECF0 (rh) */
#define RBA_REG_CAN_SISR_IENRECF0_POS                                      RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_SISR_IENRECF0_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_IENRECF1 (rh) */
#define RBA_REG_CAN_SISR_IENRECF1_POS                                      RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_SISR_IENRECF1_LEN                                      RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_CHEN (rh) */
#define RBA_REG_CAN_SISR_CHEN_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_SISR_CHEN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_TREN (rh) */
#define RBA_REG_CAN_SISR_TREN_POS                                          RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_SISR_TREN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_ALTMSG (rh) */
#define RBA_REG_CAN_SISR_ALTMSG_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_SISR_ALTMSG_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_SISR_ARBM (rh) */
#define RBA_REG_CAN_SISR_ARBM_POS                                          RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_SISR_ARBM_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_SISR_GM (rh) */
#define RBA_REG_CAN_SISR_GM_POS                                            RBA_REG_CAN_UL(14)
#define RBA_REG_CAN_SISR_GM_LEN                                            RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_ICF (rh) */
#define RBA_REG_CAN_SISR_ICF_POS                                           RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_SISR_ICF_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_RCEV (rh) */
#define RBA_REG_CAN_SISR_RCEV_POS                                          RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_SISR_RCEV_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_TCEV (rh) */
#define RBA_REG_CAN_SISR_TCEV_POS                                          RBA_REG_CAN_UL(17)
#define RBA_REG_CAN_SISR_TCEV_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_ICEV (rh) */
#define RBA_REG_CAN_SISR_ICEV_POS                                          RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_SISR_ICEV_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_ARBV (rh) */
#define RBA_REG_CAN_SISR_ARBV_POS                                          RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_SISR_ARBV_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_TMEV (rh) */
#define RBA_REG_CAN_SISR_TMEV_POS                                          RBA_REG_CAN_UL(20)
#define RBA_REG_CAN_SISR_TMEV_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_RMEV (rh) */
#define RBA_REG_CAN_SISR_RMEV_POS                                          RBA_REG_CAN_UL(21)
#define RBA_REG_CAN_SISR_RMEV_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_SISR_BCEV (rh) */
#define RBA_REG_CAN_SISR_BCEV_POS                                          RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_SISR_BCEV_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_STPTR0_STPTR (rh) */
#define RBA_REG_CAN_STPTR0_STPTR_POS                                       RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_STPTR0_STPTR_LEN                                       RBA_REG_CAN_UL(7)

/* To be removed */
/* RBA_REG_CAN_NCR0_INIT (rwh) */
#define RBA_REG_CAN_NCR0_INIT_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NCR0_INIT_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR0_TRIE (rw) */
#define RBA_REG_CAN_NCR0_TRIE_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_NCR0_TRIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR0_LECIE (rw) */
#define RBA_REG_CAN_NCR0_LECIE_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_NCR0_LECIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR0_ALIE (rw) */
#define RBA_REG_CAN_NCR0_ALIE_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NCR0_ALIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR0_CANDIS (rw) */
#define RBA_REG_CAN_NCR0_CANDIS_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NCR0_CANDIS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR0_TXDIS (rw) */
#define RBA_REG_CAN_NCR0_TXDIS_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NCR0_TXDIS_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR0_CCE (rw) */
#define RBA_REG_CAN_NCR0_CCE_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NCR0_CCE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR0_CALM (rw) */
#define RBA_REG_CAN_NCR0_CALM_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NCR0_CALM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR0_SUSEN (rw) */
#define RBA_REG_CAN_NCR0_SUSEN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NCR0_SUSEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR0_LEC (rwh) */
#define RBA_REG_CAN_NSR0_LEC_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NSR0_LEC_LEN                                           RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NSR0_TXOK (rwh) */
#define RBA_REG_CAN_NSR0_TXOK_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NSR0_TXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR0_RXOK (rwh) */
#define RBA_REG_CAN_NSR0_RXOK_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NSR0_RXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR0_ALERT (rwh) */
#define RBA_REG_CAN_NSR0_ALERT_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NSR0_ALERT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR0_EWRN (rh) */
#define RBA_REG_CAN_NSR0_EWRN_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NSR0_EWRN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR0_BOFF (rh) */
#define RBA_REG_CAN_NSR0_BOFF_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NSR0_BOFF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR0_LLE (rwh) */
#define RBA_REG_CAN_NSR0_LLE_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NSR0_LLE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR0_LOE (rwh) */
#define RBA_REG_CAN_NSR0_LOE_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NSR0_LOE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR0_SUSACK (rh) */
#define RBA_REG_CAN_NSR0_SUSACK_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_NSR0_SUSACK_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NIPR0_ALINP (rw) */
#define RBA_REG_CAN_NIPR0_ALINP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NIPR0_ALINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR0_LECINP (rw) */
#define RBA_REG_CAN_NIPR0_LECINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NIPR0_LECINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR0_TRINP (rw) */
#define RBA_REG_CAN_NIPR0_TRINP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NIPR0_TRINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR0_CFCINP (rw) */
#define RBA_REG_CAN_NIPR0_CFCINP_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NIPR0_CFCINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR0_TEINP (rw) */
#define RBA_REG_CAN_NIPR0_TEINP_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NIPR0_TEINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NPCR0_RXSEL (rw) */
#define RBA_REG_CAN_NPCR0_RXSEL_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NPCR0_RXSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NPCR0_LBM (rw) */
#define RBA_REG_CAN_NPCR0_LBM_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NPCR0_LBM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR0_BRP (rw) */
#define RBA_REG_CAN_NBTR0_BRP_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NBTR0_BRP_LEN                                          RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NBTR0_SJW (rw) */
#define RBA_REG_CAN_NBTR0_SJW_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NBTR0_SJW_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NBTR0_TSEG1 (rw) */
#define RBA_REG_CAN_NBTR0_TSEG1_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NBTR0_TSEG1_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NBTR0_TSEG2 (rw) */
#define RBA_REG_CAN_NBTR0_TSEG2_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NBTR0_TSEG2_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NBTR0_DIV8 (rw) */
#define RBA_REG_CAN_NBTR0_DIV8_POS                                         RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NBTR0_DIV8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR0_FTX (rw) */
#define RBA_REG_CAN_NBTR0_FTX_POS                                          RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NBTR0_FTX_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT0_REC (rwh) */
#define RBA_REG_CAN_NECNT0_REC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NECNT0_REC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT0_TEC (rwh) */
#define RBA_REG_CAN_NECNT0_TEC_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NECNT0_TEC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT0_EWRNLVL (rw) */
#define RBA_REG_CAN_NECNT0_EWRNLVL_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NECNT0_EWRNLVL_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT0_LETD (rh) */
#define RBA_REG_CAN_NECNT0_LETD_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NECNT0_LETD_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT0_LEINC (rh) */
#define RBA_REG_CAN_NECNT0_LEINC_POS                                       RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_NECNT0_LEINC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR0_CFC (rwh) */
#define RBA_REG_CAN_NFCR0_CFC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NFCR0_CFC_LEN                                          RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NFCR0_CFSEL (rw) */
#define RBA_REG_CAN_NFCR0_CFSEL_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NFCR0_CFSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NFCR0_CFMOD (rw) */
#define RBA_REG_CAN_NFCR0_CFMOD_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_NFCR0_CFMOD_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NFCR0_CFCIE (rw) */
#define RBA_REG_CAN_NFCR0_CFCIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NFCR0_CFCIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR0_CFCOV (rwh) */
#define RBA_REG_CAN_NFCR0_CFCOV_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NFCR0_CFCOV_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCCR0_TPSC (rw) */
#define RBA_REG_CAN_NTCCR0_TPSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTCCR0_TPSC_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTCCR0_TRIGSRC (rw) */
#define RBA_REG_CAN_NTCCR0_TRIGSRC_POS                                     RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_NTCCR0_TRIGSRC_LEN                                     RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTRTR0_RELOAD (rw) */
#define RBA_REG_CAN_NTRTR0_RELOAD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTRTR0_RELOAD_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTRTR0_TEIE (rw) */
#define RBA_REG_CAN_NTRTR0_TEIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NTRTR0_TEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTRTR0_TE (rwh) */
#define RBA_REG_CAN_NTRTR0_TE_POS                                          RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NTRTR0_TE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTATTR0_RELOAD (rw) */
#define RBA_REG_CAN_NTATTR0_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTATTR0_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTATTR0_TXMO (rw) */
#define RBA_REG_CAN_NTATTR0_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTATTR0_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTATTR0_STRT (rw) */
#define RBA_REG_CAN_NTATTR0_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTATTR0_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTBTTR0_RELOAD (rw) */
#define RBA_REG_CAN_NTBTTR0_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTBTTR0_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTBTTR0_TXMO (rw) */
#define RBA_REG_CAN_NTBTTR0_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTBTTR0_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTBTTR0_STRT (rw) */
#define RBA_REG_CAN_NTBTTR0_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTBTTR0_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCTTR0_RELOAD (rw) */
#define RBA_REG_CAN_NTCTTR0_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTCTTR0_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTCTTR0_TXMO (rw) */
#define RBA_REG_CAN_NTCTTR0_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTCTTR0_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTCTTR0_STRT (rw) */
#define RBA_REG_CAN_NTCTTR0_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTCTTR0_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR1_INIT (rwh) */
#define RBA_REG_CAN_NCR1_INIT_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NCR1_INIT_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR1_TRIE (rw) */
#define RBA_REG_CAN_NCR1_TRIE_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_NCR1_TRIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR1_LECIE (rw) */
#define RBA_REG_CAN_NCR1_LECIE_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_NCR1_LECIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR1_ALIE (rw) */
#define RBA_REG_CAN_NCR1_ALIE_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NCR1_ALIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR1_CANDIS (rw) */
#define RBA_REG_CAN_NCR1_CANDIS_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NCR1_CANDIS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR1_TXDIS (rw) */
#define RBA_REG_CAN_NCR1_TXDIS_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NCR1_TXDIS_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR1_CCE (rw) */
#define RBA_REG_CAN_NCR1_CCE_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NCR1_CCE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR1_CALM (rw) */
#define RBA_REG_CAN_NCR1_CALM_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NCR1_CALM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR1_SUSEN (rw) */
#define RBA_REG_CAN_NCR1_SUSEN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NCR1_SUSEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR1_LEC (rwh) */
#define RBA_REG_CAN_NSR1_LEC_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NSR1_LEC_LEN                                           RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NSR1_TXOK (rwh) */
#define RBA_REG_CAN_NSR1_TXOK_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NSR1_TXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR1_RXOK (rwh) */
#define RBA_REG_CAN_NSR1_RXOK_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NSR1_RXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR1_ALERT (rwh) */
#define RBA_REG_CAN_NSR1_ALERT_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NSR1_ALERT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR1_EWRN (rh) */
#define RBA_REG_CAN_NSR1_EWRN_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NSR1_EWRN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR1_BOFF (rh) */
#define RBA_REG_CAN_NSR1_BOFF_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NSR1_BOFF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR1_LLE (rwh) */
#define RBA_REG_CAN_NSR1_LLE_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NSR1_LLE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR1_LOE (rwh) */
#define RBA_REG_CAN_NSR1_LOE_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NSR1_LOE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR1_SUSACK (rh) */
#define RBA_REG_CAN_NSR1_SUSACK_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_NSR1_SUSACK_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NIPR1_ALINP (rw) */
#define RBA_REG_CAN_NIPR1_ALINP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NIPR1_ALINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR1_LECINP (rw) */
#define RBA_REG_CAN_NIPR1_LECINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NIPR1_LECINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR1_TRINP (rw) */
#define RBA_REG_CAN_NIPR1_TRINP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NIPR1_TRINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR1_CFCINP (rw) */
#define RBA_REG_CAN_NIPR1_CFCINP_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NIPR1_CFCINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR1_TEINP (rw) */
#define RBA_REG_CAN_NIPR1_TEINP_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NIPR1_TEINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NPCR1_RXSEL (rw) */
#define RBA_REG_CAN_NPCR1_RXSEL_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NPCR1_RXSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NPCR1_LBM (rw) */
#define RBA_REG_CAN_NPCR1_LBM_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NPCR1_LBM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR1_BRP (rw) */
#define RBA_REG_CAN_NBTR1_BRP_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NBTR1_BRP_LEN                                          RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NBTR1_SJW (rw) */
#define RBA_REG_CAN_NBTR1_SJW_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NBTR1_SJW_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NBTR1_TSEG1 (rw) */
#define RBA_REG_CAN_NBTR1_TSEG1_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NBTR1_TSEG1_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NBTR1_TSEG2 (rw) */
#define RBA_REG_CAN_NBTR1_TSEG2_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NBTR1_TSEG2_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NBTR1_DIV8 (rw) */
#define RBA_REG_CAN_NBTR1_DIV8_POS                                         RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NBTR1_DIV8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR1_FTX (rw) */
#define RBA_REG_CAN_NBTR1_FTX_POS                                          RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NBTR1_FTX_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT1_REC (rwh) */
#define RBA_REG_CAN_NECNT1_REC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NECNT1_REC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT1_TEC (rwh) */
#define RBA_REG_CAN_NECNT1_TEC_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NECNT1_TEC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT1_EWRNLVL (rw) */
#define RBA_REG_CAN_NECNT1_EWRNLVL_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NECNT1_EWRNLVL_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT1_LETD (rh) */
#define RBA_REG_CAN_NECNT1_LETD_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NECNT1_LETD_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT1_LEINC (rh) */
#define RBA_REG_CAN_NECNT1_LEINC_POS                                       RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_NECNT1_LEINC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR1_CFC (rwh) */
#define RBA_REG_CAN_NFCR1_CFC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NFCR1_CFC_LEN                                          RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NFCR1_CFSEL (rw) */
#define RBA_REG_CAN_NFCR1_CFSEL_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NFCR1_CFSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NFCR1_CFMOD (rw) */
#define RBA_REG_CAN_NFCR1_CFMOD_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_NFCR1_CFMOD_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NFCR1_CFCIE (rw) */
#define RBA_REG_CAN_NFCR1_CFCIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NFCR1_CFCIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR1_CFCOV (rwh) */
#define RBA_REG_CAN_NFCR1_CFCOV_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NFCR1_CFCOV_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCCR1_TPSC (rw) */
#define RBA_REG_CAN_NTCCR1_TPSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTCCR1_TPSC_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTCCR1_TRIGSRC (rw) */
#define RBA_REG_CAN_NTCCR1_TRIGSRC_POS                                     RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_NTCCR1_TRIGSRC_LEN                                     RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTRTR1_RELOAD (rw) */
#define RBA_REG_CAN_NTRTR1_RELOAD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTRTR1_RELOAD_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTRTR1_TEIE (rw) */
#define RBA_REG_CAN_NTRTR1_TEIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NTRTR1_TEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTRTR1_TE (rwh) */
#define RBA_REG_CAN_NTRTR1_TE_POS                                          RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NTRTR1_TE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTATTR1_RELOAD (rw) */
#define RBA_REG_CAN_NTATTR1_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTATTR1_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTATTR1_TXMO (rw) */
#define RBA_REG_CAN_NTATTR1_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTATTR1_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTATTR1_STRT (rw) */
#define RBA_REG_CAN_NTATTR1_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTATTR1_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTBTTR1_RELOAD (rw) */
#define RBA_REG_CAN_NTBTTR1_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTBTTR1_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTBTTR1_TXMO (rw) */
#define RBA_REG_CAN_NTBTTR1_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTBTTR1_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTBTTR1_STRT (rw) */
#define RBA_REG_CAN_NTBTTR1_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTBTTR1_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCTTR1_RELOAD (rw) */
#define RBA_REG_CAN_NTCTTR1_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTCTTR1_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTCTTR1_TXMO (rw) */
#define RBA_REG_CAN_NTCTTR1_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTCTTR1_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTCTTR1_STRT (rw) */
#define RBA_REG_CAN_NTCTTR1_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTCTTR1_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR2_INIT (rwh) */
#define RBA_REG_CAN_NCR2_INIT_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NCR2_INIT_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR2_TRIE (rw) */
#define RBA_REG_CAN_NCR2_TRIE_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_NCR2_TRIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR2_LECIE (rw) */
#define RBA_REG_CAN_NCR2_LECIE_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_NCR2_LECIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR2_ALIE (rw) */
#define RBA_REG_CAN_NCR2_ALIE_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NCR2_ALIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR2_CANDIS (rw) */
#define RBA_REG_CAN_NCR2_CANDIS_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NCR2_CANDIS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR2_TXDIS (rw) */
#define RBA_REG_CAN_NCR2_TXDIS_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NCR2_TXDIS_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR2_CCE (rw) */
#define RBA_REG_CAN_NCR2_CCE_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NCR2_CCE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR2_CALM (rw) */
#define RBA_REG_CAN_NCR2_CALM_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NCR2_CALM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR2_SUSEN (rw) */
#define RBA_REG_CAN_NCR2_SUSEN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NCR2_SUSEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR2_LEC (rwh) */
#define RBA_REG_CAN_NSR2_LEC_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NSR2_LEC_LEN                                           RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NSR2_TXOK (rwh) */
#define RBA_REG_CAN_NSR2_TXOK_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NSR2_TXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR2_RXOK (rwh) */
#define RBA_REG_CAN_NSR2_RXOK_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NSR2_RXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR2_ALERT (rwh) */
#define RBA_REG_CAN_NSR2_ALERT_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NSR2_ALERT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR2_EWRN (rh) */
#define RBA_REG_CAN_NSR2_EWRN_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NSR2_EWRN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR2_BOFF (rh) */
#define RBA_REG_CAN_NSR2_BOFF_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NSR2_BOFF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR2_LLE (rwh) */
#define RBA_REG_CAN_NSR2_LLE_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NSR2_LLE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR2_LOE (rwh) */
#define RBA_REG_CAN_NSR2_LOE_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NSR2_LOE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR2_SUSACK (rh) */
#define RBA_REG_CAN_NSR2_SUSACK_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_NSR2_SUSACK_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NIPR2_ALINP (rw) */
#define RBA_REG_CAN_NIPR2_ALINP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NIPR2_ALINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR2_LECINP (rw) */
#define RBA_REG_CAN_NIPR2_LECINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NIPR2_LECINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR2_TRINP (rw) */
#define RBA_REG_CAN_NIPR2_TRINP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NIPR2_TRINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR2_CFCINP (rw) */
#define RBA_REG_CAN_NIPR2_CFCINP_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NIPR2_CFCINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR2_TEINP (rw) */
#define RBA_REG_CAN_NIPR2_TEINP_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NIPR2_TEINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NPCR2_RXSEL (rw) */
#define RBA_REG_CAN_NPCR2_RXSEL_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NPCR2_RXSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NPCR2_LBM (rw) */
#define RBA_REG_CAN_NPCR2_LBM_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NPCR2_LBM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR2_BRP (rw) */
#define RBA_REG_CAN_NBTR2_BRP_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NBTR2_BRP_LEN                                          RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NBTR2_SJW (rw) */
#define RBA_REG_CAN_NBTR2_SJW_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NBTR2_SJW_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NBTR2_TSEG1 (rw) */
#define RBA_REG_CAN_NBTR2_TSEG1_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NBTR2_TSEG1_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NBTR2_TSEG2 (rw) */
#define RBA_REG_CAN_NBTR2_TSEG2_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NBTR2_TSEG2_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NBTR2_DIV8 (rw) */
#define RBA_REG_CAN_NBTR2_DIV8_POS                                         RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NBTR2_DIV8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR2_FTX (rw) */
#define RBA_REG_CAN_NBTR2_FTX_POS                                          RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NBTR2_FTX_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT2_REC (rwh) */
#define RBA_REG_CAN_NECNT2_REC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NECNT2_REC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT2_TEC (rwh) */
#define RBA_REG_CAN_NECNT2_TEC_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NECNT2_TEC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT2_EWRNLVL (rw) */
#define RBA_REG_CAN_NECNT2_EWRNLVL_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NECNT2_EWRNLVL_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT2_LETD (rh) */
#define RBA_REG_CAN_NECNT2_LETD_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NECNT2_LETD_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT2_LEINC (rh) */
#define RBA_REG_CAN_NECNT2_LEINC_POS                                       RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_NECNT2_LEINC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR2_CFC (rwh) */
#define RBA_REG_CAN_NFCR2_CFC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NFCR2_CFC_LEN                                          RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NFCR2_CFSEL (rw) */
#define RBA_REG_CAN_NFCR2_CFSEL_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NFCR2_CFSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NFCR2_CFMOD (rw) */
#define RBA_REG_CAN_NFCR2_CFMOD_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_NFCR2_CFMOD_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NFCR2_CFCIE (rw) */
#define RBA_REG_CAN_NFCR2_CFCIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NFCR2_CFCIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR2_CFCOV (rwh) */
#define RBA_REG_CAN_NFCR2_CFCOV_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NFCR2_CFCOV_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCCR2_TPSC (rw) */
#define RBA_REG_CAN_NTCCR2_TPSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTCCR2_TPSC_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTCCR2_TRIGSRC (rw) */
#define RBA_REG_CAN_NTCCR2_TRIGSRC_POS                                     RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_NTCCR2_TRIGSRC_LEN                                     RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTRTR2_RELOAD (rw) */
#define RBA_REG_CAN_NTRTR2_RELOAD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTRTR2_RELOAD_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTRTR2_TEIE (rw) */
#define RBA_REG_CAN_NTRTR2_TEIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NTRTR2_TEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTRTR2_TE (rwh) */
#define RBA_REG_CAN_NTRTR2_TE_POS                                          RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NTRTR2_TE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTATTR2_RELOAD (rw) */
#define RBA_REG_CAN_NTATTR2_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTATTR2_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTATTR2_TXMO (rw) */
#define RBA_REG_CAN_NTATTR2_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTATTR2_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTATTR2_STRT (rw) */
#define RBA_REG_CAN_NTATTR2_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTATTR2_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTBTTR2_RELOAD (rw) */
#define RBA_REG_CAN_NTBTTR2_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTBTTR2_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTBTTR2_TXMO (rw) */
#define RBA_REG_CAN_NTBTTR2_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTBTTR2_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTBTTR2_STRT (rw) */
#define RBA_REG_CAN_NTBTTR2_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTBTTR2_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCTTR2_RELOAD (rw) */
#define RBA_REG_CAN_NTCTTR2_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTCTTR2_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTCTTR2_TXMO (rw) */
#define RBA_REG_CAN_NTCTTR2_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTCTTR2_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTCTTR2_STRT (rw) */
#define RBA_REG_CAN_NTCTTR2_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTCTTR2_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR3_INIT (rwh) */
#define RBA_REG_CAN_NCR3_INIT_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NCR3_INIT_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR3_TRIE (rw) */
#define RBA_REG_CAN_NCR3_TRIE_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_NCR3_TRIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR3_LECIE (rw) */
#define RBA_REG_CAN_NCR3_LECIE_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_NCR3_LECIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR3_ALIE (rw) */
#define RBA_REG_CAN_NCR3_ALIE_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NCR3_ALIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR3_CANDIS (rw) */
#define RBA_REG_CAN_NCR3_CANDIS_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NCR3_CANDIS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR3_TXDIS (rw) */
#define RBA_REG_CAN_NCR3_TXDIS_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NCR3_TXDIS_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR3_CCE (rw) */
#define RBA_REG_CAN_NCR3_CCE_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NCR3_CCE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR3_CALM (rw) */
#define RBA_REG_CAN_NCR3_CALM_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NCR3_CALM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR3_SUSEN (rw) */
#define RBA_REG_CAN_NCR3_SUSEN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NCR3_SUSEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR3_LEC (rwh) */
#define RBA_REG_CAN_NSR3_LEC_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NSR3_LEC_LEN                                           RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NSR3_TXOK (rwh) */
#define RBA_REG_CAN_NSR3_TXOK_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NSR3_TXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR3_RXOK (rwh) */
#define RBA_REG_CAN_NSR3_RXOK_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NSR3_RXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR3_ALERT (rwh) */
#define RBA_REG_CAN_NSR3_ALERT_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NSR3_ALERT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR3_EWRN (rh) */
#define RBA_REG_CAN_NSR3_EWRN_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NSR3_EWRN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR3_BOFF (rh) */
#define RBA_REG_CAN_NSR3_BOFF_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NSR3_BOFF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR3_LLE (rwh) */
#define RBA_REG_CAN_NSR3_LLE_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NSR3_LLE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR3_LOE (rwh) */
#define RBA_REG_CAN_NSR3_LOE_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NSR3_LOE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR3_SUSACK (rh) */
#define RBA_REG_CAN_NSR3_SUSACK_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_NSR3_SUSACK_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NIPR3_ALINP (rw) */
#define RBA_REG_CAN_NIPR3_ALINP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NIPR3_ALINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR3_LECINP (rw) */
#define RBA_REG_CAN_NIPR3_LECINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NIPR3_LECINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR3_TRINP (rw) */
#define RBA_REG_CAN_NIPR3_TRINP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NIPR3_TRINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR3_CFCINP (rw) */
#define RBA_REG_CAN_NIPR3_CFCINP_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NIPR3_CFCINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR3_TEINP (rw) */
#define RBA_REG_CAN_NIPR3_TEINP_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NIPR3_TEINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NPCR3_RXSEL (rw) */
#define RBA_REG_CAN_NPCR3_RXSEL_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NPCR3_RXSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NPCR3_LBM (rw) */
#define RBA_REG_CAN_NPCR3_LBM_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NPCR3_LBM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR3_BRP (rw) */
#define RBA_REG_CAN_NBTR3_BRP_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NBTR3_BRP_LEN                                          RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NBTR3_SJW (rw) */
#define RBA_REG_CAN_NBTR3_SJW_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NBTR3_SJW_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NBTR3_TSEG1 (rw) */
#define RBA_REG_CAN_NBTR3_TSEG1_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NBTR3_TSEG1_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NBTR3_TSEG2 (rw) */
#define RBA_REG_CAN_NBTR3_TSEG2_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NBTR3_TSEG2_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NBTR3_DIV8 (rw) */
#define RBA_REG_CAN_NBTR3_DIV8_POS                                         RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NBTR3_DIV8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR3_FTX (rw) */
#define RBA_REG_CAN_NBTR3_FTX_POS                                          RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NBTR3_FTX_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT3_REC (rwh) */
#define RBA_REG_CAN_NECNT3_REC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NECNT3_REC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT3_TEC (rwh) */
#define RBA_REG_CAN_NECNT3_TEC_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NECNT3_TEC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT3_EWRNLVL (rw) */
#define RBA_REG_CAN_NECNT3_EWRNLVL_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NECNT3_EWRNLVL_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT3_LETD (rh) */
#define RBA_REG_CAN_NECNT3_LETD_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NECNT3_LETD_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT3_LEINC (rh) */
#define RBA_REG_CAN_NECNT3_LEINC_POS                                       RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_NECNT3_LEINC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR3_CFC (rwh) */
#define RBA_REG_CAN_NFCR3_CFC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NFCR3_CFC_LEN                                          RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NFCR3_CFSEL (rw) */
#define RBA_REG_CAN_NFCR3_CFSEL_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NFCR3_CFSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NFCR3_CFMOD (rw) */
#define RBA_REG_CAN_NFCR3_CFMOD_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_NFCR3_CFMOD_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NFCR3_CFCIE (rw) */
#define RBA_REG_CAN_NFCR3_CFCIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NFCR3_CFCIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR3_CFCOV (rwh) */
#define RBA_REG_CAN_NFCR3_CFCOV_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NFCR3_CFCOV_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCCR3_TPSC (rw) */
#define RBA_REG_CAN_NTCCR3_TPSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTCCR3_TPSC_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTCCR3_TRIGSRC (rw) */
#define RBA_REG_CAN_NTCCR3_TRIGSRC_POS                                     RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_NTCCR3_TRIGSRC_LEN                                     RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTRTR3_RELOAD (rw) */
#define RBA_REG_CAN_NTRTR3_RELOAD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTRTR3_RELOAD_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTRTR3_TEIE (rw) */
#define RBA_REG_CAN_NTRTR3_TEIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NTRTR3_TEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTRTR3_TE (rwh) */
#define RBA_REG_CAN_NTRTR3_TE_POS                                          RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NTRTR3_TE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTATTR3_RELOAD (rw) */
#define RBA_REG_CAN_NTATTR3_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTATTR3_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTATTR3_TXMO (rw) */
#define RBA_REG_CAN_NTATTR3_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTATTR3_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTATTR3_STRT (rw) */
#define RBA_REG_CAN_NTATTR3_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTATTR3_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTBTTR3_RELOAD (rw) */
#define RBA_REG_CAN_NTBTTR3_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTBTTR3_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTBTTR3_TXMO (rw) */
#define RBA_REG_CAN_NTBTTR3_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTBTTR3_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTBTTR3_STRT (rw) */
#define RBA_REG_CAN_NTBTTR3_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTBTTR3_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCTTR3_RELOAD (rw) */
#define RBA_REG_CAN_NTCTTR3_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTCTTR3_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTCTTR3_TXMO (rw) */
#define RBA_REG_CAN_NTCTTR3_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTCTTR3_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTCTTR3_STRT (rw) */
#define RBA_REG_CAN_NTCTTR3_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTCTTR3_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR4_INIT (rwh) */
#define RBA_REG_CAN_NCR4_INIT_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NCR4_INIT_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR4_TRIE (rw) */
#define RBA_REG_CAN_NCR4_TRIE_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_NCR4_TRIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR4_LECIE (rw) */
#define RBA_REG_CAN_NCR4_LECIE_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_NCR4_LECIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR4_ALIE (rw) */
#define RBA_REG_CAN_NCR4_ALIE_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NCR4_ALIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR4_CANDIS (rw) */
#define RBA_REG_CAN_NCR4_CANDIS_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NCR4_CANDIS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR4_TXDIS (rw) */
#define RBA_REG_CAN_NCR4_TXDIS_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NCR4_TXDIS_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR4_CCE (rw) */
#define RBA_REG_CAN_NCR4_CCE_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NCR4_CCE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR4_CALM (rw) */
#define RBA_REG_CAN_NCR4_CALM_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NCR4_CALM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR4_SUSEN (rw) */
#define RBA_REG_CAN_NCR4_SUSEN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NCR4_SUSEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR4_LEC (rwh) */
#define RBA_REG_CAN_NSR4_LEC_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NSR4_LEC_LEN                                           RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NSR4_TXOK (rwh) */
#define RBA_REG_CAN_NSR4_TXOK_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NSR4_TXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR4_RXOK (rwh) */
#define RBA_REG_CAN_NSR4_RXOK_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NSR4_RXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR4_ALERT (rwh) */
#define RBA_REG_CAN_NSR4_ALERT_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NSR4_ALERT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR4_EWRN (rh) */
#define RBA_REG_CAN_NSR4_EWRN_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NSR4_EWRN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR4_BOFF (rh) */
#define RBA_REG_CAN_NSR4_BOFF_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NSR4_BOFF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR4_LLE (rwh) */
#define RBA_REG_CAN_NSR4_LLE_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NSR4_LLE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR4_LOE (rwh) */
#define RBA_REG_CAN_NSR4_LOE_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NSR4_LOE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR4_SUSACK (rh) */
#define RBA_REG_CAN_NSR4_SUSACK_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_NSR4_SUSACK_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NIPR4_ALINP (rw) */
#define RBA_REG_CAN_NIPR4_ALINP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NIPR4_ALINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR4_LECINP (rw) */
#define RBA_REG_CAN_NIPR4_LECINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NIPR4_LECINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR4_TRINP (rw) */
#define RBA_REG_CAN_NIPR4_TRINP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NIPR4_TRINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR4_CFCINP (rw) */
#define RBA_REG_CAN_NIPR4_CFCINP_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NIPR4_CFCINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR4_TEINP (rw) */
#define RBA_REG_CAN_NIPR4_TEINP_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NIPR4_TEINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NPCR4_RXSEL (rw) */
#define RBA_REG_CAN_NPCR4_RXSEL_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NPCR4_RXSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NPCR4_LBM (rw) */
#define RBA_REG_CAN_NPCR4_LBM_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NPCR4_LBM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR4_BRP (rw) */
#define RBA_REG_CAN_NBTR4_BRP_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NBTR4_BRP_LEN                                          RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NBTR4_SJW (rw) */
#define RBA_REG_CAN_NBTR4_SJW_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NBTR4_SJW_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NBTR4_TSEG1 (rw) */
#define RBA_REG_CAN_NBTR4_TSEG1_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NBTR4_TSEG1_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NBTR4_TSEG2 (rw) */
#define RBA_REG_CAN_NBTR4_TSEG2_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NBTR4_TSEG2_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NBTR4_DIV8 (rw) */
#define RBA_REG_CAN_NBTR4_DIV8_POS                                         RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NBTR4_DIV8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR4_FTX (rw) */
#define RBA_REG_CAN_NBTR4_FTX_POS                                          RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NBTR4_FTX_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT4_REC (rwh) */
#define RBA_REG_CAN_NECNT4_REC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NECNT4_REC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT4_TEC (rwh) */
#define RBA_REG_CAN_NECNT4_TEC_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NECNT4_TEC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT4_EWRNLVL (rw) */
#define RBA_REG_CAN_NECNT4_EWRNLVL_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NECNT4_EWRNLVL_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT4_LETD (rh) */
#define RBA_REG_CAN_NECNT4_LETD_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NECNT4_LETD_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT4_LEINC (rh) */
#define RBA_REG_CAN_NECNT4_LEINC_POS                                       RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_NECNT4_LEINC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR4_CFC (rwh) */
#define RBA_REG_CAN_NFCR4_CFC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NFCR4_CFC_LEN                                          RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NFCR4_CFSEL (rw) */
#define RBA_REG_CAN_NFCR4_CFSEL_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NFCR4_CFSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NFCR4_CFMOD (rw) */
#define RBA_REG_CAN_NFCR4_CFMOD_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_NFCR4_CFMOD_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NFCR4_CFCIE (rw) */
#define RBA_REG_CAN_NFCR4_CFCIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NFCR4_CFCIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR4_CFCOV (rwh) */
#define RBA_REG_CAN_NFCR4_CFCOV_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NFCR4_CFCOV_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCCR4_TPSC (rw) */
#define RBA_REG_CAN_NTCCR4_TPSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTCCR4_TPSC_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTCCR4_TRIGSRC (rw) */
#define RBA_REG_CAN_NTCCR4_TRIGSRC_POS                                     RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_NTCCR4_TRIGSRC_LEN                                     RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTRTR4_RELOAD (rw) */
#define RBA_REG_CAN_NTRTR4_RELOAD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTRTR4_RELOAD_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTRTR4_TEIE (rw) */
#define RBA_REG_CAN_NTRTR4_TEIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NTRTR4_TEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTRTR4_TE (rwh) */
#define RBA_REG_CAN_NTRTR4_TE_POS                                          RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NTRTR4_TE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTATTR4_RELOAD (rw) */
#define RBA_REG_CAN_NTATTR4_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTATTR4_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTATTR4_TXMO (rw) */
#define RBA_REG_CAN_NTATTR4_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTATTR4_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTATTR4_STRT (rw) */
#define RBA_REG_CAN_NTATTR4_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTATTR4_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTBTTR4_RELOAD (rw) */
#define RBA_REG_CAN_NTBTTR4_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTBTTR4_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTBTTR4_TXMO (rw) */
#define RBA_REG_CAN_NTBTTR4_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTBTTR4_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTBTTR4_STRT (rw) */
#define RBA_REG_CAN_NTBTTR4_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTBTTR4_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCTTR4_RELOAD (rw) */
#define RBA_REG_CAN_NTCTTR4_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTCTTR4_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTCTTR4_TXMO (rw) */
#define RBA_REG_CAN_NTCTTR4_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTCTTR4_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTCTTR4_STRT (rw) */
#define RBA_REG_CAN_NTCTTR4_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTCTTR4_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR5_INIT (rwh) */
#define RBA_REG_CAN_NCR5_INIT_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NCR5_INIT_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR5_TRIE (rw) */
#define RBA_REG_CAN_NCR5_TRIE_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_NCR5_TRIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR5_LECIE (rw) */
#define RBA_REG_CAN_NCR5_LECIE_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_NCR5_LECIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR5_ALIE (rw) */
#define RBA_REG_CAN_NCR5_ALIE_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NCR5_ALIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR5_CANDIS (rw) */
#define RBA_REG_CAN_NCR5_CANDIS_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NCR5_CANDIS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR5_TXDIS (rw) */
#define RBA_REG_CAN_NCR5_TXDIS_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NCR5_TXDIS_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR5_CCE (rw) */
#define RBA_REG_CAN_NCR5_CCE_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NCR5_CCE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR5_CALM (rw) */
#define RBA_REG_CAN_NCR5_CALM_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NCR5_CALM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR5_SUSEN (rw) */
#define RBA_REG_CAN_NCR5_SUSEN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NCR5_SUSEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR5_LEC (rwh) */
#define RBA_REG_CAN_NSR5_LEC_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NSR5_LEC_LEN                                           RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NSR5_TXOK (rwh) */
#define RBA_REG_CAN_NSR5_TXOK_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NSR5_TXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR5_RXOK (rwh) */
#define RBA_REG_CAN_NSR5_RXOK_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NSR5_RXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR5_ALERT (rwh) */
#define RBA_REG_CAN_NSR5_ALERT_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NSR5_ALERT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR5_EWRN (rh) */
#define RBA_REG_CAN_NSR5_EWRN_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NSR5_EWRN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR5_BOFF (rh) */
#define RBA_REG_CAN_NSR5_BOFF_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NSR5_BOFF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR5_LLE (rwh) */
#define RBA_REG_CAN_NSR5_LLE_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NSR5_LLE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR5_LOE (rwh) */
#define RBA_REG_CAN_NSR5_LOE_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NSR5_LOE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR5_SUSACK (rh) */
#define RBA_REG_CAN_NSR5_SUSACK_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_NSR5_SUSACK_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NIPR5_ALINP (rw) */
#define RBA_REG_CAN_NIPR5_ALINP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NIPR5_ALINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR5_LECINP (rw) */
#define RBA_REG_CAN_NIPR5_LECINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NIPR5_LECINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR5_TRINP (rw) */
#define RBA_REG_CAN_NIPR5_TRINP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NIPR5_TRINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR5_CFCINP (rw) */
#define RBA_REG_CAN_NIPR5_CFCINP_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NIPR5_CFCINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR5_TEINP (rw) */
#define RBA_REG_CAN_NIPR5_TEINP_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NIPR5_TEINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NPCR5_RXSEL (rw) */
#define RBA_REG_CAN_NPCR5_RXSEL_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NPCR5_RXSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NPCR5_LBM (rw) */
#define RBA_REG_CAN_NPCR5_LBM_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NPCR5_LBM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR5_BRP (rw) */
#define RBA_REG_CAN_NBTR5_BRP_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NBTR5_BRP_LEN                                          RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NBTR5_SJW (rw) */
#define RBA_REG_CAN_NBTR5_SJW_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NBTR5_SJW_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NBTR5_TSEG1 (rw) */
#define RBA_REG_CAN_NBTR5_TSEG1_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NBTR5_TSEG1_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NBTR5_TSEG2 (rw) */
#define RBA_REG_CAN_NBTR5_TSEG2_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NBTR5_TSEG2_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NBTR5_DIV8 (rw) */
#define RBA_REG_CAN_NBTR5_DIV8_POS                                         RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NBTR5_DIV8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR5_FTX (rw) */
#define RBA_REG_CAN_NBTR5_FTX_POS                                          RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NBTR5_FTX_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT5_REC (rwh) */
#define RBA_REG_CAN_NECNT5_REC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NECNT5_REC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT5_TEC (rwh) */
#define RBA_REG_CAN_NECNT5_TEC_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NECNT5_TEC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT5_EWRNLVL (rw) */
#define RBA_REG_CAN_NECNT5_EWRNLVL_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NECNT5_EWRNLVL_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT5_LETD (rh) */
#define RBA_REG_CAN_NECNT5_LETD_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NECNT5_LETD_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT5_LEINC (rh) */
#define RBA_REG_CAN_NECNT5_LEINC_POS                                       RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_NECNT5_LEINC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR5_CFC (rwh) */
#define RBA_REG_CAN_NFCR5_CFC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NFCR5_CFC_LEN                                          RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NFCR5_CFSEL (rw) */
#define RBA_REG_CAN_NFCR5_CFSEL_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NFCR5_CFSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NFCR5_CFMOD (rw) */
#define RBA_REG_CAN_NFCR5_CFMOD_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_NFCR5_CFMOD_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NFCR5_CFCIE (rw) */
#define RBA_REG_CAN_NFCR5_CFCIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NFCR5_CFCIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR5_CFCOV (rwh) */
#define RBA_REG_CAN_NFCR5_CFCOV_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NFCR5_CFCOV_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCCR5_TPSC (rw) */
#define RBA_REG_CAN_NTCCR5_TPSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTCCR5_TPSC_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTCCR5_TRIGSRC (rw) */
#define RBA_REG_CAN_NTCCR5_TRIGSRC_POS                                     RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_NTCCR5_TRIGSRC_LEN                                     RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTRTR5_RELOAD (rw) */
#define RBA_REG_CAN_NTRTR5_RELOAD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTRTR5_RELOAD_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTRTR5_TEIE (rw) */
#define RBA_REG_CAN_NTRTR5_TEIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NTRTR5_TEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTRTR5_TE (rwh) */
#define RBA_REG_CAN_NTRTR5_TE_POS                                          RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NTRTR5_TE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTATTR5_RELOAD (rw) */
#define RBA_REG_CAN_NTATTR5_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTATTR5_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTATTR5_TXMO (rw) */
#define RBA_REG_CAN_NTATTR5_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTATTR5_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTATTR5_STRT (rw) */
#define RBA_REG_CAN_NTATTR5_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTATTR5_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTBTTR5_RELOAD (rw) */
#define RBA_REG_CAN_NTBTTR5_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTBTTR5_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTBTTR5_TXMO (rw) */
#define RBA_REG_CAN_NTBTTR5_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTBTTR5_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTBTTR5_STRT (rw) */
#define RBA_REG_CAN_NTBTTR5_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTBTTR5_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCTTR5_RELOAD (rw) */
#define RBA_REG_CAN_NTCTTR5_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTCTTR5_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTCTTR5_TXMO (rw) */
#define RBA_REG_CAN_NTCTTR5_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTCTTR5_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTCTTR5_STRT (rw) */
#define RBA_REG_CAN_NTCTTR5_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTCTTR5_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR6_INIT (rwh) */
#define RBA_REG_CAN_NCR6_INIT_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NCR6_INIT_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR6_TRIE (rw) */
#define RBA_REG_CAN_NCR6_TRIE_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_NCR6_TRIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR6_LECIE (rw) */
#define RBA_REG_CAN_NCR6_LECIE_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_NCR6_LECIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR6_ALIE (rw) */
#define RBA_REG_CAN_NCR6_ALIE_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NCR6_ALIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR6_CANDIS (rw) */
#define RBA_REG_CAN_NCR6_CANDIS_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NCR6_CANDIS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR6_TXDIS (rw) */
#define RBA_REG_CAN_NCR6_TXDIS_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NCR6_TXDIS_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR6_CCE (rw) */
#define RBA_REG_CAN_NCR6_CCE_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NCR6_CCE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR6_CALM (rw) */
#define RBA_REG_CAN_NCR6_CALM_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NCR6_CALM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR6_SUSEN (rw) */
#define RBA_REG_CAN_NCR6_SUSEN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NCR6_SUSEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR6_LEC (rwh) */
#define RBA_REG_CAN_NSR6_LEC_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NSR6_LEC_LEN                                           RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NSR6_TXOK (rwh) */
#define RBA_REG_CAN_NSR6_TXOK_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NSR6_TXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR6_RXOK (rwh) */
#define RBA_REG_CAN_NSR6_RXOK_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NSR6_RXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR6_ALERT (rwh) */
#define RBA_REG_CAN_NSR6_ALERT_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NSR6_ALERT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR6_EWRN (rh) */
#define RBA_REG_CAN_NSR6_EWRN_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NSR6_EWRN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR6_BOFF (rh) */
#define RBA_REG_CAN_NSR6_BOFF_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NSR6_BOFF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR6_LLE (rwh) */
#define RBA_REG_CAN_NSR6_LLE_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NSR6_LLE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR6_LOE (rwh) */
#define RBA_REG_CAN_NSR6_LOE_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NSR6_LOE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR6_SUSACK (rh) */
#define RBA_REG_CAN_NSR6_SUSACK_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_NSR6_SUSACK_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NIPR6_ALINP (rw) */
#define RBA_REG_CAN_NIPR6_ALINP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NIPR6_ALINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR6_LECINP (rw) */
#define RBA_REG_CAN_NIPR6_LECINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NIPR6_LECINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR6_TRINP (rw) */
#define RBA_REG_CAN_NIPR6_TRINP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NIPR6_TRINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR6_CFCINP (rw) */
#define RBA_REG_CAN_NIPR6_CFCINP_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NIPR6_CFCINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR6_TEINP (rw) */
#define RBA_REG_CAN_NIPR6_TEINP_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NIPR6_TEINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NPCR6_RXSEL (rw) */
#define RBA_REG_CAN_NPCR6_RXSEL_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NPCR6_RXSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NPCR6_LBM (rw) */
#define RBA_REG_CAN_NPCR6_LBM_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NPCR6_LBM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR6_BRP (rw) */
#define RBA_REG_CAN_NBTR6_BRP_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NBTR6_BRP_LEN                                          RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NBTR6_SJW (rw) */
#define RBA_REG_CAN_NBTR6_SJW_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NBTR6_SJW_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NBTR6_TSEG1 (rw) */
#define RBA_REG_CAN_NBTR6_TSEG1_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NBTR6_TSEG1_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NBTR6_TSEG2 (rw) */
#define RBA_REG_CAN_NBTR6_TSEG2_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NBTR6_TSEG2_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NBTR6_DIV8 (rw) */
#define RBA_REG_CAN_NBTR6_DIV8_POS                                         RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NBTR6_DIV8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR6_FTX (rw) */
#define RBA_REG_CAN_NBTR6_FTX_POS                                          RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NBTR6_FTX_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT6_REC (rwh) */
#define RBA_REG_CAN_NECNT6_REC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NECNT6_REC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT6_TEC (rwh) */
#define RBA_REG_CAN_NECNT6_TEC_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NECNT6_TEC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT6_EWRNLVL (rw) */
#define RBA_REG_CAN_NECNT6_EWRNLVL_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NECNT6_EWRNLVL_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT6_LETD (rh) */
#define RBA_REG_CAN_NECNT6_LETD_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NECNT6_LETD_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT6_LEINC (rh) */
#define RBA_REG_CAN_NECNT6_LEINC_POS                                       RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_NECNT6_LEINC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR6_CFC (rwh) */
#define RBA_REG_CAN_NFCR6_CFC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NFCR6_CFC_LEN                                          RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NFCR6_CFSEL (rw) */
#define RBA_REG_CAN_NFCR6_CFSEL_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NFCR6_CFSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NFCR6_CFMOD (rw) */
#define RBA_REG_CAN_NFCR6_CFMOD_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_NFCR6_CFMOD_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NFCR6_CFCIE (rw) */
#define RBA_REG_CAN_NFCR6_CFCIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NFCR6_CFCIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR6_CFCOV (rwh) */
#define RBA_REG_CAN_NFCR6_CFCOV_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NFCR6_CFCOV_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCCR6_TPSC (rw) */
#define RBA_REG_CAN_NTCCR6_TPSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTCCR6_TPSC_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTCCR6_TRIGSRC (rw) */
#define RBA_REG_CAN_NTCCR6_TRIGSRC_POS                                     RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_NTCCR6_TRIGSRC_LEN                                     RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTRTR6_RELOAD (rw) */
#define RBA_REG_CAN_NTRTR6_RELOAD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTRTR6_RELOAD_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTRTR6_TEIE (rw) */
#define RBA_REG_CAN_NTRTR6_TEIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NTRTR6_TEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTRTR6_TE (rwh) */
#define RBA_REG_CAN_NTRTR6_TE_POS                                          RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NTRTR6_TE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTATTR6_RELOAD (rw) */
#define RBA_REG_CAN_NTATTR6_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTATTR6_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTATTR6_TXMO (rw) */
#define RBA_REG_CAN_NTATTR6_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTATTR6_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTATTR6_STRT (rw) */
#define RBA_REG_CAN_NTATTR6_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTATTR6_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTBTTR6_RELOAD (rw) */
#define RBA_REG_CAN_NTBTTR6_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTBTTR6_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTBTTR6_TXMO (rw) */
#define RBA_REG_CAN_NTBTTR6_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTBTTR6_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTBTTR6_STRT (rw) */
#define RBA_REG_CAN_NTBTTR6_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTBTTR6_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCTTR6_RELOAD (rw) */
#define RBA_REG_CAN_NTCTTR6_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTCTTR6_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTCTTR6_TXMO (rw) */
#define RBA_REG_CAN_NTCTTR6_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTCTTR6_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTCTTR6_STRT (rw) */
#define RBA_REG_CAN_NTCTTR6_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTCTTR6_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR7_INIT (rwh) */
#define RBA_REG_CAN_NCR7_INIT_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NCR7_INIT_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR7_TRIE (rw) */
#define RBA_REG_CAN_NCR7_TRIE_POS                                          RBA_REG_CAN_UL(1)
#define RBA_REG_CAN_NCR7_TRIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR7_LECIE (rw) */
#define RBA_REG_CAN_NCR7_LECIE_POS                                         RBA_REG_CAN_UL(2)
#define RBA_REG_CAN_NCR7_LECIE_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR7_ALIE (rw) */
#define RBA_REG_CAN_NCR7_ALIE_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NCR7_ALIE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR7_CANDIS (rw) */
#define RBA_REG_CAN_NCR7_CANDIS_POS                                        RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NCR7_CANDIS_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR7_TXDIS (rw) */
#define RBA_REG_CAN_NCR7_TXDIS_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NCR7_TXDIS_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR7_CCE (rw) */
#define RBA_REG_CAN_NCR7_CCE_POS                                           RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NCR7_CCE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR7_CALM (rw) */
#define RBA_REG_CAN_NCR7_CALM_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NCR7_CALM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NCR7_SUSEN (rw) */
#define RBA_REG_CAN_NCR7_SUSEN_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NCR7_SUSEN_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR7_LEC (rwh) */
#define RBA_REG_CAN_NSR7_LEC_POS                                           RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NSR7_LEC_LEN                                           RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NSR7_TXOK (rwh) */
#define RBA_REG_CAN_NSR7_TXOK_POS                                          RBA_REG_CAN_UL(3)
#define RBA_REG_CAN_NSR7_TXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR7_RXOK (rwh) */
#define RBA_REG_CAN_NSR7_RXOK_POS                                          RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NSR7_RXOK_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR7_ALERT (rwh) */
#define RBA_REG_CAN_NSR7_ALERT_POS                                         RBA_REG_CAN_UL(5)
#define RBA_REG_CAN_NSR7_ALERT_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR7_EWRN (rh) */
#define RBA_REG_CAN_NSR7_EWRN_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NSR7_EWRN_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR7_BOFF (rh) */
#define RBA_REG_CAN_NSR7_BOFF_POS                                          RBA_REG_CAN_UL(7)
#define RBA_REG_CAN_NSR7_BOFF_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR7_LLE (rwh) */
#define RBA_REG_CAN_NSR7_LLE_POS                                           RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NSR7_LLE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR7_LOE (rwh) */
#define RBA_REG_CAN_NSR7_LOE_POS                                           RBA_REG_CAN_UL(9)
#define RBA_REG_CAN_NSR7_LOE_LEN                                           RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NSR7_SUSACK (rh) */
#define RBA_REG_CAN_NSR7_SUSACK_POS                                        RBA_REG_CAN_UL(10)
#define RBA_REG_CAN_NSR7_SUSACK_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NIPR7_ALINP (rw) */
#define RBA_REG_CAN_NIPR7_ALINP_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NIPR7_ALINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR7_LECINP (rw) */
#define RBA_REG_CAN_NIPR7_LECINP_POS                                       RBA_REG_CAN_UL(4)
#define RBA_REG_CAN_NIPR7_LECINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR7_TRINP (rw) */
#define RBA_REG_CAN_NIPR7_TRINP_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NIPR7_TRINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR7_CFCINP (rw) */
#define RBA_REG_CAN_NIPR7_CFCINP_POS                                       RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NIPR7_CFCINP_LEN                                       RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NIPR7_TEINP (rw) */
#define RBA_REG_CAN_NIPR7_TEINP_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NIPR7_TEINP_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NPCR7_RXSEL (rw) */
#define RBA_REG_CAN_NPCR7_RXSEL_POS                                        RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NPCR7_RXSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NPCR7_LBM (rw) */
#define RBA_REG_CAN_NPCR7_LBM_POS                                          RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NPCR7_LBM_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR7_BRP (rw) */
#define RBA_REG_CAN_NBTR7_BRP_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NBTR7_BRP_LEN                                          RBA_REG_CAN_UL(6)

/* RBA_REG_CAN_NBTR7_SJW (rw) */
#define RBA_REG_CAN_NBTR7_SJW_POS                                          RBA_REG_CAN_UL(6)
#define RBA_REG_CAN_NBTR7_SJW_LEN                                          RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NBTR7_TSEG1 (rw) */
#define RBA_REG_CAN_NBTR7_TSEG1_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NBTR7_TSEG1_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NBTR7_TSEG2 (rw) */
#define RBA_REG_CAN_NBTR7_TSEG2_POS                                        RBA_REG_CAN_UL(12)
#define RBA_REG_CAN_NBTR7_TSEG2_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NBTR7_DIV8 (rw) */
#define RBA_REG_CAN_NBTR7_DIV8_POS                                         RBA_REG_CAN_UL(15)
#define RBA_REG_CAN_NBTR7_DIV8_LEN                                         RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NBTR7_FTX (rw) */
#define RBA_REG_CAN_NBTR7_FTX_POS                                          RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NBTR7_FTX_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT7_REC (rwh) */
#define RBA_REG_CAN_NECNT7_REC_POS                                         RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NECNT7_REC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT7_TEC (rwh) */
#define RBA_REG_CAN_NECNT7_TEC_POS                                         RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NECNT7_TEC_LEN                                         RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT7_EWRNLVL (rw) */
#define RBA_REG_CAN_NECNT7_EWRNLVL_POS                                     RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NECNT7_EWRNLVL_LEN                                     RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NECNT7_LETD (rh) */
#define RBA_REG_CAN_NECNT7_LETD_POS                                        RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NECNT7_LETD_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NECNT7_LEINC (rh) */
#define RBA_REG_CAN_NECNT7_LEINC_POS                                       RBA_REG_CAN_UL(25)
#define RBA_REG_CAN_NECNT7_LEINC_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR7_CFC (rwh) */
#define RBA_REG_CAN_NFCR7_CFC_POS                                          RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NFCR7_CFC_LEN                                          RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NFCR7_CFSEL (rw) */
#define RBA_REG_CAN_NFCR7_CFSEL_POS                                        RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NFCR7_CFSEL_LEN                                        RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NFCR7_CFMOD (rw) */
#define RBA_REG_CAN_NFCR7_CFMOD_POS                                        RBA_REG_CAN_UL(19)
#define RBA_REG_CAN_NFCR7_CFMOD_LEN                                        RBA_REG_CAN_UL(2)

/* RBA_REG_CAN_NFCR7_CFCIE (rw) */
#define RBA_REG_CAN_NFCR7_CFCIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NFCR7_CFCIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NFCR7_CFCOV (rwh) */
#define RBA_REG_CAN_NFCR7_CFCOV_POS                                        RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NFCR7_CFCOV_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCCR7_TPSC (rw) */
#define RBA_REG_CAN_NTCCR7_TPSC_POS                                        RBA_REG_CAN_UL(8)
#define RBA_REG_CAN_NTCCR7_TPSC_LEN                                        RBA_REG_CAN_UL(4)

/* RBA_REG_CAN_NTCCR7_TRIGSRC (rw) */
#define RBA_REG_CAN_NTCCR7_TRIGSRC_POS                                     RBA_REG_CAN_UL(18)
#define RBA_REG_CAN_NTCCR7_TRIGSRC_LEN                                     RBA_REG_CAN_UL(3)

/* RBA_REG_CAN_NTRTR7_RELOAD (rw) */
#define RBA_REG_CAN_NTRTR7_RELOAD_POS                                      RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTRTR7_RELOAD_LEN                                      RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTRTR7_TEIE (rw) */
#define RBA_REG_CAN_NTRTR7_TEIE_POS                                        RBA_REG_CAN_UL(22)
#define RBA_REG_CAN_NTRTR7_TEIE_LEN                                        RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTRTR7_TE (rwh) */
#define RBA_REG_CAN_NTRTR7_TE_POS                                          RBA_REG_CAN_UL(23)
#define RBA_REG_CAN_NTRTR7_TE_LEN                                          RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTATTR7_RELOAD (rw) */
#define RBA_REG_CAN_NTATTR7_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTATTR7_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTATTR7_TXMO (rw) */
#define RBA_REG_CAN_NTATTR7_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTATTR7_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTATTR7_STRT (rw) */
#define RBA_REG_CAN_NTATTR7_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTATTR7_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTBTTR7_RELOAD (rw) */
#define RBA_REG_CAN_NTBTTR7_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTBTTR7_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTBTTR7_TXMO (rw) */
#define RBA_REG_CAN_NTBTTR7_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTBTTR7_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTBTTR7_STRT (rw) */
#define RBA_REG_CAN_NTBTTR7_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTBTTR7_STRT_LEN                                       RBA_REG_CAN_UL(1)

/* RBA_REG_CAN_NTCTTR7_RELOAD (rw) */
#define RBA_REG_CAN_NTCTTR7_RELOAD_POS                                     RBA_REG_CAN_UL(0)
#define RBA_REG_CAN_NTCTTR7_RELOAD_LEN                                     RBA_REG_CAN_UL(16)

/* RBA_REG_CAN_NTCTTR7_TXMO (rw) */
#define RBA_REG_CAN_NTCTTR7_TXMO_POS                                       RBA_REG_CAN_UL(16)
#define RBA_REG_CAN_NTCTTR7_TXMO_LEN                                       RBA_REG_CAN_UL(8)

/* RBA_REG_CAN_NTCTTR7_STRT (rw) */
#define RBA_REG_CAN_NTCTTR7_STRT_POS                                       RBA_REG_CAN_UL(24)
#define RBA_REG_CAN_NTCTTR7_STRT_LEN                                       RBA_REG_CAN_UL(1)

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
