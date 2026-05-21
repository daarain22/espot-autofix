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

 #ifndef RBA_CANR_IFX_DEV4B_H
 #define RBA_CANR_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CANR_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CANR on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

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
} rba_Reg_CANR_MsgObj_tst;

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0028000] : CAN Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0028004...0xF0028007] : reserved space
    volatile uint32 ID;                                              //[0xF0028008] : Module Identification Register
    volatile uint32 FDR;                                             //[0xF002800C] : CAN Fractional Divider Register
    volatile uint32 RESERVED1[54];                                   //[0xF0028010...0xF00280E7] : reserved space
    volatile uint32 OCS;                                             //[0xF00280E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF00280EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF00280F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF00280F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF00280F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00280FC] : Access Enable Register 0
    volatile uint32 LIST[16];                                        //[0xF0028100...0xF002813C] : List Register 0
    volatile uint32 MSPND[8];                                        //[0xF0028140...0xF002815C] : Message Pending Register 0
    volatile uint32 RESERVED2[8];                                    //[0xF0028160...0xF002817F] : reserved space
    volatile uint32 MSID[8];                                         //[0xF0028180...0xF002819C] : Message Index Register 0
    volatile uint32 RESERVED3[8];                                    //[0xF00281A0...0xF00281BF] : reserved space
    volatile uint32 MSIMASK;                                         //[0xF00281C0] : Message Index Mask Register
    volatile uint32 PANCTR;                                          //[0xF00281C4] : Panel Control Register
    volatile uint32 MCR;                                             //[0xF00281C8] : Module Control Register
    volatile uint32 MITR;                                            //[0xF00281CC] : Module Interrupt Trigger Register
    volatile uint32 MECR;                                            //[0xF00281D0] : Measure Control Register
    volatile uint32 MESTAT;                                          //[0xF00281D4] : Measure Status Register
    volatile uint32 RESERVED4[10];                                   //[0xF00281D8...0xF00281FF] : reserved space
    volatile uint32 NCR0;                                            //[0xF0028200] : Node 0 Control Register
    volatile uint32 NSR0;                                            //[0xF0028204] : Node 0 Status Register
    volatile uint32 NIPR0;                                           //[0xF0028208] : Node 0 Interrupt Pointer Register
    volatile uint32 NPCR0;                                           //[0xF002820C] : Node 0 Port Control Register
    volatile uint32 NBTR0;                                           //[0xF0028210] : Node 0 Bit Timing Register
    volatile uint32 NECNT0;                                          //[0xF0028214] : Node 0 Error Counter Register
    volatile uint32 NFCR0;                                           //[0xF0028218] : Node 0 Frame Counter Register
    volatile uint32 NTCCR0;                                          //[0xF002821C] : Node 0 Timer Clock Control Register
    volatile uint32 NTRTR0;                                          //[0xF0028220] : Node 0 Timer Receive Timeout Register
    volatile uint32 NTATTR0;                                         //[0xF0028224] : Node 0 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR0;                                         //[0xF0028228] : Node 0 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR0;                                         //[0xF002822C] : Node 0 Timer C Transmit Trigger Register
    volatile uint32 RESERVED5[52];                                   //[0xF0028230...0xF00282FF] : reserved space
    volatile uint32 NCR1;                                            //[0xF0028300] : Node 1 Control Register
    volatile uint32 NSR1;                                            //[0xF0028304] : Node 1 Status Register
    volatile uint32 NIPR1;                                           //[0xF0028308] : Node 1 Interrupt Pointer Register
    volatile uint32 NPCR1;                                           //[0xF002830C] : Node 1 Port Control Register
    volatile uint32 NBTR1;                                           //[0xF0028310] : Node 1 Bit Timing Register
    volatile uint32 NECNT1;                                          //[0xF0028314] : Node 1 Error Counter Register
    volatile uint32 NFCR1;                                           //[0xF0028318] : Node 1 Frame Counter Register
    volatile uint32 NTCCR1;                                          //[0xF002831C] : Node 1 Timer Clock Control Register
    volatile uint32 NTRTR1;                                          //[0xF0028320] : Node 1 Timer Receive Timeout Register
    volatile uint32 NTATTR1;                                         //[0xF0028324] : Node 1 Timer A Transmit Trigger Register
    volatile uint32 NTBTTR1;                                         //[0xF0028328] : Node 1 Timer B Transmit Trigger Register
    volatile uint32 NTCTTR1;                                         //[0xF002832C] : Node 1 Timer C Transmit Trigger Register
    volatile uint32 RESERVED6[820];                                  //[0xF0028330...0xF0028FFF] : reserved space
    rba_Reg_CANR_MsgObj_tst        MO[128];
} rba_Reg_CANR_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CANR_tst CANR            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_CANR_CLC_DISR (RW) */
#define RBA_REG_CANR_CLC_DISR_POS                                          RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_CLC_DISR_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_CLC_DISS (RH) */
#define RBA_REG_CANR_CLC_DISS_POS                                          RBA_REG_CANR_UL(1)
#define RBA_REG_CANR_CLC_DISS_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_CLC_EDIS (RW) */
#define RBA_REG_CANR_CLC_EDIS_POS                                          RBA_REG_CANR_UL(3)
#define RBA_REG_CANR_CLC_EDIS_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ID_MOD_REV (R) */
#define RBA_REG_CANR_ID_MOD_REV_POS                                        RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_ID_MOD_REV_LEN                                        RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_ID_MOD_TYPE (R) */
#define RBA_REG_CANR_ID_MOD_TYPE_POS                                       RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_ID_MOD_TYPE_LEN                                       RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_ID_MOD_NUMBER (R) */
#define RBA_REG_CANR_ID_MOD_NUMBER_POS                                     RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_ID_MOD_NUMBER_LEN                                     RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_FDR_STEP (RW) */
#define RBA_REG_CANR_FDR_STEP_POS                                          RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_FDR_STEP_LEN                                          RBA_REG_CANR_UL(10)

/* RBA_REG_CANR_FDR_DM (RW) */
#define RBA_REG_CANR_FDR_DM_POS                                            RBA_REG_CANR_UL(14)
#define RBA_REG_CANR_FDR_DM_LEN                                            RBA_REG_CANR_UL(2)

/* RBA_REG_CANR_OCS_TGS (RW) */
#define RBA_REG_CANR_OCS_TGS_POS                                           RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_OCS_TGS_LEN                                           RBA_REG_CANR_UL(2)

/* RBA_REG_CANR_OCS_TGB (RW) */
#define RBA_REG_CANR_OCS_TGB_POS                                           RBA_REG_CANR_UL(2)
#define RBA_REG_CANR_OCS_TGB_LEN                                           RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_OCS_TG_P (W) */
#define RBA_REG_CANR_OCS_TG_P_POS                                          RBA_REG_CANR_UL(3)
#define RBA_REG_CANR_OCS_TG_P_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_OCS_SUS (RW) */
#define RBA_REG_CANR_OCS_SUS_POS                                           RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_OCS_SUS_LEN                                           RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_OCS_SUS_P (W) */
#define RBA_REG_CANR_OCS_SUS_P_POS                                         RBA_REG_CANR_UL(28)
#define RBA_REG_CANR_OCS_SUS_P_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_OCS_SUSSTA (RH) */
#define RBA_REG_CANR_OCS_SUSSTA_POS                                        RBA_REG_CANR_UL(29)
#define RBA_REG_CANR_OCS_SUSSTA_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_KRSTCLR_CLR (W) */
#define RBA_REG_CANR_KRSTCLR_CLR_POS                                       RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_KRSTCLR_CLR_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_KRST1_RST (RWH) */
#define RBA_REG_CANR_KRST1_RST_POS                                         RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_KRST1_RST_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_KRST0_RST (RWH) */
#define RBA_REG_CANR_KRST0_RST_POS                                         RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_KRST0_RST_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_KRST0_RSTSTAT (RW) */
#define RBA_REG_CANR_KRST0_RSTSTAT_POS                                     RBA_REG_CANR_UL(1)
#define RBA_REG_CANR_KRST0_RSTSTAT_LEN                                     RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN0 (RW) */
#define RBA_REG_CANR_ACCEN0_EN0_POS                                        RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_ACCEN0_EN0_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN1 (RW) */
#define RBA_REG_CANR_ACCEN0_EN1_POS                                        RBA_REG_CANR_UL(1)
#define RBA_REG_CANR_ACCEN0_EN1_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN2 (RW) */
#define RBA_REG_CANR_ACCEN0_EN2_POS                                        RBA_REG_CANR_UL(2)
#define RBA_REG_CANR_ACCEN0_EN2_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN3 (RW) */
#define RBA_REG_CANR_ACCEN0_EN3_POS                                        RBA_REG_CANR_UL(3)
#define RBA_REG_CANR_ACCEN0_EN3_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN4 (RW) */
#define RBA_REG_CANR_ACCEN0_EN4_POS                                        RBA_REG_CANR_UL(4)
#define RBA_REG_CANR_ACCEN0_EN4_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN5 (RW) */
#define RBA_REG_CANR_ACCEN0_EN5_POS                                        RBA_REG_CANR_UL(5)
#define RBA_REG_CANR_ACCEN0_EN5_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN6 (RW) */
#define RBA_REG_CANR_ACCEN0_EN6_POS                                        RBA_REG_CANR_UL(6)
#define RBA_REG_CANR_ACCEN0_EN6_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN7 (RW) */
#define RBA_REG_CANR_ACCEN0_EN7_POS                                        RBA_REG_CANR_UL(7)
#define RBA_REG_CANR_ACCEN0_EN7_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN8 (RW) */
#define RBA_REG_CANR_ACCEN0_EN8_POS                                        RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_ACCEN0_EN8_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN9 (RW) */
#define RBA_REG_CANR_ACCEN0_EN9_POS                                        RBA_REG_CANR_UL(9)
#define RBA_REG_CANR_ACCEN0_EN9_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN10 (RW) */
#define RBA_REG_CANR_ACCEN0_EN10_POS                                       RBA_REG_CANR_UL(10)
#define RBA_REG_CANR_ACCEN0_EN10_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN11 (RW) */
#define RBA_REG_CANR_ACCEN0_EN11_POS                                       RBA_REG_CANR_UL(11)
#define RBA_REG_CANR_ACCEN0_EN11_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN12 (RW) */
#define RBA_REG_CANR_ACCEN0_EN12_POS                                       RBA_REG_CANR_UL(12)
#define RBA_REG_CANR_ACCEN0_EN12_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN13 (RW) */
#define RBA_REG_CANR_ACCEN0_EN13_POS                                       RBA_REG_CANR_UL(13)
#define RBA_REG_CANR_ACCEN0_EN13_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN14 (RW) */
#define RBA_REG_CANR_ACCEN0_EN14_POS                                       RBA_REG_CANR_UL(14)
#define RBA_REG_CANR_ACCEN0_EN14_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN15 (RW) */
#define RBA_REG_CANR_ACCEN0_EN15_POS                                       RBA_REG_CANR_UL(15)
#define RBA_REG_CANR_ACCEN0_EN15_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN16 (RW) */
#define RBA_REG_CANR_ACCEN0_EN16_POS                                       RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_ACCEN0_EN16_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN17 (RW) */
#define RBA_REG_CANR_ACCEN0_EN17_POS                                       RBA_REG_CANR_UL(17)
#define RBA_REG_CANR_ACCEN0_EN17_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN18 (RW) */
#define RBA_REG_CANR_ACCEN0_EN18_POS                                       RBA_REG_CANR_UL(18)
#define RBA_REG_CANR_ACCEN0_EN18_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN19 (RW) */
#define RBA_REG_CANR_ACCEN0_EN19_POS                                       RBA_REG_CANR_UL(19)
#define RBA_REG_CANR_ACCEN0_EN19_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN20 (RW) */
#define RBA_REG_CANR_ACCEN0_EN20_POS                                       RBA_REG_CANR_UL(20)
#define RBA_REG_CANR_ACCEN0_EN20_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN21 (RW) */
#define RBA_REG_CANR_ACCEN0_EN21_POS                                       RBA_REG_CANR_UL(21)
#define RBA_REG_CANR_ACCEN0_EN21_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN22 (RW) */
#define RBA_REG_CANR_ACCEN0_EN22_POS                                       RBA_REG_CANR_UL(22)
#define RBA_REG_CANR_ACCEN0_EN22_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN23 (RW) */
#define RBA_REG_CANR_ACCEN0_EN23_POS                                       RBA_REG_CANR_UL(23)
#define RBA_REG_CANR_ACCEN0_EN23_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN24 (RW) */
#define RBA_REG_CANR_ACCEN0_EN24_POS                                       RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_ACCEN0_EN24_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN25 (RW) */
#define RBA_REG_CANR_ACCEN0_EN25_POS                                       RBA_REG_CANR_UL(25)
#define RBA_REG_CANR_ACCEN0_EN25_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN26 (RW) */
#define RBA_REG_CANR_ACCEN0_EN26_POS                                       RBA_REG_CANR_UL(26)
#define RBA_REG_CANR_ACCEN0_EN26_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN27 (RW) */
#define RBA_REG_CANR_ACCEN0_EN27_POS                                       RBA_REG_CANR_UL(27)
#define RBA_REG_CANR_ACCEN0_EN27_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN28 (RW) */
#define RBA_REG_CANR_ACCEN0_EN28_POS                                       RBA_REG_CANR_UL(28)
#define RBA_REG_CANR_ACCEN0_EN28_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN29 (RW) */
#define RBA_REG_CANR_ACCEN0_EN29_POS                                       RBA_REG_CANR_UL(29)
#define RBA_REG_CANR_ACCEN0_EN29_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN30 (RW) */
#define RBA_REG_CANR_ACCEN0_EN30_POS                                       RBA_REG_CANR_UL(30)
#define RBA_REG_CANR_ACCEN0_EN30_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_ACCEN0_EN31 (RW) */
#define RBA_REG_CANR_ACCEN0_EN31_POS                                       RBA_REG_CANR_UL(31)
#define RBA_REG_CANR_ACCEN0_EN31_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_LISTx_BEGIN (RH) */
#define RBA_REG_CANR_LISTx_BEGIN_POS                                       RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_LISTx_BEGIN_LEN                                       RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_LISTx_END (RH) */
#define RBA_REG_CANR_LISTx_END_POS                                         RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_LISTx_END_LEN                                         RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_LISTx_SIZE (RH) */
#define RBA_REG_CANR_LISTx_SIZE_POS                                        RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_LISTx_SIZE_LEN                                        RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_LISTx_EMPTY (RH) */
#define RBA_REG_CANR_LISTx_EMPTY_POS                                       RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_LISTx_EMPTY_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MSPNDx_PND (RWH) */
#define RBA_REG_CANR_MSPNDx_PND_POS                                        RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MSPNDx_PND_LEN                                        RBA_REG_CANR_UL(32)

/* RBA_REG_CANR_MSIDx_INDEX (RH) */
#define RBA_REG_CANR_MSIDx_INDEX_POS                                       RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MSIDx_INDEX_LEN                                       RBA_REG_CANR_UL(6)

/* RBA_REG_CANR_MSIMASK_IM (RW) */
#define RBA_REG_CANR_MSIMASK_IM_POS                                        RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MSIMASK_IM_LEN                                        RBA_REG_CANR_UL(32)

/* RBA_REG_CANR_PANCTR_PANCMD (RWH) */
#define RBA_REG_CANR_PANCTR_PANCMD_POS                                     RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_PANCTR_PANCMD_LEN                                     RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_PANCTR_BUSY (RH) */
#define RBA_REG_CANR_PANCTR_BUSY_POS                                       RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_PANCTR_BUSY_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_PANCTR_RBUSY (RH) */
#define RBA_REG_CANR_PANCTR_RBUSY_POS                                      RBA_REG_CANR_UL(9)
#define RBA_REG_CANR_PANCTR_RBUSY_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_PANCTR_PANAR1 (RWH) */
#define RBA_REG_CANR_PANCTR_PANAR1_POS                                     RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_PANCTR_PANAR1_LEN                                     RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_PANCTR_PANAR2 (RWH) */
#define RBA_REG_CANR_PANCTR_PANAR2_POS                                     RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_PANCTR_PANAR2_LEN                                     RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MCR_CLKSEL (RW) */
#define RBA_REG_CANR_MCR_CLKSEL_POS                                        RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MCR_CLKSEL_LEN                                        RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_MCR_MPSEL (RW) */
#define RBA_REG_CANR_MCR_MPSEL_POS                                         RBA_REG_CANR_UL(12)
#define RBA_REG_CANR_MCR_MPSEL_LEN                                         RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_MITR_IT (W) */
#define RBA_REG_CANR_MITR_IT_POS                                           RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MITR_IT_LEN                                           RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_MECR_TH (RW) */
#define RBA_REG_CANR_MECR_TH_POS                                           RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MECR_TH_LEN                                           RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_MECR_INP (RW) */
#define RBA_REG_CANR_MECR_INP_POS                                          RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_MECR_INP_LEN                                          RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_MECR_NODE (RW) */
#define RBA_REG_CANR_MECR_NODE_POS                                         RBA_REG_CANR_UL(20)
#define RBA_REG_CANR_MECR_NODE_LEN                                         RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_MECR_ANYED (RW) */
#define RBA_REG_CANR_MECR_ANYED_POS                                        RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_MECR_ANYED_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MECR_CAPEIE (RW) */
#define RBA_REG_CANR_MECR_CAPEIE_POS                                       RBA_REG_CANR_UL(25)
#define RBA_REG_CANR_MECR_CAPEIE_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MECR_DEPTH (RW) */
#define RBA_REG_CANR_MECR_DEPTH_POS                                        RBA_REG_CANR_UL(27)
#define RBA_REG_CANR_MECR_DEPTH_LEN                                        RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_MECR_SOF (RW) */
#define RBA_REG_CANR_MECR_SOF_POS                                          RBA_REG_CANR_UL(30)
#define RBA_REG_CANR_MECR_SOF_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MESTAT_CAPT (RH) */
#define RBA_REG_CANR_MESTAT_CAPT_POS                                       RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MESTAT_CAPT_LEN                                       RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_MESTAT_CAPRED (RH) */
#define RBA_REG_CANR_MESTAT_CAPRED_POS                                     RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_MESTAT_CAPRED_LEN                                     RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MESTAT_CAPE (RWH) */
#define RBA_REG_CANR_MESTAT_CAPE_POS                                       RBA_REG_CANR_UL(17)
#define RBA_REG_CANR_MESTAT_CAPE_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR0_INIT (RWH) */
#define RBA_REG_CANR_NCR0_INIT_POS                                         RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NCR0_INIT_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR0_TRIE (RW) */
#define RBA_REG_CANR_NCR0_TRIE_POS                                         RBA_REG_CANR_UL(1)
#define RBA_REG_CANR_NCR0_TRIE_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR0_LECIE (RW) */
#define RBA_REG_CANR_NCR0_LECIE_POS                                        RBA_REG_CANR_UL(2)
#define RBA_REG_CANR_NCR0_LECIE_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR0_ALIE (RW) */
#define RBA_REG_CANR_NCR0_ALIE_POS                                         RBA_REG_CANR_UL(3)
#define RBA_REG_CANR_NCR0_ALIE_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR0_CANDIS (RW) */
#define RBA_REG_CANR_NCR0_CANDIS_POS                                       RBA_REG_CANR_UL(4)
#define RBA_REG_CANR_NCR0_CANDIS_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR0_TXDIS (RW) */
#define RBA_REG_CANR_NCR0_TXDIS_POS                                        RBA_REG_CANR_UL(5)
#define RBA_REG_CANR_NCR0_TXDIS_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR0_CCE (RW) */
#define RBA_REG_CANR_NCR0_CCE_POS                                          RBA_REG_CANR_UL(6)
#define RBA_REG_CANR_NCR0_CCE_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR0_CALM (RW) */
#define RBA_REG_CANR_NCR0_CALM_POS                                         RBA_REG_CANR_UL(7)
#define RBA_REG_CANR_NCR0_CALM_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR0_SUSEN (RW) */
#define RBA_REG_CANR_NCR0_SUSEN_POS                                        RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NCR0_SUSEN_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR0_FDEN (RW) */
#define RBA_REG_CANR_NCR0_FDEN_POS                                         RBA_REG_CANR_UL(9)
#define RBA_REG_CANR_NCR0_FDEN_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR0_LEC (RWH) */
#define RBA_REG_CANR_NSR0_LEC_POS                                          RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NSR0_LEC_LEN                                          RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NSR0_TXOK (RWH) */
#define RBA_REG_CANR_NSR0_TXOK_POS                                         RBA_REG_CANR_UL(3)
#define RBA_REG_CANR_NSR0_TXOK_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR0_RXOK (RWH) */
#define RBA_REG_CANR_NSR0_RXOK_POS                                         RBA_REG_CANR_UL(4)
#define RBA_REG_CANR_NSR0_RXOK_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR0_ALERT (RWH) */
#define RBA_REG_CANR_NSR0_ALERT_POS                                        RBA_REG_CANR_UL(5)
#define RBA_REG_CANR_NSR0_ALERT_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR0_EWRN (RH) */
#define RBA_REG_CANR_NSR0_EWRN_POS                                         RBA_REG_CANR_UL(6)
#define RBA_REG_CANR_NSR0_EWRN_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR0_BOFF (RH) */
#define RBA_REG_CANR_NSR0_BOFF_POS                                         RBA_REG_CANR_UL(7)
#define RBA_REG_CANR_NSR0_BOFF_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR0_LLE (RWH) */
#define RBA_REG_CANR_NSR0_LLE_POS                                          RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NSR0_LLE_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR0_LOE (RWH) */
#define RBA_REG_CANR_NSR0_LOE_POS                                          RBA_REG_CANR_UL(9)
#define RBA_REG_CANR_NSR0_LOE_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR0_SUSACK (RH) */
#define RBA_REG_CANR_NSR0_SUSACK_POS                                       RBA_REG_CANR_UL(10)
#define RBA_REG_CANR_NSR0_SUSACK_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR0_RESI (RH) */
#define RBA_REG_CANR_NSR0_RESI_POS                                         RBA_REG_CANR_UL(11)
#define RBA_REG_CANR_NSR0_RESI_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR0_FLEC (RWH) */
#define RBA_REG_CANR_NSR0_FLEC_POS                                         RBA_REG_CANR_UL(12)
#define RBA_REG_CANR_NSR0_FLEC_LEN                                         RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NIPR0_ALINP (RW) */
#define RBA_REG_CANR_NIPR0_ALINP_POS                                       RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NIPR0_ALINP_LEN                                       RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NIPR0_LECINP (RW) */
#define RBA_REG_CANR_NIPR0_LECINP_POS                                      RBA_REG_CANR_UL(4)
#define RBA_REG_CANR_NIPR0_LECINP_LEN                                      RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NIPR0_TRINP (RW) */
#define RBA_REG_CANR_NIPR0_TRINP_POS                                       RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NIPR0_TRINP_LEN                                       RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NIPR0_CFCINP (RW) */
#define RBA_REG_CANR_NIPR0_CFCINP_POS                                      RBA_REG_CANR_UL(12)
#define RBA_REG_CANR_NIPR0_CFCINP_LEN                                      RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NIPR0_TEINP (RW) */
#define RBA_REG_CANR_NIPR0_TEINP_POS                                       RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NIPR0_TEINP_LEN                                       RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NPCR0_RXSEL (RW) */
#define RBA_REG_CANR_NPCR0_RXSEL_POS                                       RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NPCR0_RXSEL_LEN                                       RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NPCR0_LBM (RW) */
#define RBA_REG_CANR_NPCR0_LBM_POS                                         RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NPCR0_LBM_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NBTR0_BRP (RW) */
#define RBA_REG_CANR_NBTR0_BRP_POS                                         RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NBTR0_BRP_LEN                                         RBA_REG_CANR_UL(6)

/* RBA_REG_CANR_NBTR0_SJW (RW) */
#define RBA_REG_CANR_NBTR0_SJW_POS                                         RBA_REG_CANR_UL(6)
#define RBA_REG_CANR_NBTR0_SJW_LEN                                         RBA_REG_CANR_UL(2)

/* RBA_REG_CANR_NBTR0_TSEG1 (RW) */
#define RBA_REG_CANR_NBTR0_TSEG1_POS                                       RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NBTR0_TSEG1_LEN                                       RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NBTR0_TSEG2 (RW) */
#define RBA_REG_CANR_NBTR0_TSEG2_POS                                       RBA_REG_CANR_UL(12)
#define RBA_REG_CANR_NBTR0_TSEG2_LEN                                       RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NBTR0_DIV8 (RW) */
#define RBA_REG_CANR_NBTR0_DIV8_POS                                        RBA_REG_CANR_UL(15)
#define RBA_REG_CANR_NBTR0_DIV8_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NECNT0_REC (RWH) */
#define RBA_REG_CANR_NECNT0_REC_POS                                        RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NECNT0_REC_LEN                                        RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NECNT0_TEC (RWH) */
#define RBA_REG_CANR_NECNT0_TEC_POS                                        RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NECNT0_TEC_LEN                                        RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NECNT0_EWRNLVL (RW) */
#define RBA_REG_CANR_NECNT0_EWRNLVL_POS                                    RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NECNT0_EWRNLVL_LEN                                    RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NECNT0_LETD (RH) */
#define RBA_REG_CANR_NECNT0_LETD_POS                                       RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_NECNT0_LETD_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NECNT0_LEINC (RH) */
#define RBA_REG_CANR_NECNT0_LEINC_POS                                      RBA_REG_CANR_UL(25)
#define RBA_REG_CANR_NECNT0_LEINC_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NFCR0_CFC (RWH) */
#define RBA_REG_CANR_NFCR0_CFC_POS                                         RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NFCR0_CFC_LEN                                         RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_NFCR0_CFSEL (RW) */
#define RBA_REG_CANR_NFCR0_CFSEL_POS                                       RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NFCR0_CFSEL_LEN                                       RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NFCR0_CFMOD (RW) */
#define RBA_REG_CANR_NFCR0_CFMOD_POS                                       RBA_REG_CANR_UL(19)
#define RBA_REG_CANR_NFCR0_CFMOD_LEN                                       RBA_REG_CANR_UL(2)

/* RBA_REG_CANR_NFCR0_CFCIE (RW) */
#define RBA_REG_CANR_NFCR0_CFCIE_POS                                       RBA_REG_CANR_UL(22)
#define RBA_REG_CANR_NFCR0_CFCIE_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NFCR0_CFCOV (RWH) */
#define RBA_REG_CANR_NFCR0_CFCOV_POS                                       RBA_REG_CANR_UL(23)
#define RBA_REG_CANR_NFCR0_CFCOV_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NTCCR0_TPSC (RW) */
#define RBA_REG_CANR_NTCCR0_TPSC_POS                                       RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NTCCR0_TPSC_LEN                                       RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NTCCR0_TRIGSRC (RW) */
#define RBA_REG_CANR_NTCCR0_TRIGSRC_POS                                    RBA_REG_CANR_UL(18)
#define RBA_REG_CANR_NTCCR0_TRIGSRC_LEN                                    RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NTRTR0_RELOAD (RW) */
#define RBA_REG_CANR_NTRTR0_RELOAD_POS                                     RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NTRTR0_RELOAD_LEN                                     RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_NTRTR0_TEIE (RW) */
#define RBA_REG_CANR_NTRTR0_TEIE_POS                                       RBA_REG_CANR_UL(22)
#define RBA_REG_CANR_NTRTR0_TEIE_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NTRTR0_TE (RWH) */
#define RBA_REG_CANR_NTRTR0_TE_POS                                         RBA_REG_CANR_UL(23)
#define RBA_REG_CANR_NTRTR0_TE_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NTATTR0_RELOAD (RW) */
#define RBA_REG_CANR_NTATTR0_RELOAD_POS                                    RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NTATTR0_RELOAD_LEN                                    RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_NTATTR0_TXMO (RW) */
#define RBA_REG_CANR_NTATTR0_TXMO_POS                                      RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NTATTR0_TXMO_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NTATTR0_STRT (RW) */
#define RBA_REG_CANR_NTATTR0_STRT_POS                                      RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_NTATTR0_STRT_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NTBTTR0_RELOAD (RW) */
#define RBA_REG_CANR_NTBTTR0_RELOAD_POS                                    RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NTBTTR0_RELOAD_LEN                                    RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_NTBTTR0_TXMO (RW) */
#define RBA_REG_CANR_NTBTTR0_TXMO_POS                                      RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NTBTTR0_TXMO_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NTBTTR0_STRT (RW) */
#define RBA_REG_CANR_NTBTTR0_STRT_POS                                      RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_NTBTTR0_STRT_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NTCTTR0_RELOAD (RW) */
#define RBA_REG_CANR_NTCTTR0_RELOAD_POS                                    RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NTCTTR0_RELOAD_LEN                                    RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_NTCTTR0_TXMO (RW) */
#define RBA_REG_CANR_NTCTTR0_TXMO_POS                                      RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NTCTTR0_TXMO_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NTCTTR0_STRT (RW) */
#define RBA_REG_CANR_NTCTTR0_STRT_POS                                      RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_NTCTTR0_STRT_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR1_INIT (RWH) */
#define RBA_REG_CANR_NCR1_INIT_POS                                         RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NCR1_INIT_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR1_TRIE (RW) */
#define RBA_REG_CANR_NCR1_TRIE_POS                                         RBA_REG_CANR_UL(1)
#define RBA_REG_CANR_NCR1_TRIE_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR1_LECIE (RW) */
#define RBA_REG_CANR_NCR1_LECIE_POS                                        RBA_REG_CANR_UL(2)
#define RBA_REG_CANR_NCR1_LECIE_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR1_ALIE (RW) */
#define RBA_REG_CANR_NCR1_ALIE_POS                                         RBA_REG_CANR_UL(3)
#define RBA_REG_CANR_NCR1_ALIE_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR1_CANDIS (RW) */
#define RBA_REG_CANR_NCR1_CANDIS_POS                                       RBA_REG_CANR_UL(4)
#define RBA_REG_CANR_NCR1_CANDIS_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR1_TXDIS (RW) */
#define RBA_REG_CANR_NCR1_TXDIS_POS                                        RBA_REG_CANR_UL(5)
#define RBA_REG_CANR_NCR1_TXDIS_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR1_CCE (RW) */
#define RBA_REG_CANR_NCR1_CCE_POS                                          RBA_REG_CANR_UL(6)
#define RBA_REG_CANR_NCR1_CCE_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR1_CALM (RW) */
#define RBA_REG_CANR_NCR1_CALM_POS                                         RBA_REG_CANR_UL(7)
#define RBA_REG_CANR_NCR1_CALM_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR1_SUSEN (RW) */
#define RBA_REG_CANR_NCR1_SUSEN_POS                                        RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NCR1_SUSEN_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NCR1_FDEN (RW) */
#define RBA_REG_CANR_NCR1_FDEN_POS                                         RBA_REG_CANR_UL(9)
#define RBA_REG_CANR_NCR1_FDEN_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR1_LEC (RWH) */
#define RBA_REG_CANR_NSR1_LEC_POS                                          RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NSR1_LEC_LEN                                          RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NSR1_TXOK (RWH) */
#define RBA_REG_CANR_NSR1_TXOK_POS                                         RBA_REG_CANR_UL(3)
#define RBA_REG_CANR_NSR1_TXOK_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR1_RXOK (RWH) */
#define RBA_REG_CANR_NSR1_RXOK_POS                                         RBA_REG_CANR_UL(4)
#define RBA_REG_CANR_NSR1_RXOK_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR1_ALERT (RWH) */
#define RBA_REG_CANR_NSR1_ALERT_POS                                        RBA_REG_CANR_UL(5)
#define RBA_REG_CANR_NSR1_ALERT_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR1_EWRN (RH) */
#define RBA_REG_CANR_NSR1_EWRN_POS                                         RBA_REG_CANR_UL(6)
#define RBA_REG_CANR_NSR1_EWRN_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR1_BOFF (RH) */
#define RBA_REG_CANR_NSR1_BOFF_POS                                         RBA_REG_CANR_UL(7)
#define RBA_REG_CANR_NSR1_BOFF_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR1_LLE (RWH) */
#define RBA_REG_CANR_NSR1_LLE_POS                                          RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NSR1_LLE_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR1_LOE (RWH) */
#define RBA_REG_CANR_NSR1_LOE_POS                                          RBA_REG_CANR_UL(9)
#define RBA_REG_CANR_NSR1_LOE_LEN                                          RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR1_SUSACK (RH) */
#define RBA_REG_CANR_NSR1_SUSACK_POS                                       RBA_REG_CANR_UL(10)
#define RBA_REG_CANR_NSR1_SUSACK_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR1_RESI (RH) */
#define RBA_REG_CANR_NSR1_RESI_POS                                         RBA_REG_CANR_UL(11)
#define RBA_REG_CANR_NSR1_RESI_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NSR1_FLEC (RWH) */
#define RBA_REG_CANR_NSR1_FLEC_POS                                         RBA_REG_CANR_UL(12)
#define RBA_REG_CANR_NSR1_FLEC_LEN                                         RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NIPR1_ALINP (RW) */
#define RBA_REG_CANR_NIPR1_ALINP_POS                                       RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NIPR1_ALINP_LEN                                       RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NIPR1_LECINP (RW) */
#define RBA_REG_CANR_NIPR1_LECINP_POS                                      RBA_REG_CANR_UL(4)
#define RBA_REG_CANR_NIPR1_LECINP_LEN                                      RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NIPR1_TRINP (RW) */
#define RBA_REG_CANR_NIPR1_TRINP_POS                                       RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NIPR1_TRINP_LEN                                       RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NIPR1_CFCINP (RW) */
#define RBA_REG_CANR_NIPR1_CFCINP_POS                                      RBA_REG_CANR_UL(12)
#define RBA_REG_CANR_NIPR1_CFCINP_LEN                                      RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NIPR1_TEINP (RW) */
#define RBA_REG_CANR_NIPR1_TEINP_POS                                       RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NIPR1_TEINP_LEN                                       RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NPCR1_RXSEL (RW) */
#define RBA_REG_CANR_NPCR1_RXSEL_POS                                       RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NPCR1_RXSEL_LEN                                       RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NPCR1_LBM (RW) */
#define RBA_REG_CANR_NPCR1_LBM_POS                                         RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NPCR1_LBM_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NBTR1_BRP (RW) */
#define RBA_REG_CANR_NBTR1_BRP_POS                                         RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NBTR1_BRP_LEN                                         RBA_REG_CANR_UL(6)

/* RBA_REG_CANR_NBTR1_SJW (RW) */
#define RBA_REG_CANR_NBTR1_SJW_POS                                         RBA_REG_CANR_UL(6)
#define RBA_REG_CANR_NBTR1_SJW_LEN                                         RBA_REG_CANR_UL(2)

/* RBA_REG_CANR_NBTR1_TSEG1 (RW) */
#define RBA_REG_CANR_NBTR1_TSEG1_POS                                       RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NBTR1_TSEG1_LEN                                       RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NBTR1_TSEG2 (RW) */
#define RBA_REG_CANR_NBTR1_TSEG2_POS                                       RBA_REG_CANR_UL(12)
#define RBA_REG_CANR_NBTR1_TSEG2_LEN                                       RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NBTR1_DIV8 (RW) */
#define RBA_REG_CANR_NBTR1_DIV8_POS                                        RBA_REG_CANR_UL(15)
#define RBA_REG_CANR_NBTR1_DIV8_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NECNT1_REC (RWH) */
#define RBA_REG_CANR_NECNT1_REC_POS                                        RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NECNT1_REC_LEN                                        RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NECNT1_TEC (RWH) */
#define RBA_REG_CANR_NECNT1_TEC_POS                                        RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NECNT1_TEC_LEN                                        RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NECNT1_EWRNLVL (RW) */
#define RBA_REG_CANR_NECNT1_EWRNLVL_POS                                    RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NECNT1_EWRNLVL_LEN                                    RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NECNT1_LETD (RH) */
#define RBA_REG_CANR_NECNT1_LETD_POS                                       RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_NECNT1_LETD_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NECNT1_LEINC (RH) */
#define RBA_REG_CANR_NECNT1_LEINC_POS                                      RBA_REG_CANR_UL(25)
#define RBA_REG_CANR_NECNT1_LEINC_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NFCR1_CFC (RWH) */
#define RBA_REG_CANR_NFCR1_CFC_POS                                         RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NFCR1_CFC_LEN                                         RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_NFCR1_CFSEL (RW) */
#define RBA_REG_CANR_NFCR1_CFSEL_POS                                       RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NFCR1_CFSEL_LEN                                       RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NFCR1_CFMOD (RW) */
#define RBA_REG_CANR_NFCR1_CFMOD_POS                                       RBA_REG_CANR_UL(19)
#define RBA_REG_CANR_NFCR1_CFMOD_LEN                                       RBA_REG_CANR_UL(2)

/* RBA_REG_CANR_NFCR1_CFCIE (RW) */
#define RBA_REG_CANR_NFCR1_CFCIE_POS                                       RBA_REG_CANR_UL(22)
#define RBA_REG_CANR_NFCR1_CFCIE_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NFCR1_CFCOV (RWH) */
#define RBA_REG_CANR_NFCR1_CFCOV_POS                                       RBA_REG_CANR_UL(23)
#define RBA_REG_CANR_NFCR1_CFCOV_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NTCCR1_TPSC (RW) */
#define RBA_REG_CANR_NTCCR1_TPSC_POS                                       RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_NTCCR1_TPSC_LEN                                       RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_NTCCR1_TRIGSRC (RW) */
#define RBA_REG_CANR_NTCCR1_TRIGSRC_POS                                    RBA_REG_CANR_UL(18)
#define RBA_REG_CANR_NTCCR1_TRIGSRC_LEN                                    RBA_REG_CANR_UL(3)

/* RBA_REG_CANR_NTRTR1_RELOAD (RW) */
#define RBA_REG_CANR_NTRTR1_RELOAD_POS                                     RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NTRTR1_RELOAD_LEN                                     RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_NTRTR1_TEIE (RW) */
#define RBA_REG_CANR_NTRTR1_TEIE_POS                                       RBA_REG_CANR_UL(22)
#define RBA_REG_CANR_NTRTR1_TEIE_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NTRTR1_TE (RWH) */
#define RBA_REG_CANR_NTRTR1_TE_POS                                         RBA_REG_CANR_UL(23)
#define RBA_REG_CANR_NTRTR1_TE_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NTATTR1_RELOAD (RW) */
#define RBA_REG_CANR_NTATTR1_RELOAD_POS                                    RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NTATTR1_RELOAD_LEN                                    RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_NTATTR1_TXMO (RW) */
#define RBA_REG_CANR_NTATTR1_TXMO_POS                                      RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NTATTR1_TXMO_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NTATTR1_STRT (RW) */
#define RBA_REG_CANR_NTATTR1_STRT_POS                                      RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_NTATTR1_STRT_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NTBTTR1_RELOAD (RW) */
#define RBA_REG_CANR_NTBTTR1_RELOAD_POS                                    RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NTBTTR1_RELOAD_LEN                                    RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_NTBTTR1_TXMO (RW) */
#define RBA_REG_CANR_NTBTTR1_TXMO_POS                                      RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NTBTTR1_TXMO_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NTBTTR1_STRT (RW) */
#define RBA_REG_CANR_NTBTTR1_STRT_POS                                      RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_NTBTTR1_STRT_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_NTCTTR1_RELOAD (RW) */
#define RBA_REG_CANR_NTCTTR1_RELOAD_POS                                    RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_NTCTTR1_RELOAD_LEN                                    RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_NTCTTR1_TXMO (RW) */
#define RBA_REG_CANR_NTCTTR1_TXMO_POS                                      RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_NTCTTR1_TXMO_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_NTCTTR1_STRT (RW) */
#define RBA_REG_CANR_NTCTTR1_STRT_POS                                      RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_NTCTTR1_STRT_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_MMC (RW) */
#define RBA_REG_CANR_MOFCRx_MMC_POS                                        RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MOFCRx_MMC_LEN                                        RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_MOFCRx_RXTOE (RW) */
#define RBA_REG_CANR_MOFCRx_RXTOE_POS                                      RBA_REG_CANR_UL(4)
#define RBA_REG_CANR_MOFCRx_RXTOE_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_BRS (RWH) */
#define RBA_REG_CANR_MOFCRx_BRS_POS                                        RBA_REG_CANR_UL(5)
#define RBA_REG_CANR_MOFCRx_BRS_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_FDF (RWH) */
#define RBA_REG_CANR_MOFCRx_FDF_POS                                        RBA_REG_CANR_UL(6)
#define RBA_REG_CANR_MOFCRx_FDF_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_GDFS (RW) */
#define RBA_REG_CANR_MOFCRx_GDFS_POS                                       RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_MOFCRx_GDFS_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_IDC (RW) */
#define RBA_REG_CANR_MOFCRx_IDC_POS                                        RBA_REG_CANR_UL(9)
#define RBA_REG_CANR_MOFCRx_IDC_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_DLCC (RW) */
#define RBA_REG_CANR_MOFCRx_DLCC_POS                                       RBA_REG_CANR_UL(10)
#define RBA_REG_CANR_MOFCRx_DLCC_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_DATC (RW) */
#define RBA_REG_CANR_MOFCRx_DATC_POS                                       RBA_REG_CANR_UL(11)
#define RBA_REG_CANR_MOFCRx_DATC_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_RXIE (RW) */
#define RBA_REG_CANR_MOFCRx_RXIE_POS                                       RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_MOFCRx_RXIE_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_TXIE (RW) */
#define RBA_REG_CANR_MOFCRx_TXIE_POS                                       RBA_REG_CANR_UL(17)
#define RBA_REG_CANR_MOFCRx_TXIE_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_OVIE (RW) */
#define RBA_REG_CANR_MOFCRx_OVIE_POS                                       RBA_REG_CANR_UL(18)
#define RBA_REG_CANR_MOFCRx_OVIE_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_FRREN (RW) */
#define RBA_REG_CANR_MOFCRx_FRREN_POS                                      RBA_REG_CANR_UL(20)
#define RBA_REG_CANR_MOFCRx_FRREN_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_RMM (RW) */
#define RBA_REG_CANR_MOFCRx_RMM_POS                                        RBA_REG_CANR_UL(21)
#define RBA_REG_CANR_MOFCRx_RMM_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_SDT (RW) */
#define RBA_REG_CANR_MOFCRx_SDT_POS                                        RBA_REG_CANR_UL(22)
#define RBA_REG_CANR_MOFCRx_SDT_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_STT (RW) */
#define RBA_REG_CANR_MOFCRx_STT_POS                                        RBA_REG_CANR_UL(23)
#define RBA_REG_CANR_MOFCRx_STT_LEN                                        RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOFCRx_DLC (RWH) */
#define RBA_REG_CANR_MOFCRx_DLC_POS                                        RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_MOFCRx_DLC_LEN                                        RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_MOFGPRx_BOT (RW) */
#define RBA_REG_CANR_MOFGPRx_BOT_POS                                       RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MOFGPRx_BOT_LEN                                       RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MOFGPRx_TOP (RW) */
#define RBA_REG_CANR_MOFGPRx_TOP_POS                                       RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_MOFGPRx_TOP_LEN                                       RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MOFGPRx_CUR (RWH) */
#define RBA_REG_CANR_MOFGPRx_CUR_POS                                       RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_MOFGPRx_CUR_LEN                                       RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MOFGPRx_SEL (RW) */
#define RBA_REG_CANR_MOFGPRx_SEL_POS                                       RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_MOFGPRx_SEL_LEN                                       RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MOIPRx_RXINP (RW) */
#define RBA_REG_CANR_MOIPRx_RXINP_POS                                      RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MOIPRx_RXINP_LEN                                      RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_MOIPRx_TXINP (RW) */
#define RBA_REG_CANR_MOIPRx_TXINP_POS                                      RBA_REG_CANR_UL(4)
#define RBA_REG_CANR_MOIPRx_TXINP_LEN                                      RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_MOIPRx_MPN (RW) */
#define RBA_REG_CANR_MOIPRx_MPN_POS                                        RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_MOIPRx_MPN_LEN                                        RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MOIPRx_CFCVAL (RWH) */
#define RBA_REG_CANR_MOIPRx_CFCVAL_POS                                     RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_MOIPRx_CFCVAL_LEN                                     RBA_REG_CANR_UL(16)

/* RBA_REG_CANR_MOAMRx_AM (RW) */
#define RBA_REG_CANR_MOAMRx_AM_POS                                         RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MOAMRx_AM_LEN                                         RBA_REG_CANR_UL(29)

/* RBA_REG_CANR_MOAMRx_MIDE (RW) */
#define RBA_REG_CANR_MOAMRx_MIDE_POS                                       RBA_REG_CANR_UL(29)
#define RBA_REG_CANR_MOAMRx_MIDE_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MODATALx_DB0 (RWH) */
#define RBA_REG_CANR_MODATALx_DB0_POS                                      RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MODATALx_DB0_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MODATALx_DB1 (RWH) */
#define RBA_REG_CANR_MODATALx_DB1_POS                                      RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_MODATALx_DB1_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MODATALx_DB2 (RWH) */
#define RBA_REG_CANR_MODATALx_DB2_POS                                      RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_MODATALx_DB2_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MODATALx_DB3 (RWH) */
#define RBA_REG_CANR_MODATALx_DB3_POS                                      RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_MODATALx_DB3_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MODATAHx_DB4 (RWH) */
#define RBA_REG_CANR_MODATAHx_DB4_POS                                      RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MODATAHx_DB4_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MODATAHx_DB5 (RWH) */
#define RBA_REG_CANR_MODATAHx_DB5_POS                                      RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_MODATAHx_DB5_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MODATAHx_DB6 (RWH) */
#define RBA_REG_CANR_MODATAHx_DB6_POS                                      RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_MODATAHx_DB6_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MODATAHx_DB7 (RWH) */
#define RBA_REG_CANR_MODATAHx_DB7_POS                                      RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_MODATAHx_DB7_LEN                                      RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MOARx_ID (RWH) */
#define RBA_REG_CANR_MOARx_ID_POS                                          RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MOARx_ID_LEN                                          RBA_REG_CANR_UL(29)

/* RBA_REG_CANR_MOARx_IDE (RWH) */
#define RBA_REG_CANR_MOARx_IDE_POS                                         RBA_REG_CANR_UL(29)
#define RBA_REG_CANR_MOARx_IDE_LEN                                         RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOARx_PRI (RW) */
#define RBA_REG_CANR_MOARx_PRI_POS                                         RBA_REG_CANR_UL(30)
#define RBA_REG_CANR_MOARx_PRI_LEN                                         RBA_REG_CANR_UL(2)

/* RBA_REG_CANR_MOSTATx_RXPND (RH) */
#define RBA_REG_CANR_MOSTATx_RXPND_POS                                     RBA_REG_CANR_UL(0)
#define RBA_REG_CANR_MOSTATx_RXPND_LEN                                     RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_TXPND (RH) */
#define RBA_REG_CANR_MOSTATx_TXPND_POS                                     RBA_REG_CANR_UL(1)
#define RBA_REG_CANR_MOSTATx_TXPND_LEN                                     RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_RXUPD (RH) */
#define RBA_REG_CANR_MOSTATx_RXUPD_POS                                     RBA_REG_CANR_UL(2)
#define RBA_REG_CANR_MOSTATx_RXUPD_LEN                                     RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_NEWDAT (RH) */
#define RBA_REG_CANR_MOSTATx_NEWDAT_POS                                    RBA_REG_CANR_UL(3)
#define RBA_REG_CANR_MOSTATx_NEWDAT_LEN                                    RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_MSGLST (RH) */
#define RBA_REG_CANR_MOSTATx_MSGLST_POS                                    RBA_REG_CANR_UL(4)
#define RBA_REG_CANR_MOSTATx_MSGLST_LEN                                    RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_MSGVAL (RH) */
#define RBA_REG_CANR_MOSTATx_MSGVAL_POS                                    RBA_REG_CANR_UL(5)
#define RBA_REG_CANR_MOSTATx_MSGVAL_LEN                                    RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_RTSEL (RH) */
#define RBA_REG_CANR_MOSTATx_RTSEL_POS                                     RBA_REG_CANR_UL(6)
#define RBA_REG_CANR_MOSTATx_RTSEL_LEN                                     RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_RXEN (RH) */
#define RBA_REG_CANR_MOSTATx_RXEN_POS                                      RBA_REG_CANR_UL(7)
#define RBA_REG_CANR_MOSTATx_RXEN_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_TXRQ (RH) */
#define RBA_REG_CANR_MOSTATx_TXRQ_POS                                      RBA_REG_CANR_UL(8)
#define RBA_REG_CANR_MOSTATx_TXRQ_LEN                                      RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_TXEN0 (RH) */
#define RBA_REG_CANR_MOSTATx_TXEN0_POS                                     RBA_REG_CANR_UL(9)
#define RBA_REG_CANR_MOSTATx_TXEN0_LEN                                     RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_TXEN1 (RH) */
#define RBA_REG_CANR_MOSTATx_TXEN1_POS                                     RBA_REG_CANR_UL(10)
#define RBA_REG_CANR_MOSTATx_TXEN1_LEN                                     RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_DIR (RH) */
#define RBA_REG_CANR_MOSTATx_DIR_POS                                       RBA_REG_CANR_UL(11)
#define RBA_REG_CANR_MOSTATx_DIR_LEN                                       RBA_REG_CANR_UL(1)

/* RBA_REG_CANR_MOSTATx_LIST (RH) */
#define RBA_REG_CANR_MOSTATx_LIST_POS                                      RBA_REG_CANR_UL(12)
#define RBA_REG_CANR_MOSTATx_LIST_LEN                                      RBA_REG_CANR_UL(4)

/* RBA_REG_CANR_MOSTATx_PPREV (RH) */
#define RBA_REG_CANR_MOSTATx_PPREV_POS                                     RBA_REG_CANR_UL(16)
#define RBA_REG_CANR_MOSTATx_PPREV_LEN                                     RBA_REG_CANR_UL(8)

/* RBA_REG_CANR_MOSTATx_PNEXT (RH) */
#define RBA_REG_CANR_MOSTATx_PNEXT_POS                                     RBA_REG_CANR_UL(24)
#define RBA_REG_CANR_MOSTATx_PNEXT_LEN                                     RBA_REG_CANR_UL(8)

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
