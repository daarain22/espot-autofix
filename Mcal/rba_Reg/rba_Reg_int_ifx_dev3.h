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

#ifndef RBA_INT_IFX_DEV3_H
#define RBA_INT_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_INT_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module INT on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 LWSR;
    volatile uint32 LASR;
    volatile uint32 ECR;
    volatile uint32 RESERVED[1];
} rba_Reg_INTC_Srv_Req_tst;

typedef struct
{
    volatile uint32 ID;                                              //[0xF0037008] : Module Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF003700C...0xF003700F] : reserved space
    volatile uint32 SRB0;                                            // [0xF0037010] : Service Request Broadcast Register 0
    volatile uint32 SRB1;                                            // [0xF0037014] : Service Request Broadcast Register 1
    volatile uint32 SRB2;                                            // [0xF0037018] : Service Request Broadcast Register 2
    volatile uint32 RESERVED1[25];                                   //[0xF003701C...0xF003707F] : reserved space
    volatile uint32 OOBS;                                            //[0xF0037080] : OTGM OTGB0/1 Status
    volatile uint32 OSSIC;                                           //[0xF0037084] : OTGM SSI Control
    volatile uint32 OIXTS;                                           //[0xF0037088] : OTGM IRQ MUX Trigger Set Select
    volatile uint32 OIXMS;                                           //[0xF003708C] : OTGM IRQ MUX Missed IRQ Select
    volatile uint32 OIXS0;                                           // [0xF0037090] : OTGM IRQ MUX Select 0
    volatile uint32 OIXS1;                                           // [0xF0037094] : OTGM IRQ MUX Select 1
    volatile uint32 RESERVED2[2];                                    //[0xF0037098...0xF003709F] : reserved space
    volatile uint32 OIT;                                             //[0xF00370A0] : OTGM IRQ Trace
    volatile uint32 OMISP;                                           //[0xF00370A4] : OTGM MCDS I/F Sensitivity Posedge
    volatile uint32 OMISN;                                           //[0xF00370A8] : OTGM MCDS I/F Sensitivity Negedge
    volatile uint32 RESERVED3[17];                                   //[0xF00370AC...0xF00370EF] : reserved space
    volatile uint32 ACCEN01;                                         //[0xF00370F0] : Kernel 0 Access Enable Register 1
    volatile uint32 ACCEN00;                                         //[0xF00370F4] : Access Enable Register 0
    volatile uint32 ACCEN11;                                         //[0xF00370F8] : Kernel 1 Access Enable Register 1
    volatile uint32 ACCEN10;                                         //[0xF00370FC] : Kernel 1 Access Enable Register 0
    rba_Reg_INTC_Srv_Req_tst       SRVREQ[5];
} rba_Reg_INT_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_INT_tst INT              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_INT_ID_MODREV (r) */
#define RBA_REG_INT_ID_MODREV_POS                                          RBA_REG_INT_UL(0)
#define RBA_REG_INT_ID_MODREV_LEN                                          RBA_REG_INT_UL(8)

/* RBA_REG_INT_ID_MODTYPE (r) */
#define RBA_REG_INT_ID_MODTYPE_POS                                         RBA_REG_INT_UL(8)
#define RBA_REG_INT_ID_MODTYPE_LEN                                         RBA_REG_INT_UL(8)

/* RBA_REG_INT_ID_MODNUMBER (r) */
#define RBA_REG_INT_ID_MODNUMBER_POS                                       RBA_REG_INT_UL(16)
#define RBA_REG_INT_ID_MODNUMBER_LEN                                       RBA_REG_INT_UL(16)

/* RBA_REG_INT_SRB0_TRIG0 (w) */
#define RBA_REG_INT_SRB0_TRIG0_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_SRB0_TRIG0_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB0_TRIG1 (w) */
#define RBA_REG_INT_SRB0_TRIG1_POS                                         RBA_REG_INT_UL(1)
#define RBA_REG_INT_SRB0_TRIG1_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB0_TRIG2 (w) */
#define RBA_REG_INT_SRB0_TRIG2_POS                                         RBA_REG_INT_UL(2)
#define RBA_REG_INT_SRB0_TRIG2_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB0_TRIG3 (w) */
#define RBA_REG_INT_SRB0_TRIG3_POS                                         RBA_REG_INT_UL(3)
#define RBA_REG_INT_SRB0_TRIG3_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB1_TRIG0 (w) */
#define RBA_REG_INT_SRB1_TRIG0_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_SRB1_TRIG0_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB1_TRIG1 (w) */
#define RBA_REG_INT_SRB1_TRIG1_POS                                         RBA_REG_INT_UL(1)
#define RBA_REG_INT_SRB1_TRIG1_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB1_TRIG2 (w) */
#define RBA_REG_INT_SRB1_TRIG2_POS                                         RBA_REG_INT_UL(2)
#define RBA_REG_INT_SRB1_TRIG2_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB1_TRIG3 (w) */
#define RBA_REG_INT_SRB1_TRIG3_POS                                         RBA_REG_INT_UL(3)
#define RBA_REG_INT_SRB1_TRIG3_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB2_TRIG0 (w) */
#define RBA_REG_INT_SRB2_TRIG0_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_SRB2_TRIG0_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB2_TRIG1 (w) */
#define RBA_REG_INT_SRB2_TRIG1_POS                                         RBA_REG_INT_UL(1)
#define RBA_REG_INT_SRB2_TRIG1_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB2_TRIG2 (w) */
#define RBA_REG_INT_SRB2_TRIG2_POS                                         RBA_REG_INT_UL(2)
#define RBA_REG_INT_SRB2_TRIG2_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRB2_TRIG3 (w) */
#define RBA_REG_INT_SRB2_TRIG3_POS                                         RBA_REG_INT_UL(3)
#define RBA_REG_INT_SRB2_TRIG3_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_OOBS_OTGB0 (rh) */
#define RBA_REG_INT_OOBS_OTGB0_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_OOBS_OTGB0_LEN                                         RBA_REG_INT_UL(16)

/* RBA_REG_INT_OOBS_OTGB1 (rh) */
#define RBA_REG_INT_OOBS_OTGB1_POS                                         RBA_REG_INT_UL(16)
#define RBA_REG_INT_OOBS_OTGB1_LEN                                         RBA_REG_INT_UL(16)

/* RBA_REG_INT_OSSIC_TGS (rw) */
#define RBA_REG_INT_OSSIC_TGS_POS                                          RBA_REG_INT_UL(0)
#define RBA_REG_INT_OSSIC_TGS_LEN                                          RBA_REG_INT_UL(2)

/* RBA_REG_INT_OSSIC_TGB (rw) */
#define RBA_REG_INT_OSSIC_TGB_POS                                          RBA_REG_INT_UL(2)
#define RBA_REG_INT_OSSIC_TGB_LEN                                          RBA_REG_INT_UL(1)

/* RBA_REG_INT_OIXTS_TGS (rw) */
#define RBA_REG_INT_OIXTS_TGS_POS                                          RBA_REG_INT_UL(0)
#define RBA_REG_INT_OIXTS_TGS_LEN                                          RBA_REG_INT_UL(2)

/* RBA_REG_INT_OIXTS_OBS (rw) */
#define RBA_REG_INT_OIXTS_OBS_POS                                          RBA_REG_INT_UL(8)
#define RBA_REG_INT_OIXTS_OBS_LEN                                          RBA_REG_INT_UL(2)

/* RBA_REG_INT_OIXMS_MIRQ (rw) */
#define RBA_REG_INT_OIXMS_MIRQ_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_OIXMS_MIRQ_LEN                                         RBA_REG_INT_UL(10)

/* RBA_REG_INT_OIXS0_IRQ0 (rw) */
#define RBA_REG_INT_OIXS0_IRQ0_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_OIXS0_IRQ0_LEN                                         RBA_REG_INT_UL(10)

/* RBA_REG_INT_OIXS0_IRQ1 (rw) */
#define RBA_REG_INT_OIXS0_IRQ1_POS                                         RBA_REG_INT_UL(16)
#define RBA_REG_INT_OIXS0_IRQ1_LEN                                         RBA_REG_INT_UL(10)

/* RBA_REG_INT_OIXS1_IRQ2 (rw) */
#define RBA_REG_INT_OIXS1_IRQ2_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_OIXS1_IRQ2_LEN                                         RBA_REG_INT_UL(10)

/* RBA_REG_INT_OIXS1_IRQ3 (rw) */
#define RBA_REG_INT_OIXS1_IRQ3_POS                                         RBA_REG_INT_UL(16)
#define RBA_REG_INT_OIXS1_IRQ3_LEN                                         RBA_REG_INT_UL(10)

/* RBA_REG_INT_OIT_TOS0 (rw) */
#define RBA_REG_INT_OIT_TOS0_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_OIT_TOS0_LEN                                           RBA_REG_INT_UL(4)

/* RBA_REG_INT_OIT_OE0 (rw) */
#define RBA_REG_INT_OIT_OE0_POS                                            RBA_REG_INT_UL(7)
#define RBA_REG_INT_OIT_OE0_LEN                                            RBA_REG_INT_UL(1)

/* RBA_REG_INT_OIT_TOS1 (rw) */
#define RBA_REG_INT_OIT_TOS1_POS                                           RBA_REG_INT_UL(8)
#define RBA_REG_INT_OIT_TOS1_LEN                                           RBA_REG_INT_UL(4)

/* RBA_REG_INT_OIT_OE1 (rw) */
#define RBA_REG_INT_OIT_OE1_POS                                            RBA_REG_INT_UL(15)
#define RBA_REG_INT_OIT_OE1_LEN                                            RBA_REG_INT_UL(1)

/* RBA_REG_INT_OMISP_OTGB0 (rw) */
#define RBA_REG_INT_OMISP_OTGB0_POS                                        RBA_REG_INT_UL(0)
#define RBA_REG_INT_OMISP_OTGB0_LEN                                        RBA_REG_INT_UL(16)

/* RBA_REG_INT_OMISP_OTGB1 (rw) */
#define RBA_REG_INT_OMISP_OTGB1_POS                                        RBA_REG_INT_UL(16)
#define RBA_REG_INT_OMISP_OTGB1_LEN                                        RBA_REG_INT_UL(16)

/* RBA_REG_INT_OMISN_OTGB0 (rw) */
#define RBA_REG_INT_OMISN_OTGB0_POS                                        RBA_REG_INT_UL(0)
#define RBA_REG_INT_OMISN_OTGB0_LEN                                        RBA_REG_INT_UL(16)

/* RBA_REG_INT_OMISN_OTGB1 (rw) */
#define RBA_REG_INT_OMISN_OTGB1_POS                                        RBA_REG_INT_UL(16)
#define RBA_REG_INT_OMISN_OTGB1_LEN                                        RBA_REG_INT_UL(16)

/* RBA_REG_INT_ACCEN00_EN0 (rw) */
#define RBA_REG_INT_ACCEN00_EN0_POS                                        RBA_REG_INT_UL(0)
#define RBA_REG_INT_ACCEN00_EN0_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN1 (rw) */
#define RBA_REG_INT_ACCEN00_EN1_POS                                        RBA_REG_INT_UL(1)
#define RBA_REG_INT_ACCEN00_EN1_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN2 (rw) */
#define RBA_REG_INT_ACCEN00_EN2_POS                                        RBA_REG_INT_UL(2)
#define RBA_REG_INT_ACCEN00_EN2_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN3 (rw) */
#define RBA_REG_INT_ACCEN00_EN3_POS                                        RBA_REG_INT_UL(3)
#define RBA_REG_INT_ACCEN00_EN3_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN4 (rw) */
#define RBA_REG_INT_ACCEN00_EN4_POS                                        RBA_REG_INT_UL(4)
#define RBA_REG_INT_ACCEN00_EN4_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN5 (rw) */
#define RBA_REG_INT_ACCEN00_EN5_POS                                        RBA_REG_INT_UL(5)
#define RBA_REG_INT_ACCEN00_EN5_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN6 (rw) */
#define RBA_REG_INT_ACCEN00_EN6_POS                                        RBA_REG_INT_UL(6)
#define RBA_REG_INT_ACCEN00_EN6_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN7 (rw) */
#define RBA_REG_INT_ACCEN00_EN7_POS                                        RBA_REG_INT_UL(7)
#define RBA_REG_INT_ACCEN00_EN7_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN8 (rw) */
#define RBA_REG_INT_ACCEN00_EN8_POS                                        RBA_REG_INT_UL(8)
#define RBA_REG_INT_ACCEN00_EN8_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN9 (rw) */
#define RBA_REG_INT_ACCEN00_EN9_POS                                        RBA_REG_INT_UL(9)
#define RBA_REG_INT_ACCEN00_EN9_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN10 (rw) */
#define RBA_REG_INT_ACCEN00_EN10_POS                                       RBA_REG_INT_UL(10)
#define RBA_REG_INT_ACCEN00_EN10_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN11 (rw) */
#define RBA_REG_INT_ACCEN00_EN11_POS                                       RBA_REG_INT_UL(11)
#define RBA_REG_INT_ACCEN00_EN11_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN12 (rw) */
#define RBA_REG_INT_ACCEN00_EN12_POS                                       RBA_REG_INT_UL(12)
#define RBA_REG_INT_ACCEN00_EN12_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN13 (rw) */
#define RBA_REG_INT_ACCEN00_EN13_POS                                       RBA_REG_INT_UL(13)
#define RBA_REG_INT_ACCEN00_EN13_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN14 (rw) */
#define RBA_REG_INT_ACCEN00_EN14_POS                                       RBA_REG_INT_UL(14)
#define RBA_REG_INT_ACCEN00_EN14_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN15 (rw) */
#define RBA_REG_INT_ACCEN00_EN15_POS                                       RBA_REG_INT_UL(15)
#define RBA_REG_INT_ACCEN00_EN15_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN16 (rw) */
#define RBA_REG_INT_ACCEN00_EN16_POS                                       RBA_REG_INT_UL(16)
#define RBA_REG_INT_ACCEN00_EN16_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN17 (rw) */
#define RBA_REG_INT_ACCEN00_EN17_POS                                       RBA_REG_INT_UL(17)
#define RBA_REG_INT_ACCEN00_EN17_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN18 (rw) */
#define RBA_REG_INT_ACCEN00_EN18_POS                                       RBA_REG_INT_UL(18)
#define RBA_REG_INT_ACCEN00_EN18_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN19 (rw) */
#define RBA_REG_INT_ACCEN00_EN19_POS                                       RBA_REG_INT_UL(19)
#define RBA_REG_INT_ACCEN00_EN19_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN20 (rw) */
#define RBA_REG_INT_ACCEN00_EN20_POS                                       RBA_REG_INT_UL(20)
#define RBA_REG_INT_ACCEN00_EN20_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN21 (rw) */
#define RBA_REG_INT_ACCEN00_EN21_POS                                       RBA_REG_INT_UL(21)
#define RBA_REG_INT_ACCEN00_EN21_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN22 (rw) */
#define RBA_REG_INT_ACCEN00_EN22_POS                                       RBA_REG_INT_UL(22)
#define RBA_REG_INT_ACCEN00_EN22_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN23 (rw) */
#define RBA_REG_INT_ACCEN00_EN23_POS                                       RBA_REG_INT_UL(23)
#define RBA_REG_INT_ACCEN00_EN23_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN24 (rw) */
#define RBA_REG_INT_ACCEN00_EN24_POS                                       RBA_REG_INT_UL(24)
#define RBA_REG_INT_ACCEN00_EN24_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN25 (rw) */
#define RBA_REG_INT_ACCEN00_EN25_POS                                       RBA_REG_INT_UL(25)
#define RBA_REG_INT_ACCEN00_EN25_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN26 (rw) */
#define RBA_REG_INT_ACCEN00_EN26_POS                                       RBA_REG_INT_UL(26)
#define RBA_REG_INT_ACCEN00_EN26_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN27 (rw) */
#define RBA_REG_INT_ACCEN00_EN27_POS                                       RBA_REG_INT_UL(27)
#define RBA_REG_INT_ACCEN00_EN27_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN28 (rw) */
#define RBA_REG_INT_ACCEN00_EN28_POS                                       RBA_REG_INT_UL(28)
#define RBA_REG_INT_ACCEN00_EN28_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN29 (rw) */
#define RBA_REG_INT_ACCEN00_EN29_POS                                       RBA_REG_INT_UL(29)
#define RBA_REG_INT_ACCEN00_EN29_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN30 (rw) */
#define RBA_REG_INT_ACCEN00_EN30_POS                                       RBA_REG_INT_UL(30)
#define RBA_REG_INT_ACCEN00_EN30_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN31 (rw) */
#define RBA_REG_INT_ACCEN00_EN31_POS                                       RBA_REG_INT_UL(31)
#define RBA_REG_INT_ACCEN00_EN31_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN0 (rw) */
#define RBA_REG_INT_ACCEN10_EN0_POS                                        RBA_REG_INT_UL(0)
#define RBA_REG_INT_ACCEN10_EN0_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN1 (rw) */
#define RBA_REG_INT_ACCEN10_EN1_POS                                        RBA_REG_INT_UL(1)
#define RBA_REG_INT_ACCEN10_EN1_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN2 (rw) */
#define RBA_REG_INT_ACCEN10_EN2_POS                                        RBA_REG_INT_UL(2)
#define RBA_REG_INT_ACCEN10_EN2_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN3 (rw) */
#define RBA_REG_INT_ACCEN10_EN3_POS                                        RBA_REG_INT_UL(3)
#define RBA_REG_INT_ACCEN10_EN3_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN4 (rw) */
#define RBA_REG_INT_ACCEN10_EN4_POS                                        RBA_REG_INT_UL(4)
#define RBA_REG_INT_ACCEN10_EN4_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN5 (rw) */
#define RBA_REG_INT_ACCEN10_EN5_POS                                        RBA_REG_INT_UL(5)
#define RBA_REG_INT_ACCEN10_EN5_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN6 (rw) */
#define RBA_REG_INT_ACCEN10_EN6_POS                                        RBA_REG_INT_UL(6)
#define RBA_REG_INT_ACCEN10_EN6_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN7 (rw) */
#define RBA_REG_INT_ACCEN10_EN7_POS                                        RBA_REG_INT_UL(7)
#define RBA_REG_INT_ACCEN10_EN7_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN8 (rw) */
#define RBA_REG_INT_ACCEN10_EN8_POS                                        RBA_REG_INT_UL(8)
#define RBA_REG_INT_ACCEN10_EN8_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN9 (rw) */
#define RBA_REG_INT_ACCEN10_EN9_POS                                        RBA_REG_INT_UL(9)
#define RBA_REG_INT_ACCEN10_EN9_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN10 (rw) */
#define RBA_REG_INT_ACCEN10_EN10_POS                                       RBA_REG_INT_UL(10)
#define RBA_REG_INT_ACCEN10_EN10_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN11 (rw) */
#define RBA_REG_INT_ACCEN10_EN11_POS                                       RBA_REG_INT_UL(11)
#define RBA_REG_INT_ACCEN10_EN11_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN12 (rw) */
#define RBA_REG_INT_ACCEN10_EN12_POS                                       RBA_REG_INT_UL(12)
#define RBA_REG_INT_ACCEN10_EN12_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN13 (rw) */
#define RBA_REG_INT_ACCEN10_EN13_POS                                       RBA_REG_INT_UL(13)
#define RBA_REG_INT_ACCEN10_EN13_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN14 (rw) */
#define RBA_REG_INT_ACCEN10_EN14_POS                                       RBA_REG_INT_UL(14)
#define RBA_REG_INT_ACCEN10_EN14_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN15 (rw) */
#define RBA_REG_INT_ACCEN10_EN15_POS                                       RBA_REG_INT_UL(15)
#define RBA_REG_INT_ACCEN10_EN15_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN16 (rw) */
#define RBA_REG_INT_ACCEN10_EN16_POS                                       RBA_REG_INT_UL(16)
#define RBA_REG_INT_ACCEN10_EN16_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN17 (rw) */
#define RBA_REG_INT_ACCEN10_EN17_POS                                       RBA_REG_INT_UL(17)
#define RBA_REG_INT_ACCEN10_EN17_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN18 (rw) */
#define RBA_REG_INT_ACCEN10_EN18_POS                                       RBA_REG_INT_UL(18)
#define RBA_REG_INT_ACCEN10_EN18_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN19 (rw) */
#define RBA_REG_INT_ACCEN10_EN19_POS                                       RBA_REG_INT_UL(19)
#define RBA_REG_INT_ACCEN10_EN19_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN20 (rw) */
#define RBA_REG_INT_ACCEN10_EN20_POS                                       RBA_REG_INT_UL(20)
#define RBA_REG_INT_ACCEN10_EN20_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN21 (rw) */
#define RBA_REG_INT_ACCEN10_EN21_POS                                       RBA_REG_INT_UL(21)
#define RBA_REG_INT_ACCEN10_EN21_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN22 (rw) */
#define RBA_REG_INT_ACCEN10_EN22_POS                                       RBA_REG_INT_UL(22)
#define RBA_REG_INT_ACCEN10_EN22_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN23 (rw) */
#define RBA_REG_INT_ACCEN10_EN23_POS                                       RBA_REG_INT_UL(23)
#define RBA_REG_INT_ACCEN10_EN23_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN24 (rw) */
#define RBA_REG_INT_ACCEN10_EN24_POS                                       RBA_REG_INT_UL(24)
#define RBA_REG_INT_ACCEN10_EN24_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN25 (rw) */
#define RBA_REG_INT_ACCEN10_EN25_POS                                       RBA_REG_INT_UL(25)
#define RBA_REG_INT_ACCEN10_EN25_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN26 (rw) */
#define RBA_REG_INT_ACCEN10_EN26_POS                                       RBA_REG_INT_UL(26)
#define RBA_REG_INT_ACCEN10_EN26_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN27 (rw) */
#define RBA_REG_INT_ACCEN10_EN27_POS                                       RBA_REG_INT_UL(27)
#define RBA_REG_INT_ACCEN10_EN27_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN28 (rw) */
#define RBA_REG_INT_ACCEN10_EN28_POS                                       RBA_REG_INT_UL(28)
#define RBA_REG_INT_ACCEN10_EN28_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN29 (rw) */
#define RBA_REG_INT_ACCEN10_EN29_POS                                       RBA_REG_INT_UL(29)
#define RBA_REG_INT_ACCEN10_EN29_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN30 (rw) */
#define RBA_REG_INT_ACCEN10_EN30_POS                                       RBA_REG_INT_UL(30)
#define RBA_REG_INT_ACCEN10_EN30_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN31 (rw) */
#define RBA_REG_INT_ACCEN10_EN31_POS                                       RBA_REG_INT_UL(31)
#define RBA_REG_INT_ACCEN10_EN31_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_LWSRx_PN (r) */
#define RBA_REG_INT_LWSRx_PN_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_LWSRx_PN_LEN                                           RBA_REG_INT_UL(8)

/* RBA_REG_INT_LWSRx_ECC (r) */
#define RBA_REG_INT_LWSRx_ECC_POS                                          RBA_REG_INT_UL(10)
#define RBA_REG_INT_LWSRx_ECC_LEN                                          RBA_REG_INT_UL(6)

/* RBA_REG_INT_LWSRx_ID (r) */
#define RBA_REG_INT_LWSRx_ID_POS                                           RBA_REG_INT_UL(16)
#define RBA_REG_INT_LWSRx_ID_LEN                                           RBA_REG_INT_UL(10)

/* RBA_REG_INT_LWSRx_STAT (r) */
#define RBA_REG_INT_LWSRx_STAT_POS                                         RBA_REG_INT_UL(31)
#define RBA_REG_INT_LWSRx_STAT_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_LASRx_PN (r) */
#define RBA_REG_INT_LASRx_PN_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_LASRx_PN_LEN                                           RBA_REG_INT_UL(8)

/* RBA_REG_INT_LASRx_ECC (r) */
#define RBA_REG_INT_LASRx_ECC_POS                                          RBA_REG_INT_UL(10)
#define RBA_REG_INT_LASRx_ECC_LEN                                          RBA_REG_INT_UL(6)

/* RBA_REG_INT_LASRx_ID (r) */
#define RBA_REG_INT_LASRx_ID_POS                                           RBA_REG_INT_UL(16)
#define RBA_REG_INT_LASRx_ID_LEN                                           RBA_REG_INT_UL(10)

/* RBA_REG_INT_ECRx_PN (rwh) */
#define RBA_REG_INT_ECRx_PN_POS                                            RBA_REG_INT_UL(0)
#define RBA_REG_INT_ECRx_PN_LEN                                            RBA_REG_INT_UL(8)

/* RBA_REG_INT_ECRx_ECC (rwh) */
#define RBA_REG_INT_ECRx_ECC_POS                                           RBA_REG_INT_UL(10)
#define RBA_REG_INT_ECRx_ECC_LEN                                           RBA_REG_INT_UL(6)

/* RBA_REG_INT_ECRx_ID (rwh) */
#define RBA_REG_INT_ECRx_ID_POS                                            RBA_REG_INT_UL(16)
#define RBA_REG_INT_ECRx_ID_LEN                                            RBA_REG_INT_UL(10)

/* RBA_REG_INT_ECRx_EOV (rwh) */
#define RBA_REG_INT_ECRx_EOV_POS                                           RBA_REG_INT_UL(30)
#define RBA_REG_INT_ECRx_EOV_LEN                                           RBA_REG_INT_UL(1)

/* RBA_REG_INT_ECRx_STAT (rwh) */
#define RBA_REG_INT_ECRx_STAT_POS                                          RBA_REG_INT_UL(31)
#define RBA_REG_INT_ECRx_STAT_LEN                                          RBA_REG_INT_UL(1)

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
