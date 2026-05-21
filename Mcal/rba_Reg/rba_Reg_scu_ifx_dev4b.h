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

 #ifndef RBA_SCU_IFX_DEV4B_H
 #define RBA_SCU_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SCU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SCU on TC29x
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
    volatile uint32 PLLCON0;                                         //[0xF0036018] : PLL Config0 Register
    volatile uint32 PLLCON1;                                         //[0xF003601C] : PLL Config1 Register
    volatile uint32 PLLCON2;                                         //[0xF0036020] : PLL Config2 Register
    volatile uint32 PLLERAYSTAT;                                     //[0xF0036024] : PLL_ERAY Status Register
    volatile uint32 PLLERAYCON0;                                     //[0xF0036028] : PLLERAY Config0 Register
    volatile uint32 PLLERAYCON1;                                     //[0xF003602C] : PLLERAY Config1 Register
    volatile uint32 CCUCON0;                                         //[0xF0036030] : CCU Clock Control Register 0
    volatile uint32 CCUCON1;                                         //[0xF0036034] : CCU Clock Control Register 0
    volatile uint32 FDR;                                             //[0xF0036038] : Fractional Divider Register
    volatile uint32 EXTCON;                                          //[0xF003603C] : External Clock Control Register
    volatile uint32 CCUCON2;                                         //[0xF0036040] : CCU Clock Control Register 2
    volatile uint32 CCUCON3;                                         //[0xF0036044] : CCU Clock Control Register 3
    volatile uint32 CCUCON4;                                         //[0xF0036048] : CCU Clock Control Register 4
    volatile uint32 CCUCON5;                                         //[0xF003604C] : CCU Clock Control Register 5
    volatile uint32 RSTSTAT;                                         //[0xF0036050] : Reset Status Register
    volatile uint32 RESERVED1[1];                                    //[0xF0036054...0xF0036057] : reserved space
    volatile uint32 RSTCON;                                          //[0xF0036058] : Reset Configuration Register
    volatile uint32 ARSTDIS;                                         //[0xF003605C] : Application Reset Disable Register
    volatile uint32 SWRSTCON;                                        //[0xF0036060] : Software Reset Configuration Register
    volatile uint32 RSTCON2;                                         //[0xF0036064] : Additional Reset Control Register
    volatile uint32 RESERVED2[1];                                    //[0xF0036068...0xF003606B] : reserved space
    volatile uint32 EVRRSTCON;                                       //[0xF003606C] : EVR Reset Control Register
    volatile uint32 ESRCFG0;                                         //[0xF0036070] : ESR0 Config
    volatile uint32 ESRCFG1;                                         //[0xF0036074] : ESR1 Config
    volatile uint32 ESROCFG;                                         //[0xF0036078] : ESR Output Configuration Register
    volatile uint32 SYSCON;                                          //[0xF003607C] : System Control Register
    volatile uint32 CCUCON6;                                         //[0xF0036080] : CCU Clock Control Register 6
    volatile uint32 CCUCON7;                                         //[0xF0036084] : CCU Clock Control Register 7
    volatile uint32 CCUCON8;                                         //[0xF0036088] : CCU Clock Control Register 8
    volatile uint32 CCUCON9;                                         //[0xF003608C] : CCU Clock Control Register 9
    volatile uint32 RESERVED3[3];                                    //[0xF0036090...0xF003609B] : reserved space
    volatile uint32 PDR;                                             //[0xF003609C] : ESR Pad Driver Mode Register
    volatile uint32 IOCR;                                            //[0xF00360A0] : Input/Output Control Register
    volatile uint32 OUT;                                             //[0xF00360A4] : ESR Output Register
    volatile uint32 OMR;                                             //[0xF00360A8] : ESR Output Modification Register
    volatile uint32 IN;                                              //[0xF00360AC] : ESR Input Register
    volatile uint32 EVRSTAT;                                         //[0xF00360B0] : EVR Status Register
    volatile uint32 EVRDVSTAT;                                       //[0xF00360B4] : EVR Status Register for Voltage Scaling
    volatile uint32 EVR13CON;                                        //[0xF00360B8] : EVR13 Control Register
    volatile uint32 EVR33CON;                                        //[0xF00360BC] : EVR33 Control Register
    volatile uint32 STSTAT;                                          //[0xF00360C0] : Start-up Status Register
    volatile uint32 RESERVED4[1];                                    //[0xF00360C4...0xF00360C7] : reserved space
    volatile uint32 PMSWCR0;                                         //[0xF00360C8] : Standby and Wake-up Control Register 0
    volatile uint32 PMSWSTAT;                                        //[0xF00360CC] : Standby and Wake-up Status Flag Register
    volatile uint32 PMSWSTATCLR;                                     //[0xF00360D0] : Standby and Wake-up Status Clear Register
    volatile uint32 PMCSR0;                                          //[0xF00360D4] : CPU0 Power Management Control and Status Register
    volatile uint32 PMCSR1;                                          //[0xF00360D8] : CPU1 Power Management Control and Status Register
    volatile uint32 PMCSR2;                                          //[0xF00360DC] : CPU2 Power Management Control and Status Register
    volatile uint32 DTSSTAT;                                         //[0xF00360E0] : Die Temperature Sensor Status Register
    volatile uint32 DTSCON;                                          //[0xF00360E4] : Die Temperature Sensor Control Register
    volatile uint32 PMSWCR1;                                         //[0xF00360E8] : Standby and Wake-up Control Register 1
    volatile uint32 RESERVED5[1];                                    //[0xF00360EC...0xF00360EF] : reserved space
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
    volatile uint32 LCLTEST;                                         //[0xF003613C] : LCL Test Register
    volatile uint32 CHIPID;                                          //[0xF0036140] : Chip Identification Register
    volatile uint32 MANID;                                           //[0xF0036144] : Manufacturer Identification Register
    volatile uint32 RESERVED6[2];                                    //[0xF0036148...0xF003614F] : reserved space
    volatile uint32 SAFECON;                                         //[0xF0036150] : Safety Heartbeat Register
    volatile uint32 RESERVED7[4];                                    //[0xF0036154...0xF0036163] : reserved space
    volatile uint32 LBISTCTRL0;                                      //[0xF0036164] : Logic BIST Control 0 Register
    volatile uint32 LBISTCTRL1;                                      //[0xF0036168] : Logic BIST Control 1 Register
    volatile uint32 LBISTCTRL2;                                      //[0xF003616C] : Logic BIST Control 2 Register
    volatile uint32 RESERVED8[7];                                    //[0xF0036170...0xF003618B] : reserved space
    volatile uint32 PDISC;                                           //[0xF003618C] : Pad Disable Control Register
    volatile uint32 RESERVED9[2];                                    //[0xF0036190...0xF0036197] : reserved space
    volatile uint32 EVRTRIM;                                         //[0xF0036198] : EVR Trim Register
    volatile uint32 EVRADCSTAT;                                      //[0xF003619C] : EVR ADC Status Register
    volatile uint32 EVRUVMON;                                        //[0xF00361A0] : EVR Under-voltage Configuration Register
    volatile uint32 EVROVMON;                                        //[0xF00361A4] : EVR Over-voltage Configuration Register
    volatile uint32 EVRMONCTRL;                                      //[0xF00361A8] : EVR Monitor Control Register
    volatile uint32 RESERVED10[1];                                   //[0xF00361AC...0xF00361AF] : reserved space
    volatile uint32 EVRSDCTRL1;                                      //[0xF00361B0] : EVR13 SD Control Register 1
    volatile uint32 EVRSDCTRL2;                                      //[0xF00361B4] : EVR13 SD Control Register 2
    volatile uint32 EVRSDCTRL3;                                      //[0xF00361B8] : EVR13 SD Control Register 3
    volatile uint32 EVRSDCTRL4;                                      //[0xF00361BC] : EVR13 SD Control Register 4
    volatile uint32 EVRSDCOEFF1;                                     //[0xF00361C0] : EVR13 SD Coefficient Register 1
    volatile uint32 EVRSDCOEFF2;                                     //[0xF00361C4] : EVR13 SD Coefficient Register 2
    volatile uint32 EVRSDCOEFF3;                                     //[0xF00361C8] : EVR13 SD Coefficient Register 3
    volatile uint32 EVRSDCOEFF4;                                     //[0xF00361CC] : EVR13 SD Coefficient Register 4
    volatile uint32 EVRSDCOEFF5;                                     //[0xF00361D0] : EVR13 SD Coefficient Register 5
    volatile uint32 EVRSDCOEFF6;                                     //[0xF00361D4] : EVR13 SD Coefficient Register 6
    volatile uint32 EVROSCCTRL;                                      //[0xF00361D8] : EVR Oscillator & Bandgap Register
    volatile uint32 RESERVED11[1];                                   //[0xF00361DC...0xF00361DF] : reserved space
    volatile uint32 OVCENABLE;                                       //[0xF00361E0] : Overlay Enable Register
    volatile uint32 OVCCON;                                          //[0xF00361E4] : Overlay Control Register
    volatile uint32 RESERVED12[10];                                  //[0xF00361E8...0xF003620F] : reserved space
    volatile uint32 EICR0;                                           //[0xF0036210] : External Input Channel Register 0
    volatile uint32 EICR1;                                           //[0xF0036214] : External Input Channel Register 1
    volatile uint32 EICR2;                                           //[0xF0036218] : External Input Channel Register 2
    volatile uint32 EICR3;                                           //[0xF003621C] : External Input Channel Register 3
    volatile uint32 EIFR;                                            //[0xF0036220] : External Input Flag Register
    volatile uint32 FMR;                                             //[0xF0036224] : Flag Modification Register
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

/* RBA_REG_SCU_ID_MODREV (R) */
#define RBA_REG_SCU_ID_MODREV_POS                                          RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_ID_MODREV_LEN                                          RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_ID_MODTYPE (R) */
#define RBA_REG_SCU_ID_MODTYPE_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_ID_MODTYPE_LEN                                         RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_ID_MODNUMBER (R) */
#define RBA_REG_SCU_ID_MODNUMBER_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_ID_MODNUMBER_LEN                                       RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_OSCCON_PLLLV (RH) */
#define RBA_REG_SCU_OSCCON_PLLLV_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_OSCCON_PLLLV_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_OSCRES (W) */
#define RBA_REG_SCU_OSCCON_OSCRES_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_OSCCON_OSCRES_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_GAINSEL (RW) */
#define RBA_REG_SCU_OSCCON_GAINSEL_POS                                     RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_OSCCON_GAINSEL_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_OSCCON_MODE (RW) */
#define RBA_REG_SCU_OSCCON_MODE_POS                                        RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_OSCCON_MODE_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_OSCCON_SHBY (RW) */
#define RBA_REG_SCU_OSCCON_SHBY_POS                                        RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_OSCCON_SHBY_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_PLLHV (RH) */
#define RBA_REG_SCU_OSCCON_PLLHV_POS                                       RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_OSCCON_PLLHV_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_X1D (RH) */
#define RBA_REG_SCU_OSCCON_X1D_POS                                         RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_OSCCON_X1D_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_X1DEN (RW) */
#define RBA_REG_SCU_OSCCON_X1DEN_POS                                       RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_OSCCON_X1DEN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_OSCVAL (RW) */
#define RBA_REG_SCU_OSCCON_OSCVAL_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_OSCCON_OSCVAL_LEN                                      RBA_REG_SCU_UL(5)

/* RBA_REG_SCU_OSCCON_APREN (RW) */
#define RBA_REG_SCU_OSCCON_APREN_POS                                       RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_OSCCON_APREN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_CAP0EN (RW) */
#define RBA_REG_SCU_OSCCON_CAP0EN_POS                                      RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_OSCCON_CAP0EN_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_CAP1EN (RW) */
#define RBA_REG_SCU_OSCCON_CAP1EN_POS                                      RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_OSCCON_CAP1EN_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_CAP2EN (RW) */
#define RBA_REG_SCU_OSCCON_CAP2EN_POS                                      RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_OSCCON_CAP2EN_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OSCCON_CAP3EN (RW) */
#define RBA_REG_SCU_OSCCON_CAP3EN_POS                                      RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_OSCCON_CAP3EN_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_VCOBYST (RH) */
#define RBA_REG_SCU_PLLSTAT_VCOBYST_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLSTAT_VCOBYST_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_VCOLOCK (RH) */
#define RBA_REG_SCU_PLLSTAT_VCOLOCK_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PLLSTAT_VCOLOCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_FINDIS (RH) */
#define RBA_REG_SCU_PLLSTAT_FINDIS_POS                                     RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PLLSTAT_FINDIS_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_K1RDY (RH) */
#define RBA_REG_SCU_PLLSTAT_K1RDY_POS                                      RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PLLSTAT_K1RDY_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_K2RDY (RH) */
#define RBA_REG_SCU_PLLSTAT_K2RDY_POS                                      RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PLLSTAT_K2RDY_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLSTAT_MODRUN (RH) */
#define RBA_REG_SCU_PLLSTAT_MODRUN_POS                                     RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PLLSTAT_MODRUN_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_VCOBYP (RW) */
#define RBA_REG_SCU_PLLCON0_VCOBYP_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLCON0_VCOBYP_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_VCOPWD (RW) */
#define RBA_REG_SCU_PLLCON0_VCOPWD_POS                                     RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PLLCON0_VCOPWD_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_MODEN (RW) */
#define RBA_REG_SCU_PLLCON0_MODEN_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PLLCON0_MODEN_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_SETFINDIS (W) */
#define RBA_REG_SCU_PLLCON0_SETFINDIS_POS                                  RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PLLCON0_SETFINDIS_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_CLRFINDIS (W) */
#define RBA_REG_SCU_PLLCON0_CLRFINDIS_POS                                  RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PLLCON0_CLRFINDIS_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_OSCDISCDIS (RW) */
#define RBA_REG_SCU_PLLCON0_OSCDISCDIS_POS                                 RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PLLCON0_OSCDISCDIS_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_NDIV (RW) */
#define RBA_REG_SCU_PLLCON0_NDIV_POS                                       RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_PLLCON0_NDIV_LEN                                       RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_PLLCON0_PLLPWD (RW) */
#define RBA_REG_SCU_PLLCON0_PLLPWD_POS                                     RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_PLLCON0_PLLPWD_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_RESLD (W) */
#define RBA_REG_SCU_PLLCON0_RESLD_POS                                      RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_PLLCON0_RESLD_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLCON0_PDIV (RW) */
#define RBA_REG_SCU_PLLCON0_PDIV_POS                                       RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PLLCON0_PDIV_LEN                                       RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_PLLCON1_K2DIV (RW) */
#define RBA_REG_SCU_PLLCON1_K2DIV_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLCON1_K2DIV_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_PLLCON1_K3DIV (RW) */
#define RBA_REG_SCU_PLLCON1_K3DIV_POS                                      RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PLLCON1_K3DIV_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_PLLCON1_K1DIV (RW) */
#define RBA_REG_SCU_PLLCON1_K1DIV_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_PLLCON1_K1DIV_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_PLLCON2_MODCFG (RW) */
#define RBA_REG_SCU_PLLCON2_MODCFG_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLCON2_MODCFG_LEN                                     RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_PLLERAYSTAT_VCOBYST (RH) */
#define RBA_REG_SCU_PLLERAYSTAT_VCOBYST_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLERAYSTAT_VCOBYST_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_PWDSTAT (RH) */
#define RBA_REG_SCU_PLLERAYSTAT_PWDSTAT_POS                                RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PLLERAYSTAT_PWDSTAT_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_VCOLOCK (RH) */
#define RBA_REG_SCU_PLLERAYSTAT_VCOLOCK_POS                                RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PLLERAYSTAT_VCOLOCK_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_FINDIS (RH) */
#define RBA_REG_SCU_PLLERAYSTAT_FINDIS_POS                                 RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PLLERAYSTAT_FINDIS_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_K1RDY (RH) */
#define RBA_REG_SCU_PLLERAYSTAT_K1RDY_POS                                  RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PLLERAYSTAT_K1RDY_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYSTAT_K2RDY (RH) */
#define RBA_REG_SCU_PLLERAYSTAT_K2RDY_POS                                  RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PLLERAYSTAT_K2RDY_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_VCOBYP (RW) */
#define RBA_REG_SCU_PLLERAYCON0_VCOBYP_POS                                 RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLERAYCON0_VCOBYP_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_VCOPWD (RW) */
#define RBA_REG_SCU_PLLERAYCON0_VCOPWD_POS                                 RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PLLERAYCON0_VCOPWD_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_SETFINDIS (W) */
#define RBA_REG_SCU_PLLERAYCON0_SETFINDIS_POS                              RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PLLERAYCON0_SETFINDIS_LEN                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_CLRFINDIS (W) */
#define RBA_REG_SCU_PLLERAYCON0_CLRFINDIS_POS                              RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PLLERAYCON0_CLRFINDIS_LEN                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_OSCDISCDIS (RW) */
#define RBA_REG_SCU_PLLERAYCON0_OSCDISCDIS_POS                             RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PLLERAYCON0_OSCDISCDIS_LEN                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_NDIV (RW) */
#define RBA_REG_SCU_PLLERAYCON0_NDIV_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_PLLERAYCON0_NDIV_LEN                                   RBA_REG_SCU_UL(5)

/* RBA_REG_SCU_PLLERAYCON0_PLLPWD (RW) */
#define RBA_REG_SCU_PLLERAYCON0_PLLPWD_POS                                 RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_PLLERAYCON0_PLLPWD_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_RESLD (RW) */
#define RBA_REG_SCU_PLLERAYCON0_RESLD_POS                                  RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_PLLERAYCON0_RESLD_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PLLERAYCON0_PDIV (RW) */
#define RBA_REG_SCU_PLLERAYCON0_PDIV_POS                                   RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PLLERAYCON0_PDIV_LEN                                   RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_PLLERAYCON1_K2DIV (RW) */
#define RBA_REG_SCU_PLLERAYCON1_K2DIV_POS                                  RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PLLERAYCON1_K2DIV_LEN                                  RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_PLLERAYCON1_K3DIV (RW) */
#define RBA_REG_SCU_PLLERAYCON1_K3DIV_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PLLERAYCON1_K3DIV_LEN                                  RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_PLLERAYCON1_K1DIV (RW) */
#define RBA_REG_SCU_PLLERAYCON1_K1DIV_POS                                  RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_PLLERAYCON1_K1DIV_LEN                                  RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_CCUCON0_BAUD1DIV (RW) */
#define RBA_REG_SCU_CCUCON0_BAUD1DIV_POS                                   RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON0_BAUD1DIV_LEN                                   RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_BAUD2DIV (RW) */
#define RBA_REG_SCU_CCUCON0_BAUD2DIV_POS                                   RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_CCUCON0_BAUD2DIV_LEN                                   RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_SRIDIV (RW) */
#define RBA_REG_SCU_CCUCON0_SRIDIV_POS                                     RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_CCUCON0_SRIDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_LPDIV (RW) */
#define RBA_REG_SCU_CCUCON0_LPDIV_POS                                      RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_CCUCON0_LPDIV_LEN                                      RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_SPBDIV (RW) */
#define RBA_REG_SCU_CCUCON0_SPBDIV_POS                                     RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_CCUCON0_SPBDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON0_FSI2DIV (RW) */
#define RBA_REG_SCU_CCUCON0_FSI2DIV_POS                                    RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_CCUCON0_FSI2DIV_LEN                                    RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON0_FSIDIV (RW) */
#define RBA_REG_SCU_CCUCON0_FSIDIV_POS                                     RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_CCUCON0_FSIDIV_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON0_ADCCLKSEL (RW) */
#define RBA_REG_SCU_CCUCON0_ADCCLKSEL_POS                                  RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_CCUCON0_ADCCLKSEL_LEN                                  RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON0_CLKSEL (RW) */
#define RBA_REG_SCU_CCUCON0_CLKSEL_POS                                     RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_CCUCON0_CLKSEL_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON0_UP (RW) */
#define RBA_REG_SCU_CCUCON0_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON0_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON0_LCK (RW) */
#define RBA_REG_SCU_CCUCON0_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON0_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON1_CANDIV (RW) */
#define RBA_REG_SCU_CCUCON1_CANDIV_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON1_CANDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_ERAYDIV (RW) */
#define RBA_REG_SCU_CCUCON1_ERAYDIV_POS                                    RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_CCUCON1_ERAYDIV_LEN                                    RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_STMDIV (RW) */
#define RBA_REG_SCU_CCUCON1_STMDIV_POS                                     RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_CCUCON1_STMDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_GTMDIV (RW) */
#define RBA_REG_SCU_CCUCON1_GTMDIV_POS                                     RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_CCUCON1_GTMDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_ETHDIV (RW) */
#define RBA_REG_SCU_CCUCON1_ETHDIV_POS                                     RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_CCUCON1_ETHDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_ASCLINFDIV (RW) */
#define RBA_REG_SCU_CCUCON1_ASCLINFDIV_POS                                 RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_CCUCON1_ASCLINFDIV_LEN                                 RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_ASCLINSDIV (RW) */
#define RBA_REG_SCU_CCUCON1_ASCLINSDIV_POS                                 RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_CCUCON1_ASCLINSDIV_LEN                                 RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_INSEL (RW) */
#define RBA_REG_SCU_CCUCON1_INSEL_POS                                      RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_CCUCON1_INSEL_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON1_UP (RW) */
#define RBA_REG_SCU_CCUCON1_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON1_UP_LEN                                         RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON1_LCK (RW) */
#define RBA_REG_SCU_CCUCON1_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON1_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FDR_STEP (RW) */
#define RBA_REG_SCU_FDR_STEP_POS                                           RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_FDR_STEP_LEN                                           RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_FDR_DM (RW) */
#define RBA_REG_SCU_FDR_DM_POS                                             RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_FDR_DM_LEN                                             RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_FDR_RESULT (RH) */
#define RBA_REG_SCU_FDR_RESULT_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_FDR_RESULT_LEN                                         RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_FDR_DISCLK (RWH) */
#define RBA_REG_SCU_FDR_DISCLK_POS                                         RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_FDR_DISCLK_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EXTCON_EN0 (RW) */
#define RBA_REG_SCU_EXTCON_EN0_POS                                         RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EXTCON_EN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EXTCON_SEL0 (RW) */
#define RBA_REG_SCU_EXTCON_SEL0_POS                                        RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_EXTCON_SEL0_LEN                                        RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EXTCON_EN1 (RW) */
#define RBA_REG_SCU_EXTCON_EN1_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EXTCON_EN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EXTCON_NSEL (RW) */
#define RBA_REG_SCU_EXTCON_NSEL_POS                                        RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_EXTCON_NSEL_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EXTCON_SEL1 (RW) */
#define RBA_REG_SCU_EXTCON_SEL1_POS                                        RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_EXTCON_SEL1_LEN                                        RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EXTCON_DIV1 (RW) */
#define RBA_REG_SCU_EXTCON_DIV1_POS                                        RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EXTCON_DIV1_LEN                                        RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_CCUCON2_BBBDIV (RW) */
#define RBA_REG_SCU_CCUCON2_BBBDIV_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON2_BBBDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON2_UP (W) */
#define RBA_REG_SCU_CCUCON2_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON2_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON2_LCK (RH) */
#define RBA_REG_SCU_CCUCON2_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON2_LCK_LEN                                        RBA_REG_SCU_UL(1)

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

/* RBA_REG_SCU_CCUCON3_UP (W) */
#define RBA_REG_SCU_CCUCON3_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON3_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON3_LCK (RH) */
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

/* RBA_REG_SCU_CCUCON4_UP (W) */
#define RBA_REG_SCU_CCUCON4_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON4_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON4_LCK (RH) */
#define RBA_REG_SCU_CCUCON4_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON4_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON5_MAXDIV (RW) */
#define RBA_REG_SCU_CCUCON5_MAXDIV_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON5_MAXDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON5_EBUDIV (RW) */
#define RBA_REG_SCU_CCUCON5_EBUDIV_POS                                     RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_CCUCON5_EBUDIV_LEN                                     RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CCUCON5_UP (W) */
#define RBA_REG_SCU_CCUCON5_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON5_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON5_LCK (RH) */
#define RBA_REG_SCU_CCUCON5_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON5_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_ESR0 (RH) */
#define RBA_REG_SCU_RSTSTAT_ESR0_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_RSTSTAT_ESR0_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_ESR1 (RH) */
#define RBA_REG_SCU_RSTSTAT_ESR1_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_RSTSTAT_ESR1_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_SMU (RH) */
#define RBA_REG_SCU_RSTSTAT_SMU_POS                                        RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_RSTSTAT_SMU_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_SW (RH) */
#define RBA_REG_SCU_RSTSTAT_SW_POS                                         RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_RSTSTAT_SW_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_STM0 (RH) */
#define RBA_REG_SCU_RSTSTAT_STM0_POS                                       RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_RSTSTAT_STM0_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_STM1 (RH) */
#define RBA_REG_SCU_RSTSTAT_STM1_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_RSTSTAT_STM1_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_STM2 (RH) */
#define RBA_REG_SCU_RSTSTAT_STM2_POS                                       RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_RSTSTAT_STM2_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_PORST (RH) */
#define RBA_REG_SCU_RSTSTAT_PORST_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_RSTSTAT_PORST_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_CB0 (RH) */
#define RBA_REG_SCU_RSTSTAT_CB0_POS                                        RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_RSTSTAT_CB0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_CB1 (RH) */
#define RBA_REG_SCU_RSTSTAT_CB1_POS                                        RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_RSTSTAT_CB1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_CB3 (RH) */
#define RBA_REG_SCU_RSTSTAT_CB3_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_RSTSTAT_CB3_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_EVR13 (RH) */
#define RBA_REG_SCU_RSTSTAT_EVR13_POS                                      RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_RSTSTAT_EVR13_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_EVR33 (RH) */
#define RBA_REG_SCU_RSTSTAT_EVR33_POS                                      RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_RSTSTAT_EVR33_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_SWD (RH) */
#define RBA_REG_SCU_RSTSTAT_SWD_POS                                        RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_RSTSTAT_SWD_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_HSMS (rh) */
#define RBA_REG_SCU_RSTSTAT_HSMS_POS                                       RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_RSTSTAT_HSMS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_HSMA (rh) */
#define RBA_REG_SCU_RSTSTAT_HSMA_POS                                       RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_RSTSTAT_HSMA_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTSTAT_STBYR (RH) */
#define RBA_REG_SCU_RSTSTAT_STBYR_POS                                      RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_RSTSTAT_STBYR_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTCON_ESR0 (RW) */
#define RBA_REG_SCU_RSTCON_ESR0_POS                                        RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_RSTCON_ESR0_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_ESR1 (RW) */
#define RBA_REG_SCU_RSTCON_ESR1_POS                                        RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_RSTCON_ESR1_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_SMU (RW) */
#define RBA_REG_SCU_RSTCON_SMU_POS                                         RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_RSTCON_SMU_LEN                                         RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_SW (RW) */
#define RBA_REG_SCU_RSTCON_SW_POS                                          RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_RSTCON_SW_LEN                                          RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_STM0 (RW) */
#define RBA_REG_SCU_RSTCON_STM0_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_RSTCON_STM0_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_STM1 (RW) */
#define RBA_REG_SCU_RSTCON_STM1_POS                                        RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_RSTCON_STM1_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_RSTCON_STM2 (RW) */
#define RBA_REG_SCU_RSTCON_STM2_POS                                        RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_RSTCON_STM2_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_ARSTDIS_STMODIS (RW) */
#define RBA_REG_SCU_ARSTDIS_STMODIS_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_ARSTDIS_STMODIS_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ARSTDIS_STM1DIS (RW) */
#define RBA_REG_SCU_ARSTDIS_STM1DIS_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_ARSTDIS_STM1DIS_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ARSTDIS_STM2DIS (RW) */
#define RBA_REG_SCU_ARSTDIS_STM2DIS_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_ARSTDIS_STM2DIS_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SWRSTCON_SWRSTREQ (W) */
#define RBA_REG_SCU_SWRSTCON_SWRSTREQ_POS                                  RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_SWRSTCON_SWRSTREQ_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SWRSTCON_RES (RW) */
#define RBA_REG_SCU_SWRSTCON_RES_POS                                       RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_SWRSTCON_RES_LEN                                       RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_RSTCON2_CLRC (W) */
#define RBA_REG_SCU_RSTCON2_CLRC_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_RSTCON2_CLRC_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTCON2_CSS0 (RH) */
#define RBA_REG_SCU_RSTCON2_CSS0_POS                                       RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_RSTCON2_CSS0_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTCON2_CSS1 (RH) */
#define RBA_REG_SCU_RSTCON2_CSS1_POS                                       RBA_REG_SCU_UL(13)
#define RBA_REG_SCU_RSTCON2_CSS1_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_RSTCON2_CSS2 (RH) */
#define RBA_REG_SCU_RSTCON2_CSS2_POS                                       RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_RSTCON2_CSS2_LEN                                       RBA_REG_SCU_UL(1)

/* Compatibility macro */
/* RBA_REG_SCU_RSTCON2_CSS (RW) */
#define RBA_REG_SCU_RSTCON2_CSS_POS                                        RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_RSTCON2_CSS_LEN                                        RBA_REG_SCU_UL(3)

/* End of Compatibility */

/* RBA_REG_SCU_RSTCON2_USRINFO (RW) */
#define RBA_REG_SCU_RSTCON2_USRINFO_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_RSTCON2_USRINFO_LEN                                    RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_EVRRSTCON_RST13TRIM (RW) */
#define RBA_REG_SCU_EVRRSTCON_RST13TRIM_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRRSTCON_RST13TRIM_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRRSTCON_RES (R) */
#define RBA_REG_SCU_EVRRSTCON_RES_POS                                      RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRRSTCON_RES_LEN                                      RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_EVRRSTCON_RST13OFF (RW) */
#define RBA_REG_SCU_EVRRSTCON_RST13OFF_POS                                 RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EVRRSTCON_RST13OFF_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_BPRST13OFF (W) */
#define RBA_REG_SCU_EVRRSTCON_BPRST13OFF_POS                               RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_EVRRSTCON_BPRST13OFF_LEN                               RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_RST33OFF (RW) */
#define RBA_REG_SCU_EVRRSTCON_RST33OFF_POS                                 RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EVRRSTCON_RST33OFF_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_BPRST33OFF (W) */
#define RBA_REG_SCU_EVRRSTCON_BPRST33OFF_POS                               RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EVRRSTCON_BPRST33OFF_LEN                               RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_RSTSWDOFF (RW) */
#define RBA_REG_SCU_EVRRSTCON_RSTSWDOFF_POS                                RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EVRRSTCON_RSTSWDOFF_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_BPRSTSWDOFF (W) */
#define RBA_REG_SCU_EVRRSTCON_BPRSTSWDOFF_POS                              RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_EVRRSTCON_BPRSTSWDOFF_LEN                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_SLCK (RWH) */
#define RBA_REG_SCU_EVRRSTCON_SLCK_POS                                     RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVRRSTCON_SLCK_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRRSTCON_LCK (RH) */
#define RBA_REG_SCU_EVRRSTCON_LCK_POS                                      RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRRSTCON_LCK_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ESRCFG0_EDCON (RW) */
#define RBA_REG_SCU_ESRCFG0_EDCON_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_ESRCFG0_EDCON_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_ESRCFG1_EDCON (RW) */
#define RBA_REG_SCU_ESRCFG1_EDCON_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_ESRCFG1_EDCON_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_ESROCFG_ARI (RH) */
#define RBA_REG_SCU_ESROCFG_ARI_POS                                        RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_ESROCFG_ARI_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ESROCFG_ARC (W) */
#define RBA_REG_SCU_ESROCFG_ARC_POS                                        RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_ESROCFG_ARC_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SYSCON_CCTRIG0 (RW) */
#define RBA_REG_SCU_SYSCON_CCTRIG0_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_SYSCON_CCTRIG0_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SYSCON_RAMINTM (W) */
#define RBA_REG_SCU_SYSCON_RAMINTM_POS                                     RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_SYSCON_RAMINTM_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_SYSCON_SETLUDIS (W) */
#define RBA_REG_SCU_SYSCON_SETLUDIS_POS                                    RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_SYSCON_SETLUDIS_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SYSCON_DATM (RW) */
#define RBA_REG_SCU_SYSCON_DATM_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_SYSCON_DATM_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON6_CPU0DIV (RW) */
#define RBA_REG_SCU_CCUCON6_CPU0DIV_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON6_CPU0DIV_LEN                                    RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON7_CPU1DIV (RW) */
#define RBA_REG_SCU_CCUCON7_CPU1DIV_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON7_CPU1DIV_LEN                                    RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON8_CPU2DIV (RW) */
#define RBA_REG_SCU_CCUCON8_CPU2DIV_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON8_CPU2DIV_LEN                                    RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON9_ADCDIV (RW) */
#define RBA_REG_SCU_CCUCON9_ADCDIV_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CCUCON9_ADCDIV_LEN                                     RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CCUCON9_ADCSEL (RW) */
#define RBA_REG_SCU_CCUCON9_ADCSEL_POS                                     RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_CCUCON9_ADCSEL_LEN                                     RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CCUCON9_SCLK (RW) */
#define RBA_REG_SCU_CCUCON9_SCLK_POS                                       RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_CCUCON9_SCLK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON9_UP (W) */
#define RBA_REG_SCU_CCUCON9_UP_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CCUCON9_UP_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CCUCON9_LCK (RH) */
#define RBA_REG_SCU_CCUCON9_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_CCUCON9_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDR_PD0 (RW) */
#define RBA_REG_SCU_PDR_PD0_POS                                            RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PDR_PD0_LEN                                            RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PDR_PL0 (RW) */
#define RBA_REG_SCU_PDR_PL0_POS                                            RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PDR_PL0_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDR_PD1 (RW) */
#define RBA_REG_SCU_PDR_PD1_POS                                            RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PDR_PD1_LEN                                            RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PDR_PL1 (RW) */
#define RBA_REG_SCU_PDR_PL1_POS                                            RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PDR_PL1_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IOCR_PC0 (RW) */
#define RBA_REG_SCU_IOCR_PC0_POS                                           RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_IOCR_PC0_LEN                                           RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_IOCR_PC1 (RW) */
#define RBA_REG_SCU_IOCR_PC1_POS                                           RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_IOCR_PC1_LEN                                           RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_OUT_P0 (RWH) */
#define RBA_REG_SCU_OUT_P0_POS                                             RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_OUT_P0_LEN                                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OUT_P1 (RWH) */
#define RBA_REG_SCU_OUT_P1_POS                                             RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_OUT_P1_LEN                                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OMR_PS0 (W) */
#define RBA_REG_SCU_OMR_PS0_POS                                            RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_OMR_PS0_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OMR_PS1 (W) */
#define RBA_REG_SCU_OMR_PS1_POS                                            RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_OMR_PS1_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OMR_PCL0 (W) */
#define RBA_REG_SCU_OMR_PCL0_POS                                           RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_OMR_PCL0_LEN                                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OMR_PCL1 (W) */
#define RBA_REG_SCU_OMR_PCL1_POS                                           RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_OMR_PCL1_LEN                                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IN_P0 (RH) */
#define RBA_REG_SCU_IN_P0_POS                                              RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_IN_P0_LEN                                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IN_P1 (RH) */
#define RBA_REG_SCU_IN_P1_POS                                              RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_IN_P1_LEN                                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_EVR13 (RH) */
#define RBA_REG_SCU_EVRSTAT_EVR13_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSTAT_EVR13_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_OV13 (RH) */
#define RBA_REG_SCU_EVRSTAT_OV13_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_EVRSTAT_OV13_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_EVR33 (RH) */
#define RBA_REG_SCU_EVRSTAT_EVR33_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_EVRSTAT_EVR33_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_OV33 (RH) */
#define RBA_REG_SCU_EVRSTAT_OV33_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_EVRSTAT_OV33_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_OVSWD (RH) */
#define RBA_REG_SCU_EVRSTAT_OVSWD_POS                                      RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EVRSTAT_OVSWD_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_UV13 (RH) */
#define RBA_REG_SCU_EVRSTAT_UV13_POS                                       RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_EVRSTAT_UV13_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_UV33 (RH) */
#define RBA_REG_SCU_EVRSTAT_UV33_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_EVRSTAT_UV33_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_UVSWD (RH) */
#define RBA_REG_SCU_EVRSTAT_UVSWD_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_EVRSTAT_UVSWD_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_EXTPASS13 (RH) */
#define RBA_REG_SCU_EVRSTAT_EXTPASS13_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSTAT_EXTPASS13_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_EXTPASS33 (RH) */
#define RBA_REG_SCU_EVRSTAT_EXTPASS33_POS                                  RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_EVRSTAT_EXTPASS33_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSTAT_BGPROK (RH) */
#define RBA_REG_SCU_EVRSTAT_BGPROK_POS                                     RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EVRSTAT_BGPROK_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRDVSTAT_DVS13TRIM (RH) */
#define RBA_REG_SCU_EVRDVSTAT_DVS13TRIM_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRDVSTAT_DVS13TRIM_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRDVSTAT_DVS33TRIM (RH) */
#define RBA_REG_SCU_EVRDVSTAT_DVS33TRIM_POS                                RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRDVSTAT_DVS33TRIM_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRDVSTAT_VAL (RH) */
#define RBA_REG_SCU_EVRDVSTAT_VAL_POS                                      RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRDVSTAT_VAL_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR13CON_RES (R) */
#define RBA_REG_SCU_EVR13CON_RES_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVR13CON_RES_LEN                                       RBA_REG_SCU_UL(28)

/* RBA_REG_SCU_EVR13CON_EVR13OFF (RW) */
#define RBA_REG_SCU_EVR13CON_EVR13OFF_POS                                  RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EVR13CON_EVR13OFF_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR13CON_BPEVR13OFF (W) */
#define RBA_REG_SCU_EVR13CON_BPEVR13OFF_POS                                RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_EVR13CON_BPEVR13OFF_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR13CON_LCK (RH) */
#define RBA_REG_SCU_EVR13CON_LCK_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVR13CON_LCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR33CON_RES (R) */
#define RBA_REG_SCU_EVR33CON_RES_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVR33CON_RES_LEN                                       RBA_REG_SCU_UL(28)

/* RBA_REG_SCU_EVR33CON_EVR33OFF (RW) */
#define RBA_REG_SCU_EVR33CON_EVR33OFF_POS                                  RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EVR33CON_EVR33OFF_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR33CON_BPEVR33OFF (W) */
#define RBA_REG_SCU_EVR33CON_BPEVR33OFF_POS                                RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_EVR33CON_BPEVR33OFF_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVR33CON_LCK (RH) */
#define RBA_REG_SCU_EVR33CON_LCK_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVR33CON_LCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_HWCFG (RH) */
#define RBA_REG_SCU_STSTAT_HWCFG_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_STSTAT_HWCFG_LEN                                       RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_STSTAT_FTM (RH) */
#define RBA_REG_SCU_STSTAT_FTM_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_STSTAT_FTM_LEN                                         RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_STSTAT_MODE (RH) */
#define RBA_REG_SCU_STSTAT_MODE_POS                                        RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_STSTAT_MODE_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_FCBAE (RH) */
#define RBA_REG_SCU_STSTAT_FCBAE_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_STSTAT_FCBAE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_LUDIS (RH) */
#define RBA_REG_SCU_STSTAT_LUDIS_POS                                       RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_STSTAT_LUDIS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_RES (RH) */
#define RBA_REG_SCU_STSTAT_RES_POS                                         RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_STSTAT_RES_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_TRSTL (RH) */
#define RBA_REG_SCU_STSTAT_TRSTL_POS                                       RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_STSTAT_TRSTL_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_SPDEN (RH) */
#define RBA_REG_SCU_STSTAT_SPDEN_POS                                       RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_STSTAT_SPDEN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_STSTAT_RAMINT (RH) */
#define RBA_REG_SCU_STSTAT_RAMINT_POS                                      RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_STSTAT_RAMINT_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_ESR1WKEN (RW) */
#define RBA_REG_SCU_PMSWCR0_ESR1WKEN_POS                                   RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PMSWCR0_ESR1WKEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PINAWKEN (RW) */
#define RBA_REG_SCU_PMSWCR0_PINAWKEN_POS                                   RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMSWCR0_PINAWKEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PINBWKEN (RW) */
#define RBA_REG_SCU_PMSWCR0_PINBWKEN_POS                                   RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PMSWCR0_PINBWKEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_ESR0DFEN (RW) */
#define RBA_REG_SCU_PMSWCR0_ESR0DFEN_POS                                   RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PMSWCR0_ESR0DFEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_ESR0EDCON (RW) */
#define RBA_REG_SCU_PMSWCR0_ESR0EDCON_POS                                  RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PMSWCR0_ESR0EDCON_LEN                                  RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWCR0_ESR1DFEN (RW) */
#define RBA_REG_SCU_PMSWCR0_ESR1DFEN_POS                                   RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PMSWCR0_ESR1DFEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_ESR1EDCON (RW) */
#define RBA_REG_SCU_PMSWCR0_ESR1EDCON_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMSWCR0_ESR1EDCON_LEN                                  RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWCR0_PINADFEN (RW) */
#define RBA_REG_SCU_PMSWCR0_PINADFEN_POS                                   RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_PMSWCR0_PINADFEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PINAEDCON (RW) */
#define RBA_REG_SCU_PMSWCR0_PINAEDCON_POS                                  RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_PMSWCR0_PINAEDCON_LEN                                  RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWCR0_PINBDFEN (RW) */
#define RBA_REG_SCU_PMSWCR0_PINBDFEN_POS                                   RBA_REG_SCU_UL(13)
#define RBA_REG_SCU_PMSWCR0_PINBDFEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PINBEDCON (RW) */
#define RBA_REG_SCU_PMSWCR0_PINBEDCON_POS                                  RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_PMSWCR0_PINBEDCON_LEN                                  RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWCR0_STBYRAMSEL (RW) */
#define RBA_REG_SCU_PMSWCR0_STBYRAMSEL_POS                                 RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_PMSWCR0_STBYRAMSEL_LEN                                 RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWCR0_TRISTEN (W) */
#define RBA_REG_SCU_PMSWCR0_TRISTEN_POS                                    RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_PMSWCR0_TRISTEN_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_TRISTREQ (RW) */
#define RBA_REG_SCU_PMSWCR0_TRISTREQ_POS                                   RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_PMSWCR0_TRISTREQ_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PORSTDF (RW) */
#define RBA_REG_SCU_PMSWCR0_PORSTDF_POS                                    RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_PMSWCR0_PORSTDF_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_PWRWKEN (RW) */
#define RBA_REG_SCU_PMSWCR0_PWRWKEN_POS                                    RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PMSWCR0_PWRWKEN_LEN                                    RBA_REG_SCU_UL(1)

/* Compatibility macro */
/* RBA_REG_SCU_PMSWCR0_PORSTWKP (rw) */
#define RBA_REG_SCU_PMSWCR0_PORSTWKP_POS                                   RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PMSWCR0_PORSTWKP_LEN                                   RBA_REG_SCU_UL(1)

/* End of Compatibility */

/* RBA_REG_SCU_PMSWCR0_DCDCSYNC (RW) */
#define RBA_REG_SCU_PMSWCR0_DCDCSYNC_POS                                   RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_PMSWCR0_DCDCSYNC_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_BLNKFIL (RW) */
#define RBA_REG_SCU_PMSWCR0_BLNKFIL_POS                                    RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_PMSWCR0_BLNKFIL_LEN                                    RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMSWCR0_ESR0TRIST (RW) */
#define RBA_REG_SCU_PMSWCR0_ESR0TRIST_POS                                  RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_PMSWCR0_ESR0TRIST_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR0_LCK (RH) */
#define RBA_REG_SCU_PMSWCR0_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_PMSWCR0_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_ESR1WKP (RH) */
#define RBA_REG_SCU_PMSWSTAT_ESR1WKP_POS                                   RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMSWSTAT_ESR1WKP_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_ESR1OVRUN (RH) */
#define RBA_REG_SCU_PMSWSTAT_ESR1OVRUN_POS                                 RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PMSWSTAT_ESR1OVRUN_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PINAWKP (RH) */
#define RBA_REG_SCU_PMSWSTAT_PINAWKP_POS                                   RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PMSWSTAT_PINAWKP_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PINAOVRUN (RH) */
#define RBA_REG_SCU_PMSWSTAT_PINAOVRUN_POS                                 RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PMSWSTAT_PINAOVRUN_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PINBWKP (RH) */
#define RBA_REG_SCU_PMSWSTAT_PINBWKP_POS                                   RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PMSWSTAT_PINBWKP_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PINBOVRUN (RH) */
#define RBA_REG_SCU_PMSWSTAT_PINBOVRUN_POS                                 RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PMSWSTAT_PINBOVRUN_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PWRWKP (RH) */
#define RBA_REG_SCU_PMSWSTAT_PWRWKP_POS                                    RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMSWSTAT_PWRWKP_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PORSTDF (RH) */
#define RBA_REG_SCU_PMSWSTAT_PORSTDF_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_PMSWSTAT_PORSTDF_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_HWCFGEVR (RH) */
#define RBA_REG_SCU_PMSWSTAT_HWCFGEVR_POS                                  RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_PMSWSTAT_HWCFGEVR_LEN                                  RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMSWSTAT_STBYRAM (RH) */
#define RBA_REG_SCU_PMSWSTAT_STBYRAM_POS                                   RBA_REG_SCU_UL(13)
#define RBA_REG_SCU_PMSWSTAT_STBYRAM_LEN                                   RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMSWSTAT_TRIST (RH) */
#define RBA_REG_SCU_PMSWSTAT_TRIST_POS                                     RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_PMSWSTAT_TRIST_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_ESR1WKEN (RH) */
#define RBA_REG_SCU_PMSWSTAT_ESR1WKEN_POS                                  RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_PMSWSTAT_ESR1WKEN_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PINAWKEN (RH) */
#define RBA_REG_SCU_PMSWSTAT_PINAWKEN_POS                                  RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_PMSWSTAT_PINAWKEN_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PINBWKEN (RH) */
#define RBA_REG_SCU_PMSWSTAT_PINBWKEN_POS                                  RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_PMSWSTAT_PINBWKEN_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_PWRWKEN (RH) */
#define RBA_REG_SCU_PMSWSTAT_PWRWKEN_POS                                   RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_PMSWSTAT_PWRWKEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTAT_BLNKFIL (RH) */
#define RBA_REG_SCU_PMSWSTAT_BLNKFIL_POS                                   RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PMSWSTAT_BLNKFIL_LEN                                   RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMSWSTAT_ESR0TRIST (RH) */
#define RBA_REG_SCU_PMSWSTAT_ESR0TRIST_POS                                 RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_PMSWSTAT_ESR0TRIST_LEN                                 RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_ESR1WKPCLR (W) */
#define RBA_REG_SCU_PMSWSTATCLR_ESR1WKPCLR_POS                             RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMSWSTATCLR_ESR1WKPCLR_LEN                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_ESR1OVRUNCLR (W) */
#define RBA_REG_SCU_PMSWSTATCLR_ESR1OVRUNCLR_POS                           RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PMSWSTATCLR_ESR1OVRUNCLR_LEN                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_PINAWKPCLR (W) */
#define RBA_REG_SCU_PMSWSTATCLR_PINAWKPCLR_POS                             RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PMSWSTATCLR_PINAWKPCLR_LEN                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_PINAOVRUNCLR (W) */
#define RBA_REG_SCU_PMSWSTATCLR_PINAOVRUNCLR_POS                           RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PMSWSTATCLR_PINAOVRUNCLR_LEN                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_PINBWKPCLR (W) */
#define RBA_REG_SCU_PMSWSTATCLR_PINBWKPCLR_POS                             RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PMSWSTATCLR_PINBWKPCLR_LEN                             RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_PINBOVRUNCLR (W) */
#define RBA_REG_SCU_PMSWSTATCLR_PINBOVRUNCLR_POS                           RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PMSWSTATCLR_PINBOVRUNCLR_LEN                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWSTATCLR_PWRWKPCLR (W) */
#define RBA_REG_SCU_PMSWSTATCLR_PWRWKPCLR_POS                              RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMSWSTATCLR_PWRWKPCLR_LEN                              RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMCSR0_REQSLP (RWH) */
#define RBA_REG_SCU_PMCSR0_REQSLP_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PMCSR0_REQSLP_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMCSR0_SMUSLP (RWH) */
#define RBA_REG_SCU_PMCSR0_SMUSLP_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMCSR0_SMUSLP_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMCSR0_PMST (RH) */
#define RBA_REG_SCU_PMCSR0_PMST_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMCSR0_PMST_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMCSR1_REQSLP (rwh) */
#define RBA_REG_SCU_PMCSR1_REQSLP_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PMCSR1_REQSLP_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMCSR1_SMUSLP (rwh) */
#define RBA_REG_SCU_PMCSR1_SMUSLP_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMCSR1_SMUSLP_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMCSR1_PMST (rh) */
#define RBA_REG_SCU_PMCSR1_PMST_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMCSR1_PMST_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMCSR2_REQSLP (rwh) */
#define RBA_REG_SCU_PMCSR2_REQSLP_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PMCSR2_REQSLP_LEN                                      RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_PMCSR2_SMUSLP (rwh) */
#define RBA_REG_SCU_PMCSR2_SMUSLP_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PMCSR2_SMUSLP_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMCSR2_PMST (rh) */
#define RBA_REG_SCU_PMCSR2_PMST_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMCSR2_PMST_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_DTSSTAT_RESULT (RH) */
#define RBA_REG_SCU_DTSSTAT_RESULT_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_DTSSTAT_RESULT_LEN                                     RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_DTSSTAT_RDY (RH) */
#define RBA_REG_SCU_DTSSTAT_RDY_POS                                        RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_DTSSTAT_RDY_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSSTAT_BUSY (RH) */
#define RBA_REG_SCU_DTSSTAT_BUSY_POS                                       RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_DTSSTAT_BUSY_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSCON_PWD (RW) */
#define RBA_REG_SCU_DTSCON_PWD_POS                                         RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_DTSCON_PWD_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSCON_START (W) */
#define RBA_REG_SCU_DTSCON_START_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_DTSCON_START_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSCON_CAL (RW) */
#define RBA_REG_SCU_DTSCON_CAL_POS                                         RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_DTSCON_CAL_LEN                                         RBA_REG_SCU_UL(20)

/* RBA_REG_SCU_DTSCON_SLCK (RW) */
#define RBA_REG_SCU_DTSCON_SLCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_DTSCON_SLCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR1_CPUIDLSEL (RW) */
#define RBA_REG_SCU_PMSWCR1_CPUIDLSEL_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_PMSWCR1_CPUIDLSEL_LEN                                  RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMSWCR1_IRADIS (RW) */
#define RBA_REG_SCU_PMSWCR1_IRADIS_POS                                     RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_PMSWCR1_IRADIS_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR1_CPUSEL (RW) */
#define RBA_REG_SCU_PMSWCR1_CPUSEL_POS                                     RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_PMSWCR1_CPUSEL_LEN                                     RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_PMSWCR1_STBYEVEN (W) */
#define RBA_REG_SCU_PMSWCR1_STBYEVEN_POS                                   RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_PMSWCR1_STBYEVEN_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PMSWCR1_STBYEV (RW) */
#define RBA_REG_SCU_PMSWCR1_STBYEV_POS                                     RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_PMSWCR1_STBYEV_LEN                                     RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_WDTSCON0_ENDINIT (RWH) */
#define RBA_REG_SCU_WDTSCON0_ENDINIT_POS                                   RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTSCON0_ENDINIT_LEN                                   RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON0_LCK (RWH) */
#define RBA_REG_SCU_WDTSCON0_LCK_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTSCON0_LCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON0_PW (RWH) */
#define RBA_REG_SCU_WDTSCON0_PW_POS                                        RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTSCON0_PW_LEN                                        RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_WDTSCON0_REL (RW) */
#define RBA_REG_SCU_WDTSCON0_REL_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTSCON0_REL_LEN                                       RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTSCON1_CLRIRF (RWH) */
#define RBA_REG_SCU_WDTSCON1_CLRIRF_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTSCON1_CLRIRF_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_IR0 (RW) */
#define RBA_REG_SCU_WDTSCON1_IR0_POS                                       RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTSCON1_IR0_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_DR (RW) */
#define RBA_REG_SCU_WDTSCON1_DR_POS                                        RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTSCON1_DR_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_IR1 (RW) */
#define RBA_REG_SCU_WDTSCON1_IR1_POS                                       RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTSCON1_IR1_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_UR (RW) */
#define RBA_REG_SCU_WDTSCON1_UR_POS                                        RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTSCON1_UR_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_PAR (RW) */
#define RBA_REG_SCU_WDTSCON1_PAR_POS                                       RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTSCON1_PAR_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_TCR (RW) */
#define RBA_REG_SCU_WDTSCON1_TCR_POS                                       RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTSCON1_TCR_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSCON1_TCTR (RW) */
#define RBA_REG_SCU_WDTSCON1_TCTR_POS                                      RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTSCON1_TCTR_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTSSR_AE (RH) */
#define RBA_REG_SCU_WDTSSR_AE_POS                                          RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTSSR_AE_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_OE (RH) */
#define RBA_REG_SCU_WDTSSR_OE_POS                                          RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTSSR_OE_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_IS0 (RH) */
#define RBA_REG_SCU_WDTSSR_IS0_POS                                         RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTSSR_IS0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_DS (RH) */
#define RBA_REG_SCU_WDTSSR_DS_POS                                          RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTSSR_DS_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_TO (RH) */
#define RBA_REG_SCU_WDTSSR_TO_POS                                          RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_WDTSSR_TO_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_IS1 (RH) */
#define RBA_REG_SCU_WDTSSR_IS1_POS                                         RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTSSR_IS1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_US (RH) */
#define RBA_REG_SCU_WDTSSR_US_POS                                          RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTSSR_US_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_PAS (RH) */
#define RBA_REG_SCU_WDTSSR_PAS_POS                                         RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTSSR_PAS_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_TCS (RH) */
#define RBA_REG_SCU_WDTSSR_TCS_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTSSR_TCS_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTSSR_TCT (RH) */
#define RBA_REG_SCU_WDTSSR_TCT_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTSSR_TCT_LEN                                         RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTSSR_TIM (RH) */
#define RBA_REG_SCU_WDTSSR_TIM_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTSSR_TIM_LEN                                         RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_EMSR_POL (RW) */
#define RBA_REG_SCU_EMSR_POL_POS                                           RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EMSR_POL_LEN                                           RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_MODE (RW) */
#define RBA_REG_SCU_EMSR_MODE_POS                                          RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_EMSR_MODE_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_ENON (RW) */
#define RBA_REG_SCU_EMSR_ENON_POS                                          RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_EMSR_ENON_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_PSEL (RW) */
#define RBA_REG_SCU_EMSR_PSEL_POS                                          RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_EMSR_PSEL_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_EMSF (RH) */
#define RBA_REG_SCU_EMSR_EMSF_POS                                          RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EMSR_EMSF_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_SEMSF (RH) */
#define RBA_REG_SCU_EMSR_SEMSF_POS                                         RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_EMSR_SEMSF_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EMSR_EMSFM (W) */
#define RBA_REG_SCU_EMSR_EMSFM_POS                                         RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EMSR_EMSFM_LEN                                         RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EMSR_SEMSFM (W) */
#define RBA_REG_SCU_EMSR_SEMSFM_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EMSR_SEMSFM_LEN                                        RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_WDTCPU0CON0_ENDINIT (RWH) */
#define RBA_REG_SCU_WDTCPU0CON0_ENDINIT_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU0CON0_ENDINIT_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON0_LCK (RWH) */
#define RBA_REG_SCU_WDTCPU0CON0_LCK_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU0CON0_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON0_PW (RWH) */
#define RBA_REG_SCU_WDTCPU0CON0_PW_POS                                     RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU0CON0_PW_LEN                                     RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_WDTCPU0CON0_REL (RW) */
#define RBA_REG_SCU_WDTCPU0CON0_REL_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU0CON0_REL_LEN                                    RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTCPU0CON1_IR0 (RW) */
#define RBA_REG_SCU_WDTCPU0CON1_IR0_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU0CON1_IR0_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_DR (RW) */
#define RBA_REG_SCU_WDTCPU0CON1_DR_POS                                     RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU0CON1_DR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_IR1 (RW) */
#define RBA_REG_SCU_WDTCPU0CON1_IR1_POS                                    RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU0CON1_IR1_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_UR (RW) */
#define RBA_REG_SCU_WDTCPU0CON1_UR_POS                                     RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU0CON1_UR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_PAR (RW) */
#define RBA_REG_SCU_WDTCPU0CON1_PAR_POS                                    RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU0CON1_PAR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_TCR (RW) */
#define RBA_REG_SCU_WDTCPU0CON1_TCR_POS                                    RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU0CON1_TCR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0CON1_TCTR (RW) */
#define RBA_REG_SCU_WDTCPU0CON1_TCTR_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU0CON1_TCTR_LEN                                   RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU0SR_AE (RH) */
#define RBA_REG_SCU_WDTCPU0SR_AE_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU0SR_AE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_OE (RH) */
#define RBA_REG_SCU_WDTCPU0SR_OE_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU0SR_OE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_IS0 (RH) */
#define RBA_REG_SCU_WDTCPU0SR_IS0_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU0SR_IS0_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_DS (RH) */
#define RBA_REG_SCU_WDTCPU0SR_DS_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU0SR_DS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_TO (RH) */
#define RBA_REG_SCU_WDTCPU0SR_TO_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_WDTCPU0SR_TO_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_IS1 (RH) */
#define RBA_REG_SCU_WDTCPU0SR_IS1_POS                                      RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU0SR_IS1_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_US (RH) */
#define RBA_REG_SCU_WDTCPU0SR_US_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU0SR_US_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_PAS (RH) */
#define RBA_REG_SCU_WDTCPU0SR_PAS_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU0SR_PAS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_TCS (RH) */
#define RBA_REG_SCU_WDTCPU0SR_TCS_POS                                      RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU0SR_TCS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU0SR_TCT (RH) */
#define RBA_REG_SCU_WDTCPU0SR_TCT_POS                                      RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU0SR_TCT_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU0SR_TIM (RH) */
#define RBA_REG_SCU_WDTCPU0SR_TIM_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU0SR_TIM_LEN                                      RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTCPU1CON0_ENDINIT (RWH) */
#define RBA_REG_SCU_WDTCPU1CON0_ENDINIT_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU1CON0_ENDINIT_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON0_LCK (RWH) */
#define RBA_REG_SCU_WDTCPU1CON0_LCK_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU1CON0_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON0_PW (RWH) */
#define RBA_REG_SCU_WDTCPU1CON0_PW_POS                                     RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU1CON0_PW_LEN                                     RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_WDTCPU1CON0_REL (RW) */
#define RBA_REG_SCU_WDTCPU1CON0_REL_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU1CON0_REL_LEN                                    RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTCPU1CON1_IR0 (RW) */
#define RBA_REG_SCU_WDTCPU1CON1_IR0_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU1CON1_IR0_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_DR (RW) */
#define RBA_REG_SCU_WDTCPU1CON1_DR_POS                                     RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU1CON1_DR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_IR1 (RW) */
#define RBA_REG_SCU_WDTCPU1CON1_IR1_POS                                    RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU1CON1_IR1_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_UR (RW) */
#define RBA_REG_SCU_WDTCPU1CON1_UR_POS                                     RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU1CON1_UR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_PAR (RW) */
#define RBA_REG_SCU_WDTCPU1CON1_PAR_POS                                    RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU1CON1_PAR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_TCR (RW) */
#define RBA_REG_SCU_WDTCPU1CON1_TCR_POS                                    RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU1CON1_TCR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1CON1_TCTR (RW) */
#define RBA_REG_SCU_WDTCPU1CON1_TCTR_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU1CON1_TCTR_LEN                                   RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU1SR_AE (RH) */
#define RBA_REG_SCU_WDTCPU1SR_AE_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU1SR_AE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_OE (RH) */
#define RBA_REG_SCU_WDTCPU1SR_OE_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU1SR_OE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_IS0 (RH) */
#define RBA_REG_SCU_WDTCPU1SR_IS0_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU1SR_IS0_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_DS (RH) */
#define RBA_REG_SCU_WDTCPU1SR_DS_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU1SR_DS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_TO (RH) */
#define RBA_REG_SCU_WDTCPU1SR_TO_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_WDTCPU1SR_TO_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_IS1 (RH) */
#define RBA_REG_SCU_WDTCPU1SR_IS1_POS                                      RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU1SR_IS1_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_US (RH) */
#define RBA_REG_SCU_WDTCPU1SR_US_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU1SR_US_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_PAS (RH) */
#define RBA_REG_SCU_WDTCPU1SR_PAS_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU1SR_PAS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_TCS (RH) */
#define RBA_REG_SCU_WDTCPU1SR_TCS_POS                                      RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU1SR_TCS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU1SR_TCT (RH) */
#define RBA_REG_SCU_WDTCPU1SR_TCT_POS                                      RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU1SR_TCT_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU1SR_TIM (RH) */
#define RBA_REG_SCU_WDTCPU1SR_TIM_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU1SR_TIM_LEN                                      RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTCPU2CON0_ENDINIT (RWH) */
#define RBA_REG_SCU_WDTCPU2CON0_ENDINIT_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU2CON0_ENDINIT_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON0_LCK (RWH) */
#define RBA_REG_SCU_WDTCPU2CON0_LCK_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU2CON0_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON0_PW (RWH) */
#define RBA_REG_SCU_WDTCPU2CON0_PW_POS                                     RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU2CON0_PW_LEN                                     RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_WDTCPU2CON0_REL (RW) */
#define RBA_REG_SCU_WDTCPU2CON0_REL_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU2CON0_REL_LEN                                    RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_WDTCPU2CON1_IR0 (RW) */
#define RBA_REG_SCU_WDTCPU2CON1_IR0_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU2CON1_IR0_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_DR (RW) */
#define RBA_REG_SCU_WDTCPU2CON1_DR_POS                                     RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU2CON1_DR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_IR1 (RW) */
#define RBA_REG_SCU_WDTCPU2CON1_IR1_POS                                    RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU2CON1_IR1_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_UR (RW) */
#define RBA_REG_SCU_WDTCPU2CON1_UR_POS                                     RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU2CON1_UR_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_PAR (RW) */
#define RBA_REG_SCU_WDTCPU2CON1_PAR_POS                                    RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU2CON1_PAR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_TCR (RW) */
#define RBA_REG_SCU_WDTCPU2CON1_TCR_POS                                    RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU2CON1_TCR_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2CON1_TCTR (RW) */
#define RBA_REG_SCU_WDTCPU2CON1_TCTR_POS                                   RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU2CON1_TCTR_LEN                                   RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU2SR_AE (RH) */
#define RBA_REG_SCU_WDTCPU2SR_AE_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU2SR_AE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_OE (RH) */
#define RBA_REG_SCU_WDTCPU2SR_OE_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU2SR_OE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_IS0 (RH) */
#define RBA_REG_SCU_WDTCPU2SR_IS0_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU2SR_IS0_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_DS (RH) */
#define RBA_REG_SCU_WDTCPU2SR_DS_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU2SR_DS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_TO (RH) */
#define RBA_REG_SCU_WDTCPU2SR_TO_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_WDTCPU2SR_TO_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_IS1 (RH) */
#define RBA_REG_SCU_WDTCPU2SR_IS1_POS                                      RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU2SR_IS1_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_US (RH) */
#define RBA_REG_SCU_WDTCPU2SR_US_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU2SR_US_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_PAS (RH) */
#define RBA_REG_SCU_WDTCPU2SR_PAS_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU2SR_PAS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_TCS (RH) */
#define RBA_REG_SCU_WDTCPU2SR_TCS_POS                                      RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU2SR_TCS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_TCT (RH) */
#define RBA_REG_SCU_WDTCPU2SR_TCT_POS                                      RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU2SR_TCT_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU2SR_TIM (RH) */
#define RBA_REG_SCU_WDTCPU2SR_TIM_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU2SR_TIM_LEN                                      RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_TRAPSTAT_ESR0T (RH) */
#define RBA_REG_SCU_TRAPSTAT_ESR0T_POS                                     RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_TRAPSTAT_ESR0T_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSTAT_ESR1T (RH) */
#define RBA_REG_SCU_TRAPSTAT_ESR1T_POS                                     RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_TRAPSTAT_ESR1T_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSTAT_SMUT (RH) */
#define RBA_REG_SCU_TRAPSTAT_SMUT_POS                                      RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_TRAPSTAT_SMUT_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSET_ESR0T (W) */
#define RBA_REG_SCU_TRAPSET_ESR0T_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_TRAPSET_ESR0T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSET_ESR1T (W) */
#define RBA_REG_SCU_TRAPSET_ESR1T_POS                                      RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_TRAPSET_ESR1T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPSET_SMUT (W) */
#define RBA_REG_SCU_TRAPSET_SMUT_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_TRAPSET_SMUT_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPCLR_ESR0T (W) */
#define RBA_REG_SCU_TRAPCLR_ESR0T_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_TRAPCLR_ESR0T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPCLR_ESR1T (W) */
#define RBA_REG_SCU_TRAPCLR_ESR1T_POS                                      RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_TRAPCLR_ESR1T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPCLR_SMUT (W) */
#define RBA_REG_SCU_TRAPCLR_SMUT_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_TRAPCLR_SMUT_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPDIS_ESR0T (RW) */
#define RBA_REG_SCU_TRAPDIS_ESR0T_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_TRAPDIS_ESR0T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPDIS_ESR1T (RW) */
#define RBA_REG_SCU_TRAPDIS_ESR1T_POS                                      RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_TRAPDIS_ESR1T_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_TRAPDIS_SMUT (RW) */
#define RBA_REG_SCU_TRAPDIS_SMUT_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_TRAPDIS_SMUT_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LCLCON0_LS (R) */
#define RBA_REG_SCU_LCLCON0_LS_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_LCLCON0_LS_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LCLCON0_LSEN (RW) */
#define RBA_REG_SCU_LCLCON0_LSEN_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_LCLCON0_LSEN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LCLCON1_LS (RH) */
#define RBA_REG_SCU_LCLCON1_LS_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_LCLCON1_LS_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LCLCON1_LSEN (RW) */
#define RBA_REG_SCU_LCLCON1_LSEN_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_LCLCON1_LSEN_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LCLTEST_LCLT0 (R) */
#define RBA_REG_SCU_LCLTEST_LCLT0_POS                                      RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_LCLTEST_LCLT0_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LCLTEST_LCLT1 (RWH) */
#define RBA_REG_SCU_LCLTEST_LCLT1_POS                                      RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_LCLTEST_LCLT1_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CHIPID_CHREV (R) */
#define RBA_REG_SCU_CHIPID_CHREV_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_CHIPID_CHREV_LEN                                       RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_CHIPID_CHTEC (R) */
#define RBA_REG_SCU_CHIPID_CHTEC_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_CHIPID_CHTEC_LEN                                       RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CHIPID_CHID (RW) */
#define RBA_REG_SCU_CHIPID_CHID_POS                                        RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_CHIPID_CHID_LEN                                        RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_CHIPID_EEA (RH) */
#define RBA_REG_SCU_CHIPID_EEA_POS                                         RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_CHIPID_EEA_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_CHIPID_UCODE (RW) */
#define RBA_REG_SCU_CHIPID_UCODE_POS                                       RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_CHIPID_UCODE_LEN                                       RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_CHIPID_FSIZE (RW) */
#define RBA_REG_SCU_CHIPID_FSIZE_POS                                       RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_CHIPID_FSIZE_LEN                                       RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_CHIPID_SP (RW) */
#define RBA_REG_SCU_CHIPID_SP_POS                                          RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_CHIPID_SP_LEN                                          RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_CHIPID_SEC (RW) */
#define RBA_REG_SCU_CHIPID_SEC_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_CHIPID_SEC_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_MANID_DEPT (R) */
#define RBA_REG_SCU_MANID_DEPT_POS                                         RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_MANID_DEPT_LEN                                         RBA_REG_SCU_UL(5)

/* RBA_REG_SCU_MANID_MANUF (R) */
#define RBA_REG_SCU_MANID_MANUF_POS                                        RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_MANID_MANUF_LEN                                        RBA_REG_SCU_UL(11)

/* RBA_REG_SCU_SAFECON_HBT (RW) */
#define RBA_REG_SCU_SAFECON_HBT_POS                                        RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_SAFECON_HBT_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_SAFECON_RES (RW) */
#define RBA_REG_SCU_SAFECON_RES_POS                                        RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_SAFECON_RES_LEN                                        RBA_REG_SCU_UL(31)

/* RBA_REG_SCU_WDTCPU2SR_AE (RH) */
#define RBA_REG_SCU_WDTCPU2SR_AE_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_WDTCPU2SR_AE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_OE (RH) */
#define RBA_REG_SCU_WDTCPU2SR_OE_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_WDTCPU2SR_OE_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_IS0 (RH) */
#define RBA_REG_SCU_WDTCPU2SR_IS0_POS                                      RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_WDTCPU2SR_IS0_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_DS (RH) */
#define RBA_REG_SCU_WDTCPU2SR_DS_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_WDTCPU2SR_DS_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_TO (RH) */
#define RBA_REG_SCU_WDTCPU2SR_TO_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_WDTCPU2SR_TO_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_IS1 (RH) */
#define RBA_REG_SCU_WDTCPU2SR_IS1_POS                                      RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_WDTCPU2SR_IS1_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_US (RH) */
#define RBA_REG_SCU_WDTCPU2SR_US_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_WDTCPU2SR_US_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_PAS (RH) */
#define RBA_REG_SCU_WDTCPU2SR_PAS_POS                                      RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_WDTCPU2SR_PAS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_TCS (RH) */
#define RBA_REG_SCU_WDTCPU2SR_TCS_POS                                      RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_WDTCPU2SR_TCS_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_WDTCPU2SR_TCT (RH) */
#define RBA_REG_SCU_WDTCPU2SR_TCT_POS                                      RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_WDTCPU2SR_TCT_LEN                                      RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_WDTCPU2SR_TIM (RH) */
#define RBA_REG_SCU_WDTCPU2SR_TIM_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_WDTCPU2SR_TIM_LEN                                      RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_LBISTCTRL0_LBISTREQ (W) */
#define RBA_REG_SCU_LBISTCTRL0_LBISTREQ_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_LBISTCTRL0_LBISTREQ_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LBISTCTRL0_LBISTREQP (W) */
#define RBA_REG_SCU_LBISTCTRL0_LBISTREQP_POS                               RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_LBISTCTRL0_LBISTREQP_LEN                               RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LBISTCTRL0_PATTERNS (RW) */
#define RBA_REG_SCU_LBISTCTRL0_PATTERNS_POS                                RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_LBISTCTRL0_PATTERNS_LEN                                RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_LBISTCTRL1_SEED (RW) */
#define RBA_REG_SCU_LBISTCTRL1_SEED_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_LBISTCTRL1_SEED_LEN                                    RBA_REG_SCU_UL(23)

/* RBA_REG_SCU_LBISTCTRL1_SPLITSH (RW) */
#define RBA_REG_SCU_LBISTCTRL1_SPLITSH_POS                                 RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_LBISTCTRL1_SPLITSH_LEN                                 RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_LBISTCTRL1_BODY (RW) */
#define RBA_REG_SCU_LBISTCTRL1_BODY_POS                                    RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_LBISTCTRL1_BODY_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_LBISTCTRL1_LBISTFREQU (RW) */
#define RBA_REG_SCU_LBISTCTRL1_LBISTFREQU_POS                              RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_LBISTCTRL1_LBISTFREQU_LEN                              RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_LBISTCTRL2_SIGNATURE (RH) */
#define RBA_REG_SCU_LBISTCTRL2_SIGNATURE_POS                               RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_LBISTCTRL2_SIGNATURE_LEN                               RBA_REG_SCU_UL(24)

/* RBA_REG_SCU_LBISTCTRL2_LBISTDONE (RH) */
#define RBA_REG_SCU_LBISTCTRL2_LBISTDONE_POS                               RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_LBISTCTRL2_LBISTDONE_LEN                               RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDISC_PDIS0 (RW) */
#define RBA_REG_SCU_PDISC_PDIS0_POS                                        RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PDISC_PDIS0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDISC_PDIS1 (RW) */
#define RBA_REG_SCU_PDISC_PDIS1_POS                                        RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PDISC_PDIS1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRTRIM_EVR13TRIM (RW) */
#define RBA_REG_SCU_EVRTRIM_EVR13TRIM_POS                                  RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRTRIM_EVR13TRIM_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRTRIM_SDVOUTSEL (RW) */
#define RBA_REG_SCU_EVRTRIM_SDVOUTSEL_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRTRIM_SDVOUTSEL_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRTRIM_RES (R) */
#define RBA_REG_SCU_EVRTRIM_RES_POS                                        RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRTRIM_RES_LEN                                        RBA_REG_SCU_UL(14)

/* RBA_REG_SCU_EVRTRIM_SLCK (RWH) */
#define RBA_REG_SCU_EVRTRIM_SLCK_POS                                       RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVRTRIM_SLCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRTRIM_LCK (RH) */
#define RBA_REG_SCU_EVRTRIM_LCK_POS                                        RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRTRIM_LCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRADCSTAT_ADC13V (RH) */
#define RBA_REG_SCU_EVRADCSTAT_ADC13V_POS                                  RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRADCSTAT_ADC13V_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRADCSTAT_ADC33V (RH) */
#define RBA_REG_SCU_EVRADCSTAT_ADC33V_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRADCSTAT_ADC33V_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRADCSTAT_ADCSWDV (RH) */
#define RBA_REG_SCU_EVRADCSTAT_ADCSWDV_POS                                 RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRADCSTAT_ADCSWDV_LEN                                 RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRADCSTAT_VAL (RH) */
#define RBA_REG_SCU_EVRADCSTAT_VAL_POS                                     RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRADCSTAT_VAL_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRUVMON_EVR13UVVAL (RW) */
#define RBA_REG_SCU_EVRUVMON_EVR13UVVAL_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRUVMON_EVR13UVVAL_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRUVMON_EVR33UVVAL (RW) */
#define RBA_REG_SCU_EVRUVMON_EVR33UVVAL_POS                                RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRUVMON_EVR33UVVAL_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRUVMON_SWDUVVAL (RW) */
#define RBA_REG_SCU_EVRUVMON_SWDUVVAL_POS                                  RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRUVMON_SWDUVVAL_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRUVMON_SLCK (RWH) */
#define RBA_REG_SCU_EVRUVMON_SLCK_POS                                      RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVRUVMON_SLCK_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRUVMON_LCK (RH) */
#define RBA_REG_SCU_EVRUVMON_LCK_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRUVMON_LCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVROVMON_EVR13OVVAL (RW) */
#define RBA_REG_SCU_EVROVMON_EVR13OVVAL_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVROVMON_EVR13OVVAL_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVROVMON_EVR33OVVAL (RW) */
#define RBA_REG_SCU_EVROVMON_EVR33OVVAL_POS                                RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVROVMON_EVR33OVVAL_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVROVMON_SWDOVVAL (RW) */
#define RBA_REG_SCU_EVROVMON_SWDOVVAL_POS                                  RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVROVMON_SWDOVVAL_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVROVMON_SLCK (RWH) */
#define RBA_REG_SCU_EVROVMON_SLCK_POS                                      RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVROVMON_SLCK_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVROVMON_LCK (RH) */
#define RBA_REG_SCU_EVROVMON_LCK_POS                                       RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVROVMON_LCK_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRMONCTRL_EVR13OVMOD (RW) */
#define RBA_REG_SCU_EVRMONCTRL_EVR13OVMOD_POS                              RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRMONCTRL_EVR13OVMOD_LEN                              RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_EVR13UVMOD (RW) */
#define RBA_REG_SCU_EVRMONCTRL_EVR13UVMOD_POS                              RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EVRMONCTRL_EVR13UVMOD_LEN                              RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_EVR33OVMOD (RW) */
#define RBA_REG_SCU_EVRMONCTRL_EVR33OVMOD_POS                              RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRMONCTRL_EVR33OVMOD_LEN                              RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_EVR33UVMOD (RW) */
#define RBA_REG_SCU_EVRMONCTRL_EVR33UVMOD_POS                              RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EVRMONCTRL_EVR33UVMOD_LEN                              RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_SWDOVMOD (RW) */
#define RBA_REG_SCU_EVRMONCTRL_SWDOVMOD_POS                                RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRMONCTRL_SWDOVMOD_LEN                                RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_SWDUVMOD (RW) */
#define RBA_REG_SCU_EVRMONCTRL_SWDUVMOD_POS                                RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EVRMONCTRL_SWDUVMOD_LEN                                RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_EVRMONCTRL_SLCK (RWH) */
#define RBA_REG_SCU_EVRMONCTRL_SLCK_POS                                    RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVRMONCTRL_SLCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCTRL1_SDFREQSPRD (RW) */
#define RBA_REG_SCU_EVRSDCTRL1_SDFREQSPRD_POS                              RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSDCTRL1_SDFREQSPRD_LEN                              RBA_REG_SCU_UL(16)

/* RBA_REG_SCU_EVRSDCTRL1_SDFREQ (RW) */
#define RBA_REG_SCU_EVRSDCTRL1_SDFREQ_POS                                  RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRSDCTRL1_SDFREQ_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCTRL1_SDSTEP (RW) */
#define RBA_REG_SCU_EVRSDCTRL1_SDSTEP_POS                                  RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EVRSDCTRL1_SDSTEP_LEN                                  RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVRSDCTRL1_SDSAMPLE (RW) */
#define RBA_REG_SCU_EVRSDCTRL1_SDSAMPLE_POS                                RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_EVRSDCTRL1_SDSAMPLE_LEN                                RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCTRL1_LCK (RH) */
#define RBA_REG_SCU_EVRSDCTRL1_LCK_POS                                     RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCTRL1_LCK_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCTRL2_DRVP (RW) */
#define RBA_REG_SCU_EVRSDCTRL2_DRVP_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSDCTRL2_DRVP_LEN                                    RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCTRL2_SDMINMAXDC (RW) */
#define RBA_REG_SCU_EVRSDCTRL2_SDMINMAXDC_POS                              RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSDCTRL2_SDMINMAXDC_LEN                              RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCTRL2_DRVN (RW) */
#define RBA_REG_SCU_EVRSDCTRL2_DRVN_POS                                    RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRSDCTRL2_DRVN_LEN                                    RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCTRL2_SDLUT (RW) */
#define RBA_REG_SCU_EVRSDCTRL2_SDLUT_POS                                   RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EVRSDCTRL2_SDLUT_LEN                                   RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_EVRSDCTRL2_LCK (RH) */
#define RBA_REG_SCU_EVRSDCTRL2_LCK_POS                                     RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCTRL2_LCK_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCTRL3_SDPWMPRE (RW) */
#define RBA_REG_SCU_EVRSDCTRL3_SDPWMPRE_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSDCTRL3_SDPWMPRE_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCTRL3_SDPID (RW) */
#define RBA_REG_SCU_EVRSDCTRL3_SDPID_POS                                   RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSDCTRL3_SDPID_LEN                                   RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCTRL3_SDVOKLVL (RW) */
#define RBA_REG_SCU_EVRSDCTRL3_SDVOKLVL_POS                                RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRSDCTRL3_SDVOKLVL_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCTRL3_LCK (RH) */
#define RBA_REG_SCU_EVRSDCTRL3_LCK_POS                                     RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCTRL3_LCK_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCTRL4_SYNCDIV (RW) */
#define RBA_REG_SCU_EVRSDCTRL4_SYNCDIV_POS                                 RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSDCTRL4_SYNCDIV_LEN                                 RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EVRSDCTRL4_LCK (RH) */
#define RBA_REG_SCU_EVRSDCTRL4_LCK_POS                                     RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCTRL4_LCK_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCOEFF1_SD5P (RW) */
#define RBA_REG_SCU_EVRSDCOEFF1_SD5P_POS                                   RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSDCOEFF1_SD5P_LEN                                   RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF1_SD5I (RW) */
#define RBA_REG_SCU_EVRSDCOEFF1_SD5I_POS                                   RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSDCOEFF1_SD5I_LEN                                   RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF1_SD5D (RW) */
#define RBA_REG_SCU_EVRSDCOEFF1_SD5D_POS                                   RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRSDCOEFF1_SD5D_LEN                                   RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF1_LCK (RH) */
#define RBA_REG_SCU_EVRSDCOEFF1_LCK_POS                                    RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCOEFF1_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCOEFF2_SD33P (RW) */
#define RBA_REG_SCU_EVRSDCOEFF2_SD33P_POS                                  RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSDCOEFF2_SD33P_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF2_SD33I (RW) */
#define RBA_REG_SCU_EVRSDCOEFF2_SD33I_POS                                  RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSDCOEFF2_SD33I_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF2_SD33D (RW) */
#define RBA_REG_SCU_EVRSDCOEFF2_SD33D_POS                                  RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRSDCOEFF2_SD33D_LEN                                  RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF2_LCK (RH) */
#define RBA_REG_SCU_EVRSDCOEFF2_LCK_POS                                    RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCOEFF2_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCOEFF3_CT5REG0 (RW) */
#define RBA_REG_SCU_EVRSDCOEFF3_CT5REG0_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSDCOEFF3_CT5REG0_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF3_CT5REG1 (RW) */
#define RBA_REG_SCU_EVRSDCOEFF3_CT5REG1_POS                                RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSDCOEFF3_CT5REG1_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF3_CT5REG2 (RW) */
#define RBA_REG_SCU_EVRSDCOEFF3_CT5REG2_POS                                RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRSDCOEFF3_CT5REG2_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF3_LCK (RH) */
#define RBA_REG_SCU_EVRSDCOEFF3_LCK_POS                                    RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCOEFF3_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCOEFF4_CT5REG3 (RW) */
#define RBA_REG_SCU_EVRSDCOEFF4_CT5REG3_POS                                RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSDCOEFF4_CT5REG3_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF4_CT5REG4 (RW) */
#define RBA_REG_SCU_EVRSDCOEFF4_CT5REG4_POS                                RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSDCOEFF4_CT5REG4_LEN                                RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF4_LCK (RH) */
#define RBA_REG_SCU_EVRSDCOEFF4_LCK_POS                                    RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCOEFF4_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCOEFF5_CT33REG0 (RW) */
#define RBA_REG_SCU_EVRSDCOEFF5_CT33REG0_POS                               RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSDCOEFF5_CT33REG0_LEN                               RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF5_CT33REG1 (RW) */
#define RBA_REG_SCU_EVRSDCOEFF5_CT33REG1_POS                               RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSDCOEFF5_CT33REG1_LEN                               RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF5_CT33REG2 (RW) */
#define RBA_REG_SCU_EVRSDCOEFF5_CT33REG2_POS                               RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVRSDCOEFF5_CT33REG2_LEN                               RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF5_LCK (RH) */
#define RBA_REG_SCU_EVRSDCOEFF5_LCK_POS                                    RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCOEFF5_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVRSDCOEFF6_CT33REG3 (RW) */
#define RBA_REG_SCU_EVRSDCOEFF6_CT33REG3_POS                               RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVRSDCOEFF6_CT33REG3_LEN                               RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF6_CT33REG4 (RW) */
#define RBA_REG_SCU_EVRSDCOEFF6_CT33REG4_POS                               RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EVRSDCOEFF6_CT33REG4_LEN                               RBA_REG_SCU_UL(8)

/* RBA_REG_SCU_EVRSDCOEFF6_LCK (RH) */
#define RBA_REG_SCU_EVRSDCOEFF6_LCK_POS                                    RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVRSDCOEFF6_LCK_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVROSCCTRL_OSCTRIM (RW) */
#define RBA_REG_SCU_EVROSCCTRL_OSCTRIM_POS                                 RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EVROSCCTRL_OSCTRIM_LEN                                 RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_EVROSCCTRL_OSCPTAT (RW) */
#define RBA_REG_SCU_EVROSCCTRL_OSCPTAT_POS                                 RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EVROSCCTRL_OSCPTAT_LEN                                 RBA_REG_SCU_UL(6)

/* RBA_REG_SCU_EVROSCCTRL_OSCANASEL (RW) */
#define RBA_REG_SCU_EVROSCCTRL_OSCANASEL_POS                               RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_EVROSCCTRL_OSCANASEL_LEN                               RBA_REG_SCU_UL(4)

/* RBA_REG_SCU_EVROSCCTRL_HPBGTRIM (RW) */
#define RBA_REG_SCU_EVROSCCTRL_HPBGTRIM_POS                                RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EVROSCCTRL_HPBGTRIM_LEN                                RBA_REG_SCU_UL(7)

/* RBA_REG_SCU_EVROSCCTRL_HPBGCLKEN (RW) */
#define RBA_REG_SCU_EVROSCCTRL_HPBGCLKEN_POS                               RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EVROSCCTRL_HPBGCLKEN_LEN                               RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVROSCCTRL_OSC3V3 (RW) */
#define RBA_REG_SCU_EVROSCCTRL_OSC3V3_POS                                  RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EVROSCCTRL_OSC3V3_LEN                                  RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EVROSCCTRL_LCK (RH) */
#define RBA_REG_SCU_EVROSCCTRL_LCK_POS                                     RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_EVROSCCTRL_LCK_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCENABLE_OVEN0 (RW) */
#define RBA_REG_SCU_OVCENABLE_OVEN0_POS                                    RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_OVCENABLE_OVEN0_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCENABLE_OVEN1 (RW) */
#define RBA_REG_SCU_OVCENABLE_OVEN1_POS                                    RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_OVCENABLE_OVEN1_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCENABLE_OVEN2 (RW) */
#define RBA_REG_SCU_OVCENABLE_OVEN2_POS                                    RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_OVCENABLE_OVEN2_LEN                                    RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_CSEL0 (W) */
#define RBA_REG_SCU_OVCCON_CSEL0_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_OVCCON_CSEL0_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_CSEL1 (W) */
#define RBA_REG_SCU_OVCCON_CSEL1_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_OVCCON_CSEL1_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_CSEL2 (W) */
#define RBA_REG_SCU_OVCCON_CSEL2_POS                                       RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_OVCCON_CSEL2_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_OVSTRT (W) */
#define RBA_REG_SCU_OVCCON_OVSTRT_POS                                      RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_OVCCON_OVSTRT_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_OVSTP (W) */
#define RBA_REG_SCU_OVCCON_OVSTP_POS                                       RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_OVCCON_OVSTP_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_DCINVAL (W) */
#define RBA_REG_SCU_OVCCON_DCINVAL_POS                                     RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_OVCCON_DCINVAL_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_OVCONF (RW) */
#define RBA_REG_SCU_OVCCON_OVCONF_POS                                      RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_OVCCON_OVCONF_LEN                                      RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_OVCCON_POVCONF (W) */
#define RBA_REG_SCU_OVCCON_POVCONF_POS                                     RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_OVCCON_POVCONF_LEN                                     RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_EXIS0 (RW) */
#define RBA_REG_SCU_EICR0_EXIS0_POS                                        RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EICR0_EXIS0_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR0_FEN0 (RW) */
#define RBA_REG_SCU_EICR0_FEN0_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EICR0_FEN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_REN0 (RW) */
#define RBA_REG_SCU_EICR0_REN0_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_EICR0_REN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_LDEN0 (RW) */
#define RBA_REG_SCU_EICR0_LDEN0_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EICR0_LDEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_EIEN0 (RW) */
#define RBA_REG_SCU_EICR0_EIEN0_POS                                        RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_EICR0_EIEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_INP0 (RW) */
#define RBA_REG_SCU_EICR0_INP0_POS                                         RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EICR0_INP0_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR0_EXIS1 (RW) */
#define RBA_REG_SCU_EICR0_EXIS1_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EICR0_EXIS1_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR0_FEN1 (RW) */
#define RBA_REG_SCU_EICR0_FEN1_POS                                         RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EICR0_FEN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_REN1 (RW) */
#define RBA_REG_SCU_EICR0_REN1_POS                                         RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_EICR0_REN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_LDEN1 (RW) */
#define RBA_REG_SCU_EICR0_LDEN1_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EICR0_LDEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_EIEN1 (RW) */
#define RBA_REG_SCU_EICR0_EIEN1_POS                                        RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EICR0_EIEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR0_INP1 (RW) */
#define RBA_REG_SCU_EICR0_INP1_POS                                         RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EICR0_INP1_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR1_EXIS0 (RW) */
#define RBA_REG_SCU_EICR1_EXIS0_POS                                        RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EICR1_EXIS0_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR1_FEN0 (RW) */
#define RBA_REG_SCU_EICR1_FEN0_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EICR1_FEN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_REN0 (RW) */
#define RBA_REG_SCU_EICR1_REN0_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_EICR1_REN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_LDEN0 (RW) */
#define RBA_REG_SCU_EICR1_LDEN0_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EICR1_LDEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_EIEN0 (RW) */
#define RBA_REG_SCU_EICR1_EIEN0_POS                                        RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_EICR1_EIEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_INP0 (RW) */
#define RBA_REG_SCU_EICR1_INP0_POS                                         RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EICR1_INP0_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR1_EXIS1 (RW) */
#define RBA_REG_SCU_EICR1_EXIS1_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EICR1_EXIS1_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR1_FEN1 (RW) */
#define RBA_REG_SCU_EICR1_FEN1_POS                                         RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EICR1_FEN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_REN1 (RW) */
#define RBA_REG_SCU_EICR1_REN1_POS                                         RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_EICR1_REN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_LDEN1 (RW) */
#define RBA_REG_SCU_EICR1_LDEN1_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EICR1_LDEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_EIEN1 (RW) */
#define RBA_REG_SCU_EICR1_EIEN1_POS                                        RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EICR1_EIEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR1_INP1 (RW) */
#define RBA_REG_SCU_EICR1_INP1_POS                                         RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EICR1_INP1_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR2_EXIS0 (RW) */
#define RBA_REG_SCU_EICR2_EXIS0_POS                                        RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EICR2_EXIS0_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR2_FEN0 (RW) */
#define RBA_REG_SCU_EICR2_FEN0_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EICR2_FEN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_REN0 (RW) */
#define RBA_REG_SCU_EICR2_REN0_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_EICR2_REN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_LDEN0 (RW) */
#define RBA_REG_SCU_EICR2_LDEN0_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EICR2_LDEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_EIEN0 (RW) */
#define RBA_REG_SCU_EICR2_EIEN0_POS                                        RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_EICR2_EIEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_INP0 (RW) */
#define RBA_REG_SCU_EICR2_INP0_POS                                         RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EICR2_INP0_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR2_EXIS1 (RW) */
#define RBA_REG_SCU_EICR2_EXIS1_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EICR2_EXIS1_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR2_FEN1 (RW) */
#define RBA_REG_SCU_EICR2_FEN1_POS                                         RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EICR2_FEN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_REN1 (RW) */
#define RBA_REG_SCU_EICR2_REN1_POS                                         RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_EICR2_REN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_LDEN1 (RW) */
#define RBA_REG_SCU_EICR2_LDEN1_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EICR2_LDEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_EIEN1 (RW) */
#define RBA_REG_SCU_EICR2_EIEN1_POS                                        RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EICR2_EIEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR2_INP1 (RW) */
#define RBA_REG_SCU_EICR2_INP1_POS                                         RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EICR2_INP1_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR3_EXIS0 (RW) */
#define RBA_REG_SCU_EICR3_EXIS0_POS                                        RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EICR3_EXIS0_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR3_FEN0 (RW) */
#define RBA_REG_SCU_EICR3_FEN0_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_EICR3_FEN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_REN0 (RW) */
#define RBA_REG_SCU_EICR3_REN0_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_EICR3_REN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_LDEN0 (RW) */
#define RBA_REG_SCU_EICR3_LDEN0_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_EICR3_LDEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_EIEN0 (RW) */
#define RBA_REG_SCU_EICR3_EIEN0_POS                                        RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_EICR3_EIEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_INP0 (RW) */
#define RBA_REG_SCU_EICR3_INP0_POS                                         RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_EICR3_INP0_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR3_EXIS1 (RW) */
#define RBA_REG_SCU_EICR3_EXIS1_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_EICR3_EXIS1_LEN                                        RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EICR3_FEN1 (RW) */
#define RBA_REG_SCU_EICR3_FEN1_POS                                         RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_EICR3_FEN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_REN1 (RW) */
#define RBA_REG_SCU_EICR3_REN1_POS                                         RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_EICR3_REN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_LDEN1 (RW) */
#define RBA_REG_SCU_EICR3_LDEN1_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_EICR3_LDEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_EIEN1 (RW) */
#define RBA_REG_SCU_EICR3_EIEN1_POS                                        RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_EICR3_EIEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EICR3_INP1 (RW) */
#define RBA_REG_SCU_EICR3_INP1_POS                                         RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_EICR3_INP1_LEN                                         RBA_REG_SCU_UL(3)

/* RBA_REG_SCU_EIFR_INTF0 (RH) */
#define RBA_REG_SCU_EIFR_INTF0_POS                                         RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_EIFR_INTF0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF1 (RH) */
#define RBA_REG_SCU_EIFR_INTF1_POS                                         RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_EIFR_INTF1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF2 (RH) */
#define RBA_REG_SCU_EIFR_INTF2_POS                                         RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_EIFR_INTF2_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF3 (RH) */
#define RBA_REG_SCU_EIFR_INTF3_POS                                         RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_EIFR_INTF3_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF4 (RH) */
#define RBA_REG_SCU_EIFR_INTF4_POS                                         RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_EIFR_INTF4_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF5 (RH) */
#define RBA_REG_SCU_EIFR_INTF5_POS                                         RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_EIFR_INTF5_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF6 (RH) */
#define RBA_REG_SCU_EIFR_INTF6_POS                                         RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_EIFR_INTF6_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_EIFR_INTF7 (RH) */
#define RBA_REG_SCU_EIFR_INTF7_POS                                         RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_EIFR_INTF7_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS0 (W) */
#define RBA_REG_SCU_FMR_FS0_POS                                            RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_FMR_FS0_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS1 (W) */
#define RBA_REG_SCU_FMR_FS1_POS                                            RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_FMR_FS1_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS2 (W) */
#define RBA_REG_SCU_FMR_FS2_POS                                            RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_FMR_FS2_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS3 (W) */
#define RBA_REG_SCU_FMR_FS3_POS                                            RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_FMR_FS3_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS4 (W) */
#define RBA_REG_SCU_FMR_FS4_POS                                            RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_FMR_FS4_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS5 (W) */
#define RBA_REG_SCU_FMR_FS5_POS                                            RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_FMR_FS5_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS6 (W) */
#define RBA_REG_SCU_FMR_FS6_POS                                            RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_FMR_FS6_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FS7 (W) */
#define RBA_REG_SCU_FMR_FS7_POS                                            RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_FMR_FS7_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC0 (W) */
#define RBA_REG_SCU_FMR_FC0_POS                                            RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_FMR_FC0_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC1 (W) */
#define RBA_REG_SCU_FMR_FC1_POS                                            RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_FMR_FC1_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC2 (W) */
#define RBA_REG_SCU_FMR_FC2_POS                                            RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_FMR_FC2_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC3 (W) */
#define RBA_REG_SCU_FMR_FC3_POS                                            RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_FMR_FC3_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC4 (W) */
#define RBA_REG_SCU_FMR_FC4_POS                                            RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_FMR_FC4_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC5 (W) */
#define RBA_REG_SCU_FMR_FC5_POS                                            RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_FMR_FC5_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC6 (W) */
#define RBA_REG_SCU_FMR_FC6_POS                                            RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_FMR_FC6_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_FMR_FC7 (W) */
#define RBA_REG_SCU_FMR_FC7_POS                                            RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_FMR_FC7_LEN                                            RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR0 (RH) */
#define RBA_REG_SCU_PDRR_PDR0_POS                                          RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_PDRR_PDR0_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR1 (RH) */
#define RBA_REG_SCU_PDRR_PDR1_POS                                          RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_PDRR_PDR1_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR2 (RH) */
#define RBA_REG_SCU_PDRR_PDR2_POS                                          RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_PDRR_PDR2_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR3 (RH) */
#define RBA_REG_SCU_PDRR_PDR3_POS                                          RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_PDRR_PDR3_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR4 (RH) */
#define RBA_REG_SCU_PDRR_PDR4_POS                                          RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_PDRR_PDR4_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR5 (RH) */
#define RBA_REG_SCU_PDRR_PDR5_POS                                          RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_PDRR_PDR5_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR6 (RH) */
#define RBA_REG_SCU_PDRR_PDR6_POS                                          RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_PDRR_PDR6_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_PDRR_PDR7 (RH) */
#define RBA_REG_SCU_PDRR_PDR7_POS                                          RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_PDRR_PDR7_LEN                                          RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN00 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN00_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_IGCRx_IPEN00_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN01 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN01_POS                                       RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_IGCRx_IPEN01_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN02 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN02_POS                                       RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_IGCRx_IPEN02_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN03 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN03_POS                                       RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_IGCRx_IPEN03_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN04 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN04_POS                                       RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_IGCRx_IPEN04_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN05 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN05_POS                                       RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_IGCRx_IPEN05_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN06 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN06_POS                                       RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_IGCRx_IPEN06_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN07 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN07_POS                                       RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_IGCRx_IPEN07_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_GEEN0 (RW) */
#define RBA_REG_SCU_IGCRx_GEEN0_POS                                        RBA_REG_SCU_UL(13)
#define RBA_REG_SCU_IGCRx_GEEN0_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IGP0 (RW) */
#define RBA_REG_SCU_IGCRx_IGP0_POS                                         RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_IGCRx_IGP0_LEN                                         RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_IGCRx_IPEN10 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN10_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_IGCRx_IPEN10_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN11 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN11_POS                                       RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_IGCRx_IPEN11_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN12 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN12_POS                                       RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_IGCRx_IPEN12_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN13 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN13_POS                                       RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_IGCRx_IPEN13_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN14 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN14_POS                                       RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_IGCRx_IPEN14_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN15 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN15_POS                                       RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_IGCRx_IPEN15_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN16 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN16_POS                                       RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_IGCRx_IPEN16_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IPEN17 (RW) */
#define RBA_REG_SCU_IGCRx_IPEN17_POS                                       RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_IGCRx_IPEN17_LEN                                       RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_GEEN1 (RW) */
#define RBA_REG_SCU_IGCRx_GEEN1_POS                                        RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_IGCRx_GEEN1_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_IGCRx_IGP1 (RW) */
#define RBA_REG_SCU_IGCRx_IGP1_POS                                         RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_IGCRx_IGP1_LEN                                         RBA_REG_SCU_UL(2)

/* RBA_REG_SCU_DTSLIM_LOWER (RW) */
#define RBA_REG_SCU_DTSLIM_LOWER_POS                                       RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_DTSLIM_LOWER_LEN                                       RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_DTSLIM_LLU (RWH) */
#define RBA_REG_SCU_DTSLIM_LLU_POS                                         RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_DTSLIM_LLU_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSLIM_UPPER (RW) */
#define RBA_REG_SCU_DTSLIM_UPPER_POS                                       RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_DTSLIM_UPPER_LEN                                       RBA_REG_SCU_UL(10)

/* RBA_REG_SCU_DTSLIM_SLCK (RW) */
#define RBA_REG_SCU_DTSLIM_SLCK_POS                                        RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_DTSLIM_SLCK_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_DTSLIM_UOF (RH) */
#define RBA_REG_SCU_DTSLIM_UOF_POS                                         RBA_REG_SCU_UL(31)
#define RBA_REG_SCU_DTSLIM_UOF_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN0 (RW) */
#define RBA_REG_SCU_ACCEN0_EN0_POS                                         RBA_REG_SCU_UL(0)
#define RBA_REG_SCU_ACCEN0_EN0_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN1 (RW) */
#define RBA_REG_SCU_ACCEN0_EN1_POS                                         RBA_REG_SCU_UL(1)
#define RBA_REG_SCU_ACCEN0_EN1_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN2 (RW) */
#define RBA_REG_SCU_ACCEN0_EN2_POS                                         RBA_REG_SCU_UL(2)
#define RBA_REG_SCU_ACCEN0_EN2_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN3 (RW) */
#define RBA_REG_SCU_ACCEN0_EN3_POS                                         RBA_REG_SCU_UL(3)
#define RBA_REG_SCU_ACCEN0_EN3_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN4 (RW) */
#define RBA_REG_SCU_ACCEN0_EN4_POS                                         RBA_REG_SCU_UL(4)
#define RBA_REG_SCU_ACCEN0_EN4_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN5 (RW) */
#define RBA_REG_SCU_ACCEN0_EN5_POS                                         RBA_REG_SCU_UL(5)
#define RBA_REG_SCU_ACCEN0_EN5_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN6 (RW) */
#define RBA_REG_SCU_ACCEN0_EN6_POS                                         RBA_REG_SCU_UL(6)
#define RBA_REG_SCU_ACCEN0_EN6_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN7 (RW) */
#define RBA_REG_SCU_ACCEN0_EN7_POS                                         RBA_REG_SCU_UL(7)
#define RBA_REG_SCU_ACCEN0_EN7_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN8 (RW) */
#define RBA_REG_SCU_ACCEN0_EN8_POS                                         RBA_REG_SCU_UL(8)
#define RBA_REG_SCU_ACCEN0_EN8_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN9 (RW) */
#define RBA_REG_SCU_ACCEN0_EN9_POS                                         RBA_REG_SCU_UL(9)
#define RBA_REG_SCU_ACCEN0_EN9_LEN                                         RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN10 (RW) */
#define RBA_REG_SCU_ACCEN0_EN10_POS                                        RBA_REG_SCU_UL(10)
#define RBA_REG_SCU_ACCEN0_EN10_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN11 (RW) */
#define RBA_REG_SCU_ACCEN0_EN11_POS                                        RBA_REG_SCU_UL(11)
#define RBA_REG_SCU_ACCEN0_EN11_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN12 (RW) */
#define RBA_REG_SCU_ACCEN0_EN12_POS                                        RBA_REG_SCU_UL(12)
#define RBA_REG_SCU_ACCEN0_EN12_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN13 (RW) */
#define RBA_REG_SCU_ACCEN0_EN13_POS                                        RBA_REG_SCU_UL(13)
#define RBA_REG_SCU_ACCEN0_EN13_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN14 (RW) */
#define RBA_REG_SCU_ACCEN0_EN14_POS                                        RBA_REG_SCU_UL(14)
#define RBA_REG_SCU_ACCEN0_EN14_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN15 (RW) */
#define RBA_REG_SCU_ACCEN0_EN15_POS                                        RBA_REG_SCU_UL(15)
#define RBA_REG_SCU_ACCEN0_EN15_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN16 (RW) */
#define RBA_REG_SCU_ACCEN0_EN16_POS                                        RBA_REG_SCU_UL(16)
#define RBA_REG_SCU_ACCEN0_EN16_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN17 (RW) */
#define RBA_REG_SCU_ACCEN0_EN17_POS                                        RBA_REG_SCU_UL(17)
#define RBA_REG_SCU_ACCEN0_EN17_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN18 (RW) */
#define RBA_REG_SCU_ACCEN0_EN18_POS                                        RBA_REG_SCU_UL(18)
#define RBA_REG_SCU_ACCEN0_EN18_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN19 (RW) */
#define RBA_REG_SCU_ACCEN0_EN19_POS                                        RBA_REG_SCU_UL(19)
#define RBA_REG_SCU_ACCEN0_EN19_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN20 (RW) */
#define RBA_REG_SCU_ACCEN0_EN20_POS                                        RBA_REG_SCU_UL(20)
#define RBA_REG_SCU_ACCEN0_EN20_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN21 (RW) */
#define RBA_REG_SCU_ACCEN0_EN21_POS                                        RBA_REG_SCU_UL(21)
#define RBA_REG_SCU_ACCEN0_EN21_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN22 (RW) */
#define RBA_REG_SCU_ACCEN0_EN22_POS                                        RBA_REG_SCU_UL(22)
#define RBA_REG_SCU_ACCEN0_EN22_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN23 (RW) */
#define RBA_REG_SCU_ACCEN0_EN23_POS                                        RBA_REG_SCU_UL(23)
#define RBA_REG_SCU_ACCEN0_EN23_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN24 (RW) */
#define RBA_REG_SCU_ACCEN0_EN24_POS                                        RBA_REG_SCU_UL(24)
#define RBA_REG_SCU_ACCEN0_EN24_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN25 (RW) */
#define RBA_REG_SCU_ACCEN0_EN25_POS                                        RBA_REG_SCU_UL(25)
#define RBA_REG_SCU_ACCEN0_EN25_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN26 (RW) */
#define RBA_REG_SCU_ACCEN0_EN26_POS                                        RBA_REG_SCU_UL(26)
#define RBA_REG_SCU_ACCEN0_EN26_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN27 (RW) */
#define RBA_REG_SCU_ACCEN0_EN27_POS                                        RBA_REG_SCU_UL(27)
#define RBA_REG_SCU_ACCEN0_EN27_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN28 (RW) */
#define RBA_REG_SCU_ACCEN0_EN28_POS                                        RBA_REG_SCU_UL(28)
#define RBA_REG_SCU_ACCEN0_EN28_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN29 (RW) */
#define RBA_REG_SCU_ACCEN0_EN29_POS                                        RBA_REG_SCU_UL(29)
#define RBA_REG_SCU_ACCEN0_EN29_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN30 (RW) */
#define RBA_REG_SCU_ACCEN0_EN30_POS                                        RBA_REG_SCU_UL(30)
#define RBA_REG_SCU_ACCEN0_EN30_LEN                                        RBA_REG_SCU_UL(1)

/* RBA_REG_SCU_ACCEN0_EN31 (RW) */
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
