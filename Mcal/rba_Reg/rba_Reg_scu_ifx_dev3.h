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

#ifndef RBA_SCU_IFX_DEV3_H
#define RBA_SCU_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SCU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SCU on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 ID;                                              //[0xF0036008] : Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF003600C...0xF003600F] : reserved space
    volatile uint32 OSCCON;                                          //[0xF0036010] : OSC Control Register
    volatile uint32 PLLSTAT;                                         //[0xF0036014] : PLL Status Register
    volatile uint32 PLLCON0;                                         //[0xF0036018] : PLL Configuration 0 Register
    volatile uint32 PLLCON1;                                         //[0xF003601C] : PLL Configuration 1 Register
    volatile uint32 PLLCON2;                                         //[0xF0036020] : PLL Configuration 2 Register
    volatile uint32 PLLERAYSTAT;                                     //[0xF0036024] : PLL_ERAY Status Register
    volatile uint32 PLLERAYCON0;                                     //[0xF0036028] : PLL_ERAY Configuration 0 Register
    volatile uint32 PLLERAYCON1;                                     //[0xF003602C] : PLL_ERAY Configuration 1 Register
    volatile uint32 CCUCON0;                                         //[0xF0036030] : CCU Clock Control Register 0
    volatile uint32 CCUCON1;                                         //[0xF0036034] : CCU Clock Control Register 1
    volatile uint32 FDR;                                             //[0xF0036038] : Fractional Divider Register
    volatile uint32 EXTCON;                                          //[0xF003603C] : External Clock Control Register
    volatile uint32 CCUCON2;                                         //[0xF0036040] : CCU Clock Control Register 2
    volatile uint32 CCUCON3;                                         //[0xF0036044] : CCU Clock Control Register 3
    volatile uint32 CCUCON4;                                         //[0xF0036048] : CCU Clock Control Register 4
    volatile uint32 CCUCON5;                                         //[0xF003604C] : CCU Clock Control Register 5
    volatile uint32 RSTSTAT;                                         //[0xF0036050] : Reset Status Register
    volatile uint32 RESERVED2[1];                                    //[0xF0036054...0xF0036057] : reserved space
    volatile uint32 RSTCON;                                          //[0xF0036058] : Reset Configuration Register
    volatile uint32 ARSTDIS;                                         //[0xF003605C] : Application Reset Disable Register
    volatile uint32 SWRSTCON;                                        //[0xF0036060] : Software Reset Configuration Register
    volatile uint32 RSTCON2;                                         //[0xF0036064] : Additional Reset Control Register
    volatile uint32 RESERVED3[1];                                    //[0xF0036068...0xF003606B] : reserved space
    volatile uint32 EVRRSTCON;                                       //[0xF003606C] : EVR Hard Reset Control Register
    volatile uint32 ESRCFG0;                                         //[0xF0036070] : ESR0 Input Configuration Register
    volatile uint32 ESRCFG1;                                         //[0xF0036074] : ESR1 Input Configuration Register
    volatile uint32 ESROCFG;                                         //[0xF0036078] : ESR Output Configuration Register
    volatile uint32 SYSCON;                                          //[0xF003607C] : System Control Register
    volatile uint32 RESERVED4[8];                                    //[0xF0036080...0xF003609F] : reserved space
    volatile uint32 IOCR;                                            //[0xF00360A0] : Input/Output Control Register
    volatile uint32 OUT;                                             //[0xF00360A4] : ESR Output Register
    volatile uint32 OMR;                                             //[0xF00360A8] : ESR Output Modification Register
    volatile uint32 IN;                                              //[0xF00360AC] : ESR Input Register
    volatile uint32 EVRSTAT;                                         //[0xF00360B0] : EVR Status Flag Register
    volatile uint32 RESERVED5[1];                                    //[0xF00360B4...0xF00360B7] : reserved space
    volatile uint32 EVR13CON;                                        //[0xF00360B8] : EVR13 Control Register
    volatile uint32 EVR33CON;                                        //[0xF00360BC] : EVR33 Control Register
    volatile uint32 STSTAT;                                          //[0xF00360C0] : Start-up Status Register
    volatile uint32 STCON;                                           //[0xF00360C4] : Start-up Configuration Register
    volatile uint32 PMSWCR0;                                         //[0xF00360C8] : Standby and Wake-up Control Register 0
    volatile uint32 PMSWSTAT;                                        //[0xF00360CC] : Standby and Wake-up Status Flag Register
    volatile uint32 PMSWSTATCLR;                                     //[0xF00360D0] : Standby and Wake-up Status Clear Register
    volatile uint32 PMCSR0;                                          //[0xF00360D4] : Power Management Control and Status Register
    volatile uint32 PMCSR1;                                          //[0xF00360D8] : Power Management Control and Status Register
    volatile uint32 PMCSR2;                                          //[0xF00360DC] : Power Management Control and Status Register
    volatile uint32 DTSSTAT;                                         //[0xF00360E0] : Die Temperature Sensor Status Register
    volatile uint32 DTSCON;                                          //[0xF00360E4] : Die Temperature Sensor Control Register
    volatile uint32 PMSWCR1;                                         //[0xF00360E8] : Standby and Wake-up Control Register 1
    volatile uint32 PMSWCR2;                                         //[0xF00360EC] : Standby and Wake-up Control Register 2
    volatile uint32 WDTSCON0;                                        //[0xF00360F0] : Safety WDT Control Register 0
    volatile uint32 WDTSCON1;                                        //[0xF00360F4] : Safety WDT Control Register 1
    volatile uint32 WDTSSR;                                          //[0xF00360F8] : Safety WDT Status Register
    volatile uint32 EMSR;                                            //[0xF00360FC] : Emergency Stop Register
    volatile uint32 WDTCPU0CON0;                                     //[0xF0036100] : CPU0 WDT Control Register 0
    volatile uint32 WDTCPU0CON1;                                     //[0xF0036104] : CPU0 WDT Control Register 1
    volatile uint32 WDTCPU0SR;                                       //[0xF0036108] : CPU0 WDT Status Register
    volatile uint32 WDTCPU1CON0;                                     //[0xF003610C] : CPU1 WDT Control Register 0
    volatile uint32 WDTCPU1CON1;                                     //[0xF0036110] : CPU1 WDT Control Register 1
    volatile uint32 WDTCPU1SR;                                       //[0xF0036114] : CPU1 WDT Status Register
    volatile uint32 WDTCPU2CON0;                                     //[0xF0036118] : CPU2 WDT Control Register 0
    volatile uint32 WDTCPU2CON1;                                     //[0xF003611C] : CPU2 WDT Control Register 1
    volatile uint32 WDTCPU2SR;                                       //[0xF0036120] : CPU2 WDT Status Register
    volatile uint32 TRAPSTAT;                                        //[0xF0036124] : Trap Status Register
    volatile uint32 TRAPSET;                                         //[0xF0036128] : Trap Set Register
    volatile uint32 TRAPCLR;                                         //[0xF003612C] : Trap Clear Register
    volatile uint32 TRAPDIS;                                         //[0xF0036130] : Trap Disable Register
    volatile uint32 LCLCON0;                                         //[0xF0036134] : LCL CPU0 Control Register
    volatile uint32 LCLCON1;                                         //[0xF0036138] : LCL CPU1 Control Register
    volatile uint32 RESERVED6[1];                                    //[0xF003613C...0xF003613F] : reserved space
    volatile uint32 CHIPID;                                          //[0xF0036140] : Chip Identification Register
    volatile uint32 MANID;                                           //[0xF0036144] : Manufacturer Identification Register
    volatile uint32 RESERVED7[7];                                    //[0xF0036148...0xF0036163] : reserved space
    volatile uint32 LBISTCTRL0;                                      //[0xF0036164] : Logic BIST Control 0 Register
    volatile uint32 LBISTCTRL1;                                      //[0xF0036168] : Logic BIST Control 1 Register
    volatile uint32 RESERVED8[8];                                    //[0xF003616C...0xF003618B] : reserved space
    volatile uint32 PDISC;                                           //[0xF003618C] : Pad Disable Control Register
    volatile uint32 RESERVED9[3];                                    //[0xF0036190...0xF003619B] : reserved space
    volatile uint32 EVRADCSTAT;                                      //[0xF003619C] : EVR ADC Status Register
    volatile uint32 EVRUVMON;                                        //[0xF00361A0] : EVR Under-voltage Configuration Register
    volatile uint32 EVROVMON;                                        //[0xF00361A4] : EVR Over-voltage Configuration Register
    volatile uint32 EVRMONCTRL;                                      //[0xF00361A8] : EVR Monitor Control Register
    volatile uint32 RESERVED10[1];                                   //[0xF00361AC...0xF00361AF] : reserved space
    volatile uint32 EVRSDCTRL1;                                      //[0xF00361B0] : EVR13 SD Control Register 1
    volatile uint32 RESERVED11[11];                                  //[0xF00361B4...0xF00361DF] : reserved space
    volatile uint32 OVCENABLE;                                       //[0xF00361E0] : Overlay Enable Register
    volatile uint32 OVCCON;                                          //[0xF00361E4] : Overlay Control Register
    volatile uint32 RESERVED12[10];                                  //[0xF00361E8...0xF003620F] : reserved space
    volatile uint32 EICR0;                                           //[0xF0036210] : External Input Channel Register 0
    volatile uint32 EICR1;                                           //[0xF0036214] : External Input Channel Register 1
    volatile uint32 EICR2;                                           //[0xF0036218] : External Input Channel Register 2
    volatile uint32 EICR3;                                           //[0xF003621C] : External Input Channel Register 3
    volatile uint32 EIFR;                                            //[0xF0036220] : External Input Flag Register
    volatile uint32 FMR;                                             //0xF0036224] : Flag Modification Register
    volatile uint32 PDRR;                                            //[0xF0036228] : Pattern Detection Result Register
    volatile uint32 IGCR[4];                                         //[0xF003622C...0xF0036238] : Flag Gating Register 0
    volatile uint32 RESERVED13[1];                                   //[0xF003623C...0xF003623F] : reserved space
    volatile uint32 DTSLIM;                                          //[0xF0036240] : Die Temperature Sensor Limit Register
    volatile uint32 RESERVED14[109];                                 //[0xF0036244...0xF00363F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF00363F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00363FC] : Access Enable Register 0
} rba_Reg_SCU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SCU_tst SCU              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SCU_ID_MODREV (r) */
#define RBA_REG_SCU_ID_MODREV_POS                                          RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_ID_MODREV_LEN                                          RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_ID_MODTYPE (r) */
#define RBA_REG_SCU_ID_MODTYPE_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_ID_MODTYPE_LEN                                         RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_ID_MODNUMBER (r) */
#define RBA_REG_SCU_ID_MODNUMBER_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_ID_MODNUMBER_LEN                                       RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_OSCCON_PLLLV (rh) */
#define RBA_REG_SCU_OSCCON_PLLLV_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_OSCCON_PLLLV_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_OSCRES (w) */
#define RBA_REG_SCU_OSCCON_OSCRES_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_OSCCON_OSCRES_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_GAINSEL (rw) */
#define RBA_REG_SCU_OSCCON_GAINSEL_POS                                     RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_OSCCON_GAINSEL_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_OSCCON_MODE (rw) */
#define RBA_REG_SCU_OSCCON_MODE_POS                                        RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_OSCCON_MODE_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_OSCCON_SHBY (rw) */
#define RBA_REG_SCU_OSCCON_SHBY_POS                                        RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_OSCCON_SHBY_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_PLLHV (rh) */
#define RBA_REG_SCU_OSCCON_PLLHV_POS                                       RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_OSCCON_PLLHV_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_X1D (rh) */
#define RBA_REG_SCU_OSCCON_X1D_POS                                         RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_OSCCON_X1D_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_X1DEN (rw) */
#define RBA_REG_SCU_OSCCON_X1DEN_POS                                       RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_OSCCON_X1DEN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_OSCVAL (rw) */
#define RBA_REG_SCU_OSCCON_OSCVAL_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_OSCCON_OSCVAL_LEN                                      RBA_REG_SCU_UL(5)

/* RBA_REG_SCU_OSCCON_APREN (rw) */
#define RBA_REG_SCU_OSCCON_APREN_POS                                       RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_OSCCON_APREN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_CAP0EN (rw) */
#define RBA_REG_SCU_OSCCON_CAP0EN_POS                                      RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_OSCCON_CAP0EN_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_CAP1EN (rw) */
#define RBA_REG_SCU_OSCCON_CAP1EN_POS                                      RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_OSCCON_CAP1EN_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_CAP2EN (rw) */
#define RBA_REG_SCU_OSCCON_CAP2EN_POS                                      RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_OSCCON_CAP2EN_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_CAP3EN (rw) */
#define RBA_REG_SCU_OSCCON_CAP3EN_POS                                      RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_OSCCON_CAP3EN_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_VCOBYST (rh) */
#define RBA_REG_SCU_PLLSTAT_VCOBYST_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLSTAT_VCOBYST_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_PWDSTAT (rh) */
#define RBA_REG_SCU_PLLSTAT_PWDSTAT_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PLLSTAT_PWDSTAT_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_VCOLOCK (rh) */
#define RBA_REG_SCU_PLLSTAT_VCOLOCK_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PLLSTAT_VCOLOCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_FINDIS (rh) */
#define RBA_REG_SCU_PLLSTAT_FINDIS_POS                                     RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PLLSTAT_FINDIS_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_K1RDY (rh) */
#define RBA_REG_SCU_PLLSTAT_K1RDY_POS                                      RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PLLSTAT_K1RDY_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_K2RDY (rh) */
#define RBA_REG_SCU_PLLSTAT_K2RDY_POS                                      RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PLLSTAT_K2RDY_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_BY (rh) */
#define RBA_REG_SCU_PLLSTAT_BY_POS                                         RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PLLSTAT_BY_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_MODRUN (rh) */
#define RBA_REG_SCU_PLLSTAT_MODRUN_POS                                     RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PLLSTAT_MODRUN_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_VCOBYP (rw) */
#define RBA_REG_SCU_PLLCON0_VCOBYP_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLCON0_VCOBYP_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_VCOPWD (rw) */
#define RBA_REG_SCU_PLLCON0_VCOPWD_POS                                     RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PLLCON0_VCOPWD_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_MODEN (rw) */
#define RBA_REG_SCU_PLLCON0_MODEN_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PLLCON0_MODEN_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_CEN (rw) */
#define RBA_REG_SCU_PLLCON0_CEN_POS                                        RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PLLCON0_CEN_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_SETFINDIS (w) */
#define RBA_REG_SCU_PLLCON0_SETFINDIS_POS                                  RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PLLCON0_SETFINDIS_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_CLRFINDIS (w) */
#define RBA_REG_SCU_PLLCON0_CLRFINDIS_POS                                  RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PLLCON0_CLRFINDIS_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_OSCDISCDIS (rw) */
#define RBA_REG_SCU_PLLCON0_OSCDISCDIS_POS                                 RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PLLCON0_OSCDISCDIS_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_NDIV (rw) */
#define RBA_REG_SCU_PLLCON0_NDIV_POS                                       RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_PLLCON0_NDIV_LEN                                       RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_PLLCON0_PLLPWD (rw) */
#define RBA_REG_SCU_PLLCON0_PLLPWD_POS                                     RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_PLLCON0_PLLPWD_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_RESLD (w) */
#define RBA_REG_SCU_PLLCON0_RESLD_POS                                      RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_PLLCON0_RESLD_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_PDIV (rw) */
#define RBA_REG_SCU_PLLCON0_PDIV_POS                                       RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PLLCON0_PDIV_LEN                                       RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_PLLCON1_K2DIV (rw) */
#define RBA_REG_SCU_PLLCON1_K2DIV_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLCON1_K2DIV_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_PLLCON1_K1DIV (rw) */
#define RBA_REG_SCU_PLLCON1_K1DIV_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_PLLCON1_K1DIV_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_PLLCON2_MODAMP (rw) */
#define RBA_REG_SCU_PLLCON2_MODAMP_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLCON2_MODAMP_LEN                                     RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_PLLCON2_MODFREQ (rw) */
#define RBA_REG_SCU_PLLCON2_MODFREQ_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_PLLCON2_MODFREQ_LEN                                    RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_PLLERAYSTAT_VCOBYST (rh) */
#define RBA_REG_SCU_PLLERAYSTAT_VCOBYST_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLERAYSTAT_VCOBYST_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_PWDSTAT (rh) */
#define RBA_REG_SCU_PLLERAYSTAT_PWDSTAT_POS                                RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PLLERAYSTAT_PWDSTAT_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_VCOLOCK (rh) */
#define RBA_REG_SCU_PLLERAYSTAT_VCOLOCK_POS                                RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PLLERAYSTAT_VCOLOCK_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_FINDIS (rh) */
#define RBA_REG_SCU_PLLERAYSTAT_FINDIS_POS                                 RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PLLERAYSTAT_FINDIS_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_K1RDY (rh) */
#define RBA_REG_SCU_PLLERAYSTAT_K1RDY_POS                                  RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PLLERAYSTAT_K1RDY_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_K2RDY (rh) */
#define RBA_REG_SCU_PLLERAYSTAT_K2RDY_POS                                  RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PLLERAYSTAT_K2RDY_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_BY (rh) */
#define RBA_REG_SCU_PLLERAYSTAT_BY_POS                                     RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PLLERAYSTAT_BY_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_VCOBYP (rw) */
#define RBA_REG_SCU_PLLERAYCON0_VCOBYP_POS                                 RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLERAYCON0_VCOBYP_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_VCOPWD (rw) */
#define RBA_REG_SCU_PLLERAYCON0_VCOPWD_POS                                 RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PLLERAYCON0_VCOPWD_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_SETFINDIS (w) */
#define RBA_REG_SCU_PLLERAYCON0_SETFINDIS_POS                              RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PLLERAYCON0_SETFINDIS_LEN                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_CLRFINDIS (w) */
#define RBA_REG_SCU_PLLERAYCON0_CLRFINDIS_POS                              RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PLLERAYCON0_CLRFINDIS_LEN                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_OSCDISCDIS (rw) */
#define RBA_REG_SCU_PLLERAYCON0_OSCDISCDIS_POS                             RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PLLERAYCON0_OSCDISCDIS_LEN                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_NDIV (rw) */
#define RBA_REG_SCU_PLLERAYCON0_NDIV_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_PLLERAYCON0_NDIV_LEN                                   RBA_REG_SCU_UL(5)

/* RBA_REG_SCU_PLLERAYCON0_PLLPWD (rw) */
#define RBA_REG_SCU_PLLERAYCON0_PLLPWD_POS                                 RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_PLLERAYCON0_PLLPWD_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_RESLD (w) */
#define RBA_REG_SCU_PLLERAYCON0_RESLD_POS                                  RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_PLLERAYCON0_RESLD_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_PDIV (rw) */
#define RBA_REG_SCU_PLLERAYCON0_PDIV_POS                                   RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PLLERAYCON0_PDIV_LEN                                   RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_PLLERAYCON1_K2DIV (rw) */
#define RBA_REG_SCU_PLLERAYCON1_K2DIV_POS                                  RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLERAYCON1_K2DIV_LEN                                  RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_PLLERAYCON1_K1DIV (rw) */
#define RBA_REG_SCU_PLLERAYCON1_K1DIV_POS                                  RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_PLLERAYCON1_K1DIV_LEN                                  RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_CCUCON0_CPU0DIV (rw) */
#define RBA_REG_SCU_CCUCON0_CPU0DIV_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON0_CPU0DIV_LEN                                    RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_CPU0FDR (rw) */
#define RBA_REG_SCU_CCUCON0_CPU0FDR_POS                                    RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_CCUCON0_CPU0FDR_LEN                                    RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_SRIDIV (rw) */
#define RBA_REG_SCU_CCUCON0_SRIDIV_POS                                     RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_CCUCON0_SRIDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_SRIFDR (rw) */
#define RBA_REG_SCU_CCUCON0_SRIFDR_POS                                     RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_CCUCON0_SRIFDR_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_SPBDIV (rw) */
#define RBA_REG_SCU_CCUCON0_SPBDIV_POS                                     RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_CCUCON0_SPBDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_FSI2DIV (rw) */
#define RBA_REG_SCU_CCUCON0_FSI2DIV_POS                                    RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_CCUCON0_FSI2DIV_LEN                                    RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_FSIDIV (rw) */
#define RBA_REG_SCU_CCUCON0_FSIDIV_POS                                     RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_CCUCON0_FSIDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_CLKSEL (rh) */
#define RBA_REG_SCU_CCUCON0_CLKSEL_POS                                     RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_CCUCON0_CLKSEL_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON0_UP (rw) */
#define RBA_REG_SCU_CCUCON0_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON0_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON0_LCK (rh) */
#define RBA_REG_SCU_CCUCON0_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON0_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON1_MAXDIV (rw) */
#define RBA_REG_SCU_CCUCON1_MAXDIV_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON1_MAXDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_ERAYDIV (rw) */
#define RBA_REG_SCU_CCUCON1_ERAYDIV_POS                                    RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_CCUCON1_ERAYDIV_LEN                                    RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_STMDIV (rw) */
#define RBA_REG_SCU_CCUCON1_STMDIV_POS                                     RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_CCUCON1_STMDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_GTMDIV (rw) */
#define RBA_REG_SCU_CCUCON1_GTMDIV_POS                                     RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_CCUCON1_GTMDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_ETHDIV (rw) */
#define RBA_REG_SCU_CCUCON1_ETHDIV_POS                                     RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_CCUCON1_ETHDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_INSEL (rw) */
#define RBA_REG_SCU_CCUCON1_INSEL_POS                                      RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_CCUCON1_INSEL_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON1_UP (rw) */
#define RBA_REG_SCU_CCUCON1_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON1_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON1_LCK (rh) */
#define RBA_REG_SCU_CCUCON1_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON1_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FDR_STEP (rw) */
#define RBA_REG_SCU_FDR_STEP_POS                                           RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_FDR_STEP_LEN                                           RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_FDR_DM (rw) */
#define RBA_REG_SCU_FDR_DM_POS                                             RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_FDR_DM_LEN                                             RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_FDR_RESULT (rh) */
#define RBA_REG_SCU_FDR_RESULT_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_FDR_RESULT_LEN                                         RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_FDR_DISCLK (rwh) */
#define RBA_REG_SCU_FDR_DISCLK_POS                                         RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_FDR_DISCLK_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EXTCON_EN0 (rwh) */
#define RBA_REG_SCU_EXTCON_EN0_POS                                         RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EXTCON_EN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EXTCON_SEL0 (rwh) */
#define RBA_REG_SCU_EXTCON_SEL0_POS                                        RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_EXTCON_SEL0_LEN                                        RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EXTCON_EN1 (rwh) */
#define RBA_REG_SCU_EXTCON_EN1_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EXTCON_EN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EXTCON_NSEL (rwh) */
#define RBA_REG_SCU_EXTCON_NSEL_POS                                        RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_EXTCON_NSEL_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EXTCON_SEL1 (rwh) */
#define RBA_REG_SCU_EXTCON_SEL1_POS                                        RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_EXTCON_SEL1_LEN                                        RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EXTCON_DIV1 (rw) */
#define RBA_REG_SCU_EXTCON_DIV1_POS                                        RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EXTCON_DIV1_LEN                                        RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_CCUCON2_BBBDIV (rw) */
#define RBA_REG_SCU_CCUCON2_BBBDIV_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON2_BBBDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON2_REFCLKDIV (rw) */
#define RBA_REG_SCU_CCUCON2_REFCLKDIV_POS                                  RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_CCUCON2_REFCLKDIV_LEN                                  RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON2_MCDSDIV (rw) */
#define RBA_REG_SCU_CCUCON2_MCDSDIV_POS                                    RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_CCUCON2_MCDSDIV_LEN                                    RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON2_UP (rw) */
#define RBA_REG_SCU_CCUCON2_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON2_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON2_LCK (rh) */
#define RBA_REG_SCU_CCUCON2_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON2_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_ESR0 (rh) */
#define RBA_REG_SCU_RSTSTAT_ESR0_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_RSTSTAT_ESR0_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_ESR1 (rh) */
#define RBA_REG_SCU_RSTSTAT_ESR1_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_RSTSTAT_ESR1_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_SMU (rh) */
#define RBA_REG_SCU_RSTSTAT_SMU_POS                                        RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_RSTSTAT_SMU_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_SW (rh) */
#define RBA_REG_SCU_RSTSTAT_SW_POS                                         RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_RSTSTAT_SW_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_STM0 (rh) */
#define RBA_REG_SCU_RSTSTAT_STM0_POS                                       RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_RSTSTAT_STM0_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_STM1 (rh) */
#define RBA_REG_SCU_RSTSTAT_STM1_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_RSTSTAT_STM1_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_STM2 (rh) */
#define RBA_REG_SCU_RSTSTAT_STM2_POS                                       RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_RSTSTAT_STM2_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_PORST (rh) */
#define RBA_REG_SCU_RSTSTAT_PORST_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_RSTSTAT_PORST_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_CB0 (rh) */
#define RBA_REG_SCU_RSTSTAT_CB0_POS                                        RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_RSTSTAT_CB0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_CB1 (rh) */
#define RBA_REG_SCU_RSTSTAT_CB1_POS                                        RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_RSTSTAT_CB1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_CB3 (rh) */
#define RBA_REG_SCU_RSTSTAT_CB3_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_RSTSTAT_CB3_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_TP (rh) */
#define RBA_REG_SCU_RSTSTAT_TP_POS                                         RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_RSTSTAT_TP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_TCU (r) */
#define RBA_REG_SCU_RSTSTAT_TCU_POS                                        RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_RSTSTAT_TCU_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_EVR13 (rh) */
#define RBA_REG_SCU_RSTSTAT_EVR13_POS                                      RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_RSTSTAT_EVR13_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_EVR33 (rh) */
#define RBA_REG_SCU_RSTSTAT_EVR33_POS                                      RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_RSTSTAT_EVR33_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_SWD (rh) */
#define RBA_REG_SCU_RSTSTAT_SWD_POS                                        RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_RSTSTAT_SWD_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_HSMS (rh) */
#define RBA_REG_SCU_RSTSTAT_HSMS_POS                                       RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_RSTSTAT_HSMS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_HSMA (rh) */
#define RBA_REG_SCU_RSTSTAT_HSMA_POS                                       RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_RSTSTAT_HSMA_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_STBYR (rh) */
#define RBA_REG_SCU_RSTSTAT_STBYR_POS                                      RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_RSTSTAT_STBYR_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTCON_ESR0 (rw) */
#define RBA_REG_SCU_RSTCON_ESR0_POS                                        RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_RSTCON_ESR0_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_ESR1 (rw) */
#define RBA_REG_SCU_RSTCON_ESR1_POS                                        RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_RSTCON_ESR1_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_SMU (rw) */
#define RBA_REG_SCU_RSTCON_SMU_POS                                         RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_RSTCON_SMU_LEN                                         RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_SW (rw) */
#define RBA_REG_SCU_RSTCON_SW_POS                                          RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_RSTCON_SW_LEN                                          RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_STM0 (rw) */
#define RBA_REG_SCU_RSTCON_STM0_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_RSTCON_STM0_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_STM1 (rw) */
#define RBA_REG_SCU_RSTCON_STM1_POS                                        RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_RSTCON_STM1_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_STM2 (rw) */
#define RBA_REG_SCU_RSTCON_STM2_POS                                        RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_RSTCON_STM2_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_ARSTDIS_STM0DIS (rw) */
#define RBA_REG_SCU_ARSTDIS_STM0DIS_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_ARSTDIS_STM0DIS_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ARSTDIS_STM1DIS (rw) */
#define RBA_REG_SCU_ARSTDIS_STM1DIS_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_ARSTDIS_STM1DIS_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ARSTDIS_STM2DIS (rw) */
#define RBA_REG_SCU_ARSTDIS_STM2DIS_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_ARSTDIS_STM2DIS_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SWRSTCON_SWBOOT (rw) */
#define RBA_REG_SCU_SWRSTCON_SWBOOT_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_SWRSTCON_SWBOOT_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SWRSTCON_SWRSTREQ (w) */
#define RBA_REG_SCU_SWRSTCON_SWRSTREQ_POS                                  RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_SWRSTCON_SWRSTREQ_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SWRSTCON_SWCFG (rw) */
#define RBA_REG_SCU_SWRSTCON_SWCFG_POS                                     RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_SWRSTCON_SWCFG_LEN                                     RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_RSTCON2_FRTO (rw) */
#define RBA_REG_SCU_RSTCON2_FRTO_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_RSTCON2_FRTO_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTCON2_CLRC (w) */
#define RBA_REG_SCU_RSTCON2_CLRC_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_RSTCON2_CLRC_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTCON2_FLSS (rh) */
#define RBA_REG_SCU_RSTCON2_FLSS_POS                                       RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_RSTCON2_FLSS_LEN                                       RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON2_CSS (rh) */
#define RBA_REG_SCU_RSTCON2_CSS_POS                                        RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_RSTCON2_CSS_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_RSTCON2_MCDSSS (rh) */
#define RBA_REG_SCU_RSTCON2_MCDSSS_POS                                     RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_RSTCON2_MCDSSS_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTCON2_USRINFO (rw) */
#define RBA_REG_SCU_RSTCON2_USRINFO_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_RSTCON2_USRINFO_LEN                                    RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_EVRRSTCON_RST13TRIM (rw) */
#define RBA_REG_SCU_EVRRSTCON_RST13TRIM_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRRSTCON_RST13TRIM_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRRSTCON_RST33TRIM (rw) */
#define RBA_REG_SCU_EVRRSTCON_RST33TRIM_POS                                RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRRSTCON_RST33TRIM_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRRSTCON_RSTSWDTRIM (rw) */
#define RBA_REG_SCU_EVRRSTCON_RSTSWDTRIM_POS                               RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRRSTCON_RSTSWDTRIM_LEN                               RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRRSTCON_RST13OFF (rw) */
#define RBA_REG_SCU_EVRRSTCON_RST13OFF_POS                                 RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EVRRSTCON_RST13OFF_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_BPRST13OFF (w) */
#define RBA_REG_SCU_EVRRSTCON_BPRST13OFF_POS                               RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_EVRRSTCON_BPRST13OFF_LEN                               RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_RST33OFF (rw) */
#define RBA_REG_SCU_EVRRSTCON_RST33OFF_POS                                 RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EVRRSTCON_RST33OFF_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_BPRST33OFF (w) */
#define RBA_REG_SCU_EVRRSTCON_BPRST33OFF_POS                               RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EVRRSTCON_BPRST33OFF_LEN                               RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_RSTSWDOFF (rw) */
#define RBA_REG_SCU_EVRRSTCON_RSTSWDOFF_POS                                RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EVRRSTCON_RSTSWDOFF_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_BPRSTSWDOFF (w) */
#define RBA_REG_SCU_EVRRSTCON_BPRSTSWDOFF_POS                              RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_EVRRSTCON_BPRSTSWDOFF_LEN                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_SLCK (rwh) */
#define RBA_REG_SCU_EVRRSTCON_SLCK_POS                                     RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVRRSTCON_SLCK_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_LCK (rh) */
#define RBA_REG_SCU_EVRRSTCON_LCK_POS                                      RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRRSTCON_LCK_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ESRCFG0_DFEN (rw) */
#define RBA_REG_SCU_ESRCFG0_DFEN_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_ESRCFG0_DFEN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ESRCFG0_EDCON (rw) */
#define RBA_REG_SCU_ESRCFG0_EDCON_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_ESRCFG0_EDCON_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_ESRCFG0_LCK (rh) */
#define RBA_REG_SCU_ESRCFG0_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_ESRCFG0_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ESRCFG1_DFEN (rw) */
#define RBA_REG_SCU_ESRCFG1_DFEN_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_ESRCFG1_DFEN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ESRCFG1_EDCON (rw) */
#define RBA_REG_SCU_ESRCFG1_EDCON_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_ESRCFG1_EDCON_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_ESRCFG1_LCK (rh) */
#define RBA_REG_SCU_ESRCFG1_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_ESRCFG1_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ESROCFG_ARI (rh) */
#define RBA_REG_SCU_ESROCFG_ARI_POS                                        RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_ESROCFG_ARI_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ESROCFG_ARC (w) */
#define RBA_REG_SCU_ESROCFG_ARC_POS                                        RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_ESROCFG_ARC_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SYSCON_CCTRIG0 (rw) */
#define RBA_REG_SCU_SYSCON_CCTRIG0_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_SYSCON_CCTRIG0_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SYSCON_CCTRIG1 (rw) */
#define RBA_REG_SCU_SYSCON_CCTRIG1_POS                                     RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_SYSCON_CCTRIG1_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SYSCON_RAMINTM (w) */
#define RBA_REG_SCU_SYSCON_RAMINTM_POS                                     RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_SYSCON_RAMINTM_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_SYSCON_SETLUDIS (w) */
#define RBA_REG_SCU_SYSCON_SETLUDIS_POS                                    RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_SYSCON_SETLUDIS_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SYSCON_DATM (rw) */
#define RBA_REG_SCU_SYSCON_DATM_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_SYSCON_DATM_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IOCR_PC0 (rw) */
#define RBA_REG_SCU_IOCR_PC0_POS                                           RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_IOCR_PC0_LEN                                           RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_IOCR_PC1 (rw) */
#define RBA_REG_SCU_IOCR_PC1_POS                                           RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_IOCR_PC1_LEN                                           RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_OUT_P0 (rwh) */
#define RBA_REG_SCU_OUT_P0_POS                                             RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_OUT_P0_LEN                                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OUT_P1 (rwh) */
#define RBA_REG_SCU_OUT_P1_POS                                             RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_OUT_P1_LEN                                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OMR_PS0 (w) */
#define RBA_REG_SCU_OMR_PS0_POS                                            RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_OMR_PS0_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OMR_PS1 (w) */
#define RBA_REG_SCU_OMR_PS1_POS                                            RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_OMR_PS1_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OMR_PCL0 (w) */
#define RBA_REG_SCU_OMR_PCL0_POS                                           RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_OMR_PCL0_LEN                                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OMR_PCL1 (w) */
#define RBA_REG_SCU_OMR_PCL1_POS                                           RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_OMR_PCL1_LEN                                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IN_P0 (rh) */
#define RBA_REG_SCU_IN_P0_POS                                              RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_IN_P0_LEN                                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IN_P1 (rh) */
#define RBA_REG_SCU_IN_P1_POS                                              RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_IN_P1_LEN                                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_EVR13 (rh) */
#define RBA_REG_SCU_EVRSTAT_EVR13_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSTAT_EVR13_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_OV13 (rh) */
#define RBA_REG_SCU_EVRSTAT_OV13_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_EVRSTAT_OV13_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_EVR33 (rh) */
#define RBA_REG_SCU_EVRSTAT_EVR33_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_EVRSTAT_EVR33_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_OV33 (rh) */
#define RBA_REG_SCU_EVRSTAT_OV33_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_EVRSTAT_OV33_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_OVSWD (rh) */
#define RBA_REG_SCU_EVRSTAT_OVSWD_POS                                      RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EVRSTAT_OVSWD_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_UV13 (rh) */
#define RBA_REG_SCU_EVRSTAT_UV13_POS                                       RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_EVRSTAT_UV13_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_UV33 (rh) */
#define RBA_REG_SCU_EVRSTAT_UV33_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_EVRSTAT_UV33_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_UVSWD (rh) */
#define RBA_REG_SCU_EVRSTAT_UVSWD_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_EVRSTAT_UVSWD_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_EXTPASS13 (rh) */
#define RBA_REG_SCU_EVRSTAT_EXTPASS13_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSTAT_EXTPASS13_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_EXTPASS33 (rh) */
#define RBA_REG_SCU_EVRSTAT_EXTPASS33_POS                                  RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_EVRSTAT_EXTPASS33_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_BGPROK (rh) */
#define RBA_REG_SCU_EVRSTAT_BGPROK_POS                                     RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EVRSTAT_BGPROK_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR13CON_KP (rw) */
#define RBA_REG_SCU_EVR13CON_KP_POS                                        RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVR13CON_KP_LEN                                        RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR13CON_KI (rw) */
#define RBA_REG_SCU_EVR13CON_KI_POS                                        RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EVR13CON_KI_LEN                                        RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR13CON_KD (rw) */
#define RBA_REG_SCU_EVR13CON_KD_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVR13CON_KD_LEN                                        RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR13CON_KPE (rw) */
#define RBA_REG_SCU_EVR13CON_KPE_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVR13CON_KPE_LEN                                       RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR13CON_KIE (rw) */
#define RBA_REG_SCU_EVR13CON_KIE_POS                                       RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EVR13CON_KIE_LEN                                       RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR13CON_KDE (rw) */
#define RBA_REG_SCU_EVR13CON_KDE_POS                                       RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EVR13CON_KDE_LEN                                       RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR13CON_EVR13OFF (rw) */
#define RBA_REG_SCU_EVR13CON_EVR13OFF_POS                                  RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EVR13CON_EVR13OFF_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR13CON_BPEVR13OFF (w) */
#define RBA_REG_SCU_EVR13CON_BPEVR13OFF_POS                                RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_EVR13CON_BPEVR13OFF_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR13CON_CTRL (rw) */
#define RBA_REG_SCU_EVR13CON_CTRL_POS                                      RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EVR13CON_CTRL_LEN                                      RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR13CON_LCK (rh) */
#define RBA_REG_SCU_EVR13CON_LCK_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVR13CON_LCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR33CON_KP (rw) */
#define RBA_REG_SCU_EVR33CON_KP_POS                                        RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVR33CON_KP_LEN                                        RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR33CON_KI (rw) */
#define RBA_REG_SCU_EVR33CON_KI_POS                                        RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EVR33CON_KI_LEN                                        RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR33CON_KD (rw) */
#define RBA_REG_SCU_EVR33CON_KD_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVR33CON_KD_LEN                                        RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR33CON_KPE (rw) */
#define RBA_REG_SCU_EVR33CON_KPE_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVR33CON_KPE_LEN                                       RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR33CON_KIE (rw) */
#define RBA_REG_SCU_EVR33CON_KIE_POS                                       RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EVR33CON_KIE_LEN                                       RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR33CON_KDE (rw) */
#define RBA_REG_SCU_EVR33CON_KDE_POS                                       RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EVR33CON_KDE_LEN                                       RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR33CON_EVR33OFF (rw) */
#define RBA_REG_SCU_EVR33CON_EVR33OFF_POS                                  RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EVR33CON_EVR33OFF_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR33CON_BPEVR33OFF (w) */
#define RBA_REG_SCU_EVR33CON_BPEVR33OFF_POS                                RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_EVR33CON_BPEVR33OFF_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR33CON_CTRL (rw) */
#define RBA_REG_SCU_EVR33CON_CTRL_POS                                      RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EVR33CON_CTRL_LEN                                      RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVR33CON_LCK (rh) */
#define RBA_REG_SCU_EVR33CON_LCK_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVR33CON_LCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_HWCFG (rh) */
#define RBA_REG_SCU_STSTAT_HWCFG_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_STSTAT_HWCFG_LEN                                       RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_STSTAT_MODE (rh) */
#define RBA_REG_SCU_STSTAT_MODE_POS                                        RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_STSTAT_MODE_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_FCBAE (rh) */
#define RBA_REG_SCU_STSTAT_FCBAE_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_STSTAT_FCBAE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_LUDIS (rh) */
#define RBA_REG_SCU_STSTAT_LUDIS_POS                                       RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_STSTAT_LUDIS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_TRSTL (rh) */
#define RBA_REG_SCU_STSTAT_TRSTL_POS                                       RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_STSTAT_TRSTL_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_SPDEN (rh) */
#define RBA_REG_SCU_STSTAT_SPDEN_POS                                       RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_STSTAT_SPDEN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_OTPOFF (rh) */
#define RBA_REG_SCU_STSTAT_OTPOFF_POS                                      RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_STSTAT_OTPOFF_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_FSIOFF (rh) */
#define RBA_REG_SCU_STSTAT_FSIOFF_POS                                      RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_STSTAT_FSIOFF_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_STPOVREQ (rh) */
#define RBA_REG_SCU_STSTAT_STPOVREQ_POS                                    RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_STSTAT_STPOVREQ_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_RAMINT (rh) */
#define RBA_REG_SCU_STSTAT_RAMINT_POS                                      RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_STSTAT_RAMINT_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STCON_HWCFG (w) */
#define RBA_REG_SCU_STCON_HWCFG_POS                                        RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_STCON_HWCFG_LEN                                        RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_STCON_SFCBAE (w) */
#define RBA_REG_SCU_STCON_SFCBAE_POS                                       RBA_REG_SCU_UL(13)
#define RBA_REG_SCU_STCON_SFCBAE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STCON_CFCBAE (w) */
#define RBA_REG_SCU_STCON_CFCBAE_POS                                       RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_STCON_CFCBAE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STCON_STP (rwh) */
#define RBA_REG_SCU_STCON_STP_POS                                          RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_STCON_STP_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_ESR0WKEN (rw) */
#define RBA_REG_SCU_PMSWCR0_ESR0WKEN_POS                                   RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PMSWCR0_ESR0WKEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_ESR1WKEN (rw) */
#define RBA_REG_SCU_PMSWCR0_ESR1WKEN_POS                                   RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PMSWCR0_ESR1WKEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PINAWKEN (rw) */
#define RBA_REG_SCU_PMSWCR0_PINAWKEN_POS                                   RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMSWCR0_PINAWKEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PINBWKEN (rw) */
#define RBA_REG_SCU_PMSWCR0_PINBWKEN_POS                                   RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PMSWCR0_PINBWKEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_ESR0DFEN (rw) */
#define RBA_REG_SCU_PMSWCR0_ESR0DFEN_POS                                   RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PMSWCR0_ESR0DFEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_ESR0EDCON (rw) */
#define RBA_REG_SCU_PMSWCR0_ESR0EDCON_POS                                  RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PMSWCR0_ESR0EDCON_LEN                                  RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWCR0_ESR1DFEN (rw) */
#define RBA_REG_SCU_PMSWCR0_ESR1DFEN_POS                                   RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PMSWCR0_ESR1DFEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_ESR1EDCON (rw) */
#define RBA_REG_SCU_PMSWCR0_ESR1EDCON_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMSWCR0_ESR1EDCON_LEN                                  RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWCR0_PINADFEN (rw) */
#define RBA_REG_SCU_PMSWCR0_PINADFEN_POS                                   RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_PMSWCR0_PINADFEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PINAEDCON (rw) */
#define RBA_REG_SCU_PMSWCR0_PINAEDCON_POS                                  RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_PMSWCR0_PINAEDCON_LEN                                  RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWCR0_PINBDFEN (rw) */
#define RBA_REG_SCU_PMSWCR0_PINBDFEN_POS                                   RBA_REG_SCU_UL(13)
#define RBA_REG_SCU_PMSWCR0_PINBDFEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PINBEDCON (rw) */
#define RBA_REG_SCU_PMSWCR0_PINBEDCON_POS                                  RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_PMSWCR0_PINBEDCON_LEN                                  RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWCR0_STBYRAMSEL (rw) */
#define RBA_REG_SCU_PMSWCR0_STBYRAMSEL_POS                                 RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_PMSWCR0_STBYRAMSEL_LEN                                 RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWCR0_TRISTEN (rw) */
#define RBA_REG_SCU_PMSWCR0_TRISTEN_POS                                    RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_PMSWCR0_TRISTEN_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_TRISTREQ (rw) */
#define RBA_REG_SCU_PMSWCR0_TRISTREQ_POS                                   RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_PMSWCR0_TRISTREQ_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PORSTDF (rw) */
#define RBA_REG_SCU_PMSWCR0_PORSTDF_POS                                    RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_PMSWCR0_PORSTDF_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PORSTWKP (rw) */
#define RBA_REG_SCU_PMSWCR0_PORSTWKP_POS                                   RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PMSWCR0_PORSTWKP_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_DCDCSYNC (rw) */
#define RBA_REG_SCU_PMSWCR0_DCDCSYNC_POS                                   RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_PMSWCR0_DCDCSYNC_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_LCK (rh) */
#define RBA_REG_SCU_PMSWCR0_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_PMSWCR0_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_ESR0WKP (rh) */
#define RBA_REG_SCU_PMSWSTAT_ESR0WKP_POS                                   RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PMSWSTAT_ESR0WKP_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_ESR0OVRUN (rh) */
#define RBA_REG_SCU_PMSWSTAT_ESR0OVRUN_POS                                 RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PMSWSTAT_ESR0OVRUN_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_ESR1WKP (rh) */
#define RBA_REG_SCU_PMSWSTAT_ESR1WKP_POS                                   RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMSWSTAT_ESR1WKP_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_ESR1OVRUN (rh) */
#define RBA_REG_SCU_PMSWSTAT_ESR1OVRUN_POS                                 RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PMSWSTAT_ESR1OVRUN_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PINAWKP (rh) */
#define RBA_REG_SCU_PMSWSTAT_PINAWKP_POS                                   RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PMSWSTAT_PINAWKP_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PINAOVRUN (rh) */
#define RBA_REG_SCU_PMSWSTAT_PINAOVRUN_POS                                 RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PMSWSTAT_PINAOVRUN_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PINBWKP (rh) */
#define RBA_REG_SCU_PMSWSTAT_PINBWKP_POS                                   RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PMSWSTAT_PINBWKP_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PINBOVRUN (rh) */
#define RBA_REG_SCU_PMSWSTAT_PINBOVRUN_POS                                 RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PMSWSTAT_PINBOVRUN_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PORSTWKP (rh) */
#define RBA_REG_SCU_PMSWSTAT_PORSTWKP_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMSWSTAT_PORSTWKP_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PORSTDF (rh) */
#define RBA_REG_SCU_PMSWSTAT_PORSTDF_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_PMSWSTAT_PORSTDF_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_HWCFGEVR (rh) */
#define RBA_REG_SCU_PMSWSTAT_HWCFGEVR_POS                                  RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_PMSWSTAT_HWCFGEVR_LEN                                  RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMSWSTAT_STBYRAM (rh) */
#define RBA_REG_SCU_PMSWSTAT_STBYRAM_POS                                   RBA_REG_SCU_UL(13)
#define RBA_REG_SCU_PMSWSTAT_STBYRAM_LEN                                   RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWSTAT_TRIST (rh) */
#define RBA_REG_SCU_PMSWSTAT_TRIST_POS                                     RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_PMSWSTAT_TRIST_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_SPARE0 (rh) */
#define RBA_REG_SCU_PMSWSTAT_SPARE0_POS                                    RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_PMSWSTAT_SPARE0_LEN                                    RBA_REG_SCU_UL(5)

/* RBA_REG_SCU_PMSWSTATCLR_ESR0WKPCLR (w) */
#define RBA_REG_SCU_PMSWSTATCLR_ESR0WKPCLR_POS                             RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PMSWSTATCLR_ESR0WKPCLR_LEN                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_ESR0OVRUNCLR (w) */
#define RBA_REG_SCU_PMSWSTATCLR_ESR0OVRUNCLR_POS                           RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PMSWSTATCLR_ESR0OVRUNCLR_LEN                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_ESR1WKPCLR (w) */
#define RBA_REG_SCU_PMSWSTATCLR_ESR1WKPCLR_POS                             RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMSWSTATCLR_ESR1WKPCLR_LEN                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_ESR1OVRUNCLR (w) */
#define RBA_REG_SCU_PMSWSTATCLR_ESR1OVRUNCLR_POS                           RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PMSWSTATCLR_ESR1OVRUNCLR_LEN                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_PINAWKPCLR (w) */
#define RBA_REG_SCU_PMSWSTATCLR_PINAWKPCLR_POS                             RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PMSWSTATCLR_PINAWKPCLR_LEN                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_PINAOVRUNCLR (w) */
#define RBA_REG_SCU_PMSWSTATCLR_PINAOVRUNCLR_POS                           RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PMSWSTATCLR_PINAOVRUNCLR_LEN                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_PINBWKPCLR (w) */
#define RBA_REG_SCU_PMSWSTATCLR_PINBWKPCLR_POS                             RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PMSWSTATCLR_PINBWKPCLR_LEN                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_PINBOVRUNCLR (w) */
#define RBA_REG_SCU_PMSWSTATCLR_PINBOVRUNCLR_POS                           RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PMSWSTATCLR_PINBOVRUNCLR_LEN                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_SPARECLR (w) */
#define RBA_REG_SCU_PMSWSTATCLR_SPARECLR_POS                               RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_PMSWSTATCLR_SPARECLR_LEN                               RBA_REG_SCU_UL(5)

/* RBA_REG_SCU_PMCSR0_REQSLP (rwh) */
#define RBA_REG_SCU_PMCSR0_REQSLP_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PMCSR0_REQSLP_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMCSR0_SMUSLP (rwh) */
#define RBA_REG_SCU_PMCSR0_SMUSLP_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMCSR0_SMUSLP_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMCSR0_RSTSLP (rwh) */
#define RBA_REG_SCU_PMCSR0_RSTSLP_POS                                      RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PMCSR0_RSTSLP_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMCSR0_PMST (rh) */
#define RBA_REG_SCU_PMCSR0_PMST_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMCSR0_PMST_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMCSR1_REQSLP (rwh) */
#define RBA_REG_SCU_PMCSR1_REQSLP_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PMCSR1_REQSLP_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMCSR1_SMUSLP (rwh) */
#define RBA_REG_SCU_PMCSR1_SMUSLP_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMCSR1_SMUSLP_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMCSR1_RSTSLP (rwh) */
#define RBA_REG_SCU_PMCSR1_RSTSLP_POS                                      RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PMCSR1_RSTSLP_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMCSR1_PMST (rh) */
#define RBA_REG_SCU_PMCSR1_PMST_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMCSR1_PMST_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMCSR2_REQSLP (rwh) */
#define RBA_REG_SCU_PMCSR2_REQSLP_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PMCSR2_REQSLP_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMCSR2_SMUSLP (rwh) */
#define RBA_REG_SCU_PMCSR2_SMUSLP_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMCSR2_SMUSLP_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMCSR2_RSTSLP (rwh) */
#define RBA_REG_SCU_PMCSR2_RSTSLP_POS                                      RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PMCSR2_RSTSLP_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMCSR2_PMST (rh) */
#define RBA_REG_SCU_PMCSR2_PMST_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMCSR2_PMST_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_DTSSTAT_RESULT (rh) */
#define RBA_REG_SCU_DTSSTAT_RESULT_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_DTSSTAT_RESULT_LEN                                     RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_DTSSTAT_RDY (rh) */
#define RBA_REG_SCU_DTSSTAT_RDY_POS                                        RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_DTSSTAT_RDY_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSSTAT_BUSY (rh) */
#define RBA_REG_SCU_DTSSTAT_BUSY_POS                                       RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_DTSSTAT_BUSY_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSCON_PWD (rw) */
#define RBA_REG_SCU_DTSCON_PWD_POS                                         RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_DTSCON_PWD_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSCON_START (w) */
#define RBA_REG_SCU_DTSCON_START_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_DTSCON_START_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSCON_OFFSET (rw) */
#define RBA_REG_SCU_DTSCON_OFFSET_POS                                      RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_DTSCON_OFFSET_LEN                                      RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_DTSCON_GAIN (rw) */
#define RBA_REG_SCU_DTSCON_GAIN_POS                                        RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_DTSCON_GAIN_LEN                                        RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_DTSCON_REFTRIM (rw) */
#define RBA_REG_SCU_DTSCON_REFTRIM_POS                                     RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_DTSCON_REFTRIM_LEN                                     RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_DTSCON_BGTRIM (rw) */
#define RBA_REG_SCU_DTSCON_BGTRIM_POS                                      RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_DTSCON_BGTRIM_LEN                                      RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_DTSCON_LCK (rw) */
#define RBA_REG_SCU_DTSCON_LCK_POS                                         RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_DTSCON_LCK_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR1_CPU0IDLE (w) */
#define RBA_REG_SCU_PMSWCR1_CPU0IDLE_POS                                   RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMSWCR1_CPU0IDLE_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR1_CPU1IDLE (w) */
#define RBA_REG_SCU_PMSWCR1_CPU1IDLE_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_PMSWCR1_CPU1IDLE_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR1_CPU2IDLE (w) */
#define RBA_REG_SCU_PMSWCR1_CPU2IDLE_POS                                   RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_PMSWCR1_CPU2IDLE_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR1_CPUSEL (rw) */
#define RBA_REG_SCU_PMSWCR1_CPUSEL_POS                                     RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PMSWCR1_CPUSEL_LEN                                     RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMSWCR1_LCK (rh) */
#define RBA_REG_SCU_PMSWCR1_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_PMSWCR1_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR2_SCRINT (r) */
#define RBA_REG_SCU_PMSWCR2_SCRINT_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PMSWCR2_SCRINT_LEN                                     RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_PMSWCR2_BUSY (rh) */
#define RBA_REG_SCU_PMSWCR2_BUSY_POS                                       RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMSWCR2_BUSY_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR2_SCRECC (rh) */
#define RBA_REG_SCU_PMSWCR2_SCRECC_POS                                     RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_PMSWCR2_SCRECC_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR2_SCRWDT (rh) */
#define RBA_REG_SCU_PMSWCR2_SCRWDT_POS                                     RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_PMSWCR2_SCRWDT_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR2_SCRRST (rh) */
#define RBA_REG_SCU_PMSWCR2_SCRRST_POS                                     RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_PMSWCR2_SCRRST_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR2_TCINT (rw) */
#define RBA_REG_SCU_PMSWCR2_TCINT_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_PMSWCR2_TCINT_LEN                                      RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_PMSWCR2_TCINTREQ (rw) */
#define RBA_REG_SCU_PMSWCR2_TCINTREQ_POS                                   RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PMSWCR2_TCINTREQ_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR2_SMURST (rh) */
#define RBA_REG_SCU_PMSWCR2_SMURST_POS                                     RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_PMSWCR2_SMURST_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR2_RST (rh) */
#define RBA_REG_SCU_PMSWCR2_RST_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_PMSWCR2_RST_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR2_LCK (rh) */
#define RBA_REG_SCU_PMSWCR2_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_PMSWCR2_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON0_ENDINIT (rwh) */
#define RBA_REG_SCU_WDTSCON0_ENDINIT_POS                                   RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTSCON0_ENDINIT_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON0_LCK (rwh) */
#define RBA_REG_SCU_WDTSCON0_LCK_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTSCON0_LCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON0_PW (rwh) */
#define RBA_REG_SCU_WDTSCON0_PW_POS                                        RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTSCON0_PW_LEN                                        RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_WDTSCON0_REL (rw) */
#define RBA_REG_SCU_WDTSCON0_REL_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTSCON0_REL_LEN                                       RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTSCON1_CLRIRF (rwh) */
#define RBA_REG_SCU_WDTSCON1_CLRIRF_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTSCON1_CLRIRF_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_IR1 (rw) */
#define RBA_REG_SCU_WDTSCON1_IR1_POS                                       RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTSCON1_IR1_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_IR0 (rw) */
#define RBA_REG_SCU_WDTSCON1_IR0_POS                                       RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTSCON1_IR0_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_DR (rw) */
#define RBA_REG_SCU_WDTSCON1_DR_POS                                        RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTSCON1_DR_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_UR (rw) */
#define RBA_REG_SCU_WDTSCON1_UR_POS                                        RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTSCON1_UR_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_PAR (rw) */
#define RBA_REG_SCU_WDTSCON1_PAR_POS                                       RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTSCON1_PAR_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_TCR (rw) */
#define RBA_REG_SCU_WDTSCON1_TCR_POS                                       RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTSCON1_TCR_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_TCTR (rh) */
#define RBA_REG_SCU_WDTSCON1_TCTR_POS                                      RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTSCON1_TCTR_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTSSR_AE (rh) */
#define RBA_REG_SCU_WDTSSR_AE_POS                                          RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTSSR_AE_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_OE (rh) */
#define RBA_REG_SCU_WDTSSR_OE_POS                                          RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTSSR_OE_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_IS1 (rh) */
#define RBA_REG_SCU_WDTSSR_IS1_POS                                         RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTSSR_IS1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_IS0 (rh) */
#define RBA_REG_SCU_WDTSSR_IS0_POS                                         RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTSSR_IS0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_DS (rh) */
#define RBA_REG_SCU_WDTSSR_DS_POS                                          RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTSSR_DS_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_TO (rh) */
#define RBA_REG_SCU_WDTSSR_TO_POS                                          RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_WDTSSR_TO_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_US (rh) */
#define RBA_REG_SCU_WDTSSR_US_POS                                          RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTSSR_US_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_PAS (rh) */
#define RBA_REG_SCU_WDTSSR_PAS_POS                                         RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTSSR_PAS_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_TCS (rh) */
#define RBA_REG_SCU_WDTSSR_TCS_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTSSR_TCS_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_TCT (rh) */
#define RBA_REG_SCU_WDTSSR_TCT_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTSSR_TCT_LEN                                         RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTSSR_TIM (rh) */
#define RBA_REG_SCU_WDTSSR_TIM_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTSSR_TIM_LEN                                         RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_EMSR_POL (rw) */
#define RBA_REG_SCU_EMSR_POL_POS                                           RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EMSR_POL_LEN                                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_MODE (rw) */
#define RBA_REG_SCU_EMSR_MODE_POS                                          RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_EMSR_MODE_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_ENON (rw) */
#define RBA_REG_SCU_EMSR_ENON_POS                                          RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_EMSR_ENON_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_PSEL (rw) */
#define RBA_REG_SCU_EMSR_PSEL_POS                                          RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_EMSR_PSEL_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_EMSF (rh) */
#define RBA_REG_SCU_EMSR_EMSF_POS                                          RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EMSR_EMSF_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_SEMSF (rh) */
#define RBA_REG_SCU_EMSR_SEMSF_POS                                         RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_EMSR_SEMSF_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_EMSFM (w) */
#define RBA_REG_SCU_EMSR_EMSFM_POS                                         RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EMSR_EMSFM_LEN                                         RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EMSR_SEMSFM (w) */
#define RBA_REG_SCU_EMSR_SEMSFM_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EMSR_SEMSFM_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_WDTCPU0CON0_ENDINIT (rwh) */
#define RBA_REG_SCU_WDTCPU0CON0_ENDINIT_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU0CON0_ENDINIT_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON0_LCK (rwh) */
#define RBA_REG_SCU_WDTCPU0CON0_LCK_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU0CON0_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON0_PW (rwh) */
#define RBA_REG_SCU_WDTCPU0CON0_PW_POS                                     RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU0CON0_PW_LEN                                     RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_WDTCPU0CON0_REL (rw) */
#define RBA_REG_SCU_WDTCPU0CON0_REL_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU0CON0_REL_LEN                                    RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTCPU0CON1_IR1 (rw) */
#define RBA_REG_SCU_WDTCPU0CON1_IR1_POS                                    RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU0CON1_IR1_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_IR0 (rw) */
#define RBA_REG_SCU_WDTCPU0CON1_IR0_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU0CON1_IR0_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_DR (rw) */
#define RBA_REG_SCU_WDTCPU0CON1_DR_POS                                     RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU0CON1_DR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_UR (rw) */
#define RBA_REG_SCU_WDTCPU0CON1_UR_POS                                     RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU0CON1_UR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_PAR (rw) */
#define RBA_REG_SCU_WDTCPU0CON1_PAR_POS                                    RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU0CON1_PAR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_TCR (rw) */
#define RBA_REG_SCU_WDTCPU0CON1_TCR_POS                                    RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU0CON1_TCR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_TCTR (rh) */
#define RBA_REG_SCU_WDTCPU0CON1_TCTR_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU0CON1_TCTR_LEN                                   RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU0SR_AE (rh) */
#define RBA_REG_SCU_WDTCPU0SR_AE_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU0SR_AE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_OE (rh) */
#define RBA_REG_SCU_WDTCPU0SR_OE_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU0SR_OE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_IS1 (rh) */
#define RBA_REG_SCU_WDTCPU0SR_IS1_POS                                      RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU0SR_IS1_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_IS0 (rh) */
#define RBA_REG_SCU_WDTCPU0SR_IS0_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU0SR_IS0_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_DS (rh) */
#define RBA_REG_SCU_WDTCPU0SR_DS_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU0SR_DS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_TO (rh) */
#define RBA_REG_SCU_WDTCPU0SR_TO_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_WDTCPU0SR_TO_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_US (rh) */
#define RBA_REG_SCU_WDTCPU0SR_US_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU0SR_US_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_PAS (rh) */
#define RBA_REG_SCU_WDTCPU0SR_PAS_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU0SR_PAS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_TCS (rh) */
#define RBA_REG_SCU_WDTCPU0SR_TCS_POS                                      RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU0SR_TCS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_TCT (rh) */
#define RBA_REG_SCU_WDTCPU0SR_TCT_POS                                      RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU0SR_TCT_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU0SR_TIM (rh) */
#define RBA_REG_SCU_WDTCPU0SR_TIM_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU0SR_TIM_LEN                                      RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTCPU1CON0_ENDINIT (rwh) */
#define RBA_REG_SCU_WDTCPU1CON0_ENDINIT_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU1CON0_ENDINIT_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON0_LCK (rwh) */
#define RBA_REG_SCU_WDTCPU1CON0_LCK_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU1CON0_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON0_PW (rwh) */
#define RBA_REG_SCU_WDTCPU1CON0_PW_POS                                     RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU1CON0_PW_LEN                                     RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_WDTCPU1CON0_REL (rw) */
#define RBA_REG_SCU_WDTCPU1CON0_REL_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU1CON0_REL_LEN                                    RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTCPU1CON1_IR1 (rw) */
#define RBA_REG_SCU_WDTCPU1CON1_IR1_POS                                    RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU1CON1_IR1_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_IR0 (rw) */
#define RBA_REG_SCU_WDTCPU1CON1_IR0_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU1CON1_IR0_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_DR (rw) */
#define RBA_REG_SCU_WDTCPU1CON1_DR_POS                                     RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU1CON1_DR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_UR (rw) */
#define RBA_REG_SCU_WDTCPU1CON1_UR_POS                                     RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU1CON1_UR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_PAR (rw) */
#define RBA_REG_SCU_WDTCPU1CON1_PAR_POS                                    RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU1CON1_PAR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_TCR (rw) */
#define RBA_REG_SCU_WDTCPU1CON1_TCR_POS                                    RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU1CON1_TCR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_TCTR (rh) */
#define RBA_REG_SCU_WDTCPU1CON1_TCTR_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU1CON1_TCTR_LEN                                   RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU1SR_AE (rh) */
#define RBA_REG_SCU_WDTCPU1SR_AE_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU1SR_AE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_OE (rh) */
#define RBA_REG_SCU_WDTCPU1SR_OE_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU1SR_OE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_IS1 (rh) */
#define RBA_REG_SCU_WDTCPU1SR_IS1_POS                                      RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU1SR_IS1_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_IS0 (rh) */
#define RBA_REG_SCU_WDTCPU1SR_IS0_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU1SR_IS0_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_DS (rh) */
#define RBA_REG_SCU_WDTCPU1SR_DS_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU1SR_DS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_TO (rh) */
#define RBA_REG_SCU_WDTCPU1SR_TO_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_WDTCPU1SR_TO_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_US (rh) */
#define RBA_REG_SCU_WDTCPU1SR_US_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU1SR_US_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_PAS (rh) */
#define RBA_REG_SCU_WDTCPU1SR_PAS_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU1SR_PAS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_TCS (rh) */
#define RBA_REG_SCU_WDTCPU1SR_TCS_POS                                      RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU1SR_TCS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_TCT (rh) */
#define RBA_REG_SCU_WDTCPU1SR_TCT_POS                                      RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU1SR_TCT_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU1SR_TIM (rh) */
#define RBA_REG_SCU_WDTCPU1SR_TIM_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU1SR_TIM_LEN                                      RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTCPU2CON0_ENDINIT (rwh) */
#define RBA_REG_SCU_WDTCPU2CON0_ENDINIT_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU2CON0_ENDINIT_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON0_LCK (rwh) */
#define RBA_REG_SCU_WDTCPU2CON0_LCK_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU2CON0_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON0_PW (rwh) */
#define RBA_REG_SCU_WDTCPU2CON0_PW_POS                                     RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU2CON0_PW_LEN                                     RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_WDTCPU2CON0_REL (rw) */
#define RBA_REG_SCU_WDTCPU2CON0_REL_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU2CON0_REL_LEN                                    RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTCPU2CON1_IR1 (rw) */
#define RBA_REG_SCU_WDTCPU2CON1_IR1_POS                                    RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU2CON1_IR1_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_IR0 (rw) */
#define RBA_REG_SCU_WDTCPU2CON1_IR0_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU2CON1_IR0_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_DR (rw) */
#define RBA_REG_SCU_WDTCPU2CON1_DR_POS                                     RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU2CON1_DR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_UR (rw) */
#define RBA_REG_SCU_WDTCPU2CON1_UR_POS                                     RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU2CON1_UR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_PAR (rw) */
#define RBA_REG_SCU_WDTCPU2CON1_PAR_POS                                    RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU2CON1_PAR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_TCR (rw) */
#define RBA_REG_SCU_WDTCPU2CON1_TCR_POS                                    RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU2CON1_TCR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_TCTR (rh) */
#define RBA_REG_SCU_WDTCPU2CON1_TCTR_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU2CON1_TCTR_LEN                                   RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU2SR_AE (rh) */
#define RBA_REG_SCU_WDTCPU2SR_AE_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU2SR_AE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_OE (rh) */
#define RBA_REG_SCU_WDTCPU2SR_OE_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU2SR_OE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_IS1 (rh) */
#define RBA_REG_SCU_WDTCPU2SR_IS1_POS                                      RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU2SR_IS1_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_IS0 (rh) */
#define RBA_REG_SCU_WDTCPU2SR_IS0_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU2SR_IS0_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_DS (rh) */
#define RBA_REG_SCU_WDTCPU2SR_DS_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU2SR_DS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_TO (rh) */
#define RBA_REG_SCU_WDTCPU2SR_TO_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_WDTCPU2SR_TO_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_US (rh) */
#define RBA_REG_SCU_WDTCPU2SR_US_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU2SR_US_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_PAS (rh) */
#define RBA_REG_SCU_WDTCPU2SR_PAS_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU2SR_PAS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_TCS (rh) */
#define RBA_REG_SCU_WDTCPU2SR_TCS_POS                                      RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU2SR_TCS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_TCT (rh) */
#define RBA_REG_SCU_WDTCPU2SR_TCT_POS                                      RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU2SR_TCT_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU2SR_TIM (rh) */
#define RBA_REG_SCU_WDTCPU2SR_TIM_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU2SR_TIM_LEN                                      RBA_REG_SCU_UL(16)
/* RBA_REG_SCU_CCUCON3_PLLDIV (RW) */
#define RBA_REG_SCU_CCUCON3_PLLDIV_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON3_PLLDIV_LEN                                     RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON3_PLLSEL (RW) */
#define RBA_REG_SCU_CCUCON3_PLLSEL_POS                                     RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_CCUCON3_PLLSEL_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON3_PLLERAYDIV (RW) */
#define RBA_REG_SCU_CCUCON3_PLLERAYDIV_POS                                 RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_CCUCON3_PLLERAYDIV_LEN                                 RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON3_PLLERAYSEL (RW) */
#define RBA_REG_SCU_CCUCON3_PLLERAYSEL_POS                                 RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_CCUCON3_PLLERAYSEL_LEN                                 RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON3_SRIDIV (RW) */
#define RBA_REG_SCU_CCUCON3_SRIDIV_POS                                     RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_CCUCON3_SRIDIV_LEN                                     RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON3_SRISEL (RW) */
#define RBA_REG_SCU_CCUCON3_SRISEL_POS                                     RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_CCUCON3_SRISEL_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON3_SCLK (RW) */
#define RBA_REG_SCU_CCUCON3_SCLK_POS                                       RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_CCUCON3_SCLK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON3_UP (RW) */
#define RBA_REG_SCU_CCUCON3_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON3_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON3_LCK (RW) */
#define RBA_REG_SCU_CCUCON3_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON3_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON4_SPBDIV (RW) */
#define RBA_REG_SCU_CCUCON4_SPBDIV_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON4_SPBDIV_LEN                                     RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON4_SPBSEL (RW) */
#define RBA_REG_SCU_CCUCON4_SPBSEL_POS                                     RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_CCUCON4_SPBSEL_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON4_GTMDIV (RW) */
#define RBA_REG_SCU_CCUCON4_GTMDIV_POS                                     RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_CCUCON4_GTMDIV_LEN                                     RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON4_GTMSEL (RW) */
#define RBA_REG_SCU_CCUCON4_GTMSEL_POS                                     RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_CCUCON4_GTMSEL_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON4_STMDIV (RW) */
#define RBA_REG_SCU_CCUCON4_STMDIV_POS                                     RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_CCUCON4_STMDIV_LEN                                     RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON4_STMSEL (RW) */
#define RBA_REG_SCU_CCUCON4_STMSEL_POS                                     RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_CCUCON4_STMSEL_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON4_SCLK (RW) */
#define RBA_REG_SCU_CCUCON4_SCLK_POS                                       RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_CCUCON4_SCLK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON4_UP (RW) */
#define RBA_REG_SCU_CCUCON4_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON4_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON4_LCK (RW) */
#define RBA_REG_SCU_CCUCON4_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON4_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON5_CPU0DIV (RW) */
#define RBA_REG_SCU_CCUCON5_CPU0DIV_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON5_CPU0DIV_LEN                                    RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON5_CPU1DIV (RW) */
#define RBA_REG_SCU_CCUCON5_CPU1DIV_POS                                    RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_CCUCON5_CPU1DIV_LEN                                    RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON5_CPU2DIV (RW) */
#define RBA_REG_SCU_CCUCON5_CPU2DIV_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_CCUCON5_CPU2DIV_LEN                                    RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON5_UP (RW) */
#define RBA_REG_SCU_CCUCON5_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON5_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON5_LCK (RW) */
#define RBA_REG_SCU_CCUCON5_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON5_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSTAT_ESR0T (rh) */
#define RBA_REG_SCU_TRAPSTAT_ESR0T_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_TRAPSTAT_ESR0T_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSTAT_ESR1T (rh) */
#define RBA_REG_SCU_TRAPSTAT_ESR1T_POS                                     RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_TRAPSTAT_ESR1T_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSTAT_SMUT (rh) */
#define RBA_REG_SCU_TRAPSTAT_SMUT_POS                                      RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_TRAPSTAT_SMUT_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSET_ESR0T (w) */
#define RBA_REG_SCU_TRAPSET_ESR0T_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_TRAPSET_ESR0T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSET_ESR1T (w) */
#define RBA_REG_SCU_TRAPSET_ESR1T_POS                                      RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_TRAPSET_ESR1T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSET_SMUT (w) */
#define RBA_REG_SCU_TRAPSET_SMUT_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_TRAPSET_SMUT_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPCLR_ESR0T (w) */
#define RBA_REG_SCU_TRAPCLR_ESR0T_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_TRAPCLR_ESR0T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPCLR_ESR1T (w) */
#define RBA_REG_SCU_TRAPCLR_ESR1T_POS                                      RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_TRAPCLR_ESR1T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPCLR_SMUT (w) */
#define RBA_REG_SCU_TRAPCLR_SMUT_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_TRAPCLR_SMUT_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPDIS_ESR0T (rw) */
#define RBA_REG_SCU_TRAPDIS_ESR0T_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_TRAPDIS_ESR0T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPDIS_ESR1T (rw) */
#define RBA_REG_SCU_TRAPDIS_ESR1T_POS                                      RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_TRAPDIS_ESR1T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPDIS_SMUT (rw) */
#define RBA_REG_SCU_TRAPDIS_SMUT_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_TRAPDIS_SMUT_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LCLCON0_LS (rh) */
#define RBA_REG_SCU_LCLCON0_LS_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_LCLCON0_LS_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LCLCON0_LSEN (rw) */
#define RBA_REG_SCU_LCLCON0_LSEN_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_LCLCON0_LSEN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LCLCON1_LS (rh) */
#define RBA_REG_SCU_LCLCON1_LS_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_LCLCON1_LS_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LCLCON1_LSEN (rw) */
#define RBA_REG_SCU_LCLCON1_LSEN_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_LCLCON1_LSEN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CHIPID_CHREV (r) */
#define RBA_REG_SCU_CHIPID_CHREV_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CHIPID_CHREV_LEN                                       RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CHIPID_CHTEC (r) */
#define RBA_REG_SCU_CHIPID_CHTEC_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_CHIPID_CHTEC_LEN                                       RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CHIPID_CHID (rw) */
#define RBA_REG_SCU_CHIPID_CHID_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_CHIPID_CHID_LEN                                        RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_CHIPID_EEA (rh) */
#define RBA_REG_SCU_CHIPID_EEA_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_CHIPID_EEA_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CHIPID_UCODE (rw) */
#define RBA_REG_SCU_CHIPID_UCODE_POS                                       RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_CHIPID_UCODE_LEN                                       RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_CHIPID_FSIZE (rw) */
#define RBA_REG_SCU_CHIPID_FSIZE_POS                                       RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_CHIPID_FSIZE_LEN                                       RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CHIPID_SP (rw) */
#define RBA_REG_SCU_CHIPID_SP_POS                                          RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_CHIPID_SP_LEN                                          RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CHIPID_SEC (rw) */
#define RBA_REG_SCU_CHIPID_SEC_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CHIPID_SEC_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_MANID_DEPT (r) */
#define RBA_REG_SCU_MANID_DEPT_POS                                         RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_MANID_DEPT_LEN                                         RBA_REG_SCU_UL(5)

/* RBA_REG_SCU_MANID_MANUF (r) */
#define RBA_REG_SCU_MANID_MANUF_POS                                        RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_MANID_MANUF_LEN                                        RBA_REG_SCU_UL(11)

/* RBA_REG_SCU_LBISTCTRL0_LBISTREQ (w) */
#define RBA_REG_SCU_LBISTCTRL0_LBISTREQ_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_LBISTCTRL0_LBISTREQ_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LBISTCTRL0_LBISTREQP (w) */
#define RBA_REG_SCU_LBISTCTRL0_LBISTREQP_POS                               RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_LBISTCTRL0_LBISTREQP_LEN                               RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LBISTCTRL0_PATTERNS (rw) */
#define RBA_REG_SCU_LBISTCTRL0_PATTERNS_POS                                RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_LBISTCTRL0_PATTERNS_LEN                                RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_LBISTCTRL0_SEED (rw) */
#define RBA_REG_SCU_LBISTCTRL0_SEED_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_LBISTCTRL0_SEED_LEN                                    RBA_REG_SCU_UL(15)

/* RBA_REG_SCU_LBISTCTRL0_BODY (rw) */
#define RBA_REG_SCU_LBISTCTRL0_BODY_POS                                    RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_LBISTCTRL0_BODY_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LBISTCTRL1_SIGNATURE (rh) */
#define RBA_REG_SCU_LBISTCTRL1_SIGNATURE_POS                               RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_LBISTCTRL1_SIGNATURE_LEN                               RBA_REG_SCU_UL(24)

/* RBA_REG_SCU_LBISTCTRL1_LBISTDONE (rh) */
#define RBA_REG_SCU_LBISTCTRL1_LBISTDONE_POS                               RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_LBISTCTRL1_LBISTDONE_LEN                               RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LBISTCTRL1_LBISTFREQ (rw) */
#define RBA_REG_SCU_LBISTCTRL1_LBISTFREQ_POS                               RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_LBISTCTRL1_LBISTFREQ_LEN                               RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_PDISC_PDIS0 (rw) */
#define RBA_REG_SCU_PDISC_PDIS0_POS                                        RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PDISC_PDIS0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDISC_PDIS1 (rw) */
#define RBA_REG_SCU_PDISC_PDIS1_POS                                        RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PDISC_PDIS1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRADCSTAT_ADC13V (rh) */
#define RBA_REG_SCU_EVRADCSTAT_ADC13V_POS                                  RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRADCSTAT_ADC13V_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRADCSTAT_ADC33V (rh) */
#define RBA_REG_SCU_EVRADCSTAT_ADC33V_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRADCSTAT_ADC33V_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRADCSTAT_ADCSWDV (rh) */
#define RBA_REG_SCU_EVRADCSTAT_ADCSWDV_POS                                 RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRADCSTAT_ADCSWDV_LEN                                 RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRADCSTAT_VAL (rh) */
#define RBA_REG_SCU_EVRADCSTAT_VAL_POS                                     RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRADCSTAT_VAL_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRUVMON_EVR13UVVAL (rw) */
#define RBA_REG_SCU_EVRUVMON_EVR13UVVAL_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRUVMON_EVR13UVVAL_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRUVMON_EVR33UVVAL (rw) */
#define RBA_REG_SCU_EVRUVMON_EVR33UVVAL_POS                                RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRUVMON_EVR33UVVAL_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRUVMON_SWDUVVAL (rw) */
#define RBA_REG_SCU_EVRUVMON_SWDUVVAL_POS                                  RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRUVMON_SWDUVVAL_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRUVMON_SLCK (rwh) */
#define RBA_REG_SCU_EVRUVMON_SLCK_POS                                      RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVRUVMON_SLCK_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRUVMON_LCK (rh) */
#define RBA_REG_SCU_EVRUVMON_LCK_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRUVMON_LCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVROVMON_EVR13OVVAL (rw) */
#define RBA_REG_SCU_EVROVMON_EVR13OVVAL_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVROVMON_EVR13OVVAL_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVROVMON_EVR33OVVAL (rw) */
#define RBA_REG_SCU_EVROVMON_EVR33OVVAL_POS                                RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVROVMON_EVR33OVVAL_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVROVMON_SWDOVVAL (rw) */
#define RBA_REG_SCU_EVROVMON_SWDOVVAL_POS                                  RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVROVMON_SWDOVVAL_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVROVMON_SLCK (rwh) */
#define RBA_REG_SCU_EVROVMON_SLCK_POS                                      RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVROVMON_SLCK_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVROVMON_LCK (rh) */
#define RBA_REG_SCU_EVROVMON_LCK_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVROVMON_LCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRMONCTRL_EVR13OVMOD (rw) */
#define RBA_REG_SCU_EVRMONCTRL_EVR13OVMOD_POS                              RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRMONCTRL_EVR13OVMOD_LEN                              RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_EVR13UVMOD (rw) */
#define RBA_REG_SCU_EVRMONCTRL_EVR13UVMOD_POS                              RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EVRMONCTRL_EVR13UVMOD_LEN                              RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_EVR33OVMOD (rw) */
#define RBA_REG_SCU_EVRMONCTRL_EVR33OVMOD_POS                              RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRMONCTRL_EVR33OVMOD_LEN                              RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_EVR33UVMOD (rw) */
#define RBA_REG_SCU_EVRMONCTRL_EVR33UVMOD_POS                              RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EVRMONCTRL_EVR33UVMOD_LEN                              RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_SWDOVMOD (rw) */
#define RBA_REG_SCU_EVRMONCTRL_SWDOVMOD_POS                                RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRMONCTRL_SWDOVMOD_LEN                                RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_SWDUVMOD (rw) */
#define RBA_REG_SCU_EVRMONCTRL_SWDUVMOD_POS                                RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EVRMONCTRL_SWDUVMOD_LEN                                RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_SLCK (rwh) */
#define RBA_REG_SCU_EVRMONCTRL_SLCK_POS                                    RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVRMONCTRL_SLCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCTRL1_SDFREQSPRD (rw) */
#define RBA_REG_SCU_EVRSDCTRL1_SDFREQSPRD_POS                              RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSDCTRL1_SDFREQSPRD_LEN                              RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_EVRSDCTRL1_SDFREQ (rw) */
#define RBA_REG_SCU_EVRSDCTRL1_SDFREQ_POS                                  RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRSDCTRL1_SDFREQ_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCTRL1_SDSTEP (rw) */
#define RBA_REG_SCU_EVRSDCTRL1_SDSTEP_POS                                  RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EVRSDCTRL1_SDSTEP_LEN                                  RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVRSDCTRL1_SDSAMPLE (rw) */
#define RBA_REG_SCU_EVRSDCTRL1_SDSAMPLE_POS                                RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVRSDCTRL1_SDSAMPLE_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCTRL1_LCK (rh) */
#define RBA_REG_SCU_EVRSDCTRL1_LCK_POS                                     RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCTRL1_LCK_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCENABLE_OVEN0 (rw) */
#define RBA_REG_SCU_OVCENABLE_OVEN0_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_OVCENABLE_OVEN0_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCENABLE_OVEN1 (rw) */
#define RBA_REG_SCU_OVCENABLE_OVEN1_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_OVCENABLE_OVEN1_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCENABLE_OVEN2 (rw) */
#define RBA_REG_SCU_OVCENABLE_OVEN2_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_OVCENABLE_OVEN2_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_CSEL0 (w) */
#define RBA_REG_SCU_OVCCON_CSEL0_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_OVCCON_CSEL0_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_CSEL1 (w) */
#define RBA_REG_SCU_OVCCON_CSEL1_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_OVCCON_CSEL1_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_CSEL2 (w) */
#define RBA_REG_SCU_OVCCON_CSEL2_POS                                       RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_OVCCON_CSEL2_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_PEND0 (w) */
#define RBA_REG_SCU_OVCCON_PEND0_POS                                       RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_OVCCON_PEND0_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_PEND1 (w) */
#define RBA_REG_SCU_OVCCON_PEND1_POS                                       RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_OVCCON_PEND1_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_PEND2 (w) */
#define RBA_REG_SCU_OVCCON_PEND2_POS                                       RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_OVCCON_PEND2_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_OVSTRT (w) */
#define RBA_REG_SCU_OVCCON_OVSTRT_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_OVCCON_OVSTRT_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_OVSTP (w) */
#define RBA_REG_SCU_OVCCON_OVSTP_POS                                       RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_OVCCON_OVSTP_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_DCINVAL (w) */
#define RBA_REG_SCU_OVCCON_DCINVAL_POS                                     RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_OVCCON_DCINVAL_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_OVCONF (rw) */
#define RBA_REG_SCU_OVCCON_OVCONF_POS                                      RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_OVCCON_OVCONF_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_POVCONF (w) */
#define RBA_REG_SCU_OVCCON_POVCONF_POS                                     RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_OVCCON_POVCONF_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_EXIS0 (rw) */
#define RBA_REG_SCU_EICR0_EXIS0_POS                                        RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EICR0_EXIS0_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR0_FEN0 (rw) */
#define RBA_REG_SCU_EICR0_FEN0_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EICR0_FEN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_REN0 (rw) */
#define RBA_REG_SCU_EICR0_REN0_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_EICR0_REN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_LDEN0 (rw) */
#define RBA_REG_SCU_EICR0_LDEN0_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EICR0_LDEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_EIEN0 (rw) */
#define RBA_REG_SCU_EICR0_EIEN0_POS                                        RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_EICR0_EIEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_INP0 (rw) */
#define RBA_REG_SCU_EICR0_INP0_POS                                         RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EICR0_INP0_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR0_EXIS1 (rw) */
#define RBA_REG_SCU_EICR0_EXIS1_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EICR0_EXIS1_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR0_FEN1 (rw) */
#define RBA_REG_SCU_EICR0_FEN1_POS                                         RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EICR0_FEN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_REN1 (rw) */
#define RBA_REG_SCU_EICR0_REN1_POS                                         RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_EICR0_REN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_LDEN1 (rw) */
#define RBA_REG_SCU_EICR0_LDEN1_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EICR0_LDEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_EIEN1 (rw) */
#define RBA_REG_SCU_EICR0_EIEN1_POS                                        RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EICR0_EIEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_INP1 (rw) */
#define RBA_REG_SCU_EICR0_INP1_POS                                         RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EICR0_INP1_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR1_EXIS0 (rw) */
#define RBA_REG_SCU_EICR1_EXIS0_POS                                        RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EICR1_EXIS0_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR1_FEN0 (rw) */
#define RBA_REG_SCU_EICR1_FEN0_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EICR1_FEN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_REN0 (rw) */
#define RBA_REG_SCU_EICR1_REN0_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_EICR1_REN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_LDEN0 (rw) */
#define RBA_REG_SCU_EICR1_LDEN0_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EICR1_LDEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_EIEN0 (rw) */
#define RBA_REG_SCU_EICR1_EIEN0_POS                                        RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_EICR1_EIEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_INP0 (rw) */
#define RBA_REG_SCU_EICR1_INP0_POS                                         RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EICR1_INP0_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR1_EXIS1 (rw) */
#define RBA_REG_SCU_EICR1_EXIS1_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EICR1_EXIS1_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR1_FEN1 (rw) */
#define RBA_REG_SCU_EICR1_FEN1_POS                                         RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EICR1_FEN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_REN1 (rw) */
#define RBA_REG_SCU_EICR1_REN1_POS                                         RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_EICR1_REN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_LDEN1 (rw) */
#define RBA_REG_SCU_EICR1_LDEN1_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EICR1_LDEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_EIEN1 (rw) */
#define RBA_REG_SCU_EICR1_EIEN1_POS                                        RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EICR1_EIEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_INP1 (rw) */
#define RBA_REG_SCU_EICR1_INP1_POS                                         RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EICR1_INP1_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR2_EXIS0 (rw) */
#define RBA_REG_SCU_EICR2_EXIS0_POS                                        RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EICR2_EXIS0_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR2_FEN0 (rw) */
#define RBA_REG_SCU_EICR2_FEN0_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EICR2_FEN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_REN0 (rw) */
#define RBA_REG_SCU_EICR2_REN0_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_EICR2_REN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_LDEN0 (rw) */
#define RBA_REG_SCU_EICR2_LDEN0_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EICR2_LDEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_EIEN0 (rw) */
#define RBA_REG_SCU_EICR2_EIEN0_POS                                        RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_EICR2_EIEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_INP0 (rw) */
#define RBA_REG_SCU_EICR2_INP0_POS                                         RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EICR2_INP0_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR2_EXIS1 (rw) */
#define RBA_REG_SCU_EICR2_EXIS1_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EICR2_EXIS1_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR2_FEN1 (rw) */
#define RBA_REG_SCU_EICR2_FEN1_POS                                         RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EICR2_FEN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_REN1 (rw) */
#define RBA_REG_SCU_EICR2_REN1_POS                                         RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_EICR2_REN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_LDEN1 (rw) */
#define RBA_REG_SCU_EICR2_LDEN1_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EICR2_LDEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_EIEN1 (rw) */
#define RBA_REG_SCU_EICR2_EIEN1_POS                                        RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EICR2_EIEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_INP1 (rw) */
#define RBA_REG_SCU_EICR2_INP1_POS                                         RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EICR2_INP1_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR3_EXIS0 (rw) */
#define RBA_REG_SCU_EICR3_EXIS0_POS                                        RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EICR3_EXIS0_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR3_FEN0 (rw) */
#define RBA_REG_SCU_EICR3_FEN0_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EICR3_FEN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_REN0 (rw) */
#define RBA_REG_SCU_EICR3_REN0_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_EICR3_REN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_LDEN0 (rw) */
#define RBA_REG_SCU_EICR3_LDEN0_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EICR3_LDEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_EIEN0 (rw) */
#define RBA_REG_SCU_EICR3_EIEN0_POS                                        RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_EICR3_EIEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_INP0 (rw) */
#define RBA_REG_SCU_EICR3_INP0_POS                                         RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EICR3_INP0_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR3_EXIS1 (rw) */
#define RBA_REG_SCU_EICR3_EXIS1_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EICR3_EXIS1_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR3_FEN1 (rw) */
#define RBA_REG_SCU_EICR3_FEN1_POS                                         RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EICR3_FEN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_REN1 (rw) */
#define RBA_REG_SCU_EICR3_REN1_POS                                         RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_EICR3_REN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_LDEN1 (rw) */
#define RBA_REG_SCU_EICR3_LDEN1_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EICR3_LDEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_EIEN1 (rw) */
#define RBA_REG_SCU_EICR3_EIEN1_POS                                        RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EICR3_EIEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_INP1 (rw) */
#define RBA_REG_SCU_EICR3_INP1_POS                                         RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EICR3_INP1_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EIFR_INTF0 (rh) */
#define RBA_REG_SCU_EIFR_INTF0_POS                                         RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EIFR_INTF0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF1 (rh) */
#define RBA_REG_SCU_EIFR_INTF1_POS                                         RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_EIFR_INTF1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF2 (rh) */
#define RBA_REG_SCU_EIFR_INTF2_POS                                         RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_EIFR_INTF2_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF3 (rh) */
#define RBA_REG_SCU_EIFR_INTF3_POS                                         RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_EIFR_INTF3_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF4 (rh) */
#define RBA_REG_SCU_EIFR_INTF4_POS                                         RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EIFR_INTF4_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF5 (rh) */
#define RBA_REG_SCU_EIFR_INTF5_POS                                         RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_EIFR_INTF5_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF6 (rh) */
#define RBA_REG_SCU_EIFR_INTF6_POS                                         RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_EIFR_INTF6_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF7 (rh) */
#define RBA_REG_SCU_EIFR_INTF7_POS                                         RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_EIFR_INTF7_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS0 (w) */
#define RBA_REG_SCU_FMR_FS0_POS                                            RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_FMR_FS0_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS1 (w) */
#define RBA_REG_SCU_FMR_FS1_POS                                            RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_FMR_FS1_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS2 (w) */
#define RBA_REG_SCU_FMR_FS2_POS                                            RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_FMR_FS2_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS3 (w) */
#define RBA_REG_SCU_FMR_FS3_POS                                            RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_FMR_FS3_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS4 (w) */
#define RBA_REG_SCU_FMR_FS4_POS                                            RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_FMR_FS4_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS5 (w) */
#define RBA_REG_SCU_FMR_FS5_POS                                            RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_FMR_FS5_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS6 (w) */
#define RBA_REG_SCU_FMR_FS6_POS                                            RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_FMR_FS6_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS7 (w) */
#define RBA_REG_SCU_FMR_FS7_POS                                            RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_FMR_FS7_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC0 (w) */
#define RBA_REG_SCU_FMR_FC0_POS                                            RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_FMR_FC0_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC1 (w) */
#define RBA_REG_SCU_FMR_FC1_POS                                            RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_FMR_FC1_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC2 (w) */
#define RBA_REG_SCU_FMR_FC2_POS                                            RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_FMR_FC2_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC3 (w) */
#define RBA_REG_SCU_FMR_FC3_POS                                            RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_FMR_FC3_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC4 (w) */
#define RBA_REG_SCU_FMR_FC4_POS                                            RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_FMR_FC4_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC5 (w) */
#define RBA_REG_SCU_FMR_FC5_POS                                            RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_FMR_FC5_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC6 (w) */
#define RBA_REG_SCU_FMR_FC6_POS                                            RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_FMR_FC6_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC7 (w) */
#define RBA_REG_SCU_FMR_FC7_POS                                            RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_FMR_FC7_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR0 (rh) */
#define RBA_REG_SCU_PDRR_PDR0_POS                                          RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PDRR_PDR0_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR1 (rh) */
#define RBA_REG_SCU_PDRR_PDR1_POS                                          RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PDRR_PDR1_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR2 (rh) */
#define RBA_REG_SCU_PDRR_PDR2_POS                                          RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PDRR_PDR2_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR3 (rh) */
#define RBA_REG_SCU_PDRR_PDR3_POS                                          RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PDRR_PDR3_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR4 (rh) */
#define RBA_REG_SCU_PDRR_PDR4_POS                                          RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PDRR_PDR4_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR5 (rh) */
#define RBA_REG_SCU_PDRR_PDR5_POS                                          RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PDRR_PDR5_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR6 (rh) */
#define RBA_REG_SCU_PDRR_PDR6_POS                                          RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PDRR_PDR6_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR7 (rh) */
#define RBA_REG_SCU_PDRR_PDR7_POS                                          RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PDRR_PDR7_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN00 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN00_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_IGCRx_IPEN00_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN01 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN01_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_IGCRx_IPEN01_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN02 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN02_POS                                       RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_IGCRx_IPEN02_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN03 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN03_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_IGCRx_IPEN03_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN04 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN04_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_IGCRx_IPEN04_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN05 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN05_POS                                       RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_IGCRx_IPEN05_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN06 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN06_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_IGCRx_IPEN06_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN07 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN07_POS                                       RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_IGCRx_IPEN07_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_GEEN0 (rw) */
#define RBA_REG_SCU_IGCRx_GEEN0_POS                                        RBA_REG_SCU_UL(13)
#define RBA_REG_SCU_IGCRx_GEEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IGP0 (rw) */
#define RBA_REG_SCU_IGCRx_IGP0_POS                                         RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_IGCRx_IGP0_LEN                                         RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_IGCRx_IPEN10 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN10_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_IGCRx_IPEN10_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN11 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN11_POS                                       RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_IGCRx_IPEN11_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN12 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN12_POS                                       RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_IGCRx_IPEN12_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN13 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN13_POS                                       RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_IGCRx_IPEN13_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN14 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN14_POS                                       RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_IGCRx_IPEN14_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN15 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN15_POS                                       RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_IGCRx_IPEN15_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN16 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN16_POS                                       RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_IGCRx_IPEN16_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN17 (rw) */
#define RBA_REG_SCU_IGCRx_IPEN17_POS                                       RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_IGCRx_IPEN17_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_GEEN1 (rw) */
#define RBA_REG_SCU_IGCRx_GEEN1_POS                                        RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_IGCRx_GEEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IGP1 (rw) */
#define RBA_REG_SCU_IGCRx_IGP1_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_IGCRx_IGP1_LEN                                         RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_DTSLIM_LOWER (rw) */
#define RBA_REG_SCU_DTSLIM_LOWER_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_DTSLIM_LOWER_LEN                                       RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_DTSLIM_LLU (rwh) */
#define RBA_REG_SCU_DTSLIM_LLU_POS                                         RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_DTSLIM_LLU_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSLIM_UPPER (rw) */
#define RBA_REG_SCU_DTSLIM_UPPER_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_DTSLIM_UPPER_LEN                                       RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_DTSLIM_LCK (rw) */
#define RBA_REG_SCU_DTSLIM_LCK_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_DTSLIM_LCK_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSLIM_UOF (rh) */
#define RBA_REG_SCU_DTSLIM_UOF_POS                                         RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_DTSLIM_UOF_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN0 (rw) */
#define RBA_REG_SCU_ACCEN0_EN0_POS                                         RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_ACCEN0_EN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN1 (rw) */
#define RBA_REG_SCU_ACCEN0_EN1_POS                                         RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_ACCEN0_EN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN2 (rw) */
#define RBA_REG_SCU_ACCEN0_EN2_POS                                         RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_ACCEN0_EN2_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN3 (rw) */
#define RBA_REG_SCU_ACCEN0_EN3_POS                                         RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_ACCEN0_EN3_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN4 (rw) */
#define RBA_REG_SCU_ACCEN0_EN4_POS                                         RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_ACCEN0_EN4_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN5 (rw) */
#define RBA_REG_SCU_ACCEN0_EN5_POS                                         RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_ACCEN0_EN5_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN6 (rw) */
#define RBA_REG_SCU_ACCEN0_EN6_POS                                         RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_ACCEN0_EN6_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN7 (rw) */
#define RBA_REG_SCU_ACCEN0_EN7_POS                                         RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_ACCEN0_EN7_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN8 (rw) */
#define RBA_REG_SCU_ACCEN0_EN8_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_ACCEN0_EN8_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN9 (rw) */
#define RBA_REG_SCU_ACCEN0_EN9_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_ACCEN0_EN9_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN10 (rw) */
#define RBA_REG_SCU_ACCEN0_EN10_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_ACCEN0_EN10_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN11 (rw) */
#define RBA_REG_SCU_ACCEN0_EN11_POS                                        RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_ACCEN0_EN11_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN12 (rw) */
#define RBA_REG_SCU_ACCEN0_EN12_POS                                        RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_ACCEN0_EN12_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN13 (rw) */
#define RBA_REG_SCU_ACCEN0_EN13_POS                                        RBA_REG_SCU_UL(13)
#define RBA_REG_SCU_ACCEN0_EN13_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN14 (rw) */
#define RBA_REG_SCU_ACCEN0_EN14_POS                                        RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_ACCEN0_EN14_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN15 (rw) */
#define RBA_REG_SCU_ACCEN0_EN15_POS                                        RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_ACCEN0_EN15_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN16 (rw) */
#define RBA_REG_SCU_ACCEN0_EN16_POS                                        RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_ACCEN0_EN16_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN17 (rw) */
#define RBA_REG_SCU_ACCEN0_EN17_POS                                        RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_ACCEN0_EN17_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN18 (rw) */
#define RBA_REG_SCU_ACCEN0_EN18_POS                                        RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_ACCEN0_EN18_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN19 (rw) */
#define RBA_REG_SCU_ACCEN0_EN19_POS                                        RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_ACCEN0_EN19_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN20 (rw) */
#define RBA_REG_SCU_ACCEN0_EN20_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_ACCEN0_EN20_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN21 (rw) */
#define RBA_REG_SCU_ACCEN0_EN21_POS                                        RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_ACCEN0_EN21_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN22 (rw) */
#define RBA_REG_SCU_ACCEN0_EN22_POS                                        RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_ACCEN0_EN22_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN23 (rw) */
#define RBA_REG_SCU_ACCEN0_EN23_POS                                        RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_ACCEN0_EN23_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN24 (rw) */
#define RBA_REG_SCU_ACCEN0_EN24_POS                                        RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_ACCEN0_EN24_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN25 (rw) */
#define RBA_REG_SCU_ACCEN0_EN25_POS                                        RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_ACCEN0_EN25_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN26 (rw) */
#define RBA_REG_SCU_ACCEN0_EN26_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_ACCEN0_EN26_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN27 (rw) */
#define RBA_REG_SCU_ACCEN0_EN27_POS                                        RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_ACCEN0_EN27_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN28 (rw) */
#define RBA_REG_SCU_ACCEN0_EN28_POS                                        RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_ACCEN0_EN28_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN29 (rw) */
#define RBA_REG_SCU_ACCEN0_EN29_POS                                        RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_ACCEN0_EN29_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN30 (rw) */
#define RBA_REG_SCU_ACCEN0_EN30_POS                                        RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_ACCEN0_EN30_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN31 (rw) */
#define RBA_REG_SCU_ACCEN0_EN31_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_ACCEN0_EN31_LEN                                        RBA_REG_SCU_UL(1)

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
