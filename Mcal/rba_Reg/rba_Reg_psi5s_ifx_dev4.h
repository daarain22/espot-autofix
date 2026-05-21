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

#ifndef RBA_PSI5S_IFX_DEV4_H
#define RBA_PSI5S_IFX_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PSI5S_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PSI5S on tc29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0007000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0007004...0xF0007007] : reserved space
    volatile uint32 ID;                                              //[0xF0007008] : Module Identification Register
    volatile uint32 FDR;                                             //[0xF000700C] : SMU Fractional Divider Register
    volatile uint32 FDRT;                                            //[0xF0007010] : Fractional Divider Register for Time Stamp
    volatile uint32 TSCNTA;                                          //[0xF0007014] : Time Stamp Count Register A
    volatile uint32 TSCNTB;                                          //[0xF0007018] : Time Stamp Count Register B
    volatile uint32 GCR;                                             //[0xF000701C] : Global Control Register
    volatile uint32 NFC;                                             //[0xF0007020] : Number of Frames Control Register
    volatile uint32 FCNT;                                            //[0xF0007024] : Frame Counter Register
    volatile uint32 IOCR;                                            //[0xF0007028] : Input and Output Control Register
    volatile uint32 RESERVED1[1];                                    //[0xF000702C...0xF000702F] : reserved space
    volatile uint32 RCRA[5];                                         //[0xF0007030...0xF0007040] : Receiver Control Register A0
    volatile uint32 RESERVED2[3];                                    //[0xF0007044...0xF000704F] : reserved space
    volatile uint32 RCRB[5];                                         //[0xF0007050...0xF0007060] : Receiver Control Register B0
    volatile uint32 RESERVED3[3];                                    //[0xF0007064...0xF000706F] : reserved space
    volatile uint32 WDT[5];                                          //[0xF0007070...0xF0007080] : Watch Dog Timer Register 0
    volatile uint32 RESERVED4[3];                                    //[0xF0007084...0xF000708F] : reserved space
    volatile uint32 TSCR[5];                                         //[0xF0007090...0xF00070A0] : Capture Register TSCR0
    volatile uint32 RESERVED5[3];                                    //[0xF00070A4...0xF00070AF] : reserved space
    volatile uint32 RDS;                                             //[0xF00070B0] : Receive Status Register
    volatile uint32 RDR;                                             //[0xF00070B4] : Receive Data Register
    volatile uint32 TSM;                                             //[0xF00070B8] : Time Stamp Mirror Register TSM
    volatile uint32 RESERVED6[5];                                    //[0xF00070BC...0xF00070CF] : reserved space
    volatile uint32 TAR;                                             //[0xF00070D0] : Target Address Register
    volatile uint32 BAR;                                             //[0xF00070D4] : Base Address Register
    volatile uint32 RESERVED7[6];                                    //[0xF00070D8...0xF00070EF] : reserved space
    volatile uint32 PGC[5];                                          //[0xF00070F0...0xF0007100] : Pulse Generation Control Register 0
    volatile uint32 RESERVED8[3];                                    //[0xF0007104...0xF000710F] : reserved space
    volatile uint32 CTV[5];                                          //[0xF0007110...0xF0007120] : Channel Trigger Value Register 0
    volatile uint32 RESERVED9[3];                                    //[0xF0007124...0xF000712F] : reserved space
    volatile uint32 SCR[5];                                          //[0xF0007130...0xF0007140] : Send Control Register 0
    volatile uint32 RESERVED10[3];                                   //[0xF0007144...0xF000714F] : reserved space
    volatile uint32 SDR[5];                                          //[0xF0007150...0xF0007160] : Send Data Register 0
    volatile uint32 RESERVED11[3];                                   //[0xF0007164...0xF000716F] : reserved space
    volatile uint32 CDW;                                             //[0xF0007170] : CPU Direct Write Register
    volatile uint32 RESERVED12[39];                                  //[0xF0007174...0xF000720F] : reserved space
    volatile uint32 CON;                                             //[0xF0007210] : Control Register
    volatile uint32 BG;                                              //[0xF0007214] : Baud Rate Timer/Reload Register
    volatile uint32 FDV;                                             //[0xF0007218] : Fractional Divider Register
    volatile uint32 FDO;                                             //[0xF000721C] : Fractional Divider for Output CLK Register
    volatile uint32 TBUF;                                            //[0xF0007220] : Transmit Buffer Register
    volatile uint32 RBUF;                                            //[0xF0007224] : Receive Buffer Register
    volatile uint32 RESERVED13[10];                                  //[0xF0007228...0xF000724F] : reserved space
    volatile uint32 WHBCON;                                          //[0xF0007250] : Write Hardware Bits Control Register
    volatile uint32 RESERVED14[3];                                   //[0xF0007254...0xF000725F] : reserved space
    volatile uint32 INTSTAT[5];                                      //[0xF0007260...0xF0007270] : Interrupt Status Register 0
    volatile uint32 RESERVED15[3];                                   //[0xF0007274...0xF000727F] : reserved space
    volatile uint32 INTSET[5];                                       //[0xF0007280...0xF0007290] : Interrupt Set Register 0
    volatile uint32 RESERVED16[3];                                   //[0xF0007294...0xF000729F] : reserved space
    volatile uint32 INTCLR[5];                                       //[0xF00072A0...0xF00072B0] : Interrupt Clear Register 0
    volatile uint32 RESERVED17[3];                                   //[0xF00072B4...0xF00072BF] : reserved space
    volatile uint32 INTEN[5];                                        //[0xF00072C0...0xF00072D0] : Interrupt Enable Register 0
    volatile uint32 RESERVED18[3];                                   //[0xF00072D4...0xF00072DF] : reserved space
    volatile uint32 INP[5];                                          //[0xF00072E0...0xF00072F0] : Interrupt Node Pointer Register 0
    volatile uint32 RESERVED19[3];                                   //[0xF00072F4...0xF00072FF] : reserved space
    volatile uint32 INTOV;                                           //[0xF0007300] : Interrupt Overview Register
    volatile uint32 INTSTATG;                                        //[0xF0007304] : Interrupt Status Register G
    volatile uint32 INTSETG;                                         //[0xF0007308] : Interrupt Set Register G
    volatile uint32 INTCLRG;                                         //[0xF000730C] : Interrupt Clear Register G
    volatile uint32 INTENG;                                          //[0xF0007310] : Interrupt Enable Register G
    volatile uint32 INPG;                                            //[0xF0007314] : Interrupt Node Pointer G Register
    volatile uint32 RESERVED20[45];                                  //[0xF0007318...0xF00073CB] : reserved space
    volatile uint32 OCS;                                             //[0xF00073CC] : OCDS Control and Status
    volatile uint32 ACCEN[2];                                        //[0xF00073D0...0xF00073D4] : Access Enable Register 0
    volatile uint32 KRST[2];                                         //[0xF00073D8...0xF00073DC] : Kernel Reset Register 0
    volatile uint32 KRSTCLR;                                         //[0xF00073E0] : Kernel Reset Status Clear Register
} rba_Reg_PSI5S_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PSI5S_tst PSI5S          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PSI5S_CLC_DISR (RW) */
#define RBA_REG_PSI5S_CLC_DISR_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_CLC_DISR_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CLC_DISS (RH) */
#define RBA_REG_PSI5S_CLC_DISS_POS                                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_CLC_DISS_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CLC_EDIS (RW) */
#define RBA_REG_PSI5S_CLC_EDIS_POS                                         RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_CLC_EDIS_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ID_MODREV (R) */
#define RBA_REG_PSI5S_ID_MODREV_POS                                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ID_MODREV_LEN                                        RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_ID_MODTYPE (R) */
#define RBA_REG_PSI5S_ID_MODTYPE_POS                                       RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ID_MODTYPE_LEN                                       RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_ID_MODNUM (R) */
#define RBA_REG_PSI5S_ID_MODNUM_POS                                        RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_ID_MODNUM_LEN                                        RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_FDR_STEP (RW) */
#define RBA_REG_PSI5S_FDR_STEP_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_FDR_STEP_LEN                                         RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_FDR_DM (RW) */
#define RBA_REG_PSI5S_FDR_DM_POS                                           RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_FDR_DM_LEN                                           RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_FDR_RESULT (RH) */
#define RBA_REG_PSI5S_FDR_RESULT_POS                                       RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_FDR_RESULT_LEN                                       RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_FDRT_STEP (RW) */
#define RBA_REG_PSI5S_FDRT_STEP_POS                                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_FDRT_STEP_LEN                                        RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_FDRT_DM (RW) */
#define RBA_REG_PSI5S_FDRT_DM_POS                                          RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_FDRT_DM_LEN                                          RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_FDRT_RESULT (RH) */
#define RBA_REG_PSI5S_FDRT_RESULT_POS                                      RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_FDRT_RESULT_LEN                                      RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_FDRT_ECS (RW) */
#define RBA_REG_PSI5S_FDRT_ECS_POS                                         RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_FDRT_ECS_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_FDRT_ECEA (RW) */
#define RBA_REG_PSI5S_FDRT_ECEA_POS                                        RBA_REG_PSI5S_UL(29)
#define RBA_REG_PSI5S_FDRT_ECEA_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_FDRT_ECEB (RW) */
#define RBA_REG_PSI5S_FDRT_ECEB_POS                                        RBA_REG_PSI5S_UL(30)
#define RBA_REG_PSI5S_FDRT_ECEB_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_TSCNTA_CTS (R) */
#define RBA_REG_PSI5S_TSCNTA_CTS_POS                                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_TSCNTA_CTS_LEN                                       RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_TSCNTA_ETB (RW) */
#define RBA_REG_PSI5S_TSCNTA_ETB_POS                                       RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_TSCNTA_ETB_LEN                                       RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_TSCNTA_TBS (RW) */
#define RBA_REG_PSI5S_TSCNTA_TBS_POS                                       RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_TSCNTA_TBS_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_TSCNTA_TBEA (RW) */
#define RBA_REG_PSI5S_TSCNTA_TBEA_POS                                      RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_TSCNTA_TBEA_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_TSCNTA_TBEB (RW) */
#define RBA_REG_PSI5S_TSCNTA_TBEB_POS                                      RBA_REG_PSI5S_UL(29)
#define RBA_REG_PSI5S_TSCNTA_TBEB_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_TSCNTA_CLRA (W) */
#define RBA_REG_PSI5S_TSCNTA_CLRA_POS                                      RBA_REG_PSI5S_UL(30)
#define RBA_REG_PSI5S_TSCNTA_CLRA_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_TSCNTA_CLRB (W) */
#define RBA_REG_PSI5S_TSCNTA_CLRB_POS                                      RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_TSCNTA_CLRB_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_TSCNTB_CTS (R) */
#define RBA_REG_PSI5S_TSCNTB_CTS_POS                                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_TSCNTB_CTS_LEN                                       RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_TSCNTB_ETB (RW) */
#define RBA_REG_PSI5S_TSCNTB_ETB_POS                                       RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_TSCNTB_ETB_LEN                                       RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_TSCNTB_TBS (RW) */
#define RBA_REG_PSI5S_TSCNTB_TBS_POS                                       RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_TSCNTB_TBS_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_CRCI (RW) */
#define RBA_REG_PSI5S_GCR_CRCI_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_GCR_CRCI_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_XCRCI (RW) */
#define RBA_REG_PSI5S_GCR_XCRCI_POS                                        RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_GCR_XCRCI_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_TEI (RW) */
#define RBA_REG_PSI5S_GCR_TEI_POS                                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_GCR_TEI_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_PE (RW) */
#define RBA_REG_PSI5S_GCR_PE_POS                                           RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_GCR_PE_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_FE (RW) */
#define RBA_REG_PSI5S_GCR_FE_POS                                           RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_GCR_FE_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_OE (RW) */
#define RBA_REG_PSI5S_GCR_OE_POS                                           RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_GCR_OE_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_RBI (RW) */
#define RBA_REG_PSI5S_GCR_RBI_POS                                          RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_GCR_RBI_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_HDI (RW) */
#define RBA_REG_PSI5S_GCR_HDI_POS                                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_GCR_HDI_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_ETC0 (RW) */
#define RBA_REG_PSI5S_GCR_ETC0_POS                                         RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_GCR_ETC0_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_ETC1 (RW) */
#define RBA_REG_PSI5S_GCR_ETC1_POS                                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_GCR_ETC1_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_ETC2 (RW) */
#define RBA_REG_PSI5S_GCR_ETC2_POS                                         RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_GCR_ETC2_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_ETC3 (RW) */
#define RBA_REG_PSI5S_GCR_ETC3_POS                                         RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_GCR_ETC3_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_ETC4 (RW) */
#define RBA_REG_PSI5S_GCR_ETC4_POS                                         RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_GCR_ETC4_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_CEN0 (RW) */
#define RBA_REG_PSI5S_GCR_CEN0_POS                                         RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_GCR_CEN0_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_CEN1 (RW) */
#define RBA_REG_PSI5S_GCR_CEN1_POS                                         RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_GCR_CEN1_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_CEN2 (RW) */
#define RBA_REG_PSI5S_GCR_CEN2_POS                                         RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_GCR_CEN2_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_CEN3 (RW) */
#define RBA_REG_PSI5S_GCR_CEN3_POS                                         RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_GCR_CEN3_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_CEN4 (RW) */
#define RBA_REG_PSI5S_GCR_CEN4_POS                                         RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_GCR_CEN4_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_IDT (RW) */
#define RBA_REG_PSI5S_GCR_IDT_POS                                          RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_GCR_IDT_LEN                                          RBA_REG_PSI5S_UL(4)

/* RBA_REG_PSI5S_GCR_ASC (RW) */
#define RBA_REG_PSI5S_GCR_ASC_POS                                          RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_GCR_ASC_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_NFC_NF0 (RW) */
#define RBA_REG_PSI5S_NFC_NF0_POS                                          RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_NFC_NF0_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_NFC_NF1 (RW) */
#define RBA_REG_PSI5S_NFC_NF1_POS                                          RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_NFC_NF1_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_NFC_NF2 (RW) */
#define RBA_REG_PSI5S_NFC_NF2_POS                                          RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_NFC_NF2_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_NFC_NF3 (RW) */
#define RBA_REG_PSI5S_NFC_NF3_POS                                          RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_NFC_NF3_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_NFC_NF4 (RW) */
#define RBA_REG_PSI5S_NFC_NF4_POS                                          RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_NFC_NF4_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_NFC_NF5 (RW) */
#define RBA_REG_PSI5S_NFC_NF5_POS                                          RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_NFC_NF5_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_NFC_NF6 (RW) */
#define RBA_REG_PSI5S_NFC_NF6_POS                                          RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_NFC_NF6_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_NFC_NF7 (RW) */
#define RBA_REG_PSI5S_NFC_NF7_POS                                          RBA_REG_PSI5S_UL(21)
#define RBA_REG_PSI5S_NFC_NF7_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_FCNT_FC0 (R) */
#define RBA_REG_PSI5S_FCNT_FC0_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_FCNT_FC0_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_FCNT_FC1 (R) */
#define RBA_REG_PSI5S_FCNT_FC1_POS                                         RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_FCNT_FC1_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_FCNT_FC2 (R) */
#define RBA_REG_PSI5S_FCNT_FC2_POS                                         RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_FCNT_FC2_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_FCNT_FC3 (R) */
#define RBA_REG_PSI5S_FCNT_FC3_POS                                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_FCNT_FC3_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_FCNT_FC4 (R) */
#define RBA_REG_PSI5S_FCNT_FC4_POS                                         RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_FCNT_FC4_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_FCNT_FC5 (R) */
#define RBA_REG_PSI5S_FCNT_FC5_POS                                         RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_FCNT_FC5_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_FCNT_FC6 (R) */
#define RBA_REG_PSI5S_FCNT_FC6_POS                                         RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_FCNT_FC6_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_FCNT_FC7 (R) */
#define RBA_REG_PSI5S_FCNT_FC7_POS                                         RBA_REG_PSI5S_UL(21)
#define RBA_REG_PSI5S_FCNT_FC7_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_FCNT_NFCLR0 (W) */
#define RBA_REG_PSI5S_FCNT_NFCLR0_POS                                      RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_FCNT_NFCLR0_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_FCNT_NFCLR1 (W) */
#define RBA_REG_PSI5S_FCNT_NFCLR1_POS                                      RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_FCNT_NFCLR1_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_FCNT_NFCLR2 (W) */
#define RBA_REG_PSI5S_FCNT_NFCLR2_POS                                      RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_FCNT_NFCLR2_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_FCNT_NFCLR3 (W) */
#define RBA_REG_PSI5S_FCNT_NFCLR3_POS                                      RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_FCNT_NFCLR3_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_FCNT_NFCLR4 (W) */
#define RBA_REG_PSI5S_FCNT_NFCLR4_POS                                      RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_FCNT_NFCLR4_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_FCNT_NFCLR5 (W) */
#define RBA_REG_PSI5S_FCNT_NFCLR5_POS                                      RBA_REG_PSI5S_UL(29)
#define RBA_REG_PSI5S_FCNT_NFCLR5_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_FCNT_NFCLR6 (W) */
#define RBA_REG_PSI5S_FCNT_NFCLR6_POS                                      RBA_REG_PSI5S_UL(30)
#define RBA_REG_PSI5S_FCNT_NFCLR6_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_FCNT_NFCLR7 (W) */
#define RBA_REG_PSI5S_FCNT_NFCLR7_POS                                      RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_FCNT_NFCLR7_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_IOCR_ALTI (RW) */
#define RBA_REG_PSI5S_IOCR_ALTI_POS                                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_IOCR_ALTI_LEN                                        RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_RCRAx_CRC0 (RW) */
#define RBA_REG_PSI5S_RCRAx_CRC0_POS                                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_RCRAx_CRC0_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_CRC1 (RW) */
#define RBA_REG_PSI5S_RCRAx_CRC1_POS                                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_RCRAx_CRC1_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_CRC2 (RW) */
#define RBA_REG_PSI5S_RCRAx_CRC2_POS                                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_RCRAx_CRC2_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_CRC3 (RW) */
#define RBA_REG_PSI5S_RCRAx_CRC3_POS                                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_RCRAx_CRC3_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_CRC4 (RW) */
#define RBA_REG_PSI5S_RCRAx_CRC4_POS                                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_RCRAx_CRC4_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_CRC5 (RW) */
#define RBA_REG_PSI5S_RCRAx_CRC5_POS                                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_RCRAx_CRC5_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_TSEN (RW) */
#define RBA_REG_PSI5S_RCRAx_TSEN_POS                                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_RCRAx_TSEN_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_TSP (RW) */
#define RBA_REG_PSI5S_RCRAx_TSP_POS                                        RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_RCRAx_TSP_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_TSTS (RW) */
#define RBA_REG_PSI5S_RCRAx_TSTS_POS                                       RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_RCRAx_TSTS_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_FIDS (RW) */
#define RBA_REG_PSI5S_RCRAx_FIDS_POS                                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_RCRAx_FIDS_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_WDMS (RW) */
#define RBA_REG_PSI5S_RCRAx_WDMS_POS                                       RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_RCRAx_WDMS_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RCRAx_UFC0 (RW) */
#define RBA_REG_PSI5S_RCRAx_UFC0_POS                                       RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_RCRAx_UFC0_LEN                                       RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_RCRAx_UFC1 (RW) */
#define RBA_REG_PSI5S_RCRAx_UFC1_POS                                       RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_RCRAx_UFC1_LEN                                       RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_RCRAx_UFC2 (RW) */
#define RBA_REG_PSI5S_RCRAx_UFC2_POS                                       RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_RCRAx_UFC2_LEN                                       RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_RCRAx_UFC3 (RW) */
#define RBA_REG_PSI5S_RCRAx_UFC3_POS                                       RBA_REG_PSI5S_UL(22)
#define RBA_REG_PSI5S_RCRAx_UFC3_LEN                                       RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_RCRAx_UFC4 (RW) */
#define RBA_REG_PSI5S_RCRAx_UFC4_POS                                       RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_RCRAx_UFC4_LEN                                       RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_RCRAx_UFC5 (RW) */
#define RBA_REG_PSI5S_RCRAx_UFC5_POS                                       RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_RCRAx_UFC5_LEN                                       RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_RCRBx_PDL0 (RW) */
#define RBA_REG_PSI5S_RCRBx_PDL0_POS                                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_RCRBx_PDL0_LEN                                       RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_RCRBx_PDL1 (RW) */
#define RBA_REG_PSI5S_RCRBx_PDL1_POS                                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_RCRBx_PDL1_LEN                                       RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_RCRBx_PDL2 (RW) */
#define RBA_REG_PSI5S_RCRBx_PDL2_POS                                       RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_RCRBx_PDL2_LEN                                       RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_RCRBx_PDL3 (RW) */
#define RBA_REG_PSI5S_RCRBx_PDL3_POS                                       RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_RCRBx_PDL3_LEN                                       RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_RCRBx_PDL4 (RW) */
#define RBA_REG_PSI5S_RCRBx_PDL4_POS                                       RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_RCRBx_PDL4_LEN                                       RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_RCRBx_PDL5 (RW) */
#define RBA_REG_PSI5S_RCRBx_PDL5_POS                                       RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_RCRBx_PDL5_LEN                                       RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_WDTx_WDL (RW) */
#define RBA_REG_PSI5S_WDTx_WDL_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WDTx_WDL_LEN                                         RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_TSCRx_TS (R) */
#define RBA_REG_PSI5S_TSCRx_TS_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_TSCRx_TS_LEN                                         RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_RDS_XCRC0 (R) */
#define RBA_REG_PSI5S_RDS_XCRC0_POS                                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_RDS_XCRC0_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_XCRC1 (R) */
#define RBA_REG_PSI5S_RDS_XCRC1_POS                                        RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_RDS_XCRC1_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_XCRC2 (R) */
#define RBA_REG_PSI5S_RDS_XCRC2_POS                                        RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_RDS_XCRC2_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_XCRC3 (R) */
#define RBA_REG_PSI5S_RDS_XCRC3_POS                                        RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_RDS_XCRC3_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_XCRC4 (R) */
#define RBA_REG_PSI5S_RDS_XCRC4_POS                                        RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_RDS_XCRC4_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_XCRC5 (R) */
#define RBA_REG_PSI5S_RDS_XCRC5_POS                                        RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_RDS_XCRC5_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_XCRCI (R) */
#define RBA_REG_PSI5S_RDS_XCRCI_POS                                        RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_RDS_XCRCI_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_CRC0 (R) */
#define RBA_REG_PSI5S_RDS_CRC0_POS                                         RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_RDS_CRC0_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_CRC1 (R) */
#define RBA_REG_PSI5S_RDS_CRC1_POS                                         RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_RDS_CRC1_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_CRC2 (R) */
#define RBA_REG_PSI5S_RDS_CRC2_POS                                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_RDS_CRC2_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_CRCI (R) */
#define RBA_REG_PSI5S_RDS_CRCI_POS                                         RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_RDS_CRCI_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_ERR0 (R) */
#define RBA_REG_PSI5S_RDS_ERR0_POS                                         RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_RDS_ERR0_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_ERR1 (R) */
#define RBA_REG_PSI5S_RDS_ERR1_POS                                         RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_RDS_ERR1_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_HDI (R) */
#define RBA_REG_PSI5S_RDS_HDI_POS                                          RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_RDS_HDI_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_PE (R) */
#define RBA_REG_PSI5S_RDS_PE_POS                                           RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_RDS_PE_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_FE (R) */
#define RBA_REG_PSI5S_RDS_FE_POS                                           RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_RDS_FE_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_OE (R) */
#define RBA_REG_PSI5S_RDS_OE_POS                                           RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_RDS_OE_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_TEI (R) */
#define RBA_REG_PSI5S_RDS_TEI_POS                                          RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_RDS_TEI_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_RBI (R) */
#define RBA_REG_PSI5S_RDS_RBI_POS                                          RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_RDS_RBI_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDS_FID (R) */
#define RBA_REG_PSI5S_RDS_FID_POS                                          RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_RDS_FID_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_RDS_CID (R) */
#define RBA_REG_PSI5S_RDS_CID_POS                                          RBA_REG_PSI5S_UL(22)
#define RBA_REG_PSI5S_RDS_CID_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_RDS_AFC (R) */
#define RBA_REG_PSI5S_RDS_AFC_POS                                          RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_RDS_AFC_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_RDS_PFC (R) */
#define RBA_REG_PSI5S_RDS_PFC_POS                                          RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_RDS_PFC_LEN                                          RBA_REG_PSI5S_UL(4)

/* RBA_REG_PSI5S_RDR_RD0 (R) */
#define RBA_REG_PSI5S_RDR_RD0_POS                                          RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_RDR_RD0_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD1 (R) */
#define RBA_REG_PSI5S_RDR_RD1_POS                                          RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_RDR_RD1_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD2 (R) */
#define RBA_REG_PSI5S_RDR_RD2_POS                                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_RDR_RD2_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD3 (R) */
#define RBA_REG_PSI5S_RDR_RD3_POS                                          RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_RDR_RD3_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD4 (R) */
#define RBA_REG_PSI5S_RDR_RD4_POS                                          RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_RDR_RD4_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD5 (R) */
#define RBA_REG_PSI5S_RDR_RD5_POS                                          RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_RDR_RD5_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD6 (R) */
#define RBA_REG_PSI5S_RDR_RD6_POS                                          RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_RDR_RD6_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD7 (R) */
#define RBA_REG_PSI5S_RDR_RD7_POS                                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_RDR_RD7_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD8 (R) */
#define RBA_REG_PSI5S_RDR_RD8_POS                                          RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_RDR_RD8_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD9 (R) */
#define RBA_REG_PSI5S_RDR_RD9_POS                                          RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_RDR_RD9_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD10 (R) */
#define RBA_REG_PSI5S_RDR_RD10_POS                                         RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_RDR_RD10_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD11 (R) */
#define RBA_REG_PSI5S_RDR_RD11_POS                                         RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_RDR_RD11_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD12 (R) */
#define RBA_REG_PSI5S_RDR_RD12_POS                                         RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_RDR_RD12_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD13 (R) */
#define RBA_REG_PSI5S_RDR_RD13_POS                                         RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_RDR_RD13_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD14 (R) */
#define RBA_REG_PSI5S_RDR_RD14_POS                                         RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_RDR_RD14_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD15 (R) */
#define RBA_REG_PSI5S_RDR_RD15_POS                                         RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_RDR_RD15_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD16 (R) */
#define RBA_REG_PSI5S_RDR_RD16_POS                                         RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_RDR_RD16_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD17 (R) */
#define RBA_REG_PSI5S_RDR_RD17_POS                                         RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_RDR_RD17_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD18 (R) */
#define RBA_REG_PSI5S_RDR_RD18_POS                                         RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_RDR_RD18_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD19 (R) */
#define RBA_REG_PSI5S_RDR_RD19_POS                                         RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_RDR_RD19_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD20 (R) */
#define RBA_REG_PSI5S_RDR_RD20_POS                                         RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_RDR_RD20_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD21 (R) */
#define RBA_REG_PSI5S_RDR_RD21_POS                                         RBA_REG_PSI5S_UL(21)
#define RBA_REG_PSI5S_RDR_RD21_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD22 (R) */
#define RBA_REG_PSI5S_RDR_RD22_POS                                         RBA_REG_PSI5S_UL(22)
#define RBA_REG_PSI5S_RDR_RD22_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD23 (R) */
#define RBA_REG_PSI5S_RDR_RD23_POS                                         RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_RDR_RD23_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD24 (R) */
#define RBA_REG_PSI5S_RDR_RD24_POS                                         RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_RDR_RD24_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD25 (R) */
#define RBA_REG_PSI5S_RDR_RD25_POS                                         RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_RDR_RD25_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD26 (R) */
#define RBA_REG_PSI5S_RDR_RD26_POS                                         RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_RDR_RD26_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_RD27 (R) */
#define RBA_REG_PSI5S_RDR_RD27_POS                                         RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_RDR_RD27_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_RDR_PFC (R) */
#define RBA_REG_PSI5S_RDR_PFC_POS                                          RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_RDR_PFC_LEN                                          RBA_REG_PSI5S_UL(4)

/* RBA_REG_PSI5S_TSM_TS (R) */
#define RBA_REG_PSI5S_TSM_TS_POS                                           RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_TSM_TS_LEN                                           RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_TSM_PFC (R) */
#define RBA_REG_PSI5S_TSM_PFC_POS                                          RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_TSM_PFC_LEN                                          RBA_REG_PSI5S_UL(4)

/* RBA_REG_PSI5S_TAR_TA (R) */
#define RBA_REG_PSI5S_TAR_TA_POS                                           RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_TAR_TA_LEN                                           RBA_REG_PSI5S_UL(30)

/* RBA_REG_PSI5S_BAR_BA (RW) */
#define RBA_REG_PSI5S_BAR_BA_POS                                           RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_BAR_BA_LEN                                           RBA_REG_PSI5S_UL(30)

/* RBA_REG_PSI5S_PGCx_TXCMD (RW) */
#define RBA_REG_PSI5S_PGCx_TXCMD_POS                                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_PGCx_TXCMD_LEN                                       RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_PGCx_ATXCMD (RW) */
#define RBA_REG_PSI5S_PGCx_ATXCMD_POS                                      RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_PGCx_ATXCMD_LEN                                      RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_PGCx_TBS (RW) */
#define RBA_REG_PSI5S_PGCx_TBS_POS                                         RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_PGCx_TBS_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_PGCx_ETB (RW) */
#define RBA_REG_PSI5S_PGCx_ETB_POS                                         RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_PGCx_ETB_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_PGCx_PTE (RW) */
#define RBA_REG_PSI5S_PGCx_PTE_POS                                         RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_PGCx_PTE_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_PGCx_ETS (RW) */
#define RBA_REG_PSI5S_PGCx_ETS_POS                                         RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_PGCx_ETS_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_PGCx_ETE (RW) */
#define RBA_REG_PSI5S_PGCx_ETE_POS                                         RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_PGCx_ETE_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CTVx_CTV (RW) */
#define RBA_REG_PSI5S_CTVx_CTV_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_CTVx_CTV_LEN                                         RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_CTVx_CTC (RW) */
#define RBA_REG_PSI5S_CTVx_CTC_POS                                         RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_CTVx_CTC_LEN                                         RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_SCRx_PLL (RW) */
#define RBA_REG_PSI5S_SCRx_PLL_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_SCRx_PLL_LEN                                         RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_SCRx_EPS (RW) */
#define RBA_REG_PSI5S_SCRx_EPS_POS                                         RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_SCRx_EPS_LEN                                         RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_SCRx_BSC (RW) */
#define RBA_REG_PSI5S_SCRx_BSC_POS                                         RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_SCRx_BSC_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SCRx_FLUS (W) */
#define RBA_REG_PSI5S_SCRx_FLUS_POS                                        RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_SCRx_FLUS_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SCRx_CRC (RW) */
#define RBA_REG_PSI5S_SCRx_CRC_POS                                         RBA_REG_PSI5S_UL(22)
#define RBA_REG_PSI5S_SCRx_CRC_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SCRx_STA (RW) */
#define RBA_REG_PSI5S_SCRx_STA_POS                                         RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_SCRx_STA_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SCRx_TPF (R) */
#define RBA_REG_PSI5S_SCRx_TPF_POS                                         RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_SCRx_TPF_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD0 (RW) */
#define RBA_REG_PSI5S_SDRx_SD0_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_SDRx_SD0_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD1 (RW) */
#define RBA_REG_PSI5S_SDRx_SD1_POS                                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_SDRx_SD1_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD2 (RW) */
#define RBA_REG_PSI5S_SDRx_SD2_POS                                         RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_SDRx_SD2_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD3 (RW) */
#define RBA_REG_PSI5S_SDRx_SD3_POS                                         RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_SDRx_SD3_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD4 (RW) */
#define RBA_REG_PSI5S_SDRx_SD4_POS                                         RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_SDRx_SD4_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD5 (RW) */
#define RBA_REG_PSI5S_SDRx_SD5_POS                                         RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_SDRx_SD5_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD6 (RW) */
#define RBA_REG_PSI5S_SDRx_SD6_POS                                         RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_SDRx_SD6_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD7 (RW) */
#define RBA_REG_PSI5S_SDRx_SD7_POS                                         RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_SDRx_SD7_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD8 (RW) */
#define RBA_REG_PSI5S_SDRx_SD8_POS                                         RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_SDRx_SD8_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD9 (RW) */
#define RBA_REG_PSI5S_SDRx_SD9_POS                                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_SDRx_SD9_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD10 (RW) */
#define RBA_REG_PSI5S_SDRx_SD10_POS                                        RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_SDRx_SD10_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD11 (RW) */
#define RBA_REG_PSI5S_SDRx_SD11_POS                                        RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_SDRx_SD11_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD12 (RW) */
#define RBA_REG_PSI5S_SDRx_SD12_POS                                        RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_SDRx_SD12_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD13 (RW) */
#define RBA_REG_PSI5S_SDRx_SD13_POS                                        RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_SDRx_SD13_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD14 (RW) */
#define RBA_REG_PSI5S_SDRx_SD14_POS                                        RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_SDRx_SD14_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD15 (RW) */
#define RBA_REG_PSI5S_SDRx_SD15_POS                                        RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_SDRx_SD15_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD16 (RW) */
#define RBA_REG_PSI5S_SDRx_SD16_POS                                        RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_SDRx_SD16_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD17 (RW) */
#define RBA_REG_PSI5S_SDRx_SD17_POS                                        RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_SDRx_SD17_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD18 (RW) */
#define RBA_REG_PSI5S_SDRx_SD18_POS                                        RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_SDRx_SD18_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD19 (RW) */
#define RBA_REG_PSI5S_SDRx_SD19_POS                                        RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_SDRx_SD19_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD20 (RW) */
#define RBA_REG_PSI5S_SDRx_SD20_POS                                        RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_SDRx_SD20_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD21 (RW) */
#define RBA_REG_PSI5S_SDRx_SD21_POS                                        RBA_REG_PSI5S_UL(21)
#define RBA_REG_PSI5S_SDRx_SD21_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD22 (RW) */
#define RBA_REG_PSI5S_SDRx_SD22_POS                                        RBA_REG_PSI5S_UL(22)
#define RBA_REG_PSI5S_SDRx_SD22_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_SDRx_SD23 (RW) */
#define RBA_REG_PSI5S_SDRx_SD23_POS                                        RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_SDRx_SD23_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CDW_SD0 (RW) */
#define RBA_REG_PSI5S_CDW_SD0_POS                                          RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_CDW_SD0_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CDW_SD1 (RW) */
#define RBA_REG_PSI5S_CDW_SD1_POS                                          RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_CDW_SD1_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CDW_SD2 (RW) */
#define RBA_REG_PSI5S_CDW_SD2_POS                                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_CDW_SD2_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CDW_SD3 (RW) */
#define RBA_REG_PSI5S_CDW_SD3_POS                                          RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_CDW_SD3_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CDW_SD4 (RW) */
#define RBA_REG_PSI5S_CDW_SD4_POS                                          RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_CDW_SD4_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CDW_SD5 (RW) */
#define RBA_REG_PSI5S_CDW_SD5_POS                                          RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_CDW_SD5_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CDW_SD6 (RW) */
#define RBA_REG_PSI5S_CDW_SD6_POS                                          RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_CDW_SD6_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CDW_SD7 (RW) */
#define RBA_REG_PSI5S_CDW_SD7_POS                                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_CDW_SD7_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CDW_TSI (RW) */
#define RBA_REG_PSI5S_CDW_TSI_POS                                          RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_CDW_TSI_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_M (RW) */
#define RBA_REG_PSI5S_CON_M_POS                                            RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_CON_M_LEN                                            RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_CON_STP (RW) */
#define RBA_REG_PSI5S_CON_STP_POS                                          RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_CON_STP_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_REN (R) */
#define RBA_REG_PSI5S_CON_REN_POS                                          RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_CON_REN_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_PEN (RW) */
#define RBA_REG_PSI5S_CON_PEN_POS                                          RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_CON_PEN_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_FEN (RW) */
#define RBA_REG_PSI5S_CON_FEN_POS                                          RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_CON_FEN_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_OEN (RW) */
#define RBA_REG_PSI5S_CON_OEN_POS                                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_CON_OEN_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_PE (R) */
#define RBA_REG_PSI5S_CON_PE_POS                                           RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_CON_PE_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_FE (R) */
#define RBA_REG_PSI5S_CON_FE_POS                                           RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_CON_FE_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_OE (R) */
#define RBA_REG_PSI5S_CON_OE_POS                                           RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_CON_OE_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_FDE (RW) */
#define RBA_REG_PSI5S_CON_FDE_POS                                          RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_CON_FDE_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_ODD (RW) */
#define RBA_REG_PSI5S_CON_ODD_POS                                          RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_CON_ODD_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_BRS (RW) */
#define RBA_REG_PSI5S_CON_BRS_POS                                          RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_CON_BRS_LEN                                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_LB (RW) */
#define RBA_REG_PSI5S_CON_LB_POS                                           RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_CON_LB_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_R (RW) */
#define RBA_REG_PSI5S_CON_R_POS                                            RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_CON_R_LEN                                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CON_MTX (RW) */
#define RBA_REG_PSI5S_CON_MTX_POS                                          RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_CON_MTX_LEN                                          RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_CON_ODDTX (RW) */
#define RBA_REG_PSI5S_CON_ODDTX_POS                                        RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_CON_ODDTX_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_BG_BR_VALUE (RWH) */
#define RBA_REG_PSI5S_BG_BR_VALUE_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_BG_BR_VALUE_LEN                                      RBA_REG_PSI5S_UL(13)

/* RBA_REG_PSI5S_FDV_FD_VALUE (RW) */
#define RBA_REG_PSI5S_FDV_FD_VALUE_POS                                     RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_FDV_FD_VALUE_LEN                                     RBA_REG_PSI5S_UL(11)

/* RBA_REG_PSI5S_FDO_STEP (RW) */
#define RBA_REG_PSI5S_FDO_STEP_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_FDO_STEP_LEN                                         RBA_REG_PSI5S_UL(11)

/* RBA_REG_PSI5S_FDO_DM (RW) */
#define RBA_REG_PSI5S_FDO_DM_POS                                           RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_FDO_DM_LEN                                           RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_TBUF_TD_VALUE (RW) */
#define RBA_REG_PSI5S_TBUF_TD_VALUE_POS                                    RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_TBUF_TD_VALUE_LEN                                    RBA_REG_PSI5S_UL(9)

/* RBA_REG_PSI5S_RBUF_RD_VALUE (RH) */
#define RBA_REG_PSI5S_RBUF_RD_VALUE_POS                                    RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_RBUF_RD_VALUE_LEN                                    RBA_REG_PSI5S_UL(9)

/* RBA_REG_PSI5S_WHBCON_CLRREN (W) */
#define RBA_REG_PSI5S_WHBCON_CLRREN_POS                                    RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_WHBCON_CLRREN_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WHBCON_SETREN (W) */
#define RBA_REG_PSI5S_WHBCON_SETREN_POS                                    RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_WHBCON_SETREN_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WHBCON_CLRPE (W) */
#define RBA_REG_PSI5S_WHBCON_CLRPE_POS                                     RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_WHBCON_CLRPE_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WHBCON_CLRFE (W) */
#define RBA_REG_PSI5S_WHBCON_CLRFE_POS                                     RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_WHBCON_CLRFE_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WHBCON_CLROE (W) */
#define RBA_REG_PSI5S_WHBCON_CLROE_POS                                     RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_WHBCON_CLROE_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WHBCON_SETPE (W) */
#define RBA_REG_PSI5S_WHBCON_SETPE_POS                                     RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_WHBCON_SETPE_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WHBCON_SETFE (W) */
#define RBA_REG_PSI5S_WHBCON_SETFE_POS                                     RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_WHBCON_SETFE_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WHBCON_SETOE (W) */
#define RBA_REG_PSI5S_WHBCON_SETOE_POS                                     RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_WHBCON_SETOE_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATx_RSI (RH) */
#define RBA_REG_PSI5S_INTSTATx_RSI_POS                                     RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INTSTATx_RSI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATx_RDI (RH) */
#define RBA_REG_PSI5S_INTSTATx_RDI_POS                                     RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_INTSTATx_RDI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATx_RBI (RH) */
#define RBA_REG_PSI5S_INTSTATx_RBI_POS                                     RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_INTSTATx_RBI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATx_TEI (RH) */
#define RBA_REG_PSI5S_INTSTATx_TEI_POS                                     RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INTSTATx_TEI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATx_CHCI (RH) */
#define RBA_REG_PSI5S_INTSTATx_CHCI_POS                                    RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_INTSTATx_CHCI_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATx_CRCI (RH) */
#define RBA_REG_PSI5S_INTSTATx_CRCI_POS                                    RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_INTSTATx_CRCI_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATx_TPI (RH) */
#define RBA_REG_PSI5S_INTSTATx_TPI_POS                                     RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_INTSTATx_TPI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATx_TPOI (RH) */
#define RBA_REG_PSI5S_INTSTATx_TPOI_POS                                    RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_INTSTATx_TPOI_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATx_HDI (RH) */
#define RBA_REG_PSI5S_INTSTATx_HDI_POS                                     RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_INTSTATx_HDI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETx_RSI (W) */
#define RBA_REG_PSI5S_INTSETx_RSI_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INTSETx_RSI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETx_RDI (W) */
#define RBA_REG_PSI5S_INTSETx_RDI_POS                                      RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_INTSETx_RDI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETx_RBI (W) */
#define RBA_REG_PSI5S_INTSETx_RBI_POS                                      RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_INTSETx_RBI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETx_TEI (W) */
#define RBA_REG_PSI5S_INTSETx_TEI_POS                                      RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INTSETx_TEI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETx_CHCI (W) */
#define RBA_REG_PSI5S_INTSETx_CHCI_POS                                     RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_INTSETx_CHCI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETx_CRCI (W) */
#define RBA_REG_PSI5S_INTSETx_CRCI_POS                                     RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_INTSETx_CRCI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETx_TPI (W) */
#define RBA_REG_PSI5S_INTSETx_TPI_POS                                      RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_INTSETx_TPI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETx_TPOI (W) */
#define RBA_REG_PSI5S_INTSETx_TPOI_POS                                     RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_INTSETx_TPOI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETx_HDI (W) */
#define RBA_REG_PSI5S_INTSETx_HDI_POS                                      RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_INTSETx_HDI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRx_RSI (W) */
#define RBA_REG_PSI5S_INTCLRx_RSI_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INTCLRx_RSI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRx_RDI (W) */
#define RBA_REG_PSI5S_INTCLRx_RDI_POS                                      RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_INTCLRx_RDI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRx_RBI (W) */
#define RBA_REG_PSI5S_INTCLRx_RBI_POS                                      RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_INTCLRx_RBI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRx_TEI (W) */
#define RBA_REG_PSI5S_INTCLRx_TEI_POS                                      RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INTCLRx_TEI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRx_CHCI (W) */
#define RBA_REG_PSI5S_INTCLRx_CHCI_POS                                     RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_INTCLRx_CHCI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRx_CRCI (W) */
#define RBA_REG_PSI5S_INTCLRx_CRCI_POS                                     RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_INTCLRx_CRCI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRx_TPI (W) */
#define RBA_REG_PSI5S_INTCLRx_TPI_POS                                      RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_INTCLRx_TPI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRx_TPOI (W) */
#define RBA_REG_PSI5S_INTCLRx_TPOI_POS                                     RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_INTCLRx_TPOI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRx_HDI (W) */
#define RBA_REG_PSI5S_INTCLRx_HDI_POS                                      RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_INTCLRx_HDI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENx_RSI (RW) */
#define RBA_REG_PSI5S_INTENx_RSI_POS                                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INTENx_RSI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENx_RDI (RW) */
#define RBA_REG_PSI5S_INTENx_RDI_POS                                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_INTENx_RDI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENx_RBI (RW) */
#define RBA_REG_PSI5S_INTENx_RBI_POS                                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_INTENx_RBI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENx_TEI (RW) */
#define RBA_REG_PSI5S_INTENx_TEI_POS                                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INTENx_TEI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENx_CHCI (RW) */
#define RBA_REG_PSI5S_INTENx_CHCI_POS                                      RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_INTENx_CHCI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENx_CRCI (RW) */
#define RBA_REG_PSI5S_INTENx_CRCI_POS                                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_INTENx_CRCI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENx_TPI (RW) */
#define RBA_REG_PSI5S_INTENx_TPI_POS                                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_INTENx_TPI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENx_TPOI (RW) */
#define RBA_REG_PSI5S_INTENx_TPOI_POS                                      RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_INTENx_TPOI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENx_HDI (RW) */
#define RBA_REG_PSI5S_INTENx_HDI_POS                                       RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_INTENx_HDI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INPx_RSI (RW) */
#define RBA_REG_PSI5S_INPx_RSI_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INPx_RSI_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPx_RDI (RW) */
#define RBA_REG_PSI5S_INPx_RDI_POS                                         RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INPx_RDI_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPx_RBI (RW) */
#define RBA_REG_PSI5S_INPx_RBI_POS                                         RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_INPx_RBI_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPx_TEI (RW) */
#define RBA_REG_PSI5S_INPx_TEI_POS                                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_INPx_TEI_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPx_CHCI (RW) */
#define RBA_REG_PSI5S_INPx_CHCI_POS                                        RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_INPx_CHCI_LEN                                        RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPx_CRCI (RW) */
#define RBA_REG_PSI5S_INPx_CRCI_POS                                        RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_INPx_CRCI_LEN                                        RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPx_TPI (RW) */
#define RBA_REG_PSI5S_INPx_TPI_POS                                         RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_INPx_TPI_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPx_TPOI (RW) */
#define RBA_REG_PSI5S_INPx_TPOI_POS                                        RBA_REG_PSI5S_UL(21)
#define RBA_REG_PSI5S_INPx_TPOI_LEN                                        RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPx_HDI (RW) */
#define RBA_REG_PSI5S_INPx_HDI_POS                                         RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_INPx_HDI_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INTOV_RSI (RH) */
#define RBA_REG_PSI5S_INTOV_RSI_POS                                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INTOV_RSI_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_RDI (RH) */
#define RBA_REG_PSI5S_INTOV_RDI_POS                                        RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_INTOV_RDI_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_RBI (RH) */
#define RBA_REG_PSI5S_INTOV_RBI_POS                                        RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_INTOV_RBI_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_TEI (RH) */
#define RBA_REG_PSI5S_INTOV_TEI_POS                                        RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INTOV_TEI_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_CHCI (RH) */
#define RBA_REG_PSI5S_INTOV_CHCI_POS                                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_INTOV_CHCI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_CRCI (RH) */
#define RBA_REG_PSI5S_INTOV_CRCI_POS                                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_INTOV_CRCI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_TPI (RH) */
#define RBA_REG_PSI5S_INTOV_TPI_POS                                        RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_INTOV_TPI_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_TPOI (RH) */
#define RBA_REG_PSI5S_INTOV_TPOI_POS                                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_INTOV_TPOI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_HDI (RH) */
#define RBA_REG_PSI5S_INTOV_HDI_POS                                        RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_INTOV_HDI_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_TIR (RH) */
#define RBA_REG_PSI5S_INTOV_TIR_POS                                        RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_INTOV_TIR_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_RIR (RH) */
#define RBA_REG_PSI5S_INTOV_RIR_POS                                        RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_INTOV_RIR_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_EIR (RH) */
#define RBA_REG_PSI5S_INTOV_EIR_POS                                        RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_INTOV_EIR_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_TBIR (RH) */
#define RBA_REG_PSI5S_INTOV_TBIR_POS                                       RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_INTOV_TBIR_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_XCRCI (RH) */
#define RBA_REG_PSI5S_INTOV_XCRCI_POS                                      RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_INTOV_XCRCI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTOV_FOI (RH) */
#define RBA_REG_PSI5S_INTOV_FOI_POS                                        RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_INTOV_FOI_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATG_TIR (RH) */
#define RBA_REG_PSI5S_INTSTATG_TIR_POS                                     RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INTSTATG_TIR_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATG_RIR (RH) */
#define RBA_REG_PSI5S_INTSTATG_RIR_POS                                     RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_INTSTATG_RIR_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATG_EIR (RH) */
#define RBA_REG_PSI5S_INTSTATG_EIR_POS                                     RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_INTSTATG_EIR_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATG_TBIR (RH) */
#define RBA_REG_PSI5S_INTSTATG_TBIR_POS                                    RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INTSTATG_TBIR_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATG_XCRCI (RH) */
#define RBA_REG_PSI5S_INTSTATG_XCRCI_POS                                   RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_INTSTATG_XCRCI_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSTATG_FOI (RH) */
#define RBA_REG_PSI5S_INTSTATG_FOI_POS                                     RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_INTSTATG_FOI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETG_TIR (W) */
#define RBA_REG_PSI5S_INTSETG_TIR_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INTSETG_TIR_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETG_RIR (W) */
#define RBA_REG_PSI5S_INTSETG_RIR_POS                                      RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_INTSETG_RIR_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETG_EIR (W) */
#define RBA_REG_PSI5S_INTSETG_EIR_POS                                      RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_INTSETG_EIR_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETG_TBIR (W) */
#define RBA_REG_PSI5S_INTSETG_TBIR_POS                                     RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INTSETG_TBIR_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETG_XCRCI (W) */
#define RBA_REG_PSI5S_INTSETG_XCRCI_POS                                    RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_INTSETG_XCRCI_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTSETG_FOI (W) */
#define RBA_REG_PSI5S_INTSETG_FOI_POS                                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_INTSETG_FOI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRG_TIR (W) */
#define RBA_REG_PSI5S_INTCLRG_TIR_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INTCLRG_TIR_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRG_RIR (W) */
#define RBA_REG_PSI5S_INTCLRG_RIR_POS                                      RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_INTCLRG_RIR_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRG_EIR (W) */
#define RBA_REG_PSI5S_INTCLRG_EIR_POS                                      RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_INTCLRG_EIR_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRG_TBIR (W) */
#define RBA_REG_PSI5S_INTCLRG_TBIR_POS                                     RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INTCLRG_TBIR_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRG_XCRCI (W) */
#define RBA_REG_PSI5S_INTCLRG_XCRCI_POS                                    RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_INTCLRG_XCRCI_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTCLRG_FOI (W) */
#define RBA_REG_PSI5S_INTCLRG_FOI_POS                                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_INTCLRG_FOI_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENG_TIR (RW) */
#define RBA_REG_PSI5S_INTENG_TIR_POS                                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INTENG_TIR_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENG_RIR (RW) */
#define RBA_REG_PSI5S_INTENG_RIR_POS                                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_INTENG_RIR_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENG_EIR (RW) */
#define RBA_REG_PSI5S_INTENG_EIR_POS                                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_INTENG_EIR_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENG_TBIR (RW) */
#define RBA_REG_PSI5S_INTENG_TBIR_POS                                      RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INTENG_TBIR_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENG_XCRCI (RW) */
#define RBA_REG_PSI5S_INTENG_XCRCI_POS                                     RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_INTENG_XCRCI_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INTENG_FOI (RW) */
#define RBA_REG_PSI5S_INTENG_FOI_POS                                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_INTENG_FOI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_INPG_TIR (RW) */
#define RBA_REG_PSI5S_INPG_TIR_POS                                         RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_INPG_TIR_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPG_RIR (RW) */
#define RBA_REG_PSI5S_INPG_RIR_POS                                         RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_INPG_RIR_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPG_EIR (RW) */
#define RBA_REG_PSI5S_INPG_EIR_POS                                         RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_INPG_EIR_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPG_TBIR (RW) */
#define RBA_REG_PSI5S_INPG_TBIR_POS                                        RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_INPG_TBIR_LEN                                        RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPG_XCRCI (RW) */
#define RBA_REG_PSI5S_INPG_XCRCI_POS                                       RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_INPG_XCRCI_LEN                                       RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_INPG_FOI (RW) */
#define RBA_REG_PSI5S_INPG_FOI_POS                                         RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_INPG_FOI_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_OCS_SUS (RW) */
#define RBA_REG_PSI5S_OCS_SUS_POS                                          RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_OCS_SUS_LEN                                          RBA_REG_PSI5S_UL(4)

/* RBA_REG_PSI5S_OCS_SUS_P (W) */
#define RBA_REG_PSI5S_OCS_SUS_P_POS                                        RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_OCS_SUS_P_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_OCS_SUSSTA (RH) */
#define RBA_REG_PSI5S_OCS_SUSSTA_POS                                       RBA_REG_PSI5S_UL(29)
#define RBA_REG_PSI5S_OCS_SUSSTA_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN0 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN0_POS                                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ACCEN0_EN0_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN1 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN1_POS                                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_ACCEN0_EN1_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN2 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN2_POS                                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_ACCEN0_EN2_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN3 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN3_POS                                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_ACCEN0_EN3_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN4 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN4_POS                                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_ACCEN0_EN4_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN5 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN5_POS                                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_ACCEN0_EN5_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN6 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN6_POS                                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_ACCEN0_EN6_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN7 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN7_POS                                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_ACCEN0_EN7_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN8 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN8_POS                                       RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ACCEN0_EN8_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN9 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN9_POS                                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_ACCEN0_EN9_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN10 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN10_POS                                      RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_ACCEN0_EN10_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN11 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN11_POS                                      RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_ACCEN0_EN11_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN12 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN12_POS                                      RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_ACCEN0_EN12_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN13 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN13_POS                                      RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_ACCEN0_EN13_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN14 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN14_POS                                      RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_ACCEN0_EN14_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN15 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN15_POS                                      RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_ACCEN0_EN15_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN16 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN16_POS                                      RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_ACCEN0_EN16_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN17 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN17_POS                                      RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_ACCEN0_EN17_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN18 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN18_POS                                      RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_ACCEN0_EN18_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN19 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN19_POS                                      RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_ACCEN0_EN19_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN20 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN20_POS                                      RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_ACCEN0_EN20_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN21 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN21_POS                                      RBA_REG_PSI5S_UL(21)
#define RBA_REG_PSI5S_ACCEN0_EN21_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN22 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN22_POS                                      RBA_REG_PSI5S_UL(22)
#define RBA_REG_PSI5S_ACCEN0_EN22_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN23 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN23_POS                                      RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_ACCEN0_EN23_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN24 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN24_POS                                      RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_ACCEN0_EN24_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN25 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN25_POS                                      RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_ACCEN0_EN25_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN26 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN26_POS                                      RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_ACCEN0_EN26_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN27 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN27_POS                                      RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_ACCEN0_EN27_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN28 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN28_POS                                      RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_ACCEN0_EN28_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN29 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN29_POS                                      RBA_REG_PSI5S_UL(29)
#define RBA_REG_PSI5S_ACCEN0_EN29_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN30 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN30_POS                                      RBA_REG_PSI5S_UL(30)
#define RBA_REG_PSI5S_ACCEN0_EN30_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ACCEN0_EN31 (RW) */
#define RBA_REG_PSI5S_ACCEN0_EN31_POS                                      RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_ACCEN0_EN31_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_KRSTx_RST (RWH) */
#define RBA_REG_PSI5S_KRSTx_RST_POS                                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_KRSTx_RST_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_KRSTCLR_CLR (W) */
#define RBA_REG_PSI5S_KRSTCLR_CLR_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_KRSTCLR_CLR_LEN                                      RBA_REG_PSI5S_UL(1)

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
