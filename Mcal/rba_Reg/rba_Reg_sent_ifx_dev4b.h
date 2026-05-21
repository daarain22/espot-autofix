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

 #ifndef RBA_SENT_IFX_DEV4B_H
 #define RBA_SENT_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SENT_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SENT on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CPDR;                                            //[0xF0003140] : Channel Pre Divider Register 1
    volatile uint32 CFDR;                                            //[0xF0003144] : Channel Fractional Divider Register 1
    volatile uint32 RCR;                                             //[0xF0003148] : Receiver Control Register 1
    volatile uint32 RSR;                                             //[0xF000314C] : Receive Status Register 1
    volatile uint32 SDS;                                             //[0xF0003150] : Serial Data and Status Register 1
    volatile uint32 IOCR;                                            //[0xF0003154] : Input and Output Control Register 1
    volatile uint32 SCR;                                             //[0xF0003158] : SPC Control Register 1
    volatile uint32 VIEW;                                            //[0xF000315C] : Receive Data View Register 1
    volatile uint32 INTSTAT;                                         //[0xF0003160] : Interrupt Status Register 1
    volatile uint32 INTSET;                                          //[0xF0003164] : Interrupt Set Register 1
    volatile uint32 INTCLR;                                          //[0xF0003168] : Interrupt Clear Register 1
    volatile uint32 INTEN;                                           //[0xF000316C] : Interrupt Enable Register 1
    volatile uint32 INP;                                             //[0xF0003170] : Interrupt Node Pointer Register 1
    volatile uint32 WDT;                                             //[0xF0003174] : Watch Dog Timer Register 1
    volatile uint32 RESERVED[2];                                     //[0xF0003178...0xF000317F] : reserved space
} rba_Reg_SENT_Chan_tst;

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0003000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0003004...0xF0003007] : reserved space
    volatile uint32 ID;                                              //[0xF0003008] : Module Identification Register
    volatile uint32 FDR;                                             //[0xF000300C] : SENT Fractional Divider Register
    volatile uint32 RESERVED1[1];                                    //[0xF0003010...0xF0003013] : reserved space
    volatile uint32 INTOV;                                           //[0xF0003014] : Interrupt Overview Register
    volatile uint32 TSR;                                             //[0xF0003018] : Time Stamp Register
    volatile uint32 TPD;                                             //[0xF000301C] : Time Stamp Predivider Register
    volatile uint32 RESERVED2[24];                                   //[0xF0003020...0xF000307F] : reserved space
    volatile uint32 RDR[15];                                         //[0xF0003080...0xF00030B8] : Receive Data Register 0
    volatile uint32 RESERVED3[11];                                   //[0xF00030BC...0xF00030E7] : reserved space
    volatile uint32 OCS;                                             //[0xF00030E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF00030EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF00030F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF00030F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF00030F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00030FC] : Access Enable Register 0
    rba_Reg_SENT_Chan_tst          CHANNEL[15];
    volatile uint32 RESERVED18[368];                                 //[0xF00034B8...0xF0003A7F] : reserved space
    volatile uint32 RTS[15];                                         //[0xF0003A80...0xF0003AA4] : Receive Time Stamp Register 0
} rba_Reg_SENT_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SENT_tst SENT            RBA_REG_ATTR_MEM_ZBSS_SECTION;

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

/* RBA_REG_SENT_CLC_DISR (RW) */
#define RBA_REG_SENT_CLC_DISR_POS                                          RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_CLC_DISR_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_CLC_DISS (RH) */
#define RBA_REG_SENT_CLC_DISS_POS                                          RBA_REG_SENT_UL(1)
#define RBA_REG_SENT_CLC_DISS_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_CLC_EDIS (RW) */
#define RBA_REG_SENT_CLC_EDIS_POS                                          RBA_REG_SENT_UL(3)
#define RBA_REG_SENT_CLC_EDIS_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_CLC_RMC (RW) */
#define RBA_REG_SENT_CLC_RMC_POS                                           RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_CLC_RMC_LEN                                           RBA_REG_SENT_UL(8)

/* RBA_REG_SENT_ID_MODREV (R) */
#define RBA_REG_SENT_ID_MODREV_POS                                         RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_ID_MODREV_LEN                                         RBA_REG_SENT_UL(8)

/* RBA_REG_SENT_ID_MODTYPE (R) */
#define RBA_REG_SENT_ID_MODTYPE_POS                                        RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_ID_MODTYPE_LEN                                        RBA_REG_SENT_UL(8)

/* RBA_REG_SENT_ID_MODNUM (R) */
#define RBA_REG_SENT_ID_MODNUMBER_POS                                      RBA_REG_SENT_UL(16)
#define RBA_REG_SENT_ID_MODNUMBER_LEN                                      RBA_REG_SENT_UL(16)

/* RBA_REG_SENT_FDR_STEP (RW) */
#define RBA_REG_SENT_FDR_STEP_POS                                          RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_FDR_STEP_LEN                                          RBA_REG_SENT_UL(10)

/* RBA_REG_SENT_FDR_DM (RW) */
#define RBA_REG_SENT_FDR_DM_POS                                            RBA_REG_SENT_UL(14)
#define RBA_REG_SENT_FDR_DM_LEN                                            RBA_REG_SENT_UL(2)

/* RBA_REG_SENT_FDR_RESULT (RH) */
#define RBA_REG_SENT_FDR_RESULT_POS                                        RBA_REG_SENT_UL(16)
#define RBA_REG_SENT_FDR_RESULT_LEN                                        RBA_REG_SENT_UL(10)

/* RBA_REG_SENT_INTOV_IPC0 (RH) */
#define RBA_REG_SENT_INTOV_IPC0_POS                                        RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_INTOV_IPC0_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC1 (RH) */
#define RBA_REG_SENT_INTOV_IPC1_POS                                        RBA_REG_SENT_UL(1)
#define RBA_REG_SENT_INTOV_IPC1_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC2 (RH) */
#define RBA_REG_SENT_INTOV_IPC2_POS                                        RBA_REG_SENT_UL(2)
#define RBA_REG_SENT_INTOV_IPC2_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC3 (RH) */
#define RBA_REG_SENT_INTOV_IPC3_POS                                        RBA_REG_SENT_UL(3)
#define RBA_REG_SENT_INTOV_IPC3_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC4 (RH) */
#define RBA_REG_SENT_INTOV_IPC4_POS                                        RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_INTOV_IPC4_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC5 (RH) */
#define RBA_REG_SENT_INTOV_IPC5_POS                                        RBA_REG_SENT_UL(5)
#define RBA_REG_SENT_INTOV_IPC5_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC6 (RH) */
#define RBA_REG_SENT_INTOV_IPC6_POS                                        RBA_REG_SENT_UL(6)
#define RBA_REG_SENT_INTOV_IPC6_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC7 (RH) */
#define RBA_REG_SENT_INTOV_IPC7_POS                                        RBA_REG_SENT_UL(7)
#define RBA_REG_SENT_INTOV_IPC7_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC8 (RH) */
#define RBA_REG_SENT_INTOV_IPC8_POS                                        RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_INTOV_IPC8_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC9 (RH) */
#define RBA_REG_SENT_INTOV_IPC9_POS                                        RBA_REG_SENT_UL(9)
#define RBA_REG_SENT_INTOV_IPC9_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC10 (RH) */
#define RBA_REG_SENT_INTOV_IPC10_POS                                       RBA_REG_SENT_UL(10)
#define RBA_REG_SENT_INTOV_IPC10_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC11 (RH) */
#define RBA_REG_SENT_INTOV_IPC11_POS                                       RBA_REG_SENT_UL(11)
#define RBA_REG_SENT_INTOV_IPC11_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC12 (RH) */
#define RBA_REG_SENT_INTOV_IPC12_POS                                       RBA_REG_SENT_UL(12)
#define RBA_REG_SENT_INTOV_IPC12_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC13 (RH) */
#define RBA_REG_SENT_INTOV_IPC13_POS                                       RBA_REG_SENT_UL(13)
#define RBA_REG_SENT_INTOV_IPC13_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTOV_IPC14 (RH) */
#define RBA_REG_SENT_INTOV_IPC14_POS                                       RBA_REG_SENT_UL(14)
#define RBA_REG_SENT_INTOV_IPC14_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_TSR_CTS (R) */
#define RBA_REG_SENT_TSR_CTS_POS                                           RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_TSR_CTS_LEN                                           RBA_REG_SENT_UL(32)

/* RBA_REG_SENT_TPD_TDIV (RW) */
#define RBA_REG_SENT_TPD_TDIV_POS                                          RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_TPD_TDIV_LEN                                          RBA_REG_SENT_UL(20)

/* RBA_REG_SENT_RDRx_RD0 (RH) */
#define RBA_REG_SENT_RDRx_RD0_POS                                          RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_RDRx_RD0_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_RDRx_RD1 (RH) */
#define RBA_REG_SENT_RDRx_RD1_POS                                          RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_RDRx_RD1_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_RDRx_RD2 (RH) */
#define RBA_REG_SENT_RDRx_RD2_POS                                          RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_RDRx_RD2_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_RDRx_RD3 (RH) */
#define RBA_REG_SENT_RDRx_RD3_POS                                          RBA_REG_SENT_UL(12)
#define RBA_REG_SENT_RDRx_RD3_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_RDRx_RD4 (RH) */
#define RBA_REG_SENT_RDRx_RD4_POS                                          RBA_REG_SENT_UL(16)
#define RBA_REG_SENT_RDRx_RD4_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_RDRx_RD5 (RH) */
#define RBA_REG_SENT_RDRx_RD5_POS                                          RBA_REG_SENT_UL(20)
#define RBA_REG_SENT_RDRx_RD5_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_RDRx_RD6 (RH) */
#define RBA_REG_SENT_RDRx_RD6_POS                                          RBA_REG_SENT_UL(24)
#define RBA_REG_SENT_RDRx_RD6_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_RDRx_RD7 (RH) */
#define RBA_REG_SENT_RDRx_RD7_POS                                          RBA_REG_SENT_UL(28)
#define RBA_REG_SENT_RDRx_RD7_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_OCS_SUS (RW) */
#define RBA_REG_SENT_OCS_SUS_POS                                           RBA_REG_SENT_UL(24)
#define RBA_REG_SENT_OCS_SUS_LEN                                           RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_OCS_SUS_P (W) */
#define RBA_REG_SENT_OCS_SUS_P_POS                                         RBA_REG_SENT_UL(28)
#define RBA_REG_SENT_OCS_SUS_P_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_OCS_SUSSTA (RH) */
#define RBA_REG_SENT_OCS_SUSSTA_POS                                        RBA_REG_SENT_UL(29)
#define RBA_REG_SENT_OCS_SUSSTA_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_KRSTCLR_CLR (W) */
#define RBA_REG_SENT_KRSTCLR_CLR_POS                                       RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_KRSTCLR_CLR_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_KRST1_RST (RWH) */
#define RBA_REG_SENT_KRST1_RST_POS                                         RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_KRST1_RST_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_KRST0_RST (RWH) */
#define RBA_REG_SENT_KRST0_RST_POS                                         RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_KRST0_RST_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_KRST0_RSTSTAT (RH) */
#define RBA_REG_SENT_KRST0_RSTSTAT_POS                                     RBA_REG_SENT_UL(1)
#define RBA_REG_SENT_KRST0_RSTSTAT_LEN                                     RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN0 (RW) */
#define RBA_REG_SENT_ACCEN0_EN0_POS                                        RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_ACCEN0_EN0_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN1 (RW) */
#define RBA_REG_SENT_ACCEN0_EN1_POS                                        RBA_REG_SENT_UL(1)
#define RBA_REG_SENT_ACCEN0_EN1_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN2 (RW) */
#define RBA_REG_SENT_ACCEN0_EN2_POS                                        RBA_REG_SENT_UL(2)
#define RBA_REG_SENT_ACCEN0_EN2_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN3 (RW) */
#define RBA_REG_SENT_ACCEN0_EN3_POS                                        RBA_REG_SENT_UL(3)
#define RBA_REG_SENT_ACCEN0_EN3_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN4 (RW) */
#define RBA_REG_SENT_ACCEN0_EN4_POS                                        RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_ACCEN0_EN4_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN5 (RW) */
#define RBA_REG_SENT_ACCEN0_EN5_POS                                        RBA_REG_SENT_UL(5)
#define RBA_REG_SENT_ACCEN0_EN5_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN6 (RW) */
#define RBA_REG_SENT_ACCEN0_EN6_POS                                        RBA_REG_SENT_UL(6)
#define RBA_REG_SENT_ACCEN0_EN6_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN7 (RW) */
#define RBA_REG_SENT_ACCEN0_EN7_POS                                        RBA_REG_SENT_UL(7)
#define RBA_REG_SENT_ACCEN0_EN7_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN8 (RW) */
#define RBA_REG_SENT_ACCEN0_EN8_POS                                        RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_ACCEN0_EN8_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN9 (RW) */
#define RBA_REG_SENT_ACCEN0_EN9_POS                                        RBA_REG_SENT_UL(9)
#define RBA_REG_SENT_ACCEN0_EN9_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN10 (RW) */
#define RBA_REG_SENT_ACCEN0_EN10_POS                                       RBA_REG_SENT_UL(10)
#define RBA_REG_SENT_ACCEN0_EN10_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN11 (RW) */
#define RBA_REG_SENT_ACCEN0_EN11_POS                                       RBA_REG_SENT_UL(11)
#define RBA_REG_SENT_ACCEN0_EN11_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN12 (RW) */
#define RBA_REG_SENT_ACCEN0_EN12_POS                                       RBA_REG_SENT_UL(12)
#define RBA_REG_SENT_ACCEN0_EN12_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN13 (RW) */
#define RBA_REG_SENT_ACCEN0_EN13_POS                                       RBA_REG_SENT_UL(13)
#define RBA_REG_SENT_ACCEN0_EN13_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN14 (RW) */
#define RBA_REG_SENT_ACCEN0_EN14_POS                                       RBA_REG_SENT_UL(14)
#define RBA_REG_SENT_ACCEN0_EN14_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN15 (RW) */
#define RBA_REG_SENT_ACCEN0_EN15_POS                                       RBA_REG_SENT_UL(15)
#define RBA_REG_SENT_ACCEN0_EN15_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN16 (RW) */
#define RBA_REG_SENT_ACCEN0_EN16_POS                                       RBA_REG_SENT_UL(16)
#define RBA_REG_SENT_ACCEN0_EN16_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN17 (RW) */
#define RBA_REG_SENT_ACCEN0_EN17_POS                                       RBA_REG_SENT_UL(17)
#define RBA_REG_SENT_ACCEN0_EN17_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN18 (RW) */
#define RBA_REG_SENT_ACCEN0_EN18_POS                                       RBA_REG_SENT_UL(18)
#define RBA_REG_SENT_ACCEN0_EN18_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN19 (RW) */
#define RBA_REG_SENT_ACCEN0_EN19_POS                                       RBA_REG_SENT_UL(19)
#define RBA_REG_SENT_ACCEN0_EN19_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN20 (RW) */
#define RBA_REG_SENT_ACCEN0_EN20_POS                                       RBA_REG_SENT_UL(20)
#define RBA_REG_SENT_ACCEN0_EN20_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN21 (RW) */
#define RBA_REG_SENT_ACCEN0_EN21_POS                                       RBA_REG_SENT_UL(21)
#define RBA_REG_SENT_ACCEN0_EN21_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN22 (RW) */
#define RBA_REG_SENT_ACCEN0_EN22_POS                                       RBA_REG_SENT_UL(22)
#define RBA_REG_SENT_ACCEN0_EN22_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN23 (RW) */
#define RBA_REG_SENT_ACCEN0_EN23_POS                                       RBA_REG_SENT_UL(23)
#define RBA_REG_SENT_ACCEN0_EN23_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN24 (RW) */
#define RBA_REG_SENT_ACCEN0_EN24_POS                                       RBA_REG_SENT_UL(24)
#define RBA_REG_SENT_ACCEN0_EN24_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN25 (RW) */
#define RBA_REG_SENT_ACCEN0_EN25_POS                                       RBA_REG_SENT_UL(25)
#define RBA_REG_SENT_ACCEN0_EN25_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN26 (RW) */
#define RBA_REG_SENT_ACCEN0_EN26_POS                                       RBA_REG_SENT_UL(26)
#define RBA_REG_SENT_ACCEN0_EN26_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN27 (RW) */
#define RBA_REG_SENT_ACCEN0_EN27_POS                                       RBA_REG_SENT_UL(27)
#define RBA_REG_SENT_ACCEN0_EN27_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN28 (RW) */
#define RBA_REG_SENT_ACCEN0_EN28_POS                                       RBA_REG_SENT_UL(28)
#define RBA_REG_SENT_ACCEN0_EN28_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN29 (RW) */
#define RBA_REG_SENT_ACCEN0_EN29_POS                                       RBA_REG_SENT_UL(29)
#define RBA_REG_SENT_ACCEN0_EN29_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN30 (RW) */
#define RBA_REG_SENT_ACCEN0_EN30_POS                                       RBA_REG_SENT_UL(30)
#define RBA_REG_SENT_ACCEN0_EN30_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_ACCEN0_EN31 (RW) */
#define RBA_REG_SENT_ACCEN0_EN31_POS                                       RBA_REG_SENT_UL(31)
#define RBA_REG_SENT_ACCEN0_EN31_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_CPDRx_PDIV (RW) */
#define RBA_REG_SENT_CPDRx_PDIV_POS                                        RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_CPDRx_PDIV_LEN                                        RBA_REG_SENT_UL(12)

/* RBA_REG_SENT_CFDRx_DIV (RW) */
#define RBA_REG_SENT_CFDRx_DIV_POS                                         RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_CFDRx_DIV_LEN                                         RBA_REG_SENT_UL(12)

/* RBA_REG_SENT_CFDRx_DIVM (RH) */
#define RBA_REG_SENT_CFDRx_DIVM_POS                                        RBA_REG_SENT_UL(16)
#define RBA_REG_SENT_CFDRx_DIVM_LEN                                        RBA_REG_SENT_UL(12)

/* RBA_REG_SENT_RCRx_CEN (RW) */
#define RBA_REG_SENT_RCRx_CEN_POS                                          RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_RCRx_CEN_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_IEP (RW) */
#define RBA_REG_SENT_RCRx_IEP_POS                                          RBA_REG_SENT_UL(1)
#define RBA_REG_SENT_RCRx_IEP_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_ACE (RW) */
#define RBA_REG_SENT_RCRx_ACE_POS                                          RBA_REG_SENT_UL(2)
#define RBA_REG_SENT_RCRx_ACE_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_SNI (RW) */
#define RBA_REG_SENT_RCRx_SNI_POS                                          RBA_REG_SENT_UL(3)
#define RBA_REG_SENT_RCRx_SNI_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_SDP (RW) */
#define RBA_REG_SENT_RCRx_SDP_POS                                          RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_RCRx_SDP_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_SCDIS (RW) */
#define RBA_REG_SENT_RCRx_SCDIS_POS                                        RBA_REG_SENT_UL(5)
#define RBA_REG_SENT_RCRx_SCDIS_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_CDIS (RW) */
#define RBA_REG_SENT_RCRx_CDIS_POS                                         RBA_REG_SENT_UL(6)
#define RBA_REG_SENT_RCRx_CDIS_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_CFC (RW) */
#define RBA_REG_SENT_RCRx_CFC_POS                                          RBA_REG_SENT_UL(7)
#define RBA_REG_SENT_RCRx_CFC_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_FRL (RW) */
#define RBA_REG_SENT_RCRx_FRL_POS                                          RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_RCRx_FRL_LEN                                          RBA_REG_SENT_UL(8)

/* RBA_REG_SENT_RCRx_CRZ (RW) */
#define RBA_REG_SENT_RCRx_CRZ_POS                                          RBA_REG_SENT_UL(16)
#define RBA_REG_SENT_RCRx_CRZ_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_ESF (RW) */
#define RBA_REG_SENT_RCRx_ESF_POS                                          RBA_REG_SENT_UL(17)
#define RBA_REG_SENT_RCRx_ESF_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_IDE (RW) */
#define RBA_REG_SENT_RCRx_IDE_POS                                          RBA_REG_SENT_UL(18)
#define RBA_REG_SENT_RCRx_IDE_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RCRx_SUSEN (RW) */
#define RBA_REG_SENT_RCRx_SUSEN_POS                                        RBA_REG_SENT_UL(19)
#define RBA_REG_SENT_RCRx_SUSEN_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_RSRx_CRC (R) */
#define RBA_REG_SENT_RSRx_CRC_POS                                          RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_RSRx_CRC_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_RSRx_CST (R) */
#define RBA_REG_SENT_RSRx_CST_POS                                          RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_RSRx_CST_LEN                                          RBA_REG_SENT_UL(2)

/* RBA_REG_SENT_RSRx_SCN (R) */
#define RBA_REG_SENT_RSRx_SCN_POS                                          RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_RSRx_SCN_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_SDSx_SD (R) */
#define RBA_REG_SENT_SDSx_SD_POS                                           RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_SDSx_SD_LEN                                           RBA_REG_SENT_UL(16)

/* RBA_REG_SENT_SDSx_MID (R) */
#define RBA_REG_SENT_SDSx_MID_POS                                          RBA_REG_SENT_UL(16)
#define RBA_REG_SENT_SDSx_MID_LEN                                          RBA_REG_SENT_UL(8)

/* RBA_REG_SENT_SDSx_SCRC (R) */
#define RBA_REG_SENT_SDSx_SCRC_POS                                         RBA_REG_SENT_UL(24)
#define RBA_REG_SENT_SDSx_SCRC_LEN                                         RBA_REG_SENT_UL(6)

/* RBA_REG_SENT_SDSx_CON (R) */
#define RBA_REG_SENT_SDSx_CON_POS                                          RBA_REG_SENT_UL(31)
#define RBA_REG_SENT_SDSx_CON_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_ALTI (RW) */
#define RBA_REG_SENT_IOCRx_ALTI_POS                                        RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_IOCRx_ALTI_LEN                                        RBA_REG_SENT_UL(2)

/* RBA_REG_SENT_IOCRx_DEPTH (RW) */
#define RBA_REG_SENT_IOCRx_DEPTH_POS                                       RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_IOCRx_DEPTH_LEN                                       RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_IOCRx_OIE (RW) */
#define RBA_REG_SENT_IOCRx_OIE_POS                                         RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_IOCRx_OIE_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_IIE (RW) */
#define RBA_REG_SENT_IOCRx_IIE_POS                                         RBA_REG_SENT_UL(9)
#define RBA_REG_SENT_IOCRx_IIE_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_CEC (W) */
#define RBA_REG_SENT_IOCRx_CEC_POS                                         RBA_REG_SENT_UL(10)
#define RBA_REG_SENT_IOCRx_CEC_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_REG (RH) */
#define RBA_REG_SENT_IOCRx_REG_POS                                         RBA_REG_SENT_UL(12)
#define RBA_REG_SENT_IOCRx_REG_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_FEG (RH) */
#define RBA_REG_SENT_IOCRx_FEG_POS                                         RBA_REG_SENT_UL(13)
#define RBA_REG_SENT_IOCRx_FEG_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_CREG (RW) */
#define RBA_REG_SENT_IOCRx_CREG_POS                                        RBA_REG_SENT_UL(14)
#define RBA_REG_SENT_IOCRx_CREG_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_CFEG (RW) */
#define RBA_REG_SENT_IOCRx_CFEG_POS                                        RBA_REG_SENT_UL(15)
#define RBA_REG_SENT_IOCRx_CFEG_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_ETS (RW) */
#define RBA_REG_SENT_IOCRx_ETS_POS                                         RBA_REG_SENT_UL(16)
#define RBA_REG_SENT_IOCRx_ETS_LEN                                         RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_IOCRx_EC (RH) */
#define RBA_REG_SENT_IOCRx_EC_POS                                          RBA_REG_SENT_UL(20)
#define RBA_REG_SENT_IOCRx_EC_LEN                                          RBA_REG_SENT_UL(8)

/* RBA_REG_SENT_IOCRx_CTR (RW) */
#define RBA_REG_SENT_IOCRx_CTR_POS                                         RBA_REG_SENT_UL(28)
#define RBA_REG_SENT_IOCRx_CTR_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_TRM (RH) */
#define RBA_REG_SENT_IOCRx_TRM_POS                                         RBA_REG_SENT_UL(29)
#define RBA_REG_SENT_IOCRx_TRM_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_RXM (RH) */
#define RBA_REG_SENT_IOCRx_RXM_POS                                         RBA_REG_SENT_UL(30)
#define RBA_REG_SENT_IOCRx_RXM_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_IOCRx_TXM (RH) */
#define RBA_REG_SENT_IOCRx_TXM_POS                                         RBA_REG_SENT_UL(31)
#define RBA_REG_SENT_IOCRx_TXM_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_SCRx_PLEN (RW) */
#define RBA_REG_SENT_SCRx_PLEN_POS                                         RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_SCRx_PLEN_LEN                                         RBA_REG_SENT_UL(6)

/* RBA_REG_SENT_SCRx_TRIG (RW) */
#define RBA_REG_SENT_SCRx_TRIG_POS                                         RBA_REG_SENT_UL(6)
#define RBA_REG_SENT_SCRx_TRIG_LEN                                         RBA_REG_SENT_UL(2)

/* RBA_REG_SENT_SCRx_DEL (RW) */
#define RBA_REG_SENT_SCRx_DEL_POS                                          RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_SCRx_DEL_LEN                                          RBA_REG_SENT_UL(6)

/* RBA_REG_SENT_SCRx_BASE (RW) */
#define RBA_REG_SENT_SCRx_BASE_POS                                         RBA_REG_SENT_UL(14)
#define RBA_REG_SENT_SCRx_BASE_LEN                                         RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_SCRx_TRQ (R) */
#define RBA_REG_SENT_SCRx_TRQ_POS                                          RBA_REG_SENT_UL(15)
#define RBA_REG_SENT_SCRx_TRQ_LEN                                          RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_VIEWx_RDNP0 (RW) */
#define RBA_REG_SENT_VIEWx_RDNP0_POS                                       RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_VIEWx_RDNP0_LEN                                       RBA_REG_SENT_UL(3)

/* RBA_REG_SENT_VIEWx_RDNP1 (RW) */
#define RBA_REG_SENT_VIEWx_RDNP1_POS                                       RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_VIEWx_RDNP1_LEN                                       RBA_REG_SENT_UL(3)

/* RBA_REG_SENT_VIEWx_RDNP2 (RW) */
#define RBA_REG_SENT_VIEWx_RDNP2_POS                                       RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_VIEWx_RDNP2_LEN                                       RBA_REG_SENT_UL(3)

/* RBA_REG_SENT_VIEWx_RDNP3 (RW) */
#define RBA_REG_SENT_VIEWx_RDNP3_POS                                       RBA_REG_SENT_UL(12)
#define RBA_REG_SENT_VIEWx_RDNP3_LEN                                       RBA_REG_SENT_UL(3)

/* RBA_REG_SENT_VIEWx_RDNP4 (RW) */
#define RBA_REG_SENT_VIEWx_RDNP4_POS                                       RBA_REG_SENT_UL(16)
#define RBA_REG_SENT_VIEWx_RDNP4_LEN                                       RBA_REG_SENT_UL(3)

/* RBA_REG_SENT_VIEWx_RDNP5 (RW) */
#define RBA_REG_SENT_VIEWx_RDNP5_POS                                       RBA_REG_SENT_UL(20)
#define RBA_REG_SENT_VIEWx_RDNP5_LEN                                       RBA_REG_SENT_UL(3)

/* RBA_REG_SENT_VIEWx_RDNP6 (RW) */
#define RBA_REG_SENT_VIEWx_RDNP6_POS                                       RBA_REG_SENT_UL(24)
#define RBA_REG_SENT_VIEWx_RDNP6_LEN                                       RBA_REG_SENT_UL(3)

/* RBA_REG_SENT_VIEWx_RDNP7 (RW) */
#define RBA_REG_SENT_VIEWx_RDNP7_POS                                       RBA_REG_SENT_UL(28)
#define RBA_REG_SENT_VIEWx_RDNP7_LEN                                       RBA_REG_SENT_UL(3)

/* RBA_REG_SENT_INTSTATx_RSI (RH) */
#define RBA_REG_SENT_INTSTATx_RSI_POS                                      RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_INTSTATx_RSI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_RDI (RH) */
#define RBA_REG_SENT_INTSTATx_RDI_POS                                      RBA_REG_SENT_UL(1)
#define RBA_REG_SENT_INTSTATx_RDI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_RBI (RH) */
#define RBA_REG_SENT_INTSTATx_RBI_POS                                      RBA_REG_SENT_UL(2)
#define RBA_REG_SENT_INTSTATx_RBI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_TDI (RH) */
#define RBA_REG_SENT_INTSTATx_TDI_POS                                      RBA_REG_SENT_UL(3)
#define RBA_REG_SENT_INTSTATx_TDI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_TBI (RH) */
#define RBA_REG_SENT_INTSTATx_TBI_POS                                      RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_INTSTATx_TBI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_FRI (RH) */
#define RBA_REG_SENT_INTSTATx_FRI_POS                                      RBA_REG_SENT_UL(5)
#define RBA_REG_SENT_INTSTATx_FRI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_FDI (RH) */
#define RBA_REG_SENT_INTSTATx_FDI_POS                                      RBA_REG_SENT_UL(6)
#define RBA_REG_SENT_INTSTATx_FDI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_NNI (RH) */
#define RBA_REG_SENT_INTSTATx_NNI_POS                                      RBA_REG_SENT_UL(7)
#define RBA_REG_SENT_INTSTATx_NNI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_NVI (RH) */
#define RBA_REG_SENT_INTSTATx_NVI_POS                                      RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_INTSTATx_NVI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_CRCI (RH) */
#define RBA_REG_SENT_INTSTATx_CRCI_POS                                     RBA_REG_SENT_UL(9)
#define RBA_REG_SENT_INTSTATx_CRCI_LEN                                     RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_WSI (RH) */
#define RBA_REG_SENT_INTSTATx_WSI_POS                                      RBA_REG_SENT_UL(10)
#define RBA_REG_SENT_INTSTATx_WSI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_SDI (RH) */
#define RBA_REG_SENT_INTSTATx_SDI_POS                                      RBA_REG_SENT_UL(11)
#define RBA_REG_SENT_INTSTATx_SDI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_SCRI (RH) */
#define RBA_REG_SENT_INTSTATx_SCRI_POS                                     RBA_REG_SENT_UL(12)
#define RBA_REG_SENT_INTSTATx_SCRI_LEN                                     RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSTATx_WDI (RH) */
#define RBA_REG_SENT_INTSTATx_WDI_POS                                      RBA_REG_SENT_UL(13)
#define RBA_REG_SENT_INTSTATx_WDI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_RSI (W) */
#define RBA_REG_SENT_INTSETx_RSI_POS                                       RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_INTSETx_RSI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_RDI (W) */
#define RBA_REG_SENT_INTSETx_RDI_POS                                       RBA_REG_SENT_UL(1)
#define RBA_REG_SENT_INTSETx_RDI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_RBI (W) */
#define RBA_REG_SENT_INTSETx_RBI_POS                                       RBA_REG_SENT_UL(2)
#define RBA_REG_SENT_INTSETx_RBI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_TDI (W) */
#define RBA_REG_SENT_INTSETx_TDI_POS                                       RBA_REG_SENT_UL(3)
#define RBA_REG_SENT_INTSETx_TDI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_TBI (W) */
#define RBA_REG_SENT_INTSETx_TBI_POS                                       RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_INTSETx_TBI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_FRI (W) */
#define RBA_REG_SENT_INTSETx_FRI_POS                                       RBA_REG_SENT_UL(5)
#define RBA_REG_SENT_INTSETx_FRI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_FDI (W) */
#define RBA_REG_SENT_INTSETx_FDI_POS                                       RBA_REG_SENT_UL(6)
#define RBA_REG_SENT_INTSETx_FDI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_NNI (W) */
#define RBA_REG_SENT_INTSETx_NNI_POS                                       RBA_REG_SENT_UL(7)
#define RBA_REG_SENT_INTSETx_NNI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_NVI (W) */
#define RBA_REG_SENT_INTSETx_NVI_POS                                       RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_INTSETx_NVI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_CRCI (W) */
#define RBA_REG_SENT_INTSETx_CRCI_POS                                      RBA_REG_SENT_UL(9)
#define RBA_REG_SENT_INTSETx_CRCI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_WSI (W) */
#define RBA_REG_SENT_INTSETx_WSI_POS                                       RBA_REG_SENT_UL(10)
#define RBA_REG_SENT_INTSETx_WSI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_SDI (W) */
#define RBA_REG_SENT_INTSETx_SDI_POS                                       RBA_REG_SENT_UL(11)
#define RBA_REG_SENT_INTSETx_SDI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_SCRI (W) */
#define RBA_REG_SENT_INTSETx_SCRI_POS                                      RBA_REG_SENT_UL(12)
#define RBA_REG_SENT_INTSETx_SCRI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTSETx_WDI (W) */
#define RBA_REG_SENT_INTSETx_WDI_POS                                       RBA_REG_SENT_UL(13)
#define RBA_REG_SENT_INTSETx_WDI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_RSI (W) */
#define RBA_REG_SENT_INTCLRx_RSI_POS                                       RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_INTCLRx_RSI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_RDI (W) */
#define RBA_REG_SENT_INTCLRx_RDI_POS                                       RBA_REG_SENT_UL(1)
#define RBA_REG_SENT_INTCLRx_RDI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_RBI (W) */
#define RBA_REG_SENT_INTCLRx_RBI_POS                                       RBA_REG_SENT_UL(2)
#define RBA_REG_SENT_INTCLRx_RBI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_TDI (W) */
#define RBA_REG_SENT_INTCLRx_TDI_POS                                       RBA_REG_SENT_UL(3)
#define RBA_REG_SENT_INTCLRx_TDI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_TBI (W) */
#define RBA_REG_SENT_INTCLRx_TBI_POS                                       RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_INTCLRx_TBI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_FRI (W) */
#define RBA_REG_SENT_INTCLRx_FRI_POS                                       RBA_REG_SENT_UL(5)
#define RBA_REG_SENT_INTCLRx_FRI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_FDI (W) */
#define RBA_REG_SENT_INTCLRx_FDI_POS                                       RBA_REG_SENT_UL(6)
#define RBA_REG_SENT_INTCLRx_FDI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_NNI (W) */
#define RBA_REG_SENT_INTCLRx_NNI_POS                                       RBA_REG_SENT_UL(7)
#define RBA_REG_SENT_INTCLRx_NNI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_NVI (W) */
#define RBA_REG_SENT_INTCLRx_NVI_POS                                       RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_INTCLRx_NVI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_CRCI (W) */
#define RBA_REG_SENT_INTCLRx_CRCI_POS                                      RBA_REG_SENT_UL(9)
#define RBA_REG_SENT_INTCLRx_CRCI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_WSI (W) */
#define RBA_REG_SENT_INTCLRx_WSI_POS                                       RBA_REG_SENT_UL(10)
#define RBA_REG_SENT_INTCLRx_WSI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_SDI (W) */
#define RBA_REG_SENT_INTCLRx_SDI_POS                                       RBA_REG_SENT_UL(11)
#define RBA_REG_SENT_INTCLRx_SDI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_SCRI (W) */
#define RBA_REG_SENT_INTCLRx_SCRI_POS                                      RBA_REG_SENT_UL(12)
#define RBA_REG_SENT_INTCLRx_SCRI_LEN                                      RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTCLRx_WDI (W) */
#define RBA_REG_SENT_INTCLRx_WDI_POS                                       RBA_REG_SENT_UL(13)
#define RBA_REG_SENT_INTCLRx_WDI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_RSI (RW) */
#define RBA_REG_SENT_INTENx_RSI_POS                                        RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_INTENx_RSI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_RDI (RW) */
#define RBA_REG_SENT_INTENx_RDI_POS                                        RBA_REG_SENT_UL(1)
#define RBA_REG_SENT_INTENx_RDI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_RBI (RW) */
#define RBA_REG_SENT_INTENx_RBI_POS                                        RBA_REG_SENT_UL(2)
#define RBA_REG_SENT_INTENx_RBI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_TDI (RW) */
#define RBA_REG_SENT_INTENx_TDI_POS                                        RBA_REG_SENT_UL(3)
#define RBA_REG_SENT_INTENx_TDI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_TBI (RW) */
#define RBA_REG_SENT_INTENx_TBI_POS                                        RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_INTENx_TBI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_FRI (RW) */
#define RBA_REG_SENT_INTENx_FRI_POS                                        RBA_REG_SENT_UL(5)
#define RBA_REG_SENT_INTENx_FRI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_FDI (RW) */
#define RBA_REG_SENT_INTENx_FDI_POS                                        RBA_REG_SENT_UL(6)
#define RBA_REG_SENT_INTENx_FDI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_NNI (RW) */
#define RBA_REG_SENT_INTENx_NNI_POS                                        RBA_REG_SENT_UL(7)
#define RBA_REG_SENT_INTENx_NNI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_NVI (RW) */
#define RBA_REG_SENT_INTENx_NVI_POS                                        RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_INTENx_NVI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_CRCI (RW) */
#define RBA_REG_SENT_INTENx_CRCI_POS                                       RBA_REG_SENT_UL(9)
#define RBA_REG_SENT_INTENx_CRCI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_WSI (RW) */
#define RBA_REG_SENT_INTENx_WSI_POS                                        RBA_REG_SENT_UL(10)
#define RBA_REG_SENT_INTENx_WSI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_SDI (RW) */
#define RBA_REG_SENT_INTENx_SDI_POS                                        RBA_REG_SENT_UL(11)
#define RBA_REG_SENT_INTENx_SDI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_SCRI (RW) */
#define RBA_REG_SENT_INTENx_SCRI_POS                                       RBA_REG_SENT_UL(12)
#define RBA_REG_SENT_INTENx_SCRI_LEN                                       RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INTENx_WDI (RW) */
#define RBA_REG_SENT_INTENx_WDI_POS                                        RBA_REG_SENT_UL(13)
#define RBA_REG_SENT_INTENx_WDI_LEN                                        RBA_REG_SENT_UL(1)

/* RBA_REG_SENT_INPx_RSI (RW) */
#define RBA_REG_SENT_INPx_RSI_POS                                          RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_INPx_RSI_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_INPx_RDI (RW) */
#define RBA_REG_SENT_INPx_RDI_POS                                          RBA_REG_SENT_UL(4)
#define RBA_REG_SENT_INPx_RDI_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_INPx_RBI (RW) */
#define RBA_REG_SENT_INPx_RBI_POS                                          RBA_REG_SENT_UL(8)
#define RBA_REG_SENT_INPx_RBI_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_INPx_TDI (RW) */
#define RBA_REG_SENT_INPx_TDI_POS                                          RBA_REG_SENT_UL(12)
#define RBA_REG_SENT_INPx_TDI_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_INPx_TBI (RW) */
#define RBA_REG_SENT_INPx_TBI_POS                                          RBA_REG_SENT_UL(16)
#define RBA_REG_SENT_INPx_TBI_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_INPx_ERRI (RW) */
#define RBA_REG_SENT_INPx_ERRI_POS                                         RBA_REG_SENT_UL(20)
#define RBA_REG_SENT_INPx_ERRI_LEN                                         RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_INPx_SDI (RW) */
#define RBA_REG_SENT_INPx_SDI_POS                                          RBA_REG_SENT_UL(24)
#define RBA_REG_SENT_INPx_SDI_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_INPx_WDI (RW) */
#define RBA_REG_SENT_INPx_WDI_POS                                          RBA_REG_SENT_UL(28)
#define RBA_REG_SENT_INPx_WDI_LEN                                          RBA_REG_SENT_UL(4)

/* RBA_REG_SENT_WDTx_WDLX (RW) */
#define RBA_REG_SENT_WDTx_WDLX_POS                                         RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_WDTx_WDLX_LEN                                         RBA_REG_SENT_UL(16)

/* RBA_REG_SENT_RTSx_LTS (R) */
#define RBA_REG_SENT_RTSx_LTS_POS                                          RBA_REG_SENT_UL(0)
#define RBA_REG_SENT_RTSx_LTS_LEN                                          RBA_REG_SENT_UL(32)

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
