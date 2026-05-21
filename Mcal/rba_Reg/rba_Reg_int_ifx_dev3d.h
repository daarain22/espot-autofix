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

 #ifndef RBA_INT_IFX_DEV3D_H
 #define RBA_INT_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_INT_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module INT on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 ID;                                              //[0xF0037008] : Module Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF003700C...0xF003700F] : reserved space
    volatile uint32 SRB[3];                                          //[0xF0037010...0xF0037018] : Service Request Broadcast Register 0
    volatile uint32 RESERVED1[25];                                   //[0xF003701C...0xF003707F] : reserved space
    volatile uint32 OOBS;                                            //[0xF0037080] : OTGM OTGB0/1 Status
    volatile uint32 OSSIC;                                           //[0xF0037084] : OTGM SSI Control
    volatile uint32 OIXTS;                                           //[0xF0037088] : OTGM IRQ MUX Trigger Set Select
    volatile uint32 OIXMS;                                           //[0xF003708C] : OTGM IRQ MUX Missed IRQ Select
    volatile uint32 OIXS[2];                                         //[0xF0037090...0xF0037094] : OTGM IRQ MUX Select 0
    volatile uint32 RESERVED2[2];                                    //[0xF0037098...0xF003709F] : reserved space
    volatile uint32 OIT;                                             //[0xF00370A0] : OTGM IRQ Trace
    volatile uint32 OMISP;                                           //[0xF00370A4] : OTGM MCDS I/F Sensitivity Posedge
    volatile uint32 OMISN;                                           //[0xF00370A8] : OTGM MCDS I/F Sensitivity Negedge
    volatile uint32 RESERVED3[17];                                   //[0xF00370AC...0xF00370EF] : reserved space
    volatile uint32 ACCEN01;                                         //[0xF00370F0] : Kernel 0 Access Enable Register 1
    volatile uint32 ACCEN00;                                         //[0xF00370F4] : Access Enable Register 0
    volatile uint32 ACCEN11;                                         //[0xF00370F8] : Kernel 1 Access Enable Register 1
    volatile uint32 ACCEN10;                                         //[0xF00370FC] : Kernel 1 Access Enable Register 0
    volatile uint32 LWSR0;                                           //[0xF0037100] : Latest Winning Service Request Register 0
    volatile uint32 LASR0;                                           //[0xF0037104] : Last Acknowledged Service Request Register 0
    volatile uint32 ECR0;                                            //[0xF0037108] : Error Capture Register 0
    volatile uint32 RESERVED4[1];                                    //[0xF003710C...0xF003710F] : reserved space
    volatile uint32 LWSR1;                                           //[0xF0037110] : Latest Winning Service Request Register 1
    volatile uint32 LASR1;                                           //[0xF0037114] : Last Acknowledged Service Request Register 1
    volatile uint32 ECR1;                                            //[0xF0037118] : Error Capture Register 1
    volatile uint32 RESERVED5[1];                                    //[0xF003711C...0xF003711F] : reserved space
    volatile uint32 LWSR2;                                           //[0xF0037120] : Latest Winning Service Request Register 2
    volatile uint32 LASR2;                                           //[0xF0037124] : Last Acknowledged Service Request Register 2
    volatile uint32 ECR2;                                            //[0xF0037128] : Error Capture Register 2
    volatile uint32 RESERVED6[1];                                    //[0xF003712C...0xF003712F] : reserved space
    volatile uint32 LWSR3;                                           //[0xF0037130] : Latest Winning Service Request Register 3
    volatile uint32 LASR3;                                           //[0xF0037134] : Last Acknowledged Service Request Register 3
    volatile uint32 ECR3;                                            //[0xF0037138] : Error Capture Register 3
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

/* RBA_REG_INT_ID_MOD_REV (R) */
#define RBA_REG_INT_ID_MOD_REV_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_ID_MOD_REV_LEN                                         RBA_REG_INT_UL(8)

/* RBA_REG_INT_ID_MOD_TYPE (R) */
#define RBA_REG_INT_ID_MOD_TYPE_POS                                        RBA_REG_INT_UL(8)
#define RBA_REG_INT_ID_MOD_TYPE_LEN                                        RBA_REG_INT_UL(8)

/* RBA_REG_INT_ID_MOD_NUMBER (R) */
#define RBA_REG_INT_ID_MOD_NUMBER_POS                                      RBA_REG_INT_UL(16)
#define RBA_REG_INT_ID_MOD_NUMBER_LEN                                      RBA_REG_INT_UL(16)

/* RBA_REG_INT_SRBx_TRIG0 (W) */
#define RBA_REG_INT_SRBx_TRIG0_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_SRBx_TRIG0_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRBx_TRIG1 (W) */
#define RBA_REG_INT_SRBx_TRIG1_POS                                         RBA_REG_INT_UL(1)
#define RBA_REG_INT_SRBx_TRIG1_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRBx_TRIG2 (W) */
#define RBA_REG_INT_SRBx_TRIG2_POS                                         RBA_REG_INT_UL(2)
#define RBA_REG_INT_SRBx_TRIG2_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_SRBx_TRIG3 (W) */
#define RBA_REG_INT_SRBx_TRIG3_POS                                         RBA_REG_INT_UL(3)
#define RBA_REG_INT_SRBx_TRIG3_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_OOBS_OTGB0 (RH) */
#define RBA_REG_INT_OOBS_OTGB0_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_OOBS_OTGB0_LEN                                         RBA_REG_INT_UL(16)

/* RBA_REG_INT_OOBS_OTGB1 (RH) */
#define RBA_REG_INT_OOBS_OTGB1_POS                                         RBA_REG_INT_UL(16)
#define RBA_REG_INT_OOBS_OTGB1_LEN                                         RBA_REG_INT_UL(16)

/* RBA_REG_INT_OSSIC_TGS (RW) */
#define RBA_REG_INT_OSSIC_TGS_POS                                          RBA_REG_INT_UL(0)
#define RBA_REG_INT_OSSIC_TGS_LEN                                          RBA_REG_INT_UL(2)

/* RBA_REG_INT_OSSIC_TGB (RW) */
#define RBA_REG_INT_OSSIC_TGB_POS                                          RBA_REG_INT_UL(2)
#define RBA_REG_INT_OSSIC_TGB_LEN                                          RBA_REG_INT_UL(1)

/* RBA_REG_INT_OIXTS_TGS (RW) */
#define RBA_REG_INT_OIXTS_TGS_POS                                          RBA_REG_INT_UL(0)
#define RBA_REG_INT_OIXTS_TGS_LEN                                          RBA_REG_INT_UL(2)

/* RBA_REG_INT_OIXTS_OBS (RW) */
#define RBA_REG_INT_OIXTS_OBS_POS                                          RBA_REG_INT_UL(8)
#define RBA_REG_INT_OIXTS_OBS_LEN                                          RBA_REG_INT_UL(2)

/* RBA_REG_INT_OIXMS_MIRQ (RW) */
#define RBA_REG_INT_OIXMS_MIRQ_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_OIXMS_MIRQ_LEN                                         RBA_REG_INT_UL(10)

/* RBA_REG_INT_OIXSx_IRQ2 (RW) */
#define RBA_REG_INT_OIXSx_IRQ2_POS                                         RBA_REG_INT_UL(0)
#define RBA_REG_INT_OIXSx_IRQ2_LEN                                         RBA_REG_INT_UL(10)

/* RBA_REG_INT_OIXSx_IRQ3 (RW) */
#define RBA_REG_INT_OIXSx_IRQ3_POS                                         RBA_REG_INT_UL(16)
#define RBA_REG_INT_OIXSx_IRQ3_LEN                                         RBA_REG_INT_UL(10)

/* RBA_REG_INT_OIT_TOS0 (RW) */
#define RBA_REG_INT_OIT_TOS0_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_OIT_TOS0_LEN                                           RBA_REG_INT_UL(2)

/* RBA_REG_INT_OIT_OE0 (RW) */
#define RBA_REG_INT_OIT_OE0_POS                                            RBA_REG_INT_UL(7)
#define RBA_REG_INT_OIT_OE0_LEN                                            RBA_REG_INT_UL(1)

/* RBA_REG_INT_OIT_TOS1 (RW) */
#define RBA_REG_INT_OIT_TOS1_POS                                           RBA_REG_INT_UL(8)
#define RBA_REG_INT_OIT_TOS1_LEN                                           RBA_REG_INT_UL(2)

/* RBA_REG_INT_OIT_OE1 (RW) */
#define RBA_REG_INT_OIT_OE1_POS                                            RBA_REG_INT_UL(15)
#define RBA_REG_INT_OIT_OE1_LEN                                            RBA_REG_INT_UL(1)

/* RBA_REG_INT_OMISP_OTGB0 (RW) */
#define RBA_REG_INT_OMISP_OTGB0_POS                                        RBA_REG_INT_UL(0)
#define RBA_REG_INT_OMISP_OTGB0_LEN                                        RBA_REG_INT_UL(16)

/* RBA_REG_INT_OMISP_OTGB1 (RW) */
#define RBA_REG_INT_OMISP_OTGB1_POS                                        RBA_REG_INT_UL(16)
#define RBA_REG_INT_OMISP_OTGB1_LEN                                        RBA_REG_INT_UL(16)

/* RBA_REG_INT_OMISN_OTGB0 (RW) */
#define RBA_REG_INT_OMISN_OTGB0_POS                                        RBA_REG_INT_UL(0)
#define RBA_REG_INT_OMISN_OTGB0_LEN                                        RBA_REG_INT_UL(16)

/* RBA_REG_INT_OMISN_OTGB1 (RW) */
#define RBA_REG_INT_OMISN_OTGB1_POS                                        RBA_REG_INT_UL(16)
#define RBA_REG_INT_OMISN_OTGB1_LEN                                        RBA_REG_INT_UL(16)

/* RBA_REG_INT_ACCEN00_EN0 (RW) */
#define RBA_REG_INT_ACCEN00_EN0_POS                                        RBA_REG_INT_UL(0)
#define RBA_REG_INT_ACCEN00_EN0_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN1 (RW) */
#define RBA_REG_INT_ACCEN00_EN1_POS                                        RBA_REG_INT_UL(1)
#define RBA_REG_INT_ACCEN00_EN1_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN2 (RW) */
#define RBA_REG_INT_ACCEN00_EN2_POS                                        RBA_REG_INT_UL(2)
#define RBA_REG_INT_ACCEN00_EN2_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN3 (RW) */
#define RBA_REG_INT_ACCEN00_EN3_POS                                        RBA_REG_INT_UL(3)
#define RBA_REG_INT_ACCEN00_EN3_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN4 (RW) */
#define RBA_REG_INT_ACCEN00_EN4_POS                                        RBA_REG_INT_UL(4)
#define RBA_REG_INT_ACCEN00_EN4_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN5 (RW) */
#define RBA_REG_INT_ACCEN00_EN5_POS                                        RBA_REG_INT_UL(5)
#define RBA_REG_INT_ACCEN00_EN5_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN6 (RW) */
#define RBA_REG_INT_ACCEN00_EN6_POS                                        RBA_REG_INT_UL(6)
#define RBA_REG_INT_ACCEN00_EN6_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN7 (RW) */
#define RBA_REG_INT_ACCEN00_EN7_POS                                        RBA_REG_INT_UL(7)
#define RBA_REG_INT_ACCEN00_EN7_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN8 (RW) */
#define RBA_REG_INT_ACCEN00_EN8_POS                                        RBA_REG_INT_UL(8)
#define RBA_REG_INT_ACCEN00_EN8_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN9 (RW) */
#define RBA_REG_INT_ACCEN00_EN9_POS                                        RBA_REG_INT_UL(9)
#define RBA_REG_INT_ACCEN00_EN9_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN10 (RW) */
#define RBA_REG_INT_ACCEN00_EN10_POS                                       RBA_REG_INT_UL(10)
#define RBA_REG_INT_ACCEN00_EN10_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN11 (RW) */
#define RBA_REG_INT_ACCEN00_EN11_POS                                       RBA_REG_INT_UL(11)
#define RBA_REG_INT_ACCEN00_EN11_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN12 (RW) */
#define RBA_REG_INT_ACCEN00_EN12_POS                                       RBA_REG_INT_UL(12)
#define RBA_REG_INT_ACCEN00_EN12_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN13 (RW) */
#define RBA_REG_INT_ACCEN00_EN13_POS                                       RBA_REG_INT_UL(13)
#define RBA_REG_INT_ACCEN00_EN13_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN14 (RW) */
#define RBA_REG_INT_ACCEN00_EN14_POS                                       RBA_REG_INT_UL(14)
#define RBA_REG_INT_ACCEN00_EN14_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN15 (RW) */
#define RBA_REG_INT_ACCEN00_EN15_POS                                       RBA_REG_INT_UL(15)
#define RBA_REG_INT_ACCEN00_EN15_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN16 (RW) */
#define RBA_REG_INT_ACCEN00_EN16_POS                                       RBA_REG_INT_UL(16)
#define RBA_REG_INT_ACCEN00_EN16_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN17 (RW) */
#define RBA_REG_INT_ACCEN00_EN17_POS                                       RBA_REG_INT_UL(17)
#define RBA_REG_INT_ACCEN00_EN17_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN18 (RW) */
#define RBA_REG_INT_ACCEN00_EN18_POS                                       RBA_REG_INT_UL(18)
#define RBA_REG_INT_ACCEN00_EN18_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN19 (RW) */
#define RBA_REG_INT_ACCEN00_EN19_POS                                       RBA_REG_INT_UL(19)
#define RBA_REG_INT_ACCEN00_EN19_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN20 (RW) */
#define RBA_REG_INT_ACCEN00_EN20_POS                                       RBA_REG_INT_UL(20)
#define RBA_REG_INT_ACCEN00_EN20_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN21 (RW) */
#define RBA_REG_INT_ACCEN00_EN21_POS                                       RBA_REG_INT_UL(21)
#define RBA_REG_INT_ACCEN00_EN21_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN22 (RW) */
#define RBA_REG_INT_ACCEN00_EN22_POS                                       RBA_REG_INT_UL(22)
#define RBA_REG_INT_ACCEN00_EN22_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN23 (RW) */
#define RBA_REG_INT_ACCEN00_EN23_POS                                       RBA_REG_INT_UL(23)
#define RBA_REG_INT_ACCEN00_EN23_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN24 (RW) */
#define RBA_REG_INT_ACCEN00_EN24_POS                                       RBA_REG_INT_UL(24)
#define RBA_REG_INT_ACCEN00_EN24_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN25 (RW) */
#define RBA_REG_INT_ACCEN00_EN25_POS                                       RBA_REG_INT_UL(25)
#define RBA_REG_INT_ACCEN00_EN25_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN26 (RW) */
#define RBA_REG_INT_ACCEN00_EN26_POS                                       RBA_REG_INT_UL(26)
#define RBA_REG_INT_ACCEN00_EN26_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN27 (RW) */
#define RBA_REG_INT_ACCEN00_EN27_POS                                       RBA_REG_INT_UL(27)
#define RBA_REG_INT_ACCEN00_EN27_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN28 (RW) */
#define RBA_REG_INT_ACCEN00_EN28_POS                                       RBA_REG_INT_UL(28)
#define RBA_REG_INT_ACCEN00_EN28_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN29 (RW) */
#define RBA_REG_INT_ACCEN00_EN29_POS                                       RBA_REG_INT_UL(29)
#define RBA_REG_INT_ACCEN00_EN29_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN30 (RW) */
#define RBA_REG_INT_ACCEN00_EN30_POS                                       RBA_REG_INT_UL(30)
#define RBA_REG_INT_ACCEN00_EN30_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN00_EN31 (RW) */
#define RBA_REG_INT_ACCEN00_EN31_POS                                       RBA_REG_INT_UL(31)
#define RBA_REG_INT_ACCEN00_EN31_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN0 (RW) */
#define RBA_REG_INT_ACCEN10_EN0_POS                                        RBA_REG_INT_UL(0)
#define RBA_REG_INT_ACCEN10_EN0_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN1 (RW) */
#define RBA_REG_INT_ACCEN10_EN1_POS                                        RBA_REG_INT_UL(1)
#define RBA_REG_INT_ACCEN10_EN1_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN2 (RW) */
#define RBA_REG_INT_ACCEN10_EN2_POS                                        RBA_REG_INT_UL(2)
#define RBA_REG_INT_ACCEN10_EN2_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN3 (RW) */
#define RBA_REG_INT_ACCEN10_EN3_POS                                        RBA_REG_INT_UL(3)
#define RBA_REG_INT_ACCEN10_EN3_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN4 (RW) */
#define RBA_REG_INT_ACCEN10_EN4_POS                                        RBA_REG_INT_UL(4)
#define RBA_REG_INT_ACCEN10_EN4_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN5 (RW) */
#define RBA_REG_INT_ACCEN10_EN5_POS                                        RBA_REG_INT_UL(5)
#define RBA_REG_INT_ACCEN10_EN5_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN6 (RW) */
#define RBA_REG_INT_ACCEN10_EN6_POS                                        RBA_REG_INT_UL(6)
#define RBA_REG_INT_ACCEN10_EN6_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN7 (RW) */
#define RBA_REG_INT_ACCEN10_EN7_POS                                        RBA_REG_INT_UL(7)
#define RBA_REG_INT_ACCEN10_EN7_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN8 (RW) */
#define RBA_REG_INT_ACCEN10_EN8_POS                                        RBA_REG_INT_UL(8)
#define RBA_REG_INT_ACCEN10_EN8_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN9 (RW) */
#define RBA_REG_INT_ACCEN10_EN9_POS                                        RBA_REG_INT_UL(9)
#define RBA_REG_INT_ACCEN10_EN9_LEN                                        RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN10 (RW) */
#define RBA_REG_INT_ACCEN10_EN10_POS                                       RBA_REG_INT_UL(10)
#define RBA_REG_INT_ACCEN10_EN10_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN11 (RW) */
#define RBA_REG_INT_ACCEN10_EN11_POS                                       RBA_REG_INT_UL(11)
#define RBA_REG_INT_ACCEN10_EN11_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN12 (RW) */
#define RBA_REG_INT_ACCEN10_EN12_POS                                       RBA_REG_INT_UL(12)
#define RBA_REG_INT_ACCEN10_EN12_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN13 (RW) */
#define RBA_REG_INT_ACCEN10_EN13_POS                                       RBA_REG_INT_UL(13)
#define RBA_REG_INT_ACCEN10_EN13_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN14 (RW) */
#define RBA_REG_INT_ACCEN10_EN14_POS                                       RBA_REG_INT_UL(14)
#define RBA_REG_INT_ACCEN10_EN14_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN15 (RW) */
#define RBA_REG_INT_ACCEN10_EN15_POS                                       RBA_REG_INT_UL(15)
#define RBA_REG_INT_ACCEN10_EN15_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN16 (RW) */
#define RBA_REG_INT_ACCEN10_EN16_POS                                       RBA_REG_INT_UL(16)
#define RBA_REG_INT_ACCEN10_EN16_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN17 (RW) */
#define RBA_REG_INT_ACCEN10_EN17_POS                                       RBA_REG_INT_UL(17)
#define RBA_REG_INT_ACCEN10_EN17_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN18 (RW) */
#define RBA_REG_INT_ACCEN10_EN18_POS                                       RBA_REG_INT_UL(18)
#define RBA_REG_INT_ACCEN10_EN18_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN19 (RW) */
#define RBA_REG_INT_ACCEN10_EN19_POS                                       RBA_REG_INT_UL(19)
#define RBA_REG_INT_ACCEN10_EN19_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN20 (RW) */
#define RBA_REG_INT_ACCEN10_EN20_POS                                       RBA_REG_INT_UL(20)
#define RBA_REG_INT_ACCEN10_EN20_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN21 (RW) */
#define RBA_REG_INT_ACCEN10_EN21_POS                                       RBA_REG_INT_UL(21)
#define RBA_REG_INT_ACCEN10_EN21_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN22 (RW) */
#define RBA_REG_INT_ACCEN10_EN22_POS                                       RBA_REG_INT_UL(22)
#define RBA_REG_INT_ACCEN10_EN22_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN23 (RW) */
#define RBA_REG_INT_ACCEN10_EN23_POS                                       RBA_REG_INT_UL(23)
#define RBA_REG_INT_ACCEN10_EN23_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN24 (RW) */
#define RBA_REG_INT_ACCEN10_EN24_POS                                       RBA_REG_INT_UL(24)
#define RBA_REG_INT_ACCEN10_EN24_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN25 (RW) */
#define RBA_REG_INT_ACCEN10_EN25_POS                                       RBA_REG_INT_UL(25)
#define RBA_REG_INT_ACCEN10_EN25_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN26 (RW) */
#define RBA_REG_INT_ACCEN10_EN26_POS                                       RBA_REG_INT_UL(26)
#define RBA_REG_INT_ACCEN10_EN26_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN27 (RW) */
#define RBA_REG_INT_ACCEN10_EN27_POS                                       RBA_REG_INT_UL(27)
#define RBA_REG_INT_ACCEN10_EN27_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN28 (RW) */
#define RBA_REG_INT_ACCEN10_EN28_POS                                       RBA_REG_INT_UL(28)
#define RBA_REG_INT_ACCEN10_EN28_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN29 (RW) */
#define RBA_REG_INT_ACCEN10_EN29_POS                                       RBA_REG_INT_UL(29)
#define RBA_REG_INT_ACCEN10_EN29_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN30 (RW) */
#define RBA_REG_INT_ACCEN10_EN30_POS                                       RBA_REG_INT_UL(30)
#define RBA_REG_INT_ACCEN10_EN30_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_ACCEN10_EN31 (RW) */
#define RBA_REG_INT_ACCEN10_EN31_POS                                       RBA_REG_INT_UL(31)
#define RBA_REG_INT_ACCEN10_EN31_LEN                                       RBA_REG_INT_UL(1)

/* RBA_REG_INT_LWSR0_PN (R) */
#define RBA_REG_INT_LWSR0_PN_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_LWSR0_PN_LEN                                           RBA_REG_INT_UL(8)

/* RBA_REG_INT_LWSR0_ECC (R) */
#define RBA_REG_INT_LWSR0_ECC_POS                                          RBA_REG_INT_UL(10)
#define RBA_REG_INT_LWSR0_ECC_LEN                                          RBA_REG_INT_UL(6)

/* RBA_REG_INT_LWSR0_ID (R) */
#define RBA_REG_INT_LWSR0_ID_POS                                           RBA_REG_INT_UL(16)
#define RBA_REG_INT_LWSR0_ID_LEN                                           RBA_REG_INT_UL(10)

/* RBA_REG_INT_LWSR0_STAT (R) */
#define RBA_REG_INT_LWSR0_STAT_POS                                         RBA_REG_INT_UL(31)
#define RBA_REG_INT_LWSR0_STAT_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_LASR0_PN (R) */
#define RBA_REG_INT_LASR0_PN_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_LASR0_PN_LEN                                           RBA_REG_INT_UL(8)

/* RBA_REG_INT_LASR0_ECC (R) */
#define RBA_REG_INT_LASR0_ECC_POS                                          RBA_REG_INT_UL(10)
#define RBA_REG_INT_LASR0_ECC_LEN                                          RBA_REG_INT_UL(6)

/* RBA_REG_INT_LASR0_ID (R) */
#define RBA_REG_INT_LASR0_ID_POS                                           RBA_REG_INT_UL(16)
#define RBA_REG_INT_LASR0_ID_LEN                                           RBA_REG_INT_UL(10)

/* RBA_REG_INT_ECR0_PN (RWH) */
#define RBA_REG_INT_ECR0_PN_POS                                            RBA_REG_INT_UL(0)
#define RBA_REG_INT_ECR0_PN_LEN                                            RBA_REG_INT_UL(8)

/* RBA_REG_INT_ECR0_ECC (RWH) */
#define RBA_REG_INT_ECR0_ECC_POS                                           RBA_REG_INT_UL(10)
#define RBA_REG_INT_ECR0_ECC_LEN                                           RBA_REG_INT_UL(6)

/* RBA_REG_INT_ECR0_ID (RWH) */
#define RBA_REG_INT_ECR0_ID_POS                                            RBA_REG_INT_UL(16)
#define RBA_REG_INT_ECR0_ID_LEN                                            RBA_REG_INT_UL(10)

/* RBA_REG_INT_ECR0_EOV (RWH) */
#define RBA_REG_INT_ECR0_EOV_POS                                           RBA_REG_INT_UL(30)
#define RBA_REG_INT_ECR0_EOV_LEN                                           RBA_REG_INT_UL(1)

/* RBA_REG_INT_ECR0_STAT (RWH) */
#define RBA_REG_INT_ECR0_STAT_POS                                          RBA_REG_INT_UL(31)
#define RBA_REG_INT_ECR0_STAT_LEN                                          RBA_REG_INT_UL(1)

/* RBA_REG_INT_LWSR1_PN (R) */
#define RBA_REG_INT_LWSR1_PN_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_LWSR1_PN_LEN                                           RBA_REG_INT_UL(8)

/* RBA_REG_INT_LWSR1_ECC (R) */
#define RBA_REG_INT_LWSR1_ECC_POS                                          RBA_REG_INT_UL(10)
#define RBA_REG_INT_LWSR1_ECC_LEN                                          RBA_REG_INT_UL(6)

/* RBA_REG_INT_LWSR1_ID (R) */
#define RBA_REG_INT_LWSR1_ID_POS                                           RBA_REG_INT_UL(16)
#define RBA_REG_INT_LWSR1_ID_LEN                                           RBA_REG_INT_UL(10)

/* RBA_REG_INT_LWSR1_STAT (R) */
#define RBA_REG_INT_LWSR1_STAT_POS                                         RBA_REG_INT_UL(31)
#define RBA_REG_INT_LWSR1_STAT_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_LASR1_PN (R) */
#define RBA_REG_INT_LASR1_PN_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_LASR1_PN_LEN                                           RBA_REG_INT_UL(8)

/* RBA_REG_INT_LASR1_ECC (R) */
#define RBA_REG_INT_LASR1_ECC_POS                                          RBA_REG_INT_UL(10)
#define RBA_REG_INT_LASR1_ECC_LEN                                          RBA_REG_INT_UL(6)

/* RBA_REG_INT_LASR1_ID (R) */
#define RBA_REG_INT_LASR1_ID_POS                                           RBA_REG_INT_UL(16)
#define RBA_REG_INT_LASR1_ID_LEN                                           RBA_REG_INT_UL(10)

/* RBA_REG_INT_ECR1_PN (RWH) */
#define RBA_REG_INT_ECR1_PN_POS                                            RBA_REG_INT_UL(0)
#define RBA_REG_INT_ECR1_PN_LEN                                            RBA_REG_INT_UL(8)

/* RBA_REG_INT_ECR1_ECC (RWH) */
#define RBA_REG_INT_ECR1_ECC_POS                                           RBA_REG_INT_UL(10)
#define RBA_REG_INT_ECR1_ECC_LEN                                           RBA_REG_INT_UL(6)

/* RBA_REG_INT_ECR1_ID (RWH) */
#define RBA_REG_INT_ECR1_ID_POS                                            RBA_REG_INT_UL(16)
#define RBA_REG_INT_ECR1_ID_LEN                                            RBA_REG_INT_UL(10)

/* RBA_REG_INT_ECR1_EOV (RWH) */
#define RBA_REG_INT_ECR1_EOV_POS                                           RBA_REG_INT_UL(30)
#define RBA_REG_INT_ECR1_EOV_LEN                                           RBA_REG_INT_UL(1)

/* RBA_REG_INT_ECR1_STAT (RWH) */
#define RBA_REG_INT_ECR1_STAT_POS                                          RBA_REG_INT_UL(31)
#define RBA_REG_INT_ECR1_STAT_LEN                                          RBA_REG_INT_UL(1)

/* RBA_REG_INT_LWSR2_PN (R) */
#define RBA_REG_INT_LWSR2_PN_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_LWSR2_PN_LEN                                           RBA_REG_INT_UL(8)

/* RBA_REG_INT_LWSR2_ECC (R) */
#define RBA_REG_INT_LWSR2_ECC_POS                                          RBA_REG_INT_UL(10)
#define RBA_REG_INT_LWSR2_ECC_LEN                                          RBA_REG_INT_UL(6)

/* RBA_REG_INT_LWSR2_ID (R) */
#define RBA_REG_INT_LWSR2_ID_POS                                           RBA_REG_INT_UL(16)
#define RBA_REG_INT_LWSR2_ID_LEN                                           RBA_REG_INT_UL(10)

/* RBA_REG_INT_LWSR2_STAT (R) */
#define RBA_REG_INT_LWSR2_STAT_POS                                         RBA_REG_INT_UL(31)
#define RBA_REG_INT_LWSR2_STAT_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_LASR2_PN (R) */
#define RBA_REG_INT_LASR2_PN_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_LASR2_PN_LEN                                           RBA_REG_INT_UL(8)

/* RBA_REG_INT_LASR2_ECC (R) */
#define RBA_REG_INT_LASR2_ECC_POS                                          RBA_REG_INT_UL(10)
#define RBA_REG_INT_LASR2_ECC_LEN                                          RBA_REG_INT_UL(6)

/* RBA_REG_INT_LASR2_ID (R) */
#define RBA_REG_INT_LASR2_ID_POS                                           RBA_REG_INT_UL(16)
#define RBA_REG_INT_LASR2_ID_LEN                                           RBA_REG_INT_UL(10)

/* RBA_REG_INT_ECR2_PN (RWH) */
#define RBA_REG_INT_ECR2_PN_POS                                            RBA_REG_INT_UL(0)
#define RBA_REG_INT_ECR2_PN_LEN                                            RBA_REG_INT_UL(8)

/* RBA_REG_INT_ECR2_ECC (RWH) */
#define RBA_REG_INT_ECR2_ECC_POS                                           RBA_REG_INT_UL(10)
#define RBA_REG_INT_ECR2_ECC_LEN                                           RBA_REG_INT_UL(6)

/* RBA_REG_INT_ECR2_ID (RWH) */
#define RBA_REG_INT_ECR2_ID_POS                                            RBA_REG_INT_UL(16)
#define RBA_REG_INT_ECR2_ID_LEN                                            RBA_REG_INT_UL(10)

/* RBA_REG_INT_ECR2_EOV (RWH) */
#define RBA_REG_INT_ECR2_EOV_POS                                           RBA_REG_INT_UL(30)
#define RBA_REG_INT_ECR2_EOV_LEN                                           RBA_REG_INT_UL(1)

/* RBA_REG_INT_ECR2_STAT (RWH) */
#define RBA_REG_INT_ECR2_STAT_POS                                          RBA_REG_INT_UL(31)
#define RBA_REG_INT_ECR2_STAT_LEN                                          RBA_REG_INT_UL(1)

/* RBA_REG_INT_LWSR3_PN (R) */
#define RBA_REG_INT_LWSR3_PN_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_LWSR3_PN_LEN                                           RBA_REG_INT_UL(8)

/* RBA_REG_INT_LWSR3_ECC (R) */
#define RBA_REG_INT_LWSR3_ECC_POS                                          RBA_REG_INT_UL(10)
#define RBA_REG_INT_LWSR3_ECC_LEN                                          RBA_REG_INT_UL(6)

/* RBA_REG_INT_LWSR3_ID (R) */
#define RBA_REG_INT_LWSR3_ID_POS                                           RBA_REG_INT_UL(16)
#define RBA_REG_INT_LWSR3_ID_LEN                                           RBA_REG_INT_UL(10)

/* RBA_REG_INT_LWSR3_STAT (R) */
#define RBA_REG_INT_LWSR3_STAT_POS                                         RBA_REG_INT_UL(31)
#define RBA_REG_INT_LWSR3_STAT_LEN                                         RBA_REG_INT_UL(1)

/* RBA_REG_INT_LASR3_PN (R) */
#define RBA_REG_INT_LASR3_PN_POS                                           RBA_REG_INT_UL(0)
#define RBA_REG_INT_LASR3_PN_LEN                                           RBA_REG_INT_UL(8)

/* RBA_REG_INT_LASR3_ECC (R) */
#define RBA_REG_INT_LASR3_ECC_POS                                          RBA_REG_INT_UL(10)
#define RBA_REG_INT_LASR3_ECC_LEN                                          RBA_REG_INT_UL(6)

/* RBA_REG_INT_LASR3_ID (R) */
#define RBA_REG_INT_LASR3_ID_POS                                           RBA_REG_INT_UL(16)
#define RBA_REG_INT_LASR3_ID_LEN                                           RBA_REG_INT_UL(10)

/* RBA_REG_INT_ECR3_PN (RWH) */
#define RBA_REG_INT_ECR3_PN_POS                                            RBA_REG_INT_UL(0)
#define RBA_REG_INT_ECR3_PN_LEN                                            RBA_REG_INT_UL(8)

/* RBA_REG_INT_ECR3_ECC (RWH) */
#define RBA_REG_INT_ECR3_ECC_POS                                           RBA_REG_INT_UL(10)
#define RBA_REG_INT_ECR3_ECC_LEN                                           RBA_REG_INT_UL(6)

/* RBA_REG_INT_ECR3_ID (RWH) */
#define RBA_REG_INT_ECR3_ID_POS                                            RBA_REG_INT_UL(16)
#define RBA_REG_INT_ECR3_ID_LEN                                            RBA_REG_INT_UL(10)

/* RBA_REG_INT_ECR3_EOV (RWH) */
#define RBA_REG_INT_ECR3_EOV_POS                                           RBA_REG_INT_UL(30)
#define RBA_REG_INT_ECR3_EOV_LEN                                           RBA_REG_INT_UL(1)

/* RBA_REG_INT_ECR3_STAT (RWH) */
#define RBA_REG_INT_ECR3_STAT_POS                                          RBA_REG_INT_UL(31)
#define RBA_REG_INT_ECR3_STAT_LEN                                          RBA_REG_INT_UL(1)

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
